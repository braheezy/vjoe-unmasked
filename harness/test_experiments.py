from __future__ import annotations

import argparse
import contextlib
import io
import json
import shutil
import sqlite3
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from harness.decompctl import Queue, capture_worker_result, coordinator_lock, run_agent_process, run_factory, run_worker, validate_result
from harness.experiments import (
    artifacts, attempt_history, audit, best_candidate, event_usage,
    restore_checkpoint, save_checkpoint,
)
from tools.decomp_progress import begin_experiment, finish_experiment, scratch_files


class ExperimentTests(unittest.TestCase):
    unit = "redhot/movie"
    function = "fn_test"
    expected = bytes.fromhex("4e800020")

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.queue = Queue(self.root / "queue.sqlite3")
        self.addCleanup(self.queue.close)
        self.add_task(self.unit, self.function)
        asm = self.root / "build/GVJE08/asm/redhot/movie.s"
        asm.parent.mkdir(parents=True)
        asm.write_text(".fn fn_test, global\n/* 80000000 00000000  4E 80 00 20 */ blr\n.endfn fn_test\n")
        source = self.root / "src/redhot/movie.c"
        source.parent.mkdir(parents=True)
        source.write_text("void fn_test(void) {}\n")

    def add_task(self, unit, function):
        with self.queue.connection:
            self.queue.connection.execute("""
                INSERT INTO tasks (unit,function,size,kind,compiler,version,status,updated_at)
                VALUES (?,?,4,'tiny','prodg','3.9.3','ready','now')
            """, (unit, function))

    def claim(self, queue=None):
        row = (queue or self.queue).claim(unit=self.unit, function=self.function, owner="test",
                               compiler="prodg", worktree_root=self.root / "worktrees")
        workspace = Path(row["worktree_path"])
        workspace.mkdir(parents=True)
        shutil.copytree(self.root / "src", workspace / "src")
        return row, workspace

    def candidate(self, workspace, text="void fn_test(void) {}", actual=None):
        for relative, content in zip(scratch_files(self.unit, self.function), (text, "#pragma once", "Try a different temporary.")):
            path = workspace / relative
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content)
        experiment = begin_experiment(workspace, self.unit, self.function, "3.9.3", self.expected)
        if actual is not None:
            finish_experiment(experiment, actual)
        return experiment

    def capture(self, row, kind="codegen", next_experiment="Shorten the temporary lifetime.", dependencies=None, queue=None):
        return capture_worker_result(
            root=self.root, queue=queue or self.queue, row=row,
            result={"unit": row["unit"], "function": row["function"], "status": "blocked",
                    "byte_check": "BLOCKED", "summary": "Candidate needs work.", "experiments": ["Tried a pointer local."],
                    "failure_kind": kind, "next_experiment": next_experiment, "dependencies": dependencies or []},
            result_file=self.root / "unused.json", events_file=self.root / "missing-events.jsonl")

    def test_timeout_preserves_uncompiled_candidate_and_resumes(self):
        row, workspace = self.claim()
        self.candidate(workspace, text="/* unfinished */", actual=None)
        self.capture(row, kind="timeout", next_experiment="")
        shutil.rmtree(workspace)
        self.assertEqual(self.queue.resume_candidates(unit=None, max_attempts=3), 1)
        row, workspace = self.claim()
        context = restore_checkpoint(self.root, row, workspace)
        self.assertTrue(context["must_recheck"])
        self.assertEqual((workspace / scratch_files(self.unit, self.function)[0]).read_text(), "/* unfinished */")
        self.assertEqual(context["history"][0]["failure_kind"], "timeout")
        self.assertIn("Re-run", context["history"][0]["next_experiment"])

    def test_restore_best_measured_candidate_instead_of_last_regression(self):
        row, workspace = self.claim()
        self.candidate(workspace, "/* better */", b"\x4e\x80\x00\x21")
        self.candidate(workspace, "/* worse */", b"\x00\x00\x00\x00")
        self.capture(row)
        shutil.rmtree(workspace)
        self.queue.release(self.unit, self.function)
        row, workspace = self.claim()
        context = restore_checkpoint(self.root, row, workspace)
        self.assertEqual(context["best_measurement"]["mismatched_bytes"], 1)
        self.assertEqual((workspace / scratch_files(self.unit, self.function)[0]).read_text(), "/* better */")
        self.assertEqual(self.queue.get(self.unit, self.function)["best_mismatched_bytes"], 1)

    def test_stale_or_corrupt_measurements_are_not_ranked(self):
        row, workspace = self.claim()
        self.candidate(workspace, actual=self.expected)
        self.capture(row)
        best = best_candidate(self.root, row)
        self.assertIsNotNone(best)
        (best[0] / "fn_test.c").write_text("corrupted")
        self.assertIsNone(best_candidate(self.root, row))

    def test_restore_coordinator_checkpoint_keeps_corrected_candidate_and_notes(self):
        row, workspace = self.claim()
        self.candidate(workspace, "/* old candidate */")
        self.capture(row)
        shutil.rmtree(workspace)
        self.queue.release(self.unit, self.function)
        row, workspace = self.claim()
        row = dict(row)
        archive = artifacts(self.root, self.unit, self.function)
        corrected = archive / "attempt-1-recovery.checkpoint"
        shutil.copytree(archive / "attempt-1.checkpoint", corrected)
        source, _, notes = scratch_files(self.unit, self.function)
        (corrected / source).write_text("/* ABI-correct candidate */")
        (corrected / notes).write_text("Retain the established int-return API.")
        row["checkpoint_path"] = str(corrected)
        context = restore_checkpoint(self.root, row, workspace)
        self.assertTrue(context["must_recheck"])
        self.assertEqual((workspace / source).read_text(), "/* ABI-correct candidate */")
        self.assertEqual((workspace / notes).read_text(), "Retain the established int-return API.")

    def test_restore_explicit_checkpoint_cannot_escape_its_task_archive(self):
        row, workspace = self.claim()
        self.candidate(workspace, "/* preserved candidate */")
        self.capture(row)
        shutil.rmtree(workspace)
        self.queue.release(self.unit, self.function)
        row, workspace = self.claim()
        row = dict(row)
        archive = artifacts(self.root, self.unit, self.function)
        outside = self.root / "another-task.checkpoint"
        shutil.copytree(archive / "attempt-1.checkpoint", outside)
        source = scratch_files(self.unit, self.function)[0]
        (outside / source).write_text("/* unrelated source */")
        escape = archive / "attempt-escape.checkpoint"
        escape.symlink_to(outside, target_is_directory=True)
        for checkpoint in (outside, escape):
            with self.subTest(checkpoint=checkpoint):
                row["checkpoint_path"] = str(checkpoint)
                restore_checkpoint(self.root, row, workspace)
                self.assertEqual((workspace / source).read_text(), "/* preserved candidate */")

    def test_target_change_invalidates_best_measurement(self):
        row, workspace = self.claim()
        self.candidate(workspace, actual=self.expected)
        self.capture(row)
        asm = self.root / "build/GVJE08/asm/redhot/movie.s"
        asm.write_text(asm.read_text().replace("4E 80 00 20", "4E 80 00 21"))
        self.assertIsNone(best_candidate(self.root, row))

    def test_retries_require_candidate_plan_and_budget(self):
        row, workspace = self.claim()
        self.candidate(workspace, actual=b"\x4e\x80\x00\x21")
        self.capture(row, next_experiment="")
        self.assertEqual(self.queue.resume_candidates(unit=None, max_attempts=3), 0)
        self.capture(row)
        self.assertEqual(self.queue.resume_candidates(unit=None, max_attempts=1), 0)
        self.assertEqual(self.queue.resume_candidates(unit=None, max_attempts=3), 1)

    def test_shared_dependencies_require_all_resolutions(self):
        row, workspace = self.claim()
        self.candidate(workspace)
        self.capture(row, kind="types", dependencies=["types/player", "compiler/prodg"])
        self.assertEqual(self.queue.resume_candidates(unit=None, max_attempts=10), 0)
        self.assertEqual(self.queue.resolve_blocker("types/player", "Offsets verified against three callers."), 0)
        self.assertEqual(self.queue.resolve_blocker("compiler/prodg", "Compiler probe matches."), 1)
        self.assertEqual(self.queue.get(self.unit, self.function)["status"], "ready")
        with self.assertRaises(ValueError):
            self.queue.resolve_blocker("compiler/prodg", "Repeated resolution")

    def test_open_dependency_prevents_manual_release_from_dispatching(self):
        row, workspace = self.claim()
        self.candidate(workspace)
        self.capture(row, kind="tooling", dependencies=["tooling/relocations"])
        self.queue.release(self.unit, self.function)
        self.assertEqual(self.queue.dispatchable_count(None), 0)
        with self.assertRaisesRegex(ValueError, "no ready task"):
            self.claim()

    def test_checkpoint_skips_symlinks(self):
        row, workspace = self.claim()
        source = workspace / scratch_files(self.unit, self.function)[0]
        source.parent.mkdir(parents=True)
        source.symlink_to(self.root / "src/redhot/movie.c")
        self.assertIsNone(save_checkpoint(self.root, row))

    def test_legacy_results_remain_readable_and_classified(self):
        directory = artifacts(self.root, self.unit, self.function)
        directory.mkdir(parents=True)
        legacy = {"unit": self.unit, "function": self.function, "status": "blocked",
                  "byte_check": "BLOCKED", "summary": "Only relocation fields differ", "experiments": []}
        (directory / "attempt-3.result.json").write_text(json.dumps(legacy))
        self.assertEqual(validate_result(legacy, unit=self.unit, function=self.function), legacy)
        self.assertEqual(attempt_history(self.root, self.unit, self.function)[0]["failure_kind"], "relocation")
        self.assertEqual(audit(self.root)["latest_outcomes"], {"relocation": 1})

    def test_worker_exception_archives_before_cleanup(self):
        args = argparse.Namespace()
        def execute(args, root, queue):
            row, workspace = self.claim()
            args._worker_workspace = str(workspace)
            args._worker_row = row
            self.candidate(workspace, text="/* interrupted */")
            raise RuntimeError("agent disconnected")
        with patch("harness.decompctl._run_worker_without_cleanup", side_effect=execute), \
             patch("harness.decompctl.remove_worker_workspace", side_effect=lambda root, workspace: shutil.rmtree(workspace)):
            with self.assertRaisesRegex(RuntimeError, "disconnected"):
                run_worker(args, self.root, self.queue)
        self.assertFalse(Path(args._worker_workspace).exists())
        row = self.queue.get(self.unit, self.function)
        self.assertTrue(Path(row["checkpoint_path"]).exists())
        self.assertEqual(row["failure_kind"], "infrastructure")

    def test_factory_resumes_and_stops_after_no_progress(self):
        args = argparse.Namespace(workers=2, unit=self.unit, max_tasks=10, max_attempts=8,
                                  max_stagnant_attempts=2, codex="codex", model=None, owner="test",
                                  agent_timeout_seconds=60, sandbox="danger-full-access", approval="never",
                                  skip_review=True, skip_byte_check=False, skip_final_check=True)
        calls = []
        def worker(args, root, queue):
            row, workspace = self.claim(queue)
            args._worker_row = row
            calls.append(row["attempts"])
            self.candidate(workspace, actual=b"\x4e\x80\x00\x21")
            self.capture(row, queue=queue)
            shutil.rmtree(workspace)
            return 1
        with patch.object(Queue, "sync", return_value=1), \
             patch("harness.decompctl.ensure_worker_cli"), \
             patch("harness.decompctl.run_worker", side_effect=worker), \
             contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(run_factory(args, self.root, self.queue.path), 0)
        self.assertEqual(calls, [1, 2, 3])
        self.assertEqual(self.queue.get(self.unit, self.function)["stagnant_attempts"], 2)

    def test_size_difference_counts_missing_bytes(self):
        row, workspace = self.claim()
        experiment = self.candidate(workspace)
        record = finish_experiment(experiment, self.expected + b"1234")
        self.assertEqual(record["mismatched_bytes"], 4)
        self.assertEqual(record["status"], "diff")

    def test_recover_dead_owner_preserves_candidate_before_clearing_path(self):
        row, workspace = self.claim()
        self.candidate(workspace, text="/* coordinator died */")
        self.assertEqual(self.queue.recover_owner("test", reason="coordinator died", root=self.root), 1)
        row, workspace = self.claim()
        restore_checkpoint(self.root, row, workspace)
        self.assertEqual((workspace / scratch_files(self.unit, self.function)[0]).read_text(), "/* coordinator died */")

    def test_factory_max_tasks_bounds_retries(self):
        args = argparse.Namespace(workers=1, unit=self.unit, max_tasks=1, max_attempts=8,
                                  max_stagnant_attempts=2, codex="codex", model=None, owner="test",
                                  agent_timeout_seconds=60, sandbox="danger-full-access", approval="never",
                                  skip_review=True, skip_byte_check=False, skip_final_check=True)
        def worker(args, root, queue):
            row, workspace = self.claim(queue)
            args._worker_row = row
            self.candidate(workspace, actual=b"\x4e\x80\x00\x21")
            self.capture(row, queue=queue)
            return 1
        with patch.object(Queue, "sync", return_value=1), \
             patch("harness.decompctl.ensure_worker_cli"), \
             patch("harness.decompctl.run_worker", side_effect=worker) as runner, \
             contextlib.redirect_stdout(io.StringIO()):
            run_factory(args, self.root, self.queue.path)
        self.assertEqual(runner.call_count, 1)

    def test_timeout_kills_agent_process_group_before_returning(self):
        with patch("harness.decompctl.subprocess.Popen") as popen, \
             patch("harness.decompctl.os.killpg") as kill:
            process = popen.return_value.__enter__.return_value
            process.pid = 321
            process.communicate.side_effect = [subprocess.TimeoutExpired("agent", 1), (None, None)]
            with self.assertRaises(subprocess.TimeoutExpired):
                run_agent_process(["agent"], input="prompt", timeout=1, text=True)
            self.assertEqual(kill.call_args.args[0], 321)
            self.assertTrue(popen.call_args.kwargs["start_new_session"])

    def test_usage_is_unknown_when_missing_and_sums_completed_turns(self):
        events = self.root / "events.jsonl"
        events.write_text('invalid partial line\n{"type":"turn.completed","usage":{"input_tokens":12,"output_tokens":3}}\n'
                          '{"type":"turn.completed","usage":{"input_tokens":5,"output_tokens":2}}\n')
        self.assertEqual(event_usage(events), {"input_tokens": 17, "output_tokens": 5})
        self.assertIsNone(event_usage(self.root / "missing"))

    def test_checker_compares_relocated_candidate_to_linked_asm(self):
        from tools import decomp_function as helper
        row, workspace = self.claim()
        self.candidate(workspace)
        # The split object's relocation placeholders differ from original linked instructions.
        asm = workspace / "build/GVJE08/asm/redhot/movie.s"
        asm.parent.mkdir(parents=True)
        asm.write_text(".fn fn_test, global\n/* 80000000 00000000  48 12 34 55 */ bl target\n.endfn fn_test\n")
        obj = workspace / "build/GVJE08/obj/redhot/movie.o"
        obj.parent.mkdir(parents=True)
        obj.write_bytes(b"unresolved split object")
        def relocate(obj, data, symbols, **kwargs):
            data[:] = bytes.fromhex("48123455")
        previous = Path.cwd()
        try:
            import os
            os.chdir(workspace)
            with patch.object(helper, "ensure_tool"), patch.object(helper, "compile_c_source"), \
                 patch.object(helper, "read_function_metadata", return_value={"fn_test": {"offset": 0, "size": 4}}), \
                 patch.object(helper, "read_asm_text_base", return_value=0x80000000), \
                 patch.object(helper, "read_symbol_addresses", return_value={}), \
                 patch.object(helper, "read_elf_section_data", return_value=bytes.fromhex("48000001")), \
                 patch.object(helper, "apply_compiled_relocations", side_effect=relocate), \
                 contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(helper.native_try(self.unit, self.function, version="3.9.3"), 0)
        finally:
            os.chdir(previous)
        records = [json.loads(p.read_text()) for p in workspace.glob("scratch/**/experiments/*/result.json")]
        self.assertTrue(any(r["status"] == "match" for r in records))

    def test_existing_database_migration_preserves_task_and_is_repeatable(self):
        path = self.root / "legacy.sqlite3"
        connection = sqlite3.connect(path)
        connection.executescript("""
            CREATE TABLE tasks (
                unit TEXT, function TEXT, size INTEGER, kind TEXT, compiler TEXT,
                version TEXT,
                status TEXT CHECK (status IN ('ready', 'claimed', 'submitted', 'integrated', 'blocked')),
                owner TEXT, claimed_at TEXT, attempts INTEGER,
                updated_at TEXT, worktree_path TEXT, artifact_path TEXT, result_path TEXT,
                last_failure TEXT, PRIMARY KEY (unit,function)
            );
            INSERT INTO tasks (unit,function,size,status,attempts)
            VALUES ('redhot/movie','fn_old',4,'blocked',3);
        """)
        connection.close()
        for _ in range(2):
            queue = Queue(path)
            try:
                row = queue.get("redhot/movie", "fn_old")
                self.assertEqual(row["attempts"], 3)
                self.assertEqual(row["status"], "blocked")
                self.assertEqual(row["stagnant_attempts"], 0)
                self.assertIsNone(row["checkpoint_path"])
            finally:
                queue.close()

    def test_only_one_coordinator_can_hold_the_repository(self):
        with coordinator_lock(self.root):
            with self.assertRaisesRegex(RuntimeError, "another coordinator"):
                with coordinator_lock(self.root):
                    self.fail("second coordinator acquired lock")
        with coordinator_lock(self.root):
            pass


if __name__ == "__main__":
    unittest.main()
