from __future__ import annotations

import argparse
import os
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from harness.decompctl import (
    Queue,
    capture_worker_result,
    check_stale_claim_recovery,
    configure_docker_host,
    git_blob_hash,
    integrate_submissions,
    remove_worker_workspace,
    run_worker,
    run_many,
    source_patch,
    validate_result,
    validate_review,
)


class DecompctlTests(unittest.TestCase):
    def test_docker_build_uses_narrow_deterministic_context(self) -> None:
        root = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory() as directory:
            fake_bin = Path(directory) / "bin"
            fake_bin.mkdir()
            args_file = Path(directory) / "docker-args"
            docker = fake_bin / "docker"
            docker.write_text(
                "#!/bin/sh\n"
                "printf '%s\\n' \"$@\" > \"$DOCKER_ARGS_FILE\"\n"
            )
            docker.chmod(0o755)
            env = os.environ.copy()
            env.pop("VJOE_DOCKER_IMAGE", None)
            env["DOCKER_ARGS_FILE"] = str(args_file)
            env["PATH"] = f"{fake_bin}:{env['PATH']}"

            subprocess.run([root / "tools" / "docker_build.sh"], env=env, check=True)

            self.assertEqual(
                args_file.read_text().splitlines(),
                [
                    "build",
                    "--platform",
                    "linux/amd64",
                    "-t",
                    "vjoe-unmasked-gc-amd64",
                    "-f",
                    str(root / "docker" / "amd64" / "Dockerfile"),
                    str(root / "docker" / "amd64"),
                ],
            )

    def test_docker_host_uses_paperclip_host_home(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            host_home = Path(directory)
            socket_path = host_home / ".colima" / "vjoe-gc" / "docker.sock"
            socket_path.parent.mkdir(parents=True)
            socket_path.touch()
            with patch.dict(
                os.environ,
                {"PAPERCLIP_GITHUB_HOST_HOME": str(host_home)},
                clear=False,
            ):
                os.environ.pop("DOCKER_HOST", None)
                configure_docker_host()
                self.assertEqual(os.environ["DOCKER_HOST"], f"unix://{socket_path}")

    def test_stale_claim_recovery_uses_disposable_fixture(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            check_stale_claim_recovery(root)
            self.assertEqual(list(root.iterdir()), [])

    def test_source_patch_contains_only_source_changes(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            before = Path(directory) / "before"
            after = Path(directory) / "after"
            (before / "src").mkdir(parents=True)
            (after / "src").mkdir(parents=True)
            (before / "src" / "unit.c").write_text("void fn(void) {\n}\n")
            (after / "src" / "unit.c").write_text("void fn(void) {\n    return;\n}\n")
            (after / "src" / "new.c").write_text("void other(void) {}\n")

            patch = source_patch(before, after)
            baseline = b"void fn(void) {\n}\n"

            self.assertIn("diff --git a/src/unit.c b/src/unit.c", patch)
            self.assertIn(
                f"index {git_blob_hash(baseline)}..",
                patch,
            )
            self.assertIn("+    return;", patch)
            self.assertIn("diff --git a/src/new.c b/src/new.c", patch)
            self.assertNotIn("TODO.md", patch)

    def test_result_validation_requires_evidence_fields(self) -> None:
        result = {
            "status": "matched",
            "unit": "redhot/movie",
            "function": "fn_800E5E2C",
            "byte_check": "MATCH",
            "summary": "exact match",
            "experiments": ["typed the receiver as a struct pointer"],
        }
        self.assertEqual(
            validate_result(result, unit="redhot/movie", function="fn_800E5E2C"),
            result,
        )
        with self.assertRaises(ValueError):
            validate_result(
                {**result, "experiments": None},
                unit="redhot/movie",
                function="fn_800E5E2C",
            )

    def test_review_validation_and_queue_state(self) -> None:
        review = {
            "approved": True,
            "unit": "redhot/movie",
            "function": "fn_800E5E2C",
            "summary": "patch is narrow and evidence is present",
            "issues": [],
        }
        self.assertEqual(
            validate_review(review, unit="redhot/movie", function="fn_800E5E2C"),
            review,
        )

        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            queue = Queue(root / "queue.sqlite3")
            try:
                with queue.connection:
                    queue.connection.execute(
                        """
                        INSERT INTO tasks
                        (unit, function, size, kind, compiler, version, status, updated_at)
                        VALUES (?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                        ("redhot/movie", "fn_test", 4, "tiny", "prodg", "3.9.3", "ready", "now"),
                    )
                claimed = queue.claim(
                    unit="redhot/movie",
                    function="fn_test",
                    owner="test",
                    worktree_root=root / "worktrees",
                    compiler="prodg",
                )
                self.assertEqual(claimed["status"], "claimed")
                queue.update_result(
                    unit="redhot/movie",
                    function="fn_test",
                    status="submitted",
                    artifact_path=root / "patch",
                )
                queue.update_review(
                    unit="redhot/movie",
                    function="fn_test",
                    status="approved",
                    review_path=root / "review.json",
                )
                final = queue.get("redhot/movie", "fn_test")
                self.assertEqual(final["status"], "submitted")
                self.assertEqual(final["review_status"], "approved")
                queue.update_result(
                    unit="redhot/movie",
                    function="fn_test",
                    status="integrated",
                )
                integrated = queue.get("redhot/movie", "fn_test")
                self.assertEqual(integrated["status"], "integrated")
                self.assertEqual(integrated["review_status"], "approved")
            finally:
                queue.close()

    def test_capture_does_not_copy_event_log_onto_itself(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            workspace = root / "worker"
            (root / "src" / "redhot").mkdir(parents=True)
            (workspace / "src" / "redhot").mkdir(parents=True)
            (root / "src" / "redhot" / "movie.c").write_text("void fn_test(void) {\n}\n")
            (workspace / "src" / "redhot" / "movie.c").write_text(
                "void fn_test(void) {\n    return;\n}\n"
            )

            queue = Queue(root / "queue.sqlite3")
            try:
                with queue.connection:
                    queue.connection.execute(
                        """
                        INSERT INTO tasks
                        (unit, function, size, kind, compiler, version, status, updated_at,
                         attempts, worktree_path)
                        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                        (
                            "redhot/movie",
                            "fn_test",
                            4,
                            "tiny",
                            "prodg",
                            "3.9.3",
                            "claimed",
                            "now",
                            1,
                            str(workspace),
                        ),
                    )
                row = queue.get("redhot/movie", "fn_test")
                artifact_dir = root / "build" / "GVJE08" / "harness" / "artifacts" / "redhot" / "movie" / "fn_test"
                artifact_dir.mkdir(parents=True)
                events = artifact_dir / "attempt-1.events.jsonl"
                events.write_text("{}\n")
                artifact, _ = capture_worker_result(
                    root=root,
                    queue=queue,
                    row=row,
                    result={
                        "status": "matched",
                        "unit": "redhot/movie",
                        "function": "fn_test",
                        "byte_check": "MATCH",
                        "summary": "exact match",
                        "experiments": [],
                    },
                    result_file=root / "unused-result.json",
                    events_file=events,
                )
                self.assertIsNotNone(artifact)
                self.assertEqual(queue.get("redhot/movie", "fn_test")["status"], "submitted")
                self.assertEqual(events.read_text(), "{}\n")
            finally:
                queue.close()

    def test_claim_serializes_workers_per_source_unit(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            queue = Queue(root / "queue.sqlite3")
            try:
                with queue.connection:
                    queue.connection.executemany(
                        """
                        INSERT INTO tasks
                        (unit, function, size, kind, compiler, version, status, updated_at)
                        VALUES (?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                        [
                            ("redhot/movie", "fn_a", 4, "tiny", "prodg", "3.9.3", "ready", "now"),
                            ("redhot/movie", "fn_b", 8, "tiny", "prodg", "3.9.3", "ready", "now"),
                            ("redhot/other", "fn_c", 4, "tiny", "prodg", "3.9.3", "ready", "now"),
                        ],
                    )

                first = queue.claim(
                    unit=None,
                    function=None,
                    owner="worker-1",
                    worktree_root=root / "worktrees",
                    compiler="prodg",
                )
                self.assertEqual(first["unit"], "redhot/movie")

                second = queue.claim(
                    unit=None,
                    function=None,
                    owner="worker-2",
                    worktree_root=root / "worktrees",
                    compiler="prodg",
                )
                self.assertEqual(second["unit"], "redhot/other")

                with self.assertRaises(ValueError):
                    queue.claim(
                        unit="redhot/movie",
                        function=None,
                        owner="worker-3",
                        worktree_root=root / "worktrees",
                        compiler="prodg",
                    )
            finally:
                queue.close()

    def test_integration_failure_blocks_once_and_stops_batch(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            db_path = root / "queue.sqlite3"
            queue = Queue(db_path)
            try:
                with queue.connection:
                    queue.connection.executemany(
                        """
                        INSERT INTO tasks
                        (unit, function, size, kind, compiler, version, status,
                         updated_at, attempts, artifact_path, review_status)
                        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                        [
                            (
                                "redhot/movie",
                                "fn_a",
                                4,
                                "tiny",
                                "prodg",
                                "3.9.3",
                                "submitted",
                                "now",
                                1,
                                str(root / "a.patch"),
                                "approved",
                            ),
                            (
                                "redhot/movie",
                                "fn_b",
                                8,
                                "tiny",
                                "prodg",
                                "3.9.3",
                                "submitted",
                                "now",
                                1,
                                str(root / "b.patch"),
                                "approved",
                            ),
                        ],
                    )
            finally:
                queue.close()

            args = argparse.Namespace(
                unit=None,
                skip_review=False,
                skip_byte_check=False,
                max_attempts=3,
            )
            with patch("harness.decompctl.integrate", side_effect=RuntimeError("stale patch")) as apply:
                self.assertEqual(integrate_submissions(args, root, db_path), (0, 0, 1))
                self.assertEqual(apply.call_count, 1)

            queue = Queue(db_path)
            try:
                self.assertEqual(queue.get("redhot/movie", "fn_a")["status"], "blocked")
                self.assertEqual(queue.get("redhot/movie", "fn_b")["status"], "submitted")
            finally:
                queue.close()

    def test_run_many_treats_worker_infrastructure_failure_as_fatal(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            args = argparse.Namespace(
                workers=2,
                owner="test-owner",
                function=None,
                unit=None,
                compiler="prodg",
                codex="codex",
                model=None,
                sandbox="workspace-write",
                approval="never",
            )
            with patch("harness.decompctl.run_worker", return_value=2):
                self.assertEqual(run_many(args, root, root / "queue.sqlite3"), 2)

    def test_run_worker_cleans_workspace_on_every_terminal_return(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            workspace = root / "worker"
            for result in (0, 1, 2):
                args = argparse.Namespace()

                def execute(worker_args, _root, _queue):
                    worker_args._worker_workspace = str(workspace)
                    return result

                with patch("harness.decompctl._run_worker_without_cleanup", side_effect=execute):
                    with patch("harness.decompctl.remove_worker_workspace") as cleanup:
                        self.assertEqual(run_worker(args, root, object()), result)
                        cleanup.assert_called_once_with(root, workspace)

    def test_run_worker_cleans_workspace_when_execution_raises(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            workspace = root / "worker"
            args = argparse.Namespace()

            def execute(worker_args, _root, _queue):
                worker_args._worker_workspace = str(workspace)
                raise RuntimeError("launch failed")

            with patch("harness.decompctl._run_worker_without_cleanup", side_effect=execute):
                with patch("harness.decompctl.remove_worker_workspace") as cleanup:
                    with self.assertRaisesRegex(RuntimeError, "launch failed"):
                        run_worker(args, root, object())
                    cleanup.assert_called_once_with(root, workspace)

    def test_remove_worker_workspace_removes_git_registration_and_directory(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory) / "repo"
            workspace = Path(directory) / "worker"
            retained_workspace = Path(directory) / "retained-worker"
            artifact = root / "artifacts" / "result.json"
            root.mkdir()
            subprocess.run(["git", "init", "-q"], cwd=root, check=True)
            subprocess.run(["git", "config", "user.email", "test@example.invalid"], cwd=root, check=True)
            subprocess.run(["git", "config", "user.name", "Harness Test"], cwd=root, check=True)
            (root / "tracked.txt").write_text("baseline\n")
            subprocess.run(["git", "add", "tracked.txt"], cwd=root, check=True)
            subprocess.run(["git", "commit", "-qm", "baseline"], cwd=root, check=True)
            subprocess.run(
                ["git", "worktree", "add", "--detach", str(workspace), "HEAD"],
                cwd=root,
                stdout=subprocess.DEVNULL,
                check=True,
            )
            subprocess.run(
                ["git", "worktree", "add", "--detach", str(retained_workspace), "HEAD"],
                cwd=root,
                stdout=subprocess.DEVNULL,
                check=True,
            )
            artifact.parent.mkdir()
            artifact.write_text('{"status":"blocked"}\n')

            remove_worker_workspace(root, workspace)

            self.assertFalse(workspace.exists())
            self.assertTrue(retained_workspace.exists())
            self.assertEqual(artifact.read_text(), '{"status":"blocked"}\n')
            listed = subprocess.run(
                ["git", "worktree", "list", "--porcelain"],
                cwd=root,
                text=True,
                stdout=subprocess.PIPE,
                check=True,
            ).stdout
            self.assertNotIn(str(workspace), listed)
            self.assertIn(str(retained_workspace), listed)


if __name__ == "__main__":
    unittest.main()
