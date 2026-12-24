#!/usr/bin/env python3
"""Coordinate isolated Codex workers over individual decompilation tasks.

The project remains the source of truth for code and the function manifest.
This tool owns only workflow state and worker artifacts under build/.
"""

from __future__ import annotations

import argparse
import datetime as dt
import difflib
import fcntl
import hashlib
import json
import os
import platform
import re
import shutil
import signal
import socket
import sqlite3
import subprocess
import sys
import tempfile
import threading
import time
import uuid
from contextlib import contextmanager, nullcontext
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.add_function_replacement import add_replacement
from tools.function_manifest import load_function_replacements
from tools.list_decomp_candidates import asm_instructions, classify, symbol_sizes
from harness.experiments import (
    FAILURE_KINDS, RESEARCH_KINDS, artifacts, attempt_history, audit,
    best_candidate, classify_result, event_usage, restore_checkpoint, save_checkpoint,
)
from tools.decomp_progress import atomic_json
from tools.compiler_config import DEFAULT_PRODG_VERSION, configuration, compiler_settings, SUPPORTED_COMPILERS
from harness.weekly_budget import WeeklyBudget
from harness.agent_roles import role_arguments
from harness.review_recovery import review_retry_available, prepare_review_workspace, review_diagnostic
from harness.timing import Timings, phase, timed_lock


VERSION = "GVJE08"
DEFAULT_AGENT_TIMEOUT_SECONDS = 15 * 60
STATUSES = ("ready", "claimed", "submitted", "integrated", "blocked", "retained_asm")
RESULT_STATUSES = {"matched", "blocked"}


def unit_compiler(unit: str, function: str | None = None) -> tuple[str, str]:
    try:
        settings = compiler_settings(unit, function=function)
        return settings["compiler"], settings["version"]
    except ValueError:
        return "unclassified", ""


def utc_now() -> str:
    return dt.datetime.now(dt.timezone.utc).isoformat(timespec="seconds")


def safe_name(value: str) -> str:
    return re.sub(r"[^A-Za-z0-9_.-]+", "_", value)


def path_from_root(root: Path, value: str | Path) -> Path:
    path = Path(value)
    return path if path.is_absolute() else root / path


def default_owner() -> str:
    return os.environ.get("DECOMP_OWNER") or f"{socket.gethostname()}-{os.getpid()}"


def ensure_executable(command: str) -> None:
    if Path(command).is_absolute():
        available = Path(command).is_file()
    else:
        available = shutil.which(command) is not None
    if not available:
        raise ValueError(f"Codex executable not found: {command}")


def run_agent_process(command: list[str], *, input: str, timeout: int,
                      abort_event: threading.Event | None = None,
                      rate_limit=None, timings=None, **kwargs) -> subprocess.CompletedProcess:
    execution = Timings()
    started = time.monotonic()

    def once(*parameters, **options):
        with phase(execution, "agent"):
            return _run_agent_process(*parameters, **options)

    try:
        if rate_limit is not None:
            from harness.rate_limit import run_with_backoff
            return run_with_backoff(once, command, input=input, timeout=timeout,
                                    cooldown=rate_limit, abort_event=abort_event, **kwargs)
        return once(command, input=input, timeout=timeout, abort_event=abort_event, **kwargs)
    finally:
        if timings is not None:
            active = execution.values.get("agent", 0.0)
            timings.add("agent", active)
            timings.add("provider_wait", max(0.0, time.monotonic() - started - active) if rate_limit else 0.0)


def _run_agent_process(command: list[str], *, input: str, timeout: float,
                       abort_event: threading.Event | None = None, **kwargs) -> subprocess.CompletedProcess:
    """Stop the agent's whole process group before archiving/removing its workspace."""
    kwargs.pop("check", None)
    # A timed-out communicate(input=...) can leave prompt bytes unsent. Retrying
    # with input=None stops polling stdin on POSIX, so a slow-starting CLI waits
    # forever for EOF. Give it a complete regular-file stream instead; polling,
    # cancellation and group deadlines remain independent of prompt delivery.
    with tempfile.TemporaryFile() as prompt:
        prompt.write(input.encode(kwargs.get('encoding') or 'utf-8', kwargs.get('errors') or 'strict')
                     if isinstance(input, str) else input)
        prompt.seek(0)
        return _wait_agent_process(command, prompt, timeout, abort_event, kwargs)


def _wait_agent_process(command, prompt, timeout, abort_event, kwargs):
    with subprocess.Popen(command, stdin=prompt, start_new_session=True, **kwargs) as process:
        try:
            deadline = time.monotonic() + timeout
            while True:
                if abort_event is not None and abort_event.is_set():
                    raise RuntimeError("agent interrupted by factory shutdown")
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise subprocess.TimeoutExpired(command, timeout)
                try:
                    stdout, stderr = process.communicate(timeout=min(1, remaining))
                    break
                except subprocess.TimeoutExpired:
                    if remaining <= 1:
                        raise
        except BaseException:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            process.communicate()
            raise
        return subprocess.CompletedProcess(command, process.returncode, stdout, stderr)


def ensure_worker_cli(command: str) -> None:
    ensure_executable(command)
    try:
        help_result = subprocess.run(
            [command, "exec", "--help"],
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            check=False,
        )
    except OSError as error:
        raise ValueError(f"could not inspect Codex CLI {command}: {error}") from error
    required_flag = "--dangerously-bypass-approvals-and-sandbox"
    if required_flag not in help_result.stdout:
        raise ValueError(
            f"Codex CLI {command} does not support {required_flag}; refusing to claim work"
        )


def in_build_vm() -> bool:
    return (platform.system() == "Linux" and platform.machine() == "x86_64"
            and Path("/var/lib/vjoe/project-root").is_file())


def owner_process_is_dead(owner: str) -> bool:
    match = re.fullmatch(
        rf"{re.escape(socket.gethostname())}-(?P<pid>[0-9]+)(?:-[0-9]+)?",
        owner,
    )
    if match is None:
        return False
    try:
        os.kill(int(match["pid"]), 0)
    except ProcessLookupError:
        return True
    except PermissionError:
        return False
    return False


def default_db(root: Path) -> Path:
    return root / "build" / VERSION / "harness" / "queue.sqlite3"


def default_worktree_root(root: Path) -> Path:
    return root / "build" / VERSION / "harness" / "worktrees"


def default_artifact_root(root: Path) -> Path:
    return root / "build" / VERSION / "harness" / "artifacts"


class CoordinatorBusy(RuntimeError):
    pass


@contextmanager
def coordinator_lock(root: Path, *, inherited_fd: int | None = None, wait: bool = False):
    """One factory or manual integrator may modify the canonical build at a time."""
    path = root / "build" / VERSION / "harness" / "coordinator.lock"
    path.parent.mkdir(parents=True, exist_ok=True)
    with (path.open("a+") if inherited_fd is None else os.fdopen(os.dup(inherited_fd), "a+")) as stream:
        if not os.path.samestat(os.fstat(stream.fileno()), path.stat()):
            raise ValueError("Inherited coordinator lock belongs to another repository")
        try:
            fcntl.flock(stream, fcntl.LOCK_EX | (0 if wait else fcntl.LOCK_NB))
        except BlockingIOError as error:
            raise CoordinatorBusy("another coordinator owns this repository; wait for it to finish") from error
        try:
            runs = root / "build/GVJE08/harness/dashboard/runs"
            pending = list(runs.glob("*/region-transaction.json"))
            donor_pending = list(runs.glob("*/donor-transaction.json"))
            if pending or donor_pending:
                from harness.regions import recover_transaction
                from harness.source_lock import source_lock
                with source_lock(root):
                    for marker in pending:
                        recover_transaction(root, marker.parent)
                    if donor_pending:
                        from harness.donor_session import recover_transaction as recover_donor
                        for marker in donor_pending:
                            recover_donor(root, marker.parent)
            yield stream.fileno()
        finally:
            # A dashboard runner keeps its lock through the child process exit.
            # The child must not unlock their shared open file description.
            if inherited_fd is None:
                fcntl.flock(stream, fcntl.LOCK_UN)


def check_writable_directory(path: Path) -> None:
    path.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(prefix=".decompctl-preflight-", dir=path):
        pass


def check_disposable_worktree(root: Path) -> dict[str, str]:
    worktree_root = default_worktree_root(root)
    check_writable_directory(worktree_root)
    workspace = worktree_root / f".preflight-{os.getpid()}-{uuid.uuid4().hex}"
    marker = workspace / ".decompctl-isolation-probe"
    added = False
    try:
        completed = subprocess.run(
            ["git", "worktree", "add", "--detach", str(workspace), "HEAD"],
            cwd=root,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            check=False,
        )
        if completed.returncode != 0:
            detail = completed.stderr.strip() or completed.stdout.strip()
            raise RuntimeError(f"disposable git worktree creation failed: {detail}")
        added = True
        canonical_head = subprocess.run(
            ["git", "rev-parse", "HEAD"],
            cwd=root,
            text=True,
            stdout=subprocess.PIPE,
            check=True,
        ).stdout.strip()
        worker_head = subprocess.run(
            ["git", "rev-parse", "HEAD"],
            cwd=workspace,
            text=True,
            stdout=subprocess.PIPE,
            check=True,
        ).stdout.strip()
        if worker_head != canonical_head:
            raise RuntimeError("disposable worker HEAD differs from the canonical HEAD")
        marker.write_text("isolated\n")
        if (root / marker.name).exists():
            raise RuntimeError("worker isolation marker appeared in the canonical checkout")
        marker.unlink()
        subprocess.run(
            ["git", "worktree", "remove", str(workspace)],
            cwd=root,
            check=True,
        )
        added = False
        if workspace.exists():
            raise RuntimeError("disposable worker worktree still exists after removal")
        return {"head": canonical_head, "path": str(worktree_root)}
    finally:
        if marker.exists():
            marker.unlink()
        if added:
            subprocess.run(
                ["git", "worktree", "remove", "--force", str(workspace)],
                cwd=root,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
                check=False,
            )


def check_stale_claim_recovery(path: Path) -> None:
    with tempfile.TemporaryDirectory(prefix="stale-claim-", dir=path) as directory:
        queue = Queue(Path(directory) / "queue.sqlite3")
        try:
            dead_pid = 999_999
            owner = f"{socket.gethostname()}-{dead_pid}-1"
            while not owner_process_is_dead(owner):
                dead_pid += 1
                owner = f"{socket.gethostname()}-{dead_pid}-1"
            with queue.connection:
                queue.connection.execute(
                    """
                    INSERT INTO tasks
                    (unit, function, size, kind, compiler, version, status, owner,
                     claimed_at, updated_at, attempts, worktree_path)
                    VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                    """,
                    (
                        "fixture/unit", "fn_fixture", 4, "tiny", "prodg", "3.9.3",
                        "claimed", owner, "fixture", "fixture", 1,
                        str(Path(directory) / "worker"),
                    ),
                )
            recovered = queue.recover_dead_owners(reason="preflight fixture recovery")
            row = queue.get("fixture/unit", "fn_fixture")
            if recovered != 1 or row["status"] != "ready" or row["owner"] is not None:
                raise RuntimeError("stale-claim recovery fixture did not return to ready")
        finally:
            queue.close()


def run_preflight(
    root: Path,
    db_path: Path,
    *,
    codex: str = "codex",
    baseline: bool = True,
) -> dict[str, Any]:
    required_inputs = [
        root / "Viewtiful-Joe.iso",
        root / "out" / "P-GVJE" / "sys" / "main.dol",
    ]
    missing = [
        str(path.relative_to(root)) for path in required_inputs if not path.is_file()
    ]
    if missing:
        raise RuntimeError(f"required input missing: {', '.join(missing)}")

    ensure_worker_cli(codex)
    if not in_build_vm():
        raise RuntimeError("Factory execution requires the project VM; use task decomp-preflight or task decomp-factory.")
    subprocess.run([codex, "login", "status"], cwd=root, check=True)
    check_writable_directory(db_path.parent)
    artifact_root = default_artifact_root(root)
    check_writable_directory(artifact_root)
    check_stale_claim_recovery(artifact_root)
    worktree = check_disposable_worktree(root)

    subprocess.run([sys.executable, "tools/build.py", "versions"], cwd=root, check=True)
    if baseline:
        subprocess.run([sys.executable, "tools/build.py", "check"], cwd=root, check=True)

    return {
        "status": "passed",
        "execution": "vm",
        "inputs": [str(path.relative_to(root)) for path in required_inputs],
        "queue_parent": str(db_path.parent),
        "artifact_root": str(artifact_root),
        "worktree_root": worktree["path"],
        "git_head": worktree["head"],
        "stale_claim_fixture": "recovered",
        "baseline": "passed" if baseline else "skipped",
    }


def source_relpath(unit: str) -> Path:
    return Path("src") / f"{unit}.c"


def asm_relpath(unit: str, function: str) -> Path:
    return Path("asm") / "generated" / unit / f"{function}.s"


def load_discovered_tasks(root: Path, unit_filter: str | None = None) -> list[dict[str, Any]]:
    if unit_filter and (Path(unit_filter).is_absolute() or ".." in Path(unit_filter).parts):
        raise ValueError("unit must be a project-relative unit name")
    symbols = symbol_sizes(root / "config" / VERSION / "symbols.txt")
    manifest_path = root / "config" / VERSION / "functions.json"
    replacements = load_function_replacements(manifest_path)
    replacement_by_name = {
        (replacement.unit, replacement.name): replacement
        for replacement in replacements
    }

    tasks: list[dict[str, Any]] = []
    from harness.retained_assembly import load, valid_record
    retained = load(root)
    profiles = {}
    function_profiles = configuration().get("functions", {})
    asm_root = root / "asm" / "generated"
    alias_path = root / "config" / VERSION / "symbol_aliases.json"
    aliases = json.loads(alias_path.read_text()) if alias_path.exists() else {}
    paths = (asm_root / unit_filter).glob("*.s") if unit_filter else asm_root.glob("**/*.s")
    for asm_path in sorted(paths):
        relative = asm_path.relative_to(asm_root)
        unit = relative.parent.as_posix()
        function = asm_path.stem
        from harness.runtime_policy import assembly_only_reason
        # A split can leave the previous spelling's listing on disk.
        if function in aliases and function not in symbols:
            continue
        accepted = valid_record(root, unit, function, retained)
        if assembly_only_reason(unit,function) and not accepted:
            continue
        replacement = replacement_by_name.get((unit, function))
        if unit not in profiles:
            profiles[unit] = unit_compiler(unit)
        default_compiler, default_version = profiles[unit]
        if function in function_profiles.get(unit, {}):
            default_compiler, default_version = unit_compiler(unit, function)
        if assembly_only_reason(unit, function):
            default_compiler, default_version = "unclassified", ""
        tasks.append(
            {
                "unit": unit,
                "function": function,
                "size": symbols.get(function, 0),
                "kind": classify(asm_instructions(asm_path)),
                "compiler": replacement.compiler if replacement else default_compiler,
                "version": replacement.version if replacement else default_version,
                "promoted": replacement is not None,
                "retained_asm": bool(accepted) and replacement is None,
            }
        )
    return tasks


class Queue:
    _schema_lock = threading.Lock()

    def __init__(self, path: Path):
        self.path = path
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.connection = sqlite3.connect(path, timeout=30)
        self.connection.row_factory = sqlite3.Row
        self.connection.execute("PRAGMA busy_timeout = 30000")
        with self._schema_lock:
            self.connection.execute("PRAGMA journal_mode = WAL")
            self.connection.executescript(
                """
                CREATE TABLE IF NOT EXISTS tasks (
                    unit TEXT NOT NULL,
                    function TEXT NOT NULL,
                    size INTEGER NOT NULL,
                    kind TEXT NOT NULL,
                    compiler TEXT NOT NULL,
                    version TEXT NOT NULL,
                    status TEXT NOT NULL CHECK (status IN ('ready', 'claimed', 'submitted', 'integrated', 'blocked', 'retained_asm')),
                    owner TEXT,
                    claimed_at TEXT,
                    attempts INTEGER NOT NULL DEFAULT 0,
                    updated_at TEXT NOT NULL,
                    worktree_path TEXT,
                    artifact_path TEXT,
                    result_path TEXT,
                    review_status TEXT NOT NULL DEFAULT 'unreviewed'
                        CHECK (review_status IN ('unreviewed', 'approved', 'rejected')),
                    review_path TEXT,
                    last_failure TEXT,
                    PRIMARY KEY (unit, function)
                );
                CREATE INDEX IF NOT EXISTS tasks_status_idx ON tasks(status, size, function);
                """
            )
            # SQLite cannot extend a CHECK constraint in place. Preserve every
            # column, row and index while rebuilding the old ledger transactionally.
            schema = self.connection.execute("SELECT sql FROM sqlite_master WHERE type='table' AND name='tasks'").fetchone()[0]
            if "'retained_asm'" not in schema:
                indexes = [r[0] for r in self.connection.execute("SELECT sql FROM sqlite_master WHERE type='index' AND tbl_name='tasks' AND sql IS NOT NULL")]
                with self.connection:
                    self.connection.execute("BEGIN IMMEDIATE")
                    schema = self.connection.execute("SELECT sql FROM sqlite_master WHERE type='table' AND name='tasks'").fetchone()[0]
                    if "'retained_asm'" not in schema:
                        migrated = schema.replace('CREATE TABLE tasks', 'CREATE TABLE tasks_migrating', 1).replace("'integrated', 'blocked'", "'integrated', 'blocked', 'retained_asm'", 1)
                        if migrated == schema or "'retained_asm'" not in migrated:
                            raise ValueError('Unrecognized task schema; cannot add retained assembly safely')
                        self.connection.execute(migrated)
                        self.connection.execute('INSERT INTO tasks_migrating SELECT * FROM tasks')
                        self.connection.execute('DROP TABLE tasks')
                        self.connection.execute('ALTER TABLE tasks_migrating RENAME TO tasks')
                        for index in indexes: self.connection.execute(index)
            columns = {
                row["name"]
                for row in self.connection.execute("PRAGMA table_info(tasks)").fetchall()
            }
            if "review_status" not in columns:
                self.connection.execute(
                    "ALTER TABLE tasks ADD COLUMN review_status TEXT NOT NULL DEFAULT 'unreviewed'"
                )
            if "review_path" not in columns:
                self.connection.execute("ALTER TABLE tasks ADD COLUMN review_path TEXT")
            for name, definition in {
                "failure_kind": "TEXT",
                "next_experiment": "TEXT",
                "checkpoint_path": "TEXT",
                "best_mismatched_bytes": "INTEGER",
                "stagnant_attempts": "INTEGER NOT NULL DEFAULT 0",
                "focused_run_id": "TEXT",
                "review_attempts": "INTEGER NOT NULL DEFAULT 0",
            }.items():
                if name not in columns:
                    self.connection.execute(f"ALTER TABLE tasks ADD COLUMN {name} {definition}")
            self.connection.executescript("""
                CREATE TABLE IF NOT EXISTS blockers (
                    key TEXT PRIMARY KEY, kind TEXT NOT NULL, summary TEXT NOT NULL,
                    status TEXT NOT NULL DEFAULT 'open', resolution TEXT,
                    updated_at TEXT NOT NULL
                );
                CREATE TABLE IF NOT EXISTS task_blockers (
                    unit TEXT NOT NULL, function TEXT NOT NULL, blocker_key TEXT NOT NULL,
                    PRIMARY KEY (unit, function, blocker_key)
                );
            """)
            from harness.blockers import ensure_schema
            ensure_schema(self.connection)
            self.connection.commit()

        # The checked-in decision registry survives DB restoration/crashes.
        # Reconcile only canonical queues, never isolated worker ledgers.
        if len(self.path.parents) >= 4:
            project = self.path.parents[3]
            if self.path == default_db(project) and (project / 'config/GVJE08/symbols.txt').exists():
                from harness.retained_assembly import reconcile, registry_path
                if registry_path(project).exists() or self.connection.execute("SELECT 1 FROM tasks WHERE status='retained_asm' LIMIT 1").fetchone():
                    reconcile(self, project)

    def close(self) -> None:
        self.connection.close()

    def sync(self, root: Path, unit_filter: str | None = None) -> int:
        discovered = load_discovered_tasks(root, unit_filter)

        now = utc_now()
        with self.connection:
            for task in discovered:
                existing = self.connection.execute(
                    "SELECT status FROM tasks WHERE unit = ? AND function = ?",
                    (task["unit"], task["function"]),
                ).fetchone()
                if existing is None:
                    status = "integrated" if task["promoted"] else "retained_asm" if task.get("retained_asm") else "ready"
                    self.connection.execute(
                        """
                        INSERT INTO tasks
                        (unit, function, size, kind, compiler, version, status, updated_at)
                        VALUES (?, ?, ?, ?, ?, ?, ?, ?)
                        """,
                        (
                            task["unit"],
                            task["function"],
                            task["size"],
                            task["kind"],
                            task["compiler"],
                            task["version"],
                            status,
                            now,
                        ),
                    )
                    continue

                status = existing["status"]
                if task.get("retained_asm") and status not in {"claimed", "submitted"}:
                    status = "retained_asm"
                elif status == "retained_asm" and not task.get("retained_asm"):
                    status = "blocked"
                if task["promoted"] and status not in {"claimed", "submitted"}:
                    status = "integrated"
                self.connection.execute(
                    """
                    UPDATE tasks
                    SET size = ?, kind = ?, compiler = ?, version = ?, status = ?, updated_at = ?
                    WHERE unit = ? AND function = ?
                      AND (size != ? OR kind != ? OR compiler != ? OR version != ? OR status != ?)
                    """,
                    (
                        task["size"],
                        task["kind"],
                        task["compiler"],
                        task["version"],
                        status,
                        now,
                        task["unit"],
                        task["function"],
                        task["size"], task["kind"], task["compiler"], task["version"], status,
                    ),
                )
        from harness.retained_assembly import load, valid_record
        registry = load(root)
        with self.connection:
            for row in self.connection.execute("SELECT unit,function FROM tasks WHERE status='retained_asm'").fetchall():
                if not valid_record(root,row['unit'],row['function'],registry):
                    self.connection.execute("UPDATE tasks SET status='blocked', last_failure=?, updated_at=? WHERE unit=? AND function=?",('Retained assembly decision needs review: listing changed or acceptance removed',now,row['unit'],row['function']))
        return len(discovered)

    def get(self, unit: str, function: str) -> sqlite3.Row:
        row = self.connection.execute(
            "SELECT * FROM tasks WHERE unit = ? AND function = ?",
            (unit, function),
        ).fetchone()
        if row is None:
            raise ValueError(f"unknown task: {unit}/{function}; run inventory first")
        return row

    def claim(
        self,
        *,
        unit: str | None,
        function: str | None,
        owner: str,
        worktree_root: Path,
        compiler: str | None = None,
        allow_blocked_dependencies: bool = False,
    ) -> sqlite3.Row:
        self.connection.execute("BEGIN IMMEDIATE")
        try:
            clauses = ["status = 'ready'"]
            if not allow_blocked_dependencies:
                clauses.append(
                    "NOT EXISTS (SELECT 1 FROM task_blockers t JOIN blockers b ON b.key = t.blocker_key "
                    "WHERE t.unit = tasks.unit AND t.function = tasks.function AND b.status = 'open')")
            values: list[str] = []
            if unit:
                clauses.append("unit = ?")
                values.append(unit)
            if function:
                clauses.append("function = ?")
                values.append(function)
            if compiler and compiler != "auto":
                clauses.append("compiler = ?")
                values.append(compiler)
            else:
                clauses.append("compiler IN ('prodg', 'mwcc')")
            where = " AND ".join(clauses)
            row = self.connection.execute(
                f"SELECT * FROM tasks WHERE {where} ORDER BY attempts, size, function LIMIT 1",
                values,
            ).fetchone()
            if row is None:
                raise ValueError("no ready task matches the requested filters")

            now = utc_now()
            worktree = worktree_root / row["unit"] / (
                f"{row['function']}-{safe_name(owner)}-attempt{row['attempts'] + 1}"
            )
            self.connection.execute(
                """
                UPDATE tasks
                SET status = 'claimed', owner = ?, claimed_at = ?, attempts = attempts + 1,
                    updated_at = ?, worktree_path = ?, review_status = 'unreviewed',
                    review_path = NULL, review_attempts = 0, last_failure = NULL
                WHERE unit = ? AND function = ?
                """,
                (
                    owner,
                    now,
                    now,
                    str(worktree),
                    row["unit"],
                    row["function"],
                ),
            )
            self.connection.commit()
        except Exception:
            self.connection.rollback()
            raise
        return self.get(row["unit"], row["function"])

    def record_experiment(self, row: sqlite3.Row, result: dict, checkpoint: Path | None,
                          best: dict | None) -> None:
        """Record observations separately from submission/acceptance state."""
        kind = result["failure_kind"]
        score = best["mismatched_bytes"] if best else None
        previous = row["best_mismatched_bytes"]
        improved = score is not None and (previous is None or score < previous)
        stagnant = 0 if improved else row["stagnant_attempts"] + 1
        dependencies = list(result.get("dependencies", []))
        if kind in RESEARCH_KINDS and not dependencies:
            dependencies = ["tooling/relocations" if kind == "relocation"
                            else f"{kind}/{row['unit']}"]
        with self.connection:
            self.connection.execute("""
                UPDATE tasks SET failure_kind = ?, next_experiment = ?,
                    checkpoint_path = COALESCE(?, checkpoint_path),
                    best_mismatched_bytes = ?, stagnant_attempts = ?
                WHERE unit = ? AND function = ?
            """, (kind, result["next_experiment"], str(checkpoint) if checkpoint else None,
                  score, stagnant, row["unit"], row["function"]))
            for key in dependencies:
                self.connection.execute("""
                    INSERT INTO blockers (key, kind, summary, updated_at) VALUES (?, ?, ?, ?)
                    ON CONFLICT(key) DO UPDATE SET status = 'open', resolution = NULL,
                        generation = blockers.generation + CASE WHEN blockers.status = 'resolved' THEN 1 ELSE 0 END,
                        summary = excluded.summary, updated_at = excluded.updated_at
                """, (key, kind, result["summary"], utc_now()))
                self.connection.execute("INSERT OR IGNORE INTO task_blockers VALUES (?, ?, ?)",
                                        (row["unit"], row["function"], key))

    def blockers(self) -> list[dict]:
        blockers = [dict(row) for row in self.connection.execute("""
            SELECT b.*, COUNT(t.unit) AS affected_functions FROM blockers b
            LEFT JOIN task_blockers t ON t.blocker_key = b.key
            GROUP BY b.key ORDER BY b.status, affected_functions DESC, b.key
        """)]
        for blocker in blockers:
            latest = self.connection.execute("""
                SELECT * FROM blocker_investigations WHERE blocker_key = ? AND generation = ?
                ORDER BY created_at DESC, rowid DESC LIMIT 1
            """, (blocker["key"], blocker["generation"])).fetchone()
            blocker["investigation"] = dict(latest) if latest else None
        return blockers

    def resolve_blocker(self, key: str, evidence: str, *, investigation_id: str | None = None,
                        generation: int | None = None, verified_identity: set | None = None) -> int:
        if not evidence.strip():
            raise ValueError("blocker resolution requires evidence")
        self.connection.execute("BEGIN IMMEDIATE")
        with self.connection:
            if generation is not None:
                blocker = self.connection.execute("SELECT generation FROM blockers WHERE key = ?", (key,)).fetchone()
                if not blocker or blocker["generation"] != generation:
                    raise ValueError("Blocker changed during verification")
            if verified_identity is not None:
                rows = self.connection.execute("""
                    SELECT t.* FROM tasks t JOIN task_blockers l USING (unit, function)
                    WHERE l.blocker_key = ? AND t.status = 'blocked'
                """, (key,)).fetchall()
                identity = {(t["unit"], t["function"], t["attempts"], t["checkpoint_path"]) for t in rows}
                if identity != verified_identity:
                    raise ValueError("New evidence arrived during verification; retry against the latest candidates")
            cursor = self.connection.execute("""
                UPDATE blockers SET status = 'resolved', resolution = ?, updated_at = ?
                WHERE key = ? AND status = 'open'
            """, (evidence, utc_now(), key))
            if not cursor.rowcount:
                raise ValueError(f"no open blocker: {key}")
            # All prerequisites must be resolved; unrelated blocked tasks stay blocked.
            cursor = self.connection.execute("""
                UPDATE tasks SET status = 'ready', owner = NULL, claimed_at = NULL,
                    stagnant_attempts = 0, updated_at = ?,
                    next_experiment = ?, last_failure = NULL
                WHERE status = 'blocked' AND EXISTS (
                    SELECT 1 FROM task_blockers t WHERE t.unit = tasks.unit
                    AND t.function = tasks.function AND t.blocker_key = ?
                ) AND NOT EXISTS (
                    SELECT 1 FROM task_blockers t JOIN blockers b ON b.key = t.blocker_key
                    WHERE t.unit = tasks.unit AND t.function = tasks.function AND b.status = 'open'
                )
            """, (utc_now(), f"Recheck the preserved candidate after resolving {key}: {evidence}", key))
            released = cursor.rowcount
            if investigation_id:
                self.connection.execute("""
                    UPDATE blocker_investigations SET state = 'resolved', summary = ?, updated_at = ?
                    WHERE id = ?
                """, (evidence, utc_now(), investigation_id))
            return released

    def resume_candidates(self, *, unit: str | None, max_attempts: int,
                          max_stagnant: int = 2) -> int:
        """Retry useful partial work, with lifetime attempt and no-progress limits."""
        with self.connection:
            cursor = self.connection.execute("""
                UPDATE tasks SET status = 'ready', owner = NULL, claimed_at = NULL,
                    updated_at = ?
                WHERE status = 'blocked' AND compiler IN ('prodg', 'mwcc')
                    AND (? IS NULL OR unit = ?)
                    AND failure_kind IN ('codegen', 'timeout')
                    AND checkpoint_path IS NOT NULL AND length(trim(next_experiment)) > 0
                    AND attempts < ? AND stagnant_attempts < ?
                    AND NOT EXISTS (
                        SELECT 1 FROM task_blockers t JOIN blockers b ON b.key = t.blocker_key
                        WHERE t.unit = tasks.unit AND t.function = tasks.function AND b.status = 'open'
                    )
            """, (utc_now(), unit, unit, max_attempts, max_stagnant))
            return cursor.rowcount

    def update_result(
        self,
        *,
        unit: str,
        function: str,
        status: str,
        artifact_path: Path | None = None,
        result_path: Path | None = None,
        failure: str | None = None,
    ) -> None:
        if status not in STATUSES:
            raise ValueError(f"invalid queue status: {status}")
        review_reset = (
            "review_status = 'unreviewed', review_path = NULL,"
            if status in {"submitted", "blocked"}
            else ""
        )
        with self.connection:
            self.connection.execute(
                f"""
                UPDATE tasks
                SET status = ?, artifact_path = COALESCE(?, artifact_path),
                    result_path = COALESCE(?, result_path), {review_reset}
                    last_failure = ?, updated_at = ?
                WHERE unit = ? AND function = ?
                """,
                (
                    status,
                    str(artifact_path) if artifact_path else None,
                    str(result_path) if result_path else None,
                    failure,
                    utc_now(),
                    unit,
                    function,
                ),
            )

    def release_unstarted(self, row, *, reason: str) -> bool:
        """Return a reservation when setup failed before any agent could run."""
        with self.connection:
            cursor = self.connection.execute(
                """
                UPDATE tasks
                SET status = 'ready', owner = NULL, claimed_at = NULL,
                    attempts = MAX(0, attempts - 1), worktree_path = NULL,
                    review_status = 'unreviewed', review_path = NULL,
                    last_failure = ?, updated_at = ?
                WHERE unit = ? AND function = ? AND status = 'claimed'
                    AND owner = ? AND attempts = ?
                """,
                (reason, utc_now(), row['unit'], row['function'], row['owner'], row['attempts']),
            )
            return cursor.rowcount == 1

    def update_review(
        self,
        *,
        unit: str,
        function: str,
        status: str,
        review_path: Path,
    ) -> None:
        if status not in {"approved", "rejected"}:
            raise ValueError(f"invalid review status: {status}")
        with self.connection:
            self.connection.execute(
                """
                UPDATE tasks
                SET review_status = ?, review_path = ?, last_failure = NULL, updated_at = ?
                WHERE unit = ? AND function = ?
                """,
                (status, str(review_path), utc_now(), unit, function),
            )

    def release(self, unit: str, function: str, *, reason: str | None = None) -> None:
        with self.connection:
            self.connection.execute(
                """
                UPDATE tasks
                SET status = 'ready', owner = NULL, claimed_at = NULL,
                    worktree_path = NULL, review_status = 'unreviewed', review_path = NULL,
                    artifact_path = NULL, result_path = NULL,
                    last_failure = ?, updated_at = ?
                WHERE unit = ? AND function = ? AND status IN ('claimed', 'blocked')
                """,
                (reason, utc_now(), unit, function),
            )

    def retry_submitted(self, unit: str, function: str, *, reason: str) -> None:
        with self.connection:
            self.connection.execute(
                """
                UPDATE tasks
                SET status = 'ready', owner = NULL, claimed_at = NULL,
                    worktree_path = NULL, review_status = 'unreviewed', review_path = NULL,
                    artifact_path = NULL, result_path = NULL,
                    last_failure = ?, updated_at = ?
                WHERE unit = ? AND function = ? AND status = 'submitted'
                """,
                (reason, utc_now(), unit, function),
            )

    def retry_review(self, root: Path, unit: str, function: str) -> None:
        row = self.get(unit, function)
        if not review_retry_available(root, row):
            raise ValueError("No preserved matched patch is available for a review retry")
        with self.connection:
            self.connection.execute("""
                UPDATE tasks SET status = 'submitted', owner = NULL, claimed_at = NULL,
                    review_status = 'unreviewed', review_path = NULL, review_attempts = 0,
                    last_failure = NULL, updated_at = ?
                WHERE unit = ? AND function = ? AND status = 'blocked'
            """, (utc_now(), unit, function))

    def quarantine_submitted(self, unit: str, function: str, *, reason: str) -> None:
        """Stop retrying a submitted artifact while retaining its evidence."""
        with self.connection:
            self.connection.execute(
                """
                UPDATE tasks
                SET status = 'blocked', owner = NULL, claimed_at = NULL,
                    worktree_path = NULL, last_failure = ?, updated_at = ?
                WHERE unit = ? AND function = ? AND status = 'submitted'
                """,
                (reason, utc_now(), unit, function),
            )

    def recover_owner(self, owner: str, *, reason: str, root: Path | None = None) -> int:
        if root is not None:
            for row in self.connection.execute(
                "SELECT * FROM tasks WHERE status = 'claimed' AND owner = ?", (owner,)
            ).fetchall():
                if not row["worktree_path"]:
                    continue
                checkpoint = save_checkpoint(root, row)
                result = classify_result({
                    "unit": row["unit"], "function": row["function"],
                    "status": "blocked", "byte_check": "NOT_RUN",
                    "summary": reason, "failure_kind": "infrastructure", "experiments": [],
                    "next_experiment": "Recheck the preserved candidate after recovering the interrupted worker.",
                })
                path = artifacts(root, row["unit"], row["function"]) / f"attempt-{row['attempts']}.result.json"
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(json.dumps(result, indent=2) + "\n")
                best = best_candidate(root, row)
                self.record_experiment(row, result, checkpoint, best[1] if best else None)
        with self.connection:
            cursor = self.connection.execute(
                """
                UPDATE tasks
                SET status = 'ready', owner = NULL, claimed_at = NULL,
                    worktree_path = NULL, review_status = 'unreviewed', review_path = NULL,
                    artifact_path = NULL, result_path = NULL,
                    last_failure = ?, updated_at = ?
                WHERE status = 'claimed' AND owner = ?
                """,
                (reason, utc_now(), owner),
            )
            return cursor.rowcount

    def recover_failure(self, failure_prefix: str, *, reason: str) -> int:
        with self.connection:
            cursor = self.connection.execute(
                """
                UPDATE tasks
                SET status = 'ready', owner = NULL, claimed_at = NULL,
                    worktree_path = NULL, review_status = 'unreviewed', review_path = NULL,
                    artifact_path = NULL, result_path = NULL,
                    last_failure = ?, updated_at = ?
                WHERE status = 'blocked' AND last_failure LIKE ?
                """,
                (reason, utc_now(), f"{failure_prefix}%"),
            )
            return cursor.rowcount

    def recover_dead_owners(self, *, reason: str, root: Path | None = None) -> int:
        owners = [
            row["owner"]
            for row in self.connection.execute(
                "SELECT DISTINCT owner FROM tasks WHERE status = 'claimed' AND owner IS NOT NULL"
            ).fetchall()
        ]
        return sum(
            self.recover_owner(owner, reason=reason, root=root)
            for owner in owners
            if owner_process_is_dead(owner)
        )

    def counts(
        self, unit: str | None = None, compiler: str | None = None
    ) -> dict[str, int]:
        clauses = []
        values: list[str] = []
        if unit:
            clauses.append("unit = ?")
            values.append(unit)
        if compiler == "auto":
            clauses.append("compiler IN ('prodg', 'mwcc')")
        elif compiler:
            clauses.append("compiler = ?")
            values.append(compiler)
        where = f"WHERE {' AND '.join(clauses)}" if clauses else ""
        rows = self.connection.execute(
            f"SELECT status, COUNT(*) AS count FROM tasks {where} GROUP BY status",
            values,
        ).fetchall()
        result = {status: 0 for status in STATUSES}
        result.update({row["status"]: row["count"] for row in rows})
        return result

    def dispatchable_count(self, unit: str | None) -> int:
        return self.connection.execute("""
            SELECT COUNT(*) FROM tasks WHERE status = 'ready' AND compiler IN ('prodg', 'mwcc')
                AND (? IS NULL OR unit = ?)
                AND NOT EXISTS (SELECT 1 FROM task_blockers t JOIN blockers b ON b.key = t.blocker_key
                                WHERE t.unit = tasks.unit AND t.function = tasks.function
                                AND b.status = 'open')
        """, (unit, unit)).fetchone()[0]

    def list_rows(
        self, *, unit: str | None, limit: int, status: str | None = None
    ) -> list[sqlite3.Row]:
        clauses = []
        values: list[str] = []
        if unit:
            clauses.append("unit = ?")
            values.append(unit)
        if status:
            clauses.append("status = ?")
            values.append(status)
        where = f"WHERE {' AND '.join(clauses)}" if clauses else ""
        return self.connection.execute(
            f"""
            SELECT * FROM tasks {where}
            ORDER BY CASE status WHEN 'claimed' THEN 0 WHEN 'submitted' THEN 1
                     WHEN 'blocked' THEN 2 WHEN 'ready' THEN 3 ELSE 4 END,
                     size, function LIMIT ?
            """,
            [*values, limit],
        ).fetchall()


def sdk_donor_hints(root, unit, function):
    if not unit.startswith('dolphin/'):
        return []
    path = root/'research/sdk/factory/admission.json'
    if not path.exists():
        return []
    report = json.loads(path.read_text())
    hints = next((m.get('donor_hints',{}).get(function,[]) for m in report.get('modules',[]) if m['unit']==unit), [])
    symbols=root/'config/GVJE08/symbols.txt'
    if hints and symbols.exists():
        names={int(m[2],16):m[1] for m in re.finditer(
            r'^(\w+) = \.\w+:0x([0-9A-Fa-f]+);',symbols.read_text(),re.M)}
        for hint in hints:
            for call in hint.get('resolved_calls') or []:
                call['canonical_name']=names.get(call['address'])
    return hints


def row_context(root: Path, row: sqlite3.Row) -> dict[str, Any]:
    commands = []
    settings = None
    if row["compiler"] in SUPPORTED_COMPILERS:
        settings = compiler_settings(row["unit"], function=row["function"], compiler=row["compiler"], version=row["version"])
        commands = [
            f"python3 tools/decomp_function.py init {row['unit']} {row['function']}",
            f"python3 tools/decomp_function.py try {row['unit']} {row['function']} --version {row['version']}",
            f"python3 tools/decomp_function.py promote {row['unit']} {row['function']} --version {row['version']}",
        ]
    return {
        "version": VERSION,
        "unit": row["unit"],
        "function": row["function"],
        "size": row["size"],
        "kind": row["kind"],
        "compiler": row["compiler"],
        "compiler_version": row["version"],
        "compiler_flags": settings["flags"] if settings else [],
        "compiler_profile": settings["profile"] if settings else None,
        "donor_hints": sdk_donor_hints(root, row["unit"], row["function"]),
        "status": row["status"],
        "owner": row["owner"],
        "attempts": row["attempts"],
        "asm": str(asm_relpath(row["unit"], row["function"])),
        "split_asm": str(Path("build") / VERSION / "asm" / f"{row['unit']}.s"),
        "source": str(source_relpath(row["unit"])),
        "manifest": str(Path("config") / VERSION / "functions.json"),
        "worktree": row["worktree_path"],
        "artifact": row["artifact_path"],
        "review_status": row["review_status"],
        "review": row["review_path"],
        "failure_kind": row["failure_kind"],
        "next_experiment": row["next_experiment"],
        "history": attempt_history(root, row["unit"], row["function"], before=row["attempts"]),
        "resume_file": str(Path("scratch") / row["unit"] / f"{row['function']}.resume.json"),
        "commands": commands,
        "rules": [
            "Use the original asm bytes as the exact-match oracle.",
            "Do not edit docs/TODO.md, the canonical checkout, or the manifest as worker output.",
            "Do not run a full DOL build/diff from a worker; the coordinator owns final verification.",
            "Report blocked with the compiler mismatch and the next useful experiment.",
        ] + ([
            "This compiler lane is unclassified; do not dispatch to the ProDG worker.",
        ] if row["compiler"] == "unclassified" else []),
    }


def print_json(value: Any) -> None:
    print(json.dumps(value, indent=2, sort_keys=True))


def create_worker_workspace(root: Path, row: sqlite3.Row) -> Path:
    from harness.source_lock import source_lock
    from harness.workspace_cache import worktree_lock
    with source_lock(root), worktree_lock(root):
        return _create_worker_workspace(root, row)


def _create_worker_workspace(root: Path, row: sqlite3.Row) -> Path:
    workspace = Path(row["worktree_path"])
    if workspace.exists():
        return workspace
    workspace.parent.mkdir(parents=True, exist_ok=True)
    if shutil.which("git") is None:
        raise RuntimeError("git is required to create an isolated worker workspace")

    subprocess.run(
        ["git", "worktree", "add", "--detach", str(workspace), "HEAD"],
        cwd=root,
        check=True,
        text=True,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )

    baseline_diff = subprocess.run(
        ["git", "diff", "HEAD", "--binary"],
        cwd=root,
        check=True,
        stdout=subprocess.PIPE,
    ).stdout
    if baseline_diff:
        subprocess.run(
            ["git", "apply", "--whitespace=nowarn"],
            cwd=workspace,
            input=baseline_diff,
            check=True,
        )

    untracked = subprocess.run(
        ["git", "ls-files", "--others", "--exclude-standard"],
        cwd=root,
        check=True,
        text=True,
        stdout=subprocess.PIPE,
    ).stdout.splitlines()
    for relative in untracked:
        source = root / relative
        destination = workspace / relative
        if source.is_file() or source.is_symlink():
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source, destination, follow_symlinks=False)

    # Git does not carry local listings. Uncached workspaces can span units
    # during donor review and region promotion and need independent copies.
    listings = root / "asm/generated"
    if listings.is_dir():
        shutil.copytree(listings, workspace / "asm/generated", dirs_exist_ok=True)

    build = root / "build"
    worker_build = workspace / "build"
    if build.exists() and not worker_build.exists():
        # Reuse canonical generated inputs and Linux tools without copying the
        # guest build tree into each worktree.
        worker_build.mkdir()
        for child in build.iterdir():
            (worker_build / child.name).symlink_to(child, target_is_directory=child.is_dir())

    for shared_name in ("out", "Viewtiful-Joe.iso"):
        source = root / shared_name
        destination = workspace / shared_name
        if source.exists() and not destination.exists():
            destination.symlink_to(source, target_is_directory=source.is_dir())
    return workspace


def remove_worker_workspace(root: Path, workspace: Path) -> None:
    """Remove a worker worktree after its source patch and evidence are saved."""
    from harness.workspace_cache import worktree_lock
    with worktree_lock(root):
        _remove_worker_workspace(root, workspace)


def _remove_worker_workspace(root: Path, workspace: Path) -> None:
    completed = subprocess.run(
        ["git", "worktree", "remove", "--force", str(workspace)],
        cwd=root,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        check=False,
    )
    if workspace.exists():
        detail = completed.stderr.strip() or completed.stdout.strip()
        raise RuntimeError(f"could not remove worker workspace {workspace}: {detail}")


def source_files(root: Path, paths: set[Path] | None = None) -> dict[Path, bytes]:
    source_root = root / "src"
    if not source_root.exists():
        return {}
    if paths is not None:
        return {
            relative: (root / relative).read_bytes()
            for relative in sorted(paths)
            if (root / relative).is_file()
        }
    return {
        path.relative_to(root): path.read_bytes()
        for path in sorted(source_root.glob("**/*"))
        if path.is_file()
    }


def git_blob_hash(data: bytes) -> str:
    header = f"blob {len(data)}\0".encode()
    return hashlib.sha1(header + data).hexdigest()


def source_patch(
    before_root: Path,
    after_root: Path,
    *,
    paths: set[Path] | None = None,
    before_files: dict[Path, bytes] | None = None,
) -> str:
    before = before_files if before_files is not None else source_files(before_root, paths)
    after = source_files(after_root, paths)
    chunks: list[str] = []
    for relative in sorted(set(before) | set(after)):
        old = before.get(relative)
        new = after.get(relative)
        if old == new:
            continue
        if (old is not None and b"\0" in old) or (new is not None and b"\0" in new):
            raise ValueError(f"binary source change is not supported: {relative}")
        old_lines = old.decode("utf-8").splitlines(keepends=True) if old is not None else []
        new_lines = new.decode("utf-8").splitlines(keepends=True) if new is not None else []
        chunks.append(f"diff --git a/{relative.as_posix()} b/{relative.as_posix()}\n")
        if old is None:
            chunks.append("new file mode 100644\n")
            from_name = "/dev/null"
        else:
            from_name = f"a/{relative.as_posix()}"
        if new is None:
            chunks.append("deleted file mode 100644\n")
            to_name = "/dev/null"
        else:
            to_name = f"b/{relative.as_posix()}"
        if old is not None and new is not None:
            chunks.append(
                f"index {git_blob_hash(old)}..{git_blob_hash(new)} 100644\n"
            )
        chunks.extend(
            difflib.unified_diff(
                old_lines,
                new_lines,
                fromfile=from_name,
                tofile=to_name,
            )
        )
    return "".join(chunks)


def save_worker_baseline(root: Path, row: sqlite3.Row, artifact_dir: Path) -> None:
    """Record the exact source blob from which this worker started."""
    source = Path(row_context(root, row)["source"])
    workspace = Path(row["worktree_path"])
    source_path = workspace / source
    if not source_path.is_file():
        raise RuntimeError(f"worker baseline source does not exist: {source_path}")
    completed = subprocess.run(
        ["git", "hash-object", "-w", "--stdin"],
        cwd=root,
        input=source_path.read_bytes(),
        stdout=subprocess.PIPE,
        check=True,
    )
    blob = completed.stdout.decode().strip()
    if not re.fullmatch(r"[0-9a-f]{40}", blob):
        raise RuntimeError(f"git returned an invalid baseline blob id: {blob!r}")
    (artifact_dir / f"attempt-{row['attempts']}.base.json").write_text(
        json.dumps({"source": source.as_posix(), "blob": blob}, indent=2) + "\n"
    )


def load_worker_baseline(
    root: Path, row: sqlite3.Row, artifact: Path
) -> dict[Path, bytes] | None:
    metadata = artifact.with_name(artifact.name.removesuffix(".patch") + ".base.json")
    if not metadata.exists():
        return None
    try:
        record = json.loads(metadata.read_text())
        source = Path(record["source"])
        if source != Path(row_context(root, row)["source"]):
            return None
        blob = record["blob"]
        if not isinstance(blob, str) or re.fullmatch(r"[0-9a-f]{40}", blob) is None:
            return None
        completed = subprocess.run(
            ["git", "cat-file", "blob", blob],
            cwd=root,
            stdout=subprocess.PIPE,
            check=True,
        )
    except (OSError, KeyError, TypeError, ValueError, subprocess.CalledProcessError):
        return None
    return {source: completed.stdout}


@contextmanager
def temporary_merge_index(root: Path, source: Path):
    """Run a three-way apply against the current worktree without staging it."""
    with tempfile.TemporaryDirectory(prefix="decomp-merge-index-") as directory:
        temporary_index = Path(directory) / "index"
        environment = os.environ.copy()
        environment["GIT_INDEX_FILE"] = str(temporary_index)

        source_path = root / source
        if source_path.is_file():
            blob = subprocess.run(
                ["git", "hash-object", "-w", "--stdin"],
                cwd=root,
                input=source_path.read_bytes(),
                stdout=subprocess.PIPE,
                check=True,
            ).stdout.decode().strip()
            subprocess.run(
                [
                    "git",
                    "update-index",
                    "--add",
                    "--cacheinfo",
                    f"{'100755' if source_path.stat().st_mode & 0o111 else '100644'},{blob},{source.as_posix()}",
                ],
                cwd=root,
                env=environment,
                check=True,
            )
            # --cacheinfo leaves stat fields empty. Three-way apply requires
            # current working-tree metadata even when the blob already matches.
            # This index contains only the assigned source; the user's index
            # and unrelated dirty files are never refreshed or staged.
            subprocess.run(
                ["git", "update-index", "--refresh", "--", source.as_posix()],
                cwd=root, env=environment, check=True,
            )
        yield environment


def validate_result(result: Any, *, unit: str, function: str) -> dict[str, Any]:
    if not isinstance(result, dict):
        raise ValueError("worker result must be a JSON object")
    if result.get("unit") != unit or result.get("function") != function:
        raise ValueError("worker result does not identify the claimed task")
    if result.get("status") not in RESULT_STATUSES:
        raise ValueError("worker result status must be matched or blocked")
    if result.get("byte_check") not in {"MATCH", "BLOCKED", "NOT_RUN"}:
        raise ValueError("worker result byte_check must be MATCH, BLOCKED, or NOT_RUN")
    if not isinstance(result.get("summary"), str):
        raise ValueError("worker result must include a string summary")
    if not isinstance(result.get("experiments"), list) or not all(
        isinstance(item, str) for item in result["experiments"]
    ):
        raise ValueError("worker result must include a string-array experiments field")
    if "failure_kind" in result and result["failure_kind"] not in FAILURE_KINDS:
        raise ValueError("worker result has an invalid failure_kind")
    if "next_experiment" in result and not isinstance(result["next_experiment"], str):
        raise ValueError("next_experiment must be a string")
    if "dependencies" in result and (not isinstance(result["dependencies"], list) or not all(
        isinstance(key, str) and re.fullmatch(r"[A-Za-z0-9_./-]{1,160}", key)
        for key in result["dependencies"]
    )):
        raise ValueError("dependencies must be an array of stable blocker keys")
    return result


def validate_review(result: Any, *, unit: str, function: str) -> dict[str, Any]:
    if not isinstance(result, dict):
        raise ValueError("review result must be a JSON object")
    if result.get("unit") != unit or result.get("function") != function:
        raise ValueError("review result does not identify the submitted task")
    if not isinstance(result.get("approved"), bool):
        raise ValueError("review result must include a boolean approved field")
    if not isinstance(result.get("summary"), str):
        raise ValueError("review result must include a string summary")
    if not isinstance(result.get("issues"), list) or not all(
        isinstance(item, str) for item in result["issues"]
    ):
        raise ValueError("review result must include a string-array issues field")
    return result


def capture_worker_result(
    *,
    root: Path,
    queue: Queue,
    row: sqlite3.Row,
    result: dict[str, Any],
    result_file: Path,
    events_file: Path,
    shared_session: str | None = None,
) -> tuple[Path | None, Path]:
    artifact_dir = default_artifact_root(root) / row["unit"] / row["function"]
    artifact_dir.mkdir(parents=True, exist_ok=True)
    attempt = row["attempts"]
    checkpoint = save_checkpoint(root, row)
    result = classify_result(result)
    result['recorded_at'] = utc_now()
    # Keep size/profile evidence with each receipt so history survives later
    # task renames or inventory changes without guessing historical settings.
    result.setdefault("function_size", row["size"])
    result.setdefault("compiler", row["compiler"])
    result.setdefault("compiler_version", row["version"])
    result["usage"] = None if shared_session else event_usage(events_file)
    if shared_session:
        result["attempt_kind"] = "dedicated"
        result["shared_session"] = shared_session
    if result["failure_kind"] == "timeout" and checkpoint and not result["next_experiment"]:
        result["next_experiment"] = (
            "Re-run the preserved candidate, inspect the first differing instruction, "
            "and choose one source-shape change using the saved notes."
        )
    best = best_candidate(root, row)
    queue.record_experiment(row, result, checkpoint, best[1] if best else None)
    saved_result = artifact_dir / f"attempt-{attempt}.result.json"
    atomic_json(saved_result, result)
    if events_file.exists() and not shared_session:
        destination = artifact_dir / f"attempt-{attempt}.events.jsonl"
        if events_file.resolve() != destination.resolve():
            shutil.copy2(events_file, destination)

    artifact: Path | None = None
    workspace = Path(row["worktree_path"])
    if workspace.exists():
        source = Path(row_context(root, row)["source"])
        patch = source_patch(
            root,
            workspace,
            paths={source},
            before_files=load_worker_baseline(
                root, row, artifact_dir / f"attempt-{attempt}.patch"
            ),
        )
        if patch:
            artifact = artifact_dir / f"attempt-{attempt}.patch"
            artifact.write_text(patch)

    if result["status"] == "matched" and result["byte_check"] == "MATCH" and artifact:
        queue.update_result(
            unit=row["unit"],
            function=row["function"],
            status="submitted",
            artifact_path=artifact,
            result_path=saved_result,
        )
    else:
        queue.update_result(
            unit=row["unit"],
            function=row["function"],
            status="blocked",
            artifact_path=artifact,
            result_path=saved_result,
            failure=result.get("summary"),
        )
    return artifact, saved_result


def render_worker_prompt(root: Path, row: sqlite3.Row) -> str:
    template = root / "harness" / "prompts" / "decomp-worker.md"
    context = json.dumps(row_context(root, row), indent=2, sort_keys=True)
    return template.read_text().replace("{{TASK_CONTEXT}}", context)


def render_reviewer_prompt(
    root: Path, row: sqlite3.Row, artifact: Path
) -> str:
    template = root / "harness" / "prompts" / "reviewer.md"
    context = json.dumps(
        {
            "task": row_context(root, row),
            "artifact": str(artifact),
            "worker_result": row["result_path"],
            "recovery_byte_check": str(artifact.with_suffix(".bytecheck.json"))
                if artifact.with_suffix(".bytecheck.json").exists() else None,
            "scratch_experiments": str(path_from_root(root, row["worktree_path"] or root)
                / "scratch" / row["unit"] / row["function"] / "experiments"),
            "preserved_checkpoint": row["checkpoint_path"],
        },
        indent=2,
        sort_keys=True,
    )
    return template.read_text().replace("{{REVIEW_CONTEXT}}", context)


def _run_worker_without_cleanup(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    timings = Timings()
    args._timings = timings
    if args.compiler not in {None, "auto", *SUPPORTED_COMPILERS}:
        raise ValueError(
            f"no worker adapter exists for compiler {args.compiler!r}; use a dedicated lane"
        )
    if args.sandbox != "danger-full-access":
        raise ValueError("VM workers require --sandbox danger-full-access")
    if args.agent_timeout_seconds < 1:
        raise ValueError("--agent-timeout-seconds must be at least 1")
    ensure_worker_cli(args.codex)
    owner = args.owner or default_owner()
    # Snapshot canonical source only between serial integrations. Once created,
    # the worktree and its baseline blob are independent of subsequent merges.
    baseline = getattr(args, "_workspace_cache", None)
    with timed_lock(getattr(args, "_source_lock", nullcontext()), timings, "source_lock"):
        if getattr(args, '_check_storage', False):
            from harness.storage_health import storage_health
            storage=storage_health(root/'build')
            if not storage['ok']:
                raise RuntimeError('Cannot prepare dedicated workspace: '+storage['reason'])
        budget = getattr(args, "_weekly_budget", None)
        halt = getattr(args, "_halt_event", None)
        stop_file = getattr(args, "stop_file", None)
        if ((budget and budget.stop_requested.is_set()) or (halt and halt.is_set())
                or (stop_file and Path(stop_file).exists())):
            return 0
        if not getattr(args, "_inventory_ready", False):
            with phase(timings, "inventory"):
                queue.sync(root, args.unit)
        row = queue.claim(
            unit=args.unit, function=args.function, owner=owner,
            worktree_root=default_worktree_root(root), compiler=args.compiler,
            allow_blocked_dependencies=getattr(args, "_allow_blocked_dependencies", False),
        )
        args._worker_workspace = str(row["worktree_path"])
        args._worker_row = row
        if baseline:
            with phase(timings, "baseline"):
                baseline.prepare()
                baseline.refresh([f"src/{row['unit']}.c", "config/GVJE08/functions.json"])
        else:
            with phase(timings, "checkout"):
                workspace = create_worker_workspace(root, row)
    if baseline:
        try:
            with phase(timings, "checkout"):
                workspace = baseline.create(row)
        except Exception as error:
            queue.release_unstarted(row, reason=f"could not create worker workspace; no agent ran: {error}")
            args._worker_workspace = None
            del args._worker_row
            raise
    artifact_dir = default_artifact_root(root) / row["unit"] / row["function"]
    artifact_dir.mkdir(parents=True, exist_ok=True)
    with phase(timings, "restore"):
        restore_checkpoint(root, row, workspace)
    result_file = artifact_dir / f"attempt-{row['attempts']}.codex.json"
    events_file = artifact_dir / f"attempt-{row['attempts']}.codex.events.jsonl"
    try:
        with phase(timings, "save_baseline"):
            save_worker_baseline(root, row, artifact_dir)
    except Exception as error:
        queue.update_result(
            unit=row["unit"],
            function=row["function"],
            status="blocked",
            failure=f"could not save worker baseline: {error}",
        )
        raise
    schema = root / "harness" / "schemas" / "task-result.json"
    print(f"Running {row['unit']}/{row['function']} in {workspace}")

    if getattr(args, "_templates", False):
        from harness.trivial import try_saved_candidate
        with phase(timings, "saved_candidate_recheck"):
            saved_candidate=try_saved_candidate(root,workspace,row)
        if saved_candidate:
            saved_candidate.update(attempt_kind="factory",work_method="saved-candidate-recheck",
                elapsed_seconds=timings.snapshot().get("saved_candidate_recheck",0),timings_seconds=timings.snapshot())
            with phase(timings,"capture"):
                capture_worker_result(root=root,queue=queue,row=row,result=saved_candidate,
                    result_file=result_file,events_file=events_file)
            args._worker_captured=True
            return 0

    # First attempts on recognized leaves share the batch baseline and use a
    # bounded deterministic candidate. Review and canonical byte gates still run.
    if getattr(args, "_templates", False) and row["attempts"] == 1:
        from harness.trivial import try_template
        with phase(timings, "template"):
            template_result = try_template(root, workspace, row)
        if template_result:
            template_result.update(attempt_kind="factory", work_method="template",
                                   elapsed_seconds=timings.snapshot().get("template", 0),
                                   timings_seconds=timings.snapshot())
            with phase(timings, "capture"):
                _, saved = capture_worker_result(root=root, queue=queue, row=row, result=template_result,
                                                result_file=result_file, events_file=events_file)
            saved_data = json.loads(saved.read_text())
            saved_data["timings_seconds"] = timings.snapshot()
            atomic_json(saved, saved_data)
            args._worker_captured = True
            return 0

    command = [
        args.codex,
        "exec",
        "--json",
        "--ephemeral",
        "-C",
        str(workspace),
        "--dangerously-bypass-approvals-and-sandbox",
        "--output-schema",
        str(schema),
        "--output-last-message",
        str(result_file),
    ]
    command.extend(role_arguments(root, getattr(args, "_agent_role", "decomp_worker"), args.model))
    command.append("-")

    worker_env = os.environ.copy()
    launch_error: OSError | None = None
    timed_out = False
    completed: subprocess.CompletedProcess[str] | None = None
    started_at = time.monotonic()
    with events_file.open("w") as events:
        try:
            completed = run_agent_process(
                command,
                cwd=workspace,
                input=render_worker_prompt(root, row),
                text=True,
                stdout=events,
                stderr=subprocess.STDOUT,
                env=worker_env,
                timings=timings,
                timeout=args.agent_timeout_seconds,
                rate_limit=getattr(args, "_rate_limit", None),
                abort_event=getattr(args, "_abort_event", None),
                check=False,
            )
        except subprocess.TimeoutExpired:
            timed_out = True
            events.write(
                f"codex worker timed out after {args.agent_timeout_seconds} seconds\n"
            )
        except OSError as error:
            launch_error = error
            events.write(f"codex launch failed: {error}\n")

    invalid_result = False
    missing_result = False
    if launch_error is not None:
        result = {
            "status": "blocked",
            "unit": row["unit"],
            "function": row["function"],
            "byte_check": "NOT_RUN",
            "summary": f"could not launch codex: {launch_error}",
            "experiments": [],
        }
    elif timed_out:
        result = {
            "status": "blocked",
            "unit": row["unit"],
            "function": row["function"],
            "byte_check": "NOT_RUN",
            "summary": f"codex worker timed out after {args.agent_timeout_seconds} seconds",
            "experiments": [],
        }
    elif result_file.exists():
        try:
            result = validate_result(
                json.loads(result_file.read_text()),
                unit=row["unit"],
                function=row["function"],
            )
        except (OSError, json.JSONDecodeError, ValueError) as error:
            invalid_result = True
            result = {
                "status": "blocked",
                "unit": row["unit"],
                "function": row["function"],
                "byte_check": "NOT_RUN",
                "summary": f"Invalid Codex result: {error}",
                "experiments": [],
            }
    else:
        missing_result = True
        result = {
            "status": "blocked",
            "unit": row["unit"],
            "function": row["function"],
            "byte_check": "NOT_RUN",
            "summary": (
                f"codex worker timed out after {args.agent_timeout_seconds} seconds"
                if timed_out
                else f"codex exited {completed.returncode} without a result file"
            ),
            "experiments": [],
        }

    if completed is not None and completed.returncode != 0 and result["status"] == "matched":
        result["status"] = "blocked"
        result["byte_check"] = "NOT_RUN"
        result["summary"] = f"codex exited {completed.returncode}: {result['summary']}"

    infrastructure_failure = (launch_error is not None or invalid_result or missing_result
                              or (completed is not None and completed.returncode != 0))
    if infrastructure_failure:
        diagnostic = review_diagnostic(events_file)
        if diagnostic:
            result["summary"] = f"Worker could not complete: {diagnostic}"
        result["failure_kind"] = "infrastructure"
        args._failure_detail = dict(task=f"{row['unit']}/{row['function']}",
                                    stage="Matching", message=result["summary"])

    result["attempt_kind"] = "dedicated" if getattr(args, "_agent_role", None) == "decomp_focus" else "factory"
    result["elapsed_seconds"] = round(time.monotonic() - started_at, 3)

    capture_started = time.monotonic()
    artifact, saved_result = capture_worker_result(
        root=root,
        queue=queue,
        row=row,
        result=result,
        result_file=result_file,
        events_file=events_file,
    )
    timings.add("capture", time.monotonic() - capture_started)
    saved_data = json.loads(saved_result.read_text())
    saved_data["timings_seconds"] = timings.snapshot()
    atomic_json(saved_result, saved_data)
    args._worker_captured = True
    print_json(
        {
            "task": f"{row['unit']}/{row['function']}",
            "status": result["status"],
            "artifact": str(artifact) if artifact else None,
            "result": str(saved_result),
            "codex_exit": completed.returncode if completed is not None else None,
            "failure": getattr(args, "_failure_detail", None),
        }
    )
    if timed_out:
        return 1
    if launch_error is not None or invalid_result or missing_result or completed is None:
        return 2
    if completed.returncode != 0:
        return 2
    return 0 if result["status"] == "matched" and artifact else 1


def run_worker(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    for name in ("_worker_workspace", "_worker_row", "_worker_captured"):
        if hasattr(args, name):
            delattr(args, name)
    try:
        return _run_worker_without_cleanup(args, root, queue)
    finally:
        workspace = getattr(args, "_worker_workspace", None)
        if workspace is not None:
            if not getattr(args, "_worker_captured", False) and hasattr(args, "_worker_row"):
                row = args._worker_row
                # If archiving fails, retain the worktree for recovery instead of deleting it.
                checkpoint = save_checkpoint(root, row)
                result = classify_result({
                    "unit": row["unit"], "function": row["function"],
                    "status": "blocked", "byte_check": "NOT_RUN",
                    "failure_kind": "infrastructure",
                    "summary": f"Worker interrupted before recording a result: {sys.exc_info()[1] or 'inspect the event log'}",
                    "experiments": [], "next_experiment": "Recheck the preserved candidate after recovery.",
                })
                path = artifacts(root, row["unit"], row["function"]) / f"attempt-{row['attempts']}.result.json"
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(json.dumps(result, indent=2) + "\n")
                queue.record_experiment(row, result, checkpoint, None)
                queue.update_result(unit=row["unit"], function=row["function"], status="blocked",
                                    result_path=path, failure=result["summary"])
            retain = (getattr(args, "_retain_workspace", False)
                      and getattr(args, "_worker_captured", False)
                      and queue.get(args.unit or args._worker_row["unit"],
                                    args._worker_row["function"])["status"] == "submitted")
            if not retain:
                with phase(getattr(args, "_timings", Timings()), "cleanup"):
                    remove_worker_workspace(root, Path(workspace))


def run_many(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    if args.workers < 1:
        raise ValueError("--workers must be at least 1")
    args._source_lock = getattr(args, "_source_lock", threading.RLock())

    def run_one(index: int) -> int:
        worker_args = argparse.Namespace(**vars(args))
        worker_args.function = None
        budget = getattr(args, "_weekly_budget", None)
        if budget is not None and budget.stop_requested.is_set():
            return 0
        base_owner = args.owner or default_owner()
        worker_args.owner = f"{base_owner}-{index + 1}"
        queue = Queue(db_path)
        try:
            try:
                return run_worker(worker_args, root, queue)
            except ValueError as error:
                # Another worker may have claimed the last ready function.
                # Malformed configuration and launch failures remain fatal.
                if str(error) == "no ready task matches the requested filters":
                    return 0
                print(f"decompctl: worker setup failed: {error}", file=sys.stderr)
                return 2
            except Exception as error:
                print(f"decompctl: worker failed before producing a result: {error}", file=sys.stderr)
                return 2
        finally:
            if hasattr(worker_args, "_worker_row"):
                with dispatch_lock:
                    dispatched[0] += 1
            queue.close()

    dispatch_lock = threading.Lock()
    dispatched = [0]
    results: list[int] = []
    executor = ThreadPoolExecutor(max_workers=args.workers)
    futures = [executor.submit(run_one, index) for index in range(args.workers)]
    try:
        for future in as_completed(futures):
            try:
                results.append(future.result())
            except Exception as error:
                print(f"decompctl: worker failed before producing a result: {error}", file=sys.stderr)
                results.append(2)
    except KeyboardInterrupt:
        for future in futures:
            future.cancel()
        executor.shutdown(wait=True, cancel_futures=True)
        recovery_queue = Queue(db_path)
        base_owner = args.owner or default_owner()
        recovered = sum(
            recovery_queue.recover_owner(
                f"{base_owner}-{index + 1}",
                reason="recovered after interrupted worker run",
                root=root,
            )
            for index in range(args.workers)
        )
        recovery_queue.close()
        print(f"decompctl: interrupted; recovered {recovered} worker claim(s)", file=sys.stderr)
        return 130
    else:
        executor.shutdown(wait=True)
    args._dispatched_count = dispatched[0]
    if any(result == 2 for result in results):
        return 2
    return 0 if results and all(result == 0 for result in results) else 1


def review_submissions(
    args: argparse.Namespace, root: Path, db_path: Path
) -> tuple[int, int]:
    queue = Queue(db_path)
    try:
        rows = [
            row
            for row in queue.list_rows(
                unit=args.unit, limit=100000, status="submitted"
            )
            if row["review_status"] == "unreviewed"
        ]
    finally:
        queue.close()
    if not rows:
        return 0, 0

    def review_one(row: sqlite3.Row) -> int:
        budget = getattr(args, "_weekly_budget", None)
        if budget is not None and budget.stop_requested.is_set():
            return 0
        review_args = argparse.Namespace(
            unit=row["unit"],
            function=row["function"],
            codex=args.codex,
            model=args.model,
            sandbox="read-only",
            approval="never",
            agent_timeout_seconds=args.agent_timeout_seconds,
        )
        review_queue = Queue(db_path)
        try:
            return run_review(review_args, root, review_queue)
        except Exception as error:
            print(
                f"decompctl: review failed for {row['unit']}/{row['function']}: {error}",
                file=sys.stderr,
            )
            return 2
        finally:
            review_queue.close()

    results: list[int] = []
    with ThreadPoolExecutor(max_workers=min(args.workers, len(rows))) as executor:
        futures = [executor.submit(review_one, row) for row in rows]
        for future in as_completed(futures):
            try:
                results.append(future.result())
            except Exception as error:
                print(f"decompctl: review failed before producing a result: {error}", file=sys.stderr)
                results.append(2)
    return sum(result == 1 for result in results), sum(result == 2 for result in results)


def integrate_submissions(
    args: argparse.Namespace, root: Path, db_path: Path
) -> tuple[int, int, int]:
    queue = Queue(db_path)
    integrated = 0
    retried = 0
    failures = 0
    try:
        rows = queue.list_rows(unit=args.unit, limit=100000, status="submitted")
        for row in rows:
            approved = row["review_status"] == "approved"
            if args.skip_review or approved:
                integrate_args = argparse.Namespace(
                    unit=row["unit"],
                    function=row["function"],
                    artifact=None,
                    byte_check=not args.skip_byte_check,
                    require_review=not args.skip_review,
                    dry_run=False,
                    _timings=getattr(args, "_pipeline_timings", Timings()),
                )
                try:
                    integrate(integrate_args, root, queue)
                    integrated += 1
                    baseline = getattr(args, "_workspace_cache", None)
                    if baseline:
                        baseline.refresh([f"src/{row['unit']}.c", "config/GVJE08/functions.json"])
                except Exception as error:
                    detail = {
                        "task": f"{row['unit']}/{row['function']}",
                        "stage": getattr(error, "stage", "Integration"),
                        "message": str(error), "artifact": row["artifact_path"],
                        "diagnostic": getattr(error, "diagnostic", None),
                    }
                    queue.update_result(
                        unit=row["unit"],
                        function=row["function"],
                        status="blocked",
                        failure=f"integration failed: {error}",
                    )
                    print(
                        f"decompctl: integration failed for {row['unit']}/{row['function']}: {error}",
                        file=sys.stderr,
                    )
                    if getattr(error, "candidate_rejected_after_restore", False):
                        if not hasattr(args, "_integration_rejections"):
                            args._integration_rejections = []
                        args._integration_rejections.append(detail)
                        print("decompctl: candidate blocked; source and manifest restored exactly; "
                              "continuing other functions", flush=True)
                        continue
                    failures += 1
                    args._failure_detail = detail
                    break
                continue

            if row["review_status"] != "rejected":
                continue
            if row["attempts"] >= args.max_attempts:
                if not hasattr(args, "_review_exhaustions"):
                    args._review_exhaustions = []
                args._review_exhaustions.append(f"{row['unit']}/{row['function']}")
                queue.quarantine_submitted(
                    row["unit"],
                    row["function"],
                    reason=f"review rejected after {args.max_attempts} attempts",
                )
                print(
                    f"decompctl: {row['unit']}/{row['function']} reached max attempts "
                    f"({args.max_attempts}) after review rejection",
                    file=sys.stderr,
                )
                continue
            reason = "review rejected"
            if row["review_path"]:
                try:
                    review = json.loads(Path(row["review_path"]).read_text())
                    issues = review.get("issues") or []
                    reason = "; ".join([review.get("summary", reason), *issues])
                except (OSError, json.JSONDecodeError, TypeError):
                    pass
            queue.retry_submitted(row["unit"], row["function"], reason=reason)
            retried += 1
    finally:
        queue.close()
    return integrated, retried, failures


def run_factory(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    minimum = getattr(args, "weekly_remaining_min", None)
    if minimum is None:
        return _run_factory(args, root, db_path)
    stop_file = getattr(args, "stop_file", None)
    status_path = (Path(stop_file).parent / "weekly-budget.json" if stop_file
                   else root / "build" / VERSION / "harness" / "weekly-budget.json")
    budget = WeeklyBudget(args.codex, root, minimum, status_path)
    args._weekly_budget = budget
    try:
        budget.start()
        return _run_factory(args, root, db_path)
    finally:
        budget.close()
        del args._weekly_budget


def _run_factory(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    factory_timings = Timings()
    if getattr(args, "region_boundary_size", 16) < 0:
        raise ValueError("--region-boundary-size cannot be negative")
    if not -1 <= getattr(args, 'remote_workers', -1) <= 32:
        raise ValueError('--remote-workers must be auto (-1) or between 0 and 32')
    if args.workers < 1:
        raise ValueError("--workers must be at least 1")
    if args.max_tasks < 0:
        raise ValueError("--max-tasks cannot be negative")
    if args.max_attempts < 1:
        raise ValueError("--max-attempts must be at least 1")
    if args.agent_timeout_seconds < 1:
        raise ValueError("--agent-timeout-seconds must be at least 1")
    if getattr(args, "max_stagnant_attempts", 2) < 1:
        raise ValueError("--max-stagnant-attempts must be at least 1")
    if getattr(args, "max_blocker_investigations", 2) < 0:
        raise ValueError("--max-blocker-investigations cannot be negative")
    if getattr(args, "blocker_timeout_seconds", 1800) < 1:
        raise ValueError("--blocker-timeout-seconds must be at least 1")

    queue = Queue(db_path)
    recovered_claims = queue.recover_dead_owners(
        reason="recovered claim from interrupted factory process", root=root,
    )
    with phase(factory_timings, "initial_inventory"):
        queue.sync(root, args.unit)
    from harness.blockers import recover_investigations, EXPECTED_DOL_SHA1
    restored_blocker_fix = recover_investigations(queue, root)
    from harness.review_recovery import consume_review_retries
    recovered_reviews = consume_review_retries(root, queue, args.unit)
    queue.close()
    if restored_blocker_fix:
        integration_command([sys.executable, "tools/check_replacements.py"], cwd=root,
                            stage="Validate recovered blocker baseline")
        integration_command([sys.executable, "tools/check_replacement_bytes.py"], cwd=root,
                            stage="Compile recovered blocker baseline")
        integration_command([sys.executable, "tools/build.py", "build"], cwd=root,
                            stage="Verify recovered blocker baseline")
        if hashlib.sha1((root / "build/GVJE08/main.dol").read_bytes()).hexdigest() != EXPECTED_DOL_SHA1:
            raise ValueError("Recovered blocker baseline has a DOL checksum mismatch")
    args._failure_detail = None
    from harness.pipeline import run_pipeline
    progress = run_pipeline(args, root, db_path)
    progress["recovered_reviews"] = recovered_reviews
    budget = getattr(args, "_weekly_budget", None)
    if budget is not None:
        budget.close()
        if budget.stop_requested.is_set():
            progress.update(stopped=True, stop_reason=budget.snapshot()["stop_reason"])
    final_check = ("interrupted" if progress["interrupted"] else
                   progress["halted_reason"] or "skipped")
    if ((progress["integrated_this_run"] or progress.get("blockers_resolved")
         or getattr(args, "_blocker_rollback", False)) and not progress["interrupted"]
            and progress["halted_reason"] is None and not args.skip_final_check):
        print("decompctl: verifying final DOL", flush=True)
        verification_started = time.monotonic()
        try:
            integration_command([sys.executable, "tools/build.py", "build"],
                                cwd=root, stage="Final DOL verification")
            final_check = "passed"
        except Exception as error:
            final_check = "failed"
            args._failure_detail = {"task": "Final build", "stage": getattr(error, "stage", "Final build"),
                                   "message": str(error), "diagnostic": getattr(error, "diagnostic", None)}
        finally:
            factory_timings.add("final_verification", time.monotonic() - verification_started)
    queue = Queue(db_path)
    try:
        with phase(factory_timings, "final_inventory"):
            queue.sync(root, args.unit)
        counts = queue.counts(args.unit)
        dispatchable = queue.counts(args.unit, compiler="auto")
        open_blocker_count = sum(b["status"] == "open" for b in queue.blockers())
    finally:
        queue.close()
    progress["pipeline"].setdefault("timings_seconds", {}).update(factory_timings.snapshot())
    if hasattr(args, "_preflight_seconds"):
        progress["pipeline"]["timings_seconds"]["preflight"] = round(args._preflight_seconds, 3)
    print_json({**progress, "counts": counts, "dispatchable": dispatchable,
                "recovered_claims": recovered_claims, "open_blocker_count": open_blocker_count,
                "weekly_budget": budget.snapshot() if budget is not None else None,
                "failure": args._failure_detail, "final_check": final_check})
    if progress["interrupted"]:
        return 130
    return (0 if (progress["halted_reason"] is None and not progress["integration_failures"]
                  and (not counts["submitted"] or (budget and budget.stop_requested.is_set()))
                  and final_check != "failed") else 1)


def run_review(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    args._review_created_workspace = None
    try:
        return _run_review(args, root, queue)
    except Exception as error:
        queue.update_result(unit=args.unit, function=args.function, status="blocked",
                            failure=f"Could not complete saved-match review: {error}")
        raise
    finally:
        workspace = args._review_created_workspace
        if workspace is not None and workspace.exists():
            if not getattr(args, "_defer_review_cleanup", False):
                remove_worker_workspace(root, workspace)


def _run_review(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    review_started = time.monotonic()
    ensure_executable(args.codex)
    if args.agent_timeout_seconds < 1:
        raise ValueError("--agent-timeout-seconds must be at least 1")
    row = queue.get(args.unit, args.function)
    if row["status"] != "submitted":
        raise ValueError(f"{args.unit}/{args.function} is {row['status']}, expected submitted")
    review_root = prepare_review_workspace(args, root, queue, row)
    row = queue.get(args.unit, args.function)
    artifact = path_from_root(root, row["artifact_path"])
    if not artifact.exists():
        raise ValueError(f"patch artifact does not exist: {artifact}")

    artifact_dir = default_artifact_root(root) / row["unit"] / row["function"]
    artifact_dir.mkdir(parents=True, exist_ok=True)
    budget = getattr(args, "_weekly_budget", None)
    if budget is not None and budget.stop_requested.is_set():
        return 0
    review_number = row["review_attempts"] + 1
    with queue.connection:
        queue.connection.execute("UPDATE tasks SET review_attempts = ? WHERE unit = ? AND function = ?",
                                 (review_number, row["unit"], row["function"]))
    review_file = artifact_dir / f"attempt-{row['attempts']}.review.json"
    events_file = artifact_dir / f"attempt-{row['attempts']}.review.events.jsonl"
    for previous in (review_file, events_file):
        if previous.exists():
            archived = artifact_dir / f"attempt-{row['attempts']}.review-before-{uuid.uuid4().hex}.{previous.suffix.lstrip('.')}"
            shutil.copy2(previous, archived)
    review_file.unlink(missing_ok=True)
    schema = root / "harness" / "schemas" / "review-result.json"
    command = [
        args.codex,
        "exec",
        "--json",
        "--ephemeral",
        "-C",
        str(review_root),
        "-s",
        args.sandbox,
        "--output-schema",
        str(schema),
        "--output-last-message",
        str(review_file),
    ]
    command.extend(role_arguments(root, "reviewer", args.model))
    command.append("-")

    print(f"Reviewing {row['unit']}/{row['function']} from {artifact}")
    agent_started = time.monotonic()
    review_execution = Timings()
    timed_out = False
    completed: subprocess.CompletedProcess[str] | None = None
    with events_file.open("w") as events:
        try:
            completed = run_agent_process(
                command,
                cwd=review_root,
                timings=review_execution,
                input=render_reviewer_prompt(root, row, artifact),
                text=True,
                stdout=events,
                stderr=subprocess.STDOUT,
                timeout=args.agent_timeout_seconds,
                rate_limit=getattr(args, "_rate_limit", None),
                abort_event=getattr(args, "_abort_event", None),
                check=False,
            )
        except subprocess.TimeoutExpired:
            timed_out = True
            events.write(
                f"codex reviewer timed out after {args.agent_timeout_seconds} seconds\n"
            )

    clocks = review_execution.snapshot()
    atomic_json(artifact_dir / f"attempt-{row['attempts']}.review-{review_number}.timing.json",
                dict(setup_seconds=round(agent_started - review_started, 3),
                     agent_seconds=clocks.get("agent", 0), provider_wait_seconds=clocks.get("provider_wait", 0)))
    if getattr(args, "_timings", None):
        args._timings.add("review_setup", agent_started - review_started)
        for name, seconds in clocks.items():
            args._timings.add("review_" + name, seconds)
    invalid_review = False
    missing_review = False
    if review_file.exists():
        try:
            review = validate_review(
                json.loads(review_file.read_text()),
                unit=row["unit"],
                function=row["function"],
            )
        except (OSError, json.JSONDecodeError, ValueError) as error:
            invalid_review = True
            review = {
                "approved": False,
                "unit": row["unit"],
                "function": row["function"],
                "summary": f"Invalid Codex review: {error}",
                "issues": [str(error)],
            }
            review_file.write_text(json.dumps(review, indent=2) + "\n")
    else:
        missing_review = True
        review = {
            "approved": False,
            "unit": row["unit"],
            "function": row["function"],
            "summary": (
                f"codex reviewer timed out after {args.agent_timeout_seconds} seconds"
                if timed_out
                else f"codex exited {completed.returncode} without a review file"
            ),
            "issues": ["No structured review was produced."],
        }
        review_file.write_text(json.dumps(review, indent=2) + "\n")

    if completed is not None and completed.returncode != 0:
        review["approved"] = False
        review["summary"] = f"codex exited {completed.returncode}: {review['summary']}"
        review_file.write_text(json.dumps(review, indent=2) + "\n")

    if timed_out or missing_review or invalid_review or (completed is not None and completed.returncode):
        diagnostic = review_diagnostic(events_file)
        if diagnostic:
            review["summary"] = f"Review could not complete: {diagnostic}"
            review_file.write_text(json.dumps(review, indent=2) + "\n")
    from harness.review_recovery import inaccessible_review
    review_infrastructure_failure = (
        inaccessible_review(review)
        or invalid_review
        or missing_review
        or timed_out
        or (completed is not None and completed.returncode != 0)
    )
    if review_infrastructure_failure:
        args._failure_detail = dict(task=f"{row['unit']}/{row['function']}",
                                    stage="Review", message=review["summary"])
    review_status = "approved" if review["approved"] else "rejected"
    if review_infrastructure_failure:
        queue.update_result(
            unit=row["unit"],
            function=row["function"],
            status="submitted" if review_number < 2 else "blocked",
            failure=review["summary"],
        )
    else:
        queue.update_review(
            unit=row["unit"],
            function=row["function"],
            status=review_status,
            review_path=review_file,
        )
    print_json(
        {
            "task": f"{row['unit']}/{row['function']}",
            "status": ("review_retry_pending" if review_infrastructure_failure and review_number < 2 else
                       "blocked" if review_infrastructure_failure else review_status),
            "review": str(review_file),
            "issues": review["issues"],
            "failure": getattr(args, "_failure_detail", None),
        }
    )
    if review_infrastructure_failure:
        return 3 if review_number < 2 else 2
    return 0 if review["approved"] else 1


class IntegrationError(RuntimeError):
    def __init__(self, stage: str, message: str):
        self.diagnostic = message
        if "dereferencing pointer to incomplete type" in message:
            message = "A struct definition is missing from the compiler input."
        super().__init__(message)
        self.stage = stage


def replacement_check_timeout(function_count: int) -> int:
    # A unit check invokes the compiler and compares the linked bytes for each replacement.
    return max(300, 10 * function_count)


def integration_byte_arguments(unit: str, function: str, before: bytes, after: bytes) -> list[str]:
    """Declarations are the shared inputs extracted into each compiled function."""
    from tools.relink import c_declarations
    arguments = ["--unit", unit]
    if c_declarations(before.decode()) == c_declarations(after.decode()):
        arguments += ["--function", function]
    return arguments


def integration_diagnostic(output: str, returncode: int) -> str:
    """Retain compiler context: CodeWarrior puts the reason after its caret."""
    lines = output.splitlines()
    markers = ("error:", "dereferencing", "undefined", "diff ", "conflict",
               "does not match index", "unsupported", "unknown", "not found", "no such file")
    for index, line in enumerate(lines):
        if any(word in line.lower() for word in markers):
            return "\n".join(lines[max(0,index-4):index+10]).strip()[:12000]
    return "\n".join(lines[-12:]).strip() or f"Command exited {returncode}"


def candidate_integration_diagnostic(message: str) -> bool:
    # Never hide an infrastructure failure just because compiler output also
    # mentions a declaration. Rollback is verified separately by the caller.
    if re.search(r"no space left|disk quota|permission denied|input/output error|"
                 r"cannot allocate memory|out of memory|timed out|no such file|"
                 r"unable to open database", message, re.IGNORECASE):
        return False
    return re.search(
        r"conflicting types|previous declaration|dereferencing pointer|"
        r"incompatible type|undeclared|redeclared|redefined|redefinition of|too (?:few|many) arguments|"
        r"patch failed|does not apply|does not match index|with conflicts|"
        r"^DIFF\b", message, re.IGNORECASE | re.MULTILINE) is not None


def integration_command(command: list[str], *, stage: str, timeout: int = 300, **kwargs) -> None:
    """Keep diagnostics visible and bound time spent waiting on a stuck tool."""
    kwargs.pop("check", None)
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               text=True, start_new_session=True, **kwargs)
    try:
        output, _ = process.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        try:
            os.killpg(process.pid, signal.SIGTERM)
        except ProcessLookupError:
            pass
        try:
            output, _ = process.communicate(timeout=5)
        except subprocess.TimeoutExpired:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            output, _ = process.communicate()
        if output:
            print(output, end="" if output.endswith("\n") else "\n", flush=True)
        raise IntegrationError(stage, f"{stage}: command timed out after {timeout} seconds; compiler process group was stopped")
    if output:
        print(output, end="" if output.endswith("\n") else "\n", flush=True)
    if process.returncode:
        raise IntegrationError(stage, integration_diagnostic(output, process.returncode))


def integrate(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    from harness.source_lock import source_lock
    with source_lock(root):
        return _integrate(args, root, queue)


def _integrate(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    from harness.runtime_policy import assembly_only_reason
    from harness.retained_assembly import valid_record
    reason = "Explicitly retained assembly; reopen its decision before integration" if valid_record(root,args.unit,args.function) else assembly_only_reason(args.unit,args.function)
    if reason:
        error=IntegrationError("Admission",reason)
        error.candidate_rejected_after_restore=True
        raise error
    timings = getattr(args, "_timings", Timings())

    def checked(command, *, stage, default_timeout=300, **kwargs):
        with phase(timings, "integration_" + stage.lower().replace(" ", "_")):
            print(f"Integration {args.unit}/{args.function}: {stage}", flush=True)
            integration_command(command, stage=stage,
                                timeout=getattr(args, "command_timeout_seconds", default_timeout), **kwargs)

    row = queue.get(args.unit, args.function)
    if row["status"] != "submitted":
        raise ValueError(f"{args.unit}/{args.function} is {row['status']}, expected submitted")
    if args.require_review and row["review_status"] != "approved":
        raise ValueError(
            f"{args.unit}/{args.function} has review status {row['review_status']}; "
            "run review first or omit --require-review"
        )

    # Interrupted publishers can leave an approved submission in the ledger
    # after its source was already verified and registered. Recheck that source
    # before reconciling the task; applying its old patch again can invalidate an
    # otherwise healthy multi-function recovery transaction.
    manifest_path = root / 'config' / VERSION / 'functions.json'
    unit_replacements = [entry for entry in load_function_replacements(manifest_path) if entry.unit == args.unit]
    registered = next((entry for entry in unit_replacements if entry.name == args.function), None)
    if registered is not None:
        if getattr(args, "_stage_only", False):
            return 0  # The group verifier checks the whole registered unit.
        if getattr(args, 'dry_run', False):
            print_json({'task': f'{args.unit}/{args.function}', 'dry_run': True,
                        'reconcile_existing': True})
            return 0
        checked([sys.executable, 'tools/check_replacement_bytes.py', '--unit', args.unit,
                 '--function', args.function], stage='Recheck already registered source', cwd=root)
        queue.update_result(unit=args.unit, function=args.function, status='integrated')
        print_json({'task': f'{args.unit}/{args.function}', 'status': 'integrated',
                    'reconciled_existing': True})
        return 0
    artifact = path_from_root(root, args.artifact or row["artifact_path"])
    if not artifact.exists():
        raise ValueError(f"patch artifact does not exist: {artifact}")

    patch_text = artifact.read_text()
    patch_paths = re.findall(r"^(?:---|\+\+\+) (?:a/|b/)?([^\t\n]+)", patch_text, re.MULTILINE)
    if any(not path.startswith("src/") for path in patch_paths if path != "/dev/null"):
        raise ValueError("worker patches may only modify src/**; manifest integration is coordinator-owned")
    allowed_source = row_context(root, row)["source"]
    changed_sources = {path for path in patch_paths if path != "/dev/null"}
    if any(path != allowed_source for path in changed_sources):
        raise ValueError(
            f"worker patch may only modify {allowed_source}; review unrelated source edits"
        )

    if args.dry_run:
        print_json({"task": f"{args.unit}/{args.function}", "artifact": str(artifact), "dry_run": True})
        return 0

    manifest = root / "config" / VERSION / "functions.json"
    manifest_backup = manifest.read_bytes()
    applied = False
    source = Path(row_context(root, row)["source"])
    source_backup = (root / source).read_bytes()
    three_way = load_worker_baseline(root, row, artifact) is not None
    apply_flags = ["--3way"] if three_way else []
    try:
        apply_context = temporary_merge_index(root, source) if three_way else nullcontext(None)
        with apply_context as apply_environment:
            checked(
                ["git", "apply", "--check", *apply_flags, str(artifact)],
                stage="Check source patch",
                cwd=root,
                env=apply_environment,
            )
            applied = True
            checked(
                ["git", "apply", *apply_flags, str(artifact)],
                stage="Apply source patch",
                cwd=root,
                env=apply_environment,
            )
        add_replacement(
            manifest_path=Path("config") / VERSION / "functions.json",
            splits_path=Path("config") / VERSION / "splits.txt",
            unit=args.unit,
            function=args.function,
            source=source,
            compiler=row["compiler"],
            version=row["version"],
            force=False,
        )
        if getattr(args, "_stage_only", False):
            return 0
        checked(
            [
                sys.executable,
                "tools/check_replacements.py",
                "--manifest",
                f"config/{VERSION}/functions.json",
                "--splits",
                f"config/{VERSION}/splits.txt",
                "--unit", args.unit,
            ],
            stage="Validate replacement manifest",
            cwd=root,
        )
        if args.byte_check:
            selection = integration_byte_arguments(args.unit, args.function, source_backup, (root / source).read_bytes())
            checked(
                [sys.executable, "tools/check_replacement_bytes.py", *selection],
                stage="Compile and check promoted source",
                default_timeout=replacement_check_timeout(1 if "--function" in selection else len(unit_replacements) + 1),
                cwd=root,
            )
    except Exception as error:
        manifest.write_bytes(manifest_backup)
        if applied:
            # Restore the exact pre-integration contents, including existing
            # edits, even if three-way apply wrote a partial/conflicted file.
            (root / source).write_bytes(source_backup)
        # Only known candidate/merge failures may be isolated. A compiler launch,
        # filesystem, database or rollback failure must still halt the factory.
        restored = (manifest.read_bytes() == manifest_backup
                    and (root / source).read_bytes() == source_backup)
        candidate_stages = {"Check source patch", "Apply source patch",
                            "Compile and check promoted source"}
        candidate_diagnostic = candidate_integration_diagnostic(getattr(error, "diagnostic", str(error)))
        if (restored and isinstance(error, IntegrationError)
                and error.stage in candidate_stages and candidate_diagnostic):
            error.candidate_rejected_after_restore = True
        raise

    queue.update_result(unit=args.unit, function=args.function, status="integrated")
    print_json({"task": f"{args.unit}/{args.function}", "status": "integrated"})
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description="Coordinate Codex decompilation workers.")
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--db", type=Path, help="queue database path; defaults under build/GVJE08")
    sub = parser.add_subparsers(dest="command", required=True)

    preflight = sub.add_parser(
        "preflight",
        help="verify unattended worker prerequisites without claiming a function",
    )
    preflight.add_argument("--codex", default="codex")

    inventory = sub.add_parser("inventory", help="sync asm functions into the task ledger")
    inventory.add_argument("--unit")

    status = sub.add_parser("status", help="show task counts and active tasks")
    status.add_argument("--unit")
    status.add_argument("--limit", type=int, default=20)

    claim = sub.add_parser("claim", help="atomically claim one ready function")
    claim.add_argument("--unit")
    claim.add_argument("--function")
    claim.add_argument("--owner", default=None)
    claim.add_argument("--compiler", default="auto", choices=["auto", *SUPPORTED_COMPILERS])

    context = sub.add_parser("context", help="print the structured context for one task")
    context.add_argument("unit")
    context.add_argument("function")

    run = sub.add_parser("run", help="claim and run one Codex worker")
    run.add_argument("--unit")
    run.add_argument("--function")
    run.add_argument("--owner", default=None)
    run.add_argument("--compiler", default="auto", choices=["auto", *SUPPORTED_COMPILERS])
    run.add_argument("--codex", default="codex")
    run.add_argument("--model")
    run.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS
    )
    run.add_argument("--sandbox", choices=["danger-full-access"], default="danger-full-access")
    run.add_argument("--approval", choices=["never", "on-request"], default="never")

    run_many = sub.add_parser("run-many", help="run several isolated Codex workers in parallel")
    run_many.add_argument("--unit")
    run_many.add_argument("--owner", default=None)
    run_many.add_argument("--workers", type=int, default=2)
    run_many.add_argument("--compiler", default="auto", choices=["auto", *SUPPORTED_COMPILERS])
    run_many.add_argument("--codex", default="codex")
    run_many.add_argument("--model")
    run_many.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS
    )
    run_many.add_argument("--sandbox", choices=["danger-full-access"], default="danger-full-access")
    run_many.add_argument("--approval", choices=["never", "on-request"], default="never")

    factory = sub.add_parser(
        "factory", help="continuously dispatch, review, and integrate decompilation work"
    )
    factory.add_argument("--unit")
    factory.add_argument("--coordinator-fd", type=int, help=argparse.SUPPRESS)
    factory.add_argument("--owner", default=None)
    factory.add_argument("--workers", type=int, default=2)
    factory.add_argument("--no-templates", action="store_true", help="disable bounded leaf candidates")
    factory.add_argument("--region-boundary-size", type=int, default=16,
                         help="drain and yield to reviewed regions after this many attempts; 0 disables handoff")
    factory.add_argument("--remote-workers", type=int, default=-1,
                         help="LAN matching cap; -1 uses online machine capacity automatically, 0 disables")
    factory.add_argument("--shared-workers", action="store_true",
                         help="use live dashboard machine limits for Lima and LAN runners")
    factory.add_argument("--max-tasks", type=int, default=0, help="stop after this many attempts; 0 means drain the lane")
    factory.add_argument("--max-attempts", type=int, default=3, help="lifetime attempt ceiling for automatic retries")
    factory.add_argument("--max-stagnant-attempts", type=int, default=2,
                         help="stop automatic retries after this many attempts without a better measured candidate")
    factory.add_argument("--stop-file", type=Path,
                         help="finish the current batch and final verification when this file exists")
    factory.add_argument("--weekly-remaining-min", type=float,
                         help="optional weekly subscription percent to preserve; checked every minute")
    factory.add_argument("--codex", default="codex")
    factory.add_argument("--model")
    factory.add_argument("--max-blocker-investigations", type=int, default=2,
                         help="maximum specialist sessions per batch; 0 disables automatic investigation")
    factory.add_argument("--blocker-timeout-seconds", type=int, default=1800,
                         help="wall-clock limit for each specialist/review/verification stage")
    factory.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS,
        help="hard wall-clock limit for each worker or reviewer Codex process",
    )
    factory.add_argument("--sandbox", choices=["danger-full-access"], default="danger-full-access")
    factory.add_argument("--approval", choices=["never", "on-request"], default="never")
    factory.add_argument("--skip-review", action="store_true")
    factory.add_argument("--skip-byte-check", action="store_true")
    factory.add_argument("--skip-final-check", action="store_true")

    submit = sub.add_parser("submit", help="record a manually completed worker result")
    submit.add_argument("unit")
    submit.add_argument("function")
    submit.add_argument("--result", type=Path, required=True)
    submit.add_argument("--artifact", type=Path, required=True)

    integrate_parser = sub.add_parser("integrate", help="apply a submitted source patch and register it")
    integrate_parser.add_argument("unit")
    integrate_parser.add_argument("function")
    integrate_parser.add_argument("--artifact", type=Path)
    integrate_parser.add_argument("--byte-check", action="store_true")
    integrate_parser.add_argument("--require-review", action="store_true")
    integrate_parser.add_argument("--dry-run", action="store_true")

    review = sub.add_parser("review", help="run a read-only Codex review on a submitted patch")
    review.add_argument("unit")
    review.add_argument("function")
    review.add_argument("--codex", default="codex")
    review.add_argument("--model")
    review.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS
    )
    review.add_argument("--sandbox", choices=["read-only"], default="read-only")
    review.add_argument("--approval", choices=["never", "on-request"], default="never")

    release = sub.add_parser("release", help="return a claimed or blocked task to ready")
    release.add_argument("unit")
    release.add_argument("function")
    release.add_argument("--reason")

    quarantine = sub.add_parser(
        "quarantine", help="stop retrying one submitted artifact while retaining its evidence"
    )
    quarantine.add_argument("unit")
    quarantine.add_argument("function")
    quarantine.add_argument("--reason", required=True)

    recover = sub.add_parser("recover", help="reopen interrupted claims or known infrastructure failures")
    recover_selector = recover.add_mutually_exclusive_group(required=True)
    recover_selector.add_argument("--owner")
    recover_selector.add_argument("--failure-prefix")
    recover.add_argument("--reason", default="recovered after interrupted worker run")

    sub.add_parser("audit", help="summarize saved attempt outcomes without changing the queue")
    history = sub.add_parser("history", help="show durable experiments and reviews for a function")
    history.add_argument("unit")
    history.add_argument("function")
    sub.add_parser("blockers", help="list shared research/tooling blockers and affected functions")
    investigate_parser = sub.add_parser("investigate-blocker", help="queue an explicit retry of a shared blocker investigation")
    investigate_parser.add_argument("key")
    resolve = sub.add_parser("resolve-blocker", help="record verified findings and release dependent functions")
    resolve.add_argument("key")
    resolve.add_argument("--evidence", required=True)

    return parser


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    root = args.root.resolve()
    os.chdir(root)
    if args.command == "audit":
        print_json(audit(root))
        return 0
    if args.command == "history":
        print_json({"unit": args.unit, "function": args.function,
                    "attempts": attempt_history(root, args.unit, args.function)})
        return 0
    if not in_build_vm():
        print("Factory commands run in the project VM; use task decomp-* or task vm-ssh.", file=sys.stderr)
        return 1
    db_path = path_from_root(root, args.db or default_db(root))
    if args.command in {"preflight", "factory"}:
        try:
            from harness.region_handoff import ready_regions
            if getattr(args, "coordinator_fd", None) is None and ready_regions(root):
                raise CoordinatorBusy("a reviewed region is waiting to prepare units; retry after it finishes")
            with coordinator_lock(root, inherited_fd=getattr(args, "coordinator_fd", None)) as descriptor:
                args._coordinator_fd = descriptor
                preflight_started = time.monotonic()
                report = run_preflight(root, db_path, codex=args.codex)
                args._preflight_seconds = time.monotonic() - preflight_started
                if args.command == "factory":
                    return run_factory(args, root, db_path)
        except (OSError, RuntimeError, ValueError, subprocess.CalledProcessError) as error:
            print(f"decompctl: {args.command} failed: {error}", file=sys.stderr)
            return 1
        except KeyboardInterrupt:
            return 130
        if args.command == "preflight":
            print_json(report)
            return 0
    queue = Queue(db_path)
    try:
        if args.command == "inventory":
            count = queue.sync(root, args.unit)
            print_json({"database": str(db_path), "discovered": count, "counts": queue.counts(args.unit)})
            return 0
        if args.command == "status":
            queue.sync(root, args.unit)
            rows = queue.list_rows(unit=args.unit, limit=args.limit)
            print_json(
                {
                    "database": str(db_path),
                    "counts": queue.counts(args.unit),
                    "tasks": [dict(row) for row in rows],
                }
            )
            return 0
        if args.command == "claim":
            queue.sync(root, args.unit)
            row = queue.claim(
                unit=args.unit,
                function=args.function,
                owner=args.owner or default_owner(),
                worktree_root=default_worktree_root(root),
                compiler=args.compiler,
            )
            print_json(row_context(root, row))
            return 0
        if args.command == "context":
            print_json(row_context(root, queue.get(args.unit, args.function)))
            return 0
        if args.command == "blockers":
            print_json({"blockers": queue.blockers()})
            return 0
        if args.command == "investigate-blocker":
            from harness.blockers import retry_investigation
            with coordinator_lock(root):
                print_json(retry_investigation(queue, args.key))
            return 0
        if args.command == "resolve-blocker":
            with coordinator_lock(root):
                released = queue.resolve_blocker(args.key, args.evidence)
            print_json({"key": args.key, "released": released})
            return 0
        if args.command == "run":
            return run_worker(args, root, queue)
        if args.command == "run-many":
            return run_many(args, root, db_path)
        if args.command == "review":
            with coordinator_lock(root):
                return run_review(args, root, queue)
        if args.command == "submit":
            row = queue.get(args.unit, args.function)
            if row["status"] not in {"claimed", "blocked"}:
                raise ValueError(
                    f"{args.unit}/{args.function} is {row['status']}, expected claimed or blocked"
                )
            result = validate_result(
                json.loads(path_from_root(root, args.result).read_text()),
                unit=args.unit,
                function=args.function,
            )
            artifact = path_from_root(root, args.artifact)
            if result["status"] != "matched" or result["byte_check"] != "MATCH":
                raise ValueError("only a matched result with byte_check MATCH can be submitted")
            if not artifact.exists():
                raise ValueError(f"patch artifact does not exist: {artifact}")
            queue.update_result(
                unit=row["unit"],
                function=row["function"],
                status="submitted",
                artifact_path=artifact,
                result_path=path_from_root(root, args.result),
            )
            print_json({"task": f"{args.unit}/{args.function}", "status": "submitted", "artifact": str(artifact)})
            return 0
        if args.command == "integrate":
            with coordinator_lock(root):
                return integrate(args, root, queue)
        if args.command == "release":
            row = queue.get(args.unit, args.function)
            if review_retry_available(root, row):
                from harness.review_recovery import queue_review_retry
                print_json(queue_review_retry(root, row))
                return 0
            queue.release(args.unit, args.function, reason=args.reason)
            print_json({"task": f"{args.unit}/{args.function}", "status": "ready"})
            return 0
        if args.command == "quarantine":
            row = queue.get(args.unit, args.function)
            if row["status"] != "submitted":
                raise ValueError(
                    f"{args.unit}/{args.function} is {row['status']}, expected submitted"
                )
            queue.quarantine_submitted(args.unit, args.function, reason=args.reason)
            print_json({"task": f"{args.unit}/{args.function}", "status": "blocked"})
            return 0
        if args.command == "recover":
            if args.owner:
                recovered = queue.recover_owner(args.owner, reason=args.reason, root=root)
                print_json({"owner": args.owner, "recovered": recovered})
            else:
                recovered = queue.recover_failure(args.failure_prefix, reason=args.reason)
                print_json({"failure_prefix": args.failure_prefix, "recovered": recovered})
            return 0
        raise AssertionError(args.command)
    except KeyboardInterrupt:
        print("decompctl: interrupted", file=sys.stderr)
        return 130
    except (OSError, RuntimeError, ValueError, subprocess.CalledProcessError, sqlite3.Error) as error:
        print(f"decompctl: error: {error}", file=sys.stderr)
        return 1
    finally:
        queue.close()


if __name__ == "__main__":
    raise SystemExit(main())
