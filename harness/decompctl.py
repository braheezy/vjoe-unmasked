#!/usr/bin/env python3
"""Coordinate isolated Codex workers over individual decompilation tasks.

The project remains the source of truth for code and the function manifest.
This tool owns only workflow state and worker artifacts under build/.
"""

from __future__ import annotations

import argparse
import datetime as dt
import difflib
import hashlib
import json
import os
import re
import shutil
import socket
import sqlite3
import subprocess
import sys
import tempfile
import threading
import uuid
from contextlib import contextmanager, nullcontext
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.add_function_replacement import add_replacement
from tools.function_manifest import load_function_replacements
from tools.list_decomp_candidates import asm_instructions, classify, symbol_sizes


VERSION = "GVJE08"
DEFAULT_PRODG_VERSION = "3.9.3"
DEFAULT_AGENT_TIMEOUT_SECONDS = 15 * 60
STATUSES = ("ready", "claimed", "submitted", "integrated", "blocked")
RESULT_STATUSES = {"matched", "blocked"}
UNIT_DEFAULTS = {
    # research.md identifies this unit as C++, so do not dispatch it to the
    # ProDG C worker until a dedicated adapter is added.
    "redhot/snd_seq2": ("unclassified", ""),
}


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
    if "--approve-for-me" not in help_result.stdout:
        raise ValueError(
            f"Codex CLI {command} does not support --approve-for-me; refusing to claim work"
        )


def configure_docker_host() -> None:
    if os.environ.get("DOCKER_HOST"):
        return
    candidate_homes = [
        Path(value)
        for value in (os.environ.get("PAPERCLIP_GITHUB_HOST_HOME"), str(Path.home()))
        if value
    ]
    for home in candidate_homes:
        socket_path = home / ".colima" / "vjoe-gc" / "docker.sock"
        if socket_path.exists():
            os.environ["DOCKER_HOST"] = f"unix://{socket_path}"
            return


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

    docker_host = os.environ.get("DOCKER_HOST", "")
    if not docker_host.startswith("unix://"):
        raise RuntimeError("DOCKER_HOST must select the vjoe-gc Colima Unix socket")
    docker_socket = Path(docker_host.removeprefix("unix://"))
    if not docker_socket.exists():
        raise RuntimeError(f"Docker socket does not exist: {docker_socket}")

    ensure_worker_cli(codex)
    check_writable_directory(db_path.parent)
    artifact_root = default_artifact_root(root)
    check_writable_directory(artifact_root)
    check_stale_claim_recovery(artifact_root)
    worktree = check_disposable_worktree(root)

    subprocess.run(
        ["docker", "info", "--format", "{{.ServerVersion}} {{.Architecture}}"],
        cwd=root,
        check=True,
    )
    subprocess.run(["ninja", "-v", "docker-prodg-versions"], cwd=root, check=True)
    if baseline:
        subprocess.run(["ninja", "-v", "docker-diff"], cwd=root, check=True)

    return {
        "status": "passed",
        "docker_host": docker_host,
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
    return Path("asm") / "nonmatchings" / unit / f"{function}.s"


def load_discovered_tasks(root: Path) -> list[dict[str, Any]]:
    symbols = symbol_sizes(root / "config" / VERSION / "symbols.txt")
    manifest_path = root / "config" / VERSION / "functions.json"
    replacements = load_function_replacements(manifest_path)
    replacement_by_name = {
        (replacement.unit, replacement.name): replacement
        for replacement in replacements
    }

    tasks: list[dict[str, Any]] = []
    asm_root = root / "asm" / "nonmatchings"
    for asm_path in sorted(asm_root.glob("**/*.s")):
        relative = asm_path.relative_to(asm_root)
        unit = relative.parent.as_posix()
        function = asm_path.stem
        replacement = replacement_by_name.get((unit, function))
        default_compiler, default_version = UNIT_DEFAULTS.get(
            unit, ("prodg", DEFAULT_PRODG_VERSION)
        )
        tasks.append(
            {
                "unit": unit,
                "function": function,
                "size": symbols.get(function, 0),
                "kind": classify(asm_instructions(asm_path)),
                "compiler": replacement.compiler if replacement else default_compiler,
                "version": replacement.version if replacement else default_version,
                "promoted": replacement is not None,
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
                    status TEXT NOT NULL CHECK (status IN ('ready', 'claimed', 'submitted', 'integrated', 'blocked')),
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
            self.connection.commit()

    def close(self) -> None:
        self.connection.close()

    def sync(self, root: Path, unit_filter: str | None = None) -> int:
        discovered = load_discovered_tasks(root)
        if unit_filter:
            discovered = [task for task in discovered if task["unit"] == unit_filter]

        now = utc_now()
        with self.connection:
            for task in discovered:
                existing = self.connection.execute(
                    "SELECT status FROM tasks WHERE unit = ? AND function = ?",
                    (task["unit"], task["function"]),
                ).fetchone()
                if existing is None:
                    status = "integrated" if task["promoted"] else "ready"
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
                if task["promoted"] and status not in {"claimed", "submitted"}:
                    status = "integrated"
                self.connection.execute(
                    """
                    UPDATE tasks
                    SET size = ?, kind = ?, compiler = ?, version = ?, status = ?, updated_at = ?
                    WHERE unit = ? AND function = ?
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
                    ),
                )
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
    ) -> sqlite3.Row:
        self.connection.execute("BEGIN IMMEDIATE")
        try:
            clauses = [
                "status = 'ready'",
                "NOT EXISTS ("
                "SELECT 1 FROM tasks AS active "
                "WHERE active.unit = tasks.unit "
                "AND active.status IN ('claimed', 'submitted')"
                ")",
            ]
            values: list[str] = []
            if unit:
                clauses.append("unit = ?")
                values.append(unit)
            if function:
                clauses.append("function = ?")
                values.append(function)
            if compiler:
                clauses.append("compiler = ?")
                values.append(compiler)
            where = " AND ".join(clauses)
            row = self.connection.execute(
                f"SELECT * FROM tasks WHERE {where} ORDER BY size, function LIMIT 1",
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
                    review_path = NULL, last_failure = NULL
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
                SET review_status = ?, review_path = ?, updated_at = ?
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

    def recover_owner(self, owner: str, *, reason: str) -> int:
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

    def recover_dead_owners(self, *, reason: str) -> int:
        owners = [
            row["owner"]
            for row in self.connection.execute(
                "SELECT DISTINCT owner FROM tasks WHERE status = 'claimed' AND owner IS NOT NULL"
            ).fetchall()
        ]
        return sum(
            self.recover_owner(owner, reason=reason)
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
        if compiler:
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


def row_context(root: Path, row: sqlite3.Row) -> dict[str, Any]:
    commands = []
    if row["compiler"] == "prodg":
        commands = [
            f"python3 tools/decomp_function.py init {row['unit']} {row['function']} --force",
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
        "commands": commands,
        "rules": [
            "Use the original asm bytes as the exact-match oracle.",
            "Do not edit TODO.md, the canonical checkout, or the manifest as worker output.",
            "Do not run the full docker-diff from a worker.",
            "Report blocked with the compiler mismatch and the next useful experiment.",
        ] + ([
            "This compiler lane is unclassified; do not dispatch to the ProDG worker.",
        ] if row["compiler"] == "unclassified" else []),
    }


def print_json(value: Any) -> None:
    print(json.dumps(value, indent=2, sort_keys=True))


def create_worker_workspace(root: Path, row: sqlite3.Row) -> Path:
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
        ["git", "diff", "--binary"],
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

    build = root / "build"
    worker_build = workspace / "build"
    if build.exists() and not worker_build.exists():
        # Keep host-side tools pointed at the canonical generated inputs while
        # leaving a real mount point for Docker. run_worker passes the same
        # path as VJOE_SHARED_BUILD to the worker's child processes.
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
    git_index = subprocess.run(
        ["git", "rev-parse", "--git-path", "index"],
        cwd=root,
        stdout=subprocess.PIPE,
        text=True,
        check=True,
    ).stdout.strip()
    git_index_path = Path(git_index)
    if not git_index_path.is_absolute():
        git_index_path = root / git_index_path

    with tempfile.TemporaryDirectory(prefix="decomp-merge-index-") as directory:
        temporary_index = Path(directory) / "index"
        shutil.copy2(git_index_path, temporary_index)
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
                    f"100644,{blob},{source.as_posix()}",
                ],
                cwd=root,
                env=environment,
                check=True,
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
) -> tuple[Path | None, Path]:
    artifact_dir = default_artifact_root(root) / row["unit"] / row["function"]
    artifact_dir.mkdir(parents=True, exist_ok=True)
    attempt = row["attempts"]
    saved_result = artifact_dir / f"attempt-{attempt}.result.json"
    saved_result.write_text(json.dumps(result, indent=2) + "\n")
    if events_file.exists():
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
        },
        indent=2,
        sort_keys=True,
    )
    return template.read_text().replace("{{REVIEW_CONTEXT}}", context)


def _run_worker_without_cleanup(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    if args.compiler != "prodg":
        raise ValueError(
            f"no worker adapter exists for compiler {args.compiler!r}; use a dedicated lane"
        )
    if args.sandbox != "workspace-write":
        raise ValueError("decompilation workers require --sandbox workspace-write")
    if args.agent_timeout_seconds < 1:
        raise ValueError("--agent-timeout-seconds must be at least 1")
    ensure_worker_cli(args.codex)
    owner = args.owner or default_owner()
    queue.sync(root, args.unit)
    row = queue.claim(
        unit=args.unit,
        function=args.function,
        owner=owner,
        worktree_root=default_worktree_root(root),
        compiler=args.compiler,
    )
    args._worker_workspace = str(row["worktree_path"])
    try:
        workspace = create_worker_workspace(root, row)
    except Exception as error:
        queue.update_result(
            unit=row["unit"],
            function=row["function"],
            status="blocked",
            failure=f"could not create worker workspace: {error}",
        )
        raise
    artifact_dir = default_artifact_root(root) / row["unit"] / row["function"]
    artifact_dir.mkdir(parents=True, exist_ok=True)
    result_file = artifact_dir / f"attempt-{row['attempts']}.codex.json"
    events_file = artifact_dir / f"attempt-{row['attempts']}.codex.events.jsonl"
    try:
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

    command = [
        args.codex,
        "exec",
        "--json",
        "--ephemeral",
        "-C",
        str(workspace),
        # Codex CLI 0.150+ uses --approve-for-me; the older -a spelling was
        # rejected before the worker ever received its prompt. This flag
        # selects workspace-write mode on current Codex CLI versions.
        "--approve-for-me",
        "--output-schema",
        str(schema),
        "--output-last-message",
        str(result_file),
    ]
    if args.model:
        command.extend(["--model", args.model])
    command.append("-")

    print(f"Running {row['unit']}/{row['function']} in {workspace}")
    worker_env = os.environ.copy()
    worker_env["VJOE_SHARED_BUILD"] = str((root / "build").resolve())
    launch_error: OSError | None = None
    timed_out = False
    completed: subprocess.CompletedProcess[str] | None = None
    with events_file.open("w") as events:
        try:
            completed = subprocess.run(
                command,
                cwd=workspace,
                input=render_worker_prompt(root, row),
                text=True,
                stdout=events,
                stderr=subprocess.STDOUT,
                env=worker_env,
                timeout=args.agent_timeout_seconds,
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

    artifact, saved_result = capture_worker_result(
        root=root,
        queue=queue,
        row=row,
        result=result,
        result_file=result_file,
        events_file=events_file,
    )
    print_json(
        {
            "task": f"{row['unit']}/{row['function']}",
            "status": result["status"],
            "artifact": str(artifact) if artifact else None,
            "result": str(saved_result),
            "codex_exit": completed.returncode if completed is not None else None,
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
    if hasattr(args, "_worker_workspace"):
        delattr(args, "_worker_workspace")
    try:
        return _run_worker_without_cleanup(args, root, queue)
    finally:
        workspace = getattr(args, "_worker_workspace", None)
        if workspace is not None:
            remove_worker_workspace(root, Path(workspace))


def run_many(args: argparse.Namespace, root: Path, db_path: Path) -> int:
    if args.workers < 1:
        raise ValueError("--workers must be at least 1")

    def run_one(index: int) -> int:
        worker_args = argparse.Namespace(**vars(args))
        worker_args.function = None
        base_owner = args.owner or default_owner()
        worker_args.owner = f"{base_owner}-{index + 1}"
        queue = Queue(db_path)
        try:
            try:
                return run_worker(worker_args, root, queue)
            except ValueError as error:
                # With per-unit serialization, another worker may already own
                # the only ready task in a lane. That worker is simply idle;
                # malformed configuration and launch failures remain fatal.
                if str(error) == "no ready task matches the requested filters":
                    return 0
                print(f"decompctl: worker setup failed: {error}", file=sys.stderr)
                return 2
            except Exception as error:
                print(f"decompctl: worker failed before producing a result: {error}", file=sys.stderr)
                return 2
        finally:
            queue.close()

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
            )
            for index in range(args.workers)
        )
        recovery_queue.close()
        print(f"decompctl: interrupted; recovered {recovered} worker claim(s)", file=sys.stderr)
        return 130
    else:
        executor.shutdown(wait=True)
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
                )
                try:
                    integrate(integrate_args, root, queue)
                    integrated += 1
                except Exception as error:
                    failures += 1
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
                    break
                continue

            if row["review_status"] != "rejected":
                continue
            if row["attempts"] >= args.max_attempts:
                failures += 1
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
    if args.workers < 1:
        raise ValueError("--workers must be at least 1")
    if args.max_tasks < 0:
        raise ValueError("--max-tasks cannot be negative")
    if args.max_attempts < 1:
        raise ValueError("--max-attempts must be at least 1")
    if args.agent_timeout_seconds < 1:
        raise ValueError("--agent-timeout-seconds must be at least 1")

    queue = Queue(db_path)
    recovered_claims = queue.recover_dead_owners(
        reason="recovered claim from interrupted factory process"
    )
    queue.sync(root, args.unit)
    queue.close()
    dispatched = 0
    integrated = 0
    rounds = 0
    retried = 0
    review_failures = 0
    integration_failures = 0
    halted_reason: str | None = None
    interrupted = False

    while True:
        if not args.skip_review:
            batch_review_failures, batch_review_infrastructure_failures = review_submissions(
                args, root, db_path
            )
            review_failures += batch_review_failures
            if batch_review_infrastructure_failures:
                halted_reason = "review infrastructure failure"
                print(
                    "decompctl: halting factory after review infrastructure failure",
                    file=sys.stderr,
                )
                break
        batch_integrated, batch_retried, batch_failures = integrate_submissions(args, root, db_path)
        integrated += batch_integrated
        retried += batch_retried
        integration_failures += batch_failures
        if batch_failures:
            halted_reason = "integration failure"
            print(
                "decompctl: halting factory after integration failure; "
                "the failed artifact is blocked for inspection",
                file=sys.stderr,
            )
            break

        if args.max_tasks and dispatched >= args.max_tasks:
            break

        queue = Queue(db_path)
        ready = queue.counts(args.unit, compiler="prodg")["ready"]
        queue.close()
        if ready == 0:
            break
        ensure_worker_cli(args.codex)
        batch_size = min(args.workers, ready)
        if args.max_tasks:
            batch_size = min(batch_size, args.max_tasks - dispatched)
        worker_args = argparse.Namespace(
            unit=args.unit,
            function=None,
            owner=args.owner,
            workers=batch_size,
            compiler="prodg",
            codex=args.codex,
            model=args.model,
            sandbox=args.sandbox,
            approval=args.approval,
            agent_timeout_seconds=args.agent_timeout_seconds,
        )
        worker_exit = run_many(worker_args, root, db_path)
        if worker_exit == 130:
            interrupted = True
            break
        if worker_exit == 2:
            halted_reason = "worker infrastructure failure"
            print(
                "decompctl: halting factory after worker infrastructure failure",
                file=sys.stderr,
            )
            break
        dispatched += batch_size
        rounds += 1

    if not interrupted and halted_reason is None:
        if not args.skip_review:
            batch_review_failures, batch_review_infrastructure_failures = review_submissions(
                args, root, db_path
            )
            review_failures += batch_review_failures
            if batch_review_infrastructure_failures:
                halted_reason = "review infrastructure failure"
        if halted_reason is None:
            batch_integrated, batch_retried, batch_failures = integrate_submissions(
                args, root, db_path
            )
            integrated += batch_integrated
            retried += batch_retried
            integration_failures += batch_failures

    final_check = "interrupted" if interrupted else (halted_reason or "skipped")
    if integrated and not interrupted and halted_reason is None and not args.skip_final_check:
        subprocess.run([sys.executable, "tools/check_replacements.py"], cwd=root, check=True)
        final = subprocess.run(["ninja", "-v", "docker-diff"], cwd=root, check=False)
        final_check = "passed" if final.returncode == 0 else "failed"

    queue = Queue(db_path)
    queue.sync(root, args.unit)
    counts = queue.counts(args.unit)
    dispatchable = queue.counts(args.unit, compiler="prodg")
    queue.close()
    print_json(
        {
            "counts": counts,
            "dispatchable": dispatchable,
            "dispatched": dispatched,
            "recovered_claims": recovered_claims,
            "integrated_this_run": integrated,
            "retried_after_review": retried,
            "rounds": rounds,
            "interrupted": interrupted,
            "review_failures": review_failures,
            "integration_failures": integration_failures,
            "halted_reason": halted_reason,
            "final_check": final_check,
        }
    )
    if interrupted:
        return 130
    return (
        0
        if (
            halted_reason is None
            and not integration_failures
            and not counts["submitted"]
            and final_check != "failed"
        )
        else 1
    )


def run_review(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    ensure_executable(args.codex)
    if args.agent_timeout_seconds < 1:
        raise ValueError("--agent-timeout-seconds must be at least 1")
    row = queue.get(args.unit, args.function)
    if row["status"] != "submitted":
        raise ValueError(f"{args.unit}/{args.function} is {row['status']}, expected submitted")
    artifact = path_from_root(root, row["artifact_path"])
    if not artifact.exists():
        raise ValueError(f"patch artifact does not exist: {artifact}")

    artifact_dir = default_artifact_root(root) / row["unit"] / row["function"]
    artifact_dir.mkdir(parents=True, exist_ok=True)
    review_file = artifact_dir / f"attempt-{row['attempts']}.review.json"
    events_file = artifact_dir / f"attempt-{row['attempts']}.review.events.jsonl"
    schema = root / "harness" / "schemas" / "review-result.json"
    command = [
        args.codex,
        "exec",
        "--json",
        "--ephemeral",
        "-C",
        str(root),
        "-s",
        args.sandbox,
        "--output-schema",
        str(schema),
        "--output-last-message",
        str(review_file),
    ]
    if args.model:
        command.extend(["--model", args.model])
    command.append("-")

    print(f"Reviewing {row['unit']}/{row['function']} from {artifact}")
    timed_out = False
    completed: subprocess.CompletedProcess[str] | None = None
    with events_file.open("w") as events:
        try:
            completed = subprocess.run(
                command,
                cwd=root,
                input=render_reviewer_prompt(root, row, artifact),
                text=True,
                stdout=events,
                stderr=subprocess.STDOUT,
                timeout=args.agent_timeout_seconds,
                check=False,
            )
        except subprocess.TimeoutExpired:
            timed_out = True
            events.write(
                f"codex reviewer timed out after {args.agent_timeout_seconds} seconds\n"
            )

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

    review_infrastructure_failure = (
        invalid_review
        or missing_review
        or timed_out
        or (completed is not None and completed.returncode != 0)
    )
    review_status = "approved" if review["approved"] else "rejected"
    if review_infrastructure_failure:
        queue.update_result(
            unit=row["unit"],
            function=row["function"],
            status="blocked",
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
            "status": "blocked" if review_infrastructure_failure else review_status,
            "review": str(review_file),
            "issues": review["issues"],
        }
    )
    if review_infrastructure_failure:
        return 2
    return 0 if review["approved"] else 1


def integrate(args: argparse.Namespace, root: Path, queue: Queue) -> int:
    row = queue.get(args.unit, args.function)
    if row["status"] != "submitted":
        raise ValueError(f"{args.unit}/{args.function} is {row['status']}, expected submitted")
    if args.require_review and row["review_status"] != "approved":
        raise ValueError(
            f"{args.unit}/{args.function} has review status {row['review_status']}; "
            "run review first or omit --require-review"
        )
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
    three_way = load_worker_baseline(root, row, artifact) is not None
    apply_flags = ["--3way"] if three_way else []
    try:
        apply_context = temporary_merge_index(root, source) if three_way else nullcontext(None)
        with apply_context as apply_environment:
            subprocess.run(
                ["git", "apply", "--check", *apply_flags, str(artifact)],
                cwd=root,
                env=apply_environment,
                check=True,
            )
            subprocess.run(
                ["git", "apply", *apply_flags, str(artifact)],
                cwd=root,
                env=apply_environment,
                check=True,
            )
        applied = True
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
        subprocess.run([sys.executable, "configure.py"], cwd=root, check=True)
        subprocess.run(
            [
                sys.executable,
                "tools/check_replacements.py",
                "--manifest",
                f"config/{VERSION}/functions.json",
                "--splits",
                f"config/{VERSION}/splits.txt",
            ],
            cwd=root,
            check=True,
        )
        if args.byte_check:
            subprocess.run(
                [
                    "tools/compiler_container.sh",
                    "exec",
                    "python3",
                    "tools/check_replacement_bytes.py",
                    "--unit",
                    args.unit,
                    "--function",
                    args.function,
                ],
                cwd=root,
                check=True,
            )
    except Exception:
        manifest.write_bytes(manifest_backup)
        if applied:
            rollback_context = (
                temporary_merge_index(root, source) if three_way else nullcontext(None)
            )
            with rollback_context as rollback_environment:
                subprocess.run(
                    ["git", "apply", "-R", *apply_flags, str(artifact)],
                    cwd=root,
                    env=rollback_environment,
                    check=False,
                )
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
    claim.add_argument("--compiler", default="prodg")

    context = sub.add_parser("context", help="print the structured context for one task")
    context.add_argument("unit")
    context.add_argument("function")

    run = sub.add_parser("run", help="claim and run one Codex worker")
    run.add_argument("--unit")
    run.add_argument("--function")
    run.add_argument("--owner", default=None)
    run.add_argument("--compiler", default="prodg")
    run.add_argument("--codex", default="codex")
    run.add_argument("--model")
    run.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS
    )
    run.add_argument("--sandbox", choices=["read-only", "workspace-write"], default="workspace-write")
    run.add_argument("--approval", choices=["never", "on-request"], default="never")

    run_many = sub.add_parser("run-many", help="run several isolated Codex workers in parallel")
    run_many.add_argument("--unit")
    run_many.add_argument("--owner", default=None)
    run_many.add_argument("--workers", type=int, default=2)
    run_many.add_argument("--compiler", default="prodg")
    run_many.add_argument("--codex", default="codex")
    run_many.add_argument("--model")
    run_many.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS
    )
    run_many.add_argument("--sandbox", choices=["read-only", "workspace-write"], default="workspace-write")
    run_many.add_argument("--approval", choices=["never", "on-request"], default="never")

    factory = sub.add_parser(
        "factory", help="continuously dispatch, review, and integrate decompilation work"
    )
    factory.add_argument("--unit")
    factory.add_argument("--owner", default=None)
    factory.add_argument("--workers", type=int, default=2)
    factory.add_argument("--max-tasks", type=int, default=0, help="stop after this many attempts; 0 means drain the lane")
    factory.add_argument("--max-attempts", type=int, default=3, help="retry limit after reviewer rejection")
    factory.add_argument("--codex", default="codex")
    factory.add_argument("--model")
    factory.add_argument(
        "--agent-timeout-seconds", type=int, default=DEFAULT_AGENT_TIMEOUT_SECONDS,
        help="hard wall-clock limit for each worker or reviewer Codex process",
    )
    factory.add_argument("--sandbox", choices=["read-only", "workspace-write"], default="workspace-write")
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

    return parser


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    root = args.root.resolve()
    os.chdir(root)
    configure_docker_host()
    db_path = path_from_root(root, args.db or default_db(root))
    if args.command in {"preflight", "factory"}:
        try:
            report = run_preflight(root, db_path, codex=args.codex)
        except (OSError, RuntimeError, ValueError, subprocess.CalledProcessError) as error:
            print(f"decompctl: preflight failed before function claim: {error}", file=sys.stderr)
            return 1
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
        if args.command == "run":
            return run_worker(args, root, queue)
        if args.command == "run-many":
            return run_many(args, root, db_path)
        if args.command == "factory":
            return run_factory(args, root, db_path)
        if args.command == "review":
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
            return integrate(args, root, queue)
        if args.command == "release":
            queue.get(args.unit, args.function)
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
                recovered = queue.recover_owner(args.owner, reason=args.reason)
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
