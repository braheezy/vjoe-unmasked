#!/usr/bin/env python3
"""Preview or retire completed GVJE08 factory data in an idle project VM."""
from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import re
import shutil
import sqlite3
import sys
import stat
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from harness.decompctl import coordinator_lock, in_build_vm
from harness.source_lock import source_lock
from harness.workspace_cache import worktree_lock
from tools.archive_workspace import archive, sha256

HARNESS = ROOT / "build/GVJE08/harness"
GROUPS = ("baselines", "permuter", "jobs")


def read_rows(path, query):
    db = sqlite3.connect(path.as_uri() + "?mode=ro", uri=True)
    try:
        return db.execute(query).fetchall()
    finally:
        db.close()


def check_idle(harness):
    for record in (harness / "dashboard/runs").glob("*/*-transaction.json"):
        # Older dashboard runs kept the verified receipt alongside run.json.
        if (record.name == "canonical-transaction.json"
                and json.loads(record.read_text()).get("state") == "verified"):
            continue
        raise RuntimeError(f"Pending factory transaction: {record}")
    rows = read_rows(harness / "queue.sqlite3",
                     "SELECT status, focused_run_id FROM tasks")
    if not rows or any(status not in {"integrated", "retained_asm"} or reserved
                       for status, reserved in rows):
        raise RuntimeError("The queue is empty, unfinished or reserved")
    for record in (harness / "dashboard/runs").glob("*/run.json"):
        if json.loads(record.read_text()).get("status") not in {
                "completed", "failed", "stopped", "interrupted"}:
            raise RuntimeError(f"Unfinished run: {record}")
    broker = harness / "remote/runners.sqlite3"
    if broker.exists() and read_rows(broker, "SELECT id FROM jobs WHERE state IN ('queued','leased')"):
        raise RuntimeError("Runner jobs are pending")


def checked_directory(path):
    if path.resolve(strict=True) != path or not path.is_dir():
        raise ValueError(f"Refusing redirected or invalid path: {path}")
    return path


def accepted_jobs(harness):
    remote = harness / "remote"
    db = remote / "runners.sqlite3"
    if not db.exists():
        return
    rows = read_rows(db, "SELECT id, input_sha, result_sha FROM jobs "
                         "WHERE kind='match' AND state='accepted' ORDER BY id")
    for name, source, result in rows:
        if not re.fullmatch("[0-9a-f]{32}", name):
            raise ValueError("Invalid job identifier")
        job = remote / "jobs" / name
        if not job.exists():
            continue
        checked_directory(job)
        incoming = job / "input.tar.gz"
        expanded = job / "received"
        if incoming.is_symlink() or expanded.is_symlink():
            raise ValueError(f"Redirected job data: {job}")
        if not incoming.exists() and not expanded.exists():
            continue
        saved = job / "result.tar.gz"
        if saved.is_symlink() or not saved.is_file() or sha256(saved) != result:
            raise ValueError(f"Cannot verify accepted result: {job}")
        if incoming.exists() and (not incoming.is_file() or sha256(incoming) != source):
            raise ValueError(f"Cannot verify transport input: {job}")
        if expanded.exists():
            checked_directory(expanded)
        yield job, source, result


def select(harness, group):
    if group == "jobs":
        jobs = list(accepted_jobs(harness))
        paths = [job / "received" for job, _, _ in jobs if (job / "received").exists()]
    elif group == "baselines":
        jobs = []
        paths = sorted(checked_directory(p) for p in (harness / "baselines").glob("batch-*"))
    elif group == "permuter":
        jobs = []
        path = harness.parent / "permuter"
        paths = [checked_directory(path)] if path.exists() else []
    else:
        raise ValueError(group)
    return paths, jobs


def check_tree(path):
    """Tar ignores sockets. Never retire partial archives or nested checkouts."""
    with os.scandir(path) as entries:
        for entry in entries:
            if entry.name == ".git":
                raise ValueError(f"Git checkout requires separate review: {entry.path}")
            mode = entry.stat(follow_symlinks=False).st_mode
            if stat.S_ISDIR(mode):
                if os.path.ismount(entry.path):
                    raise ValueError(f"Nested mount: {entry.path}")
                check_tree(entry.path)
            elif not (stat.S_ISREG(mode) or stat.S_ISLNK(mode)):
                raise ValueError(f"Special file: {entry.path}")


def retire(group, output):
    paths, jobs = select(HARNESS, group)
    print(f"{group}: {len(paths)} directories, {len(jobs)} verified jobs", flush=True)
    if output is None or not (paths or jobs):
        return
    for path in paths:
        check_tree(path)
    receipt = {"paths": [str(p.relative_to(ROOT)) for p in paths],
               "jobs": [(job.name, source, result) for job, source, result in jobs]}
    (output / f"{group}.json").write_text(json.dumps(receipt, indent=2) + "\n")
    if paths:
        archive(ROOT, paths, output / f"{group}.tar.zst")
    check_idle(HARNESS)
    if (paths, jobs) != select(HARNESS, group):
        raise RuntimeError("Selection changed while archiving")
    for path in paths:
        shutil.rmtree(checked_directory(path))
    for job, _, _ in jobs:
        (checked_directory(job) / "input.tar.gz").unlink(missing_ok=True)
    print(f"Retired {group}. Kept job results, broker records and queue.", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("groups", nargs="*", metavar="GROUP", help=", ".join(GROUPS))
    parser.add_argument("--apply", action="store_true", help="Archive, verify and retire named groups")
    args = parser.parse_args()
    if set(args.groups) - set(GROUPS) or (args.apply and not args.groups):
        parser.error("Choose one or more groups from " + ", ".join(GROUPS))
    if not in_build_vm() or ROOT != Path("/work") or not os.path.ismount(ROOT / "build"):
        parser.error("Run with task vm-cleanup in the primary build VM")
    checked_directory(HARNESS)
    os.umask(0o077)
    # Normal coordinator entry recovers interrupted transactions. Even a
    # preview must leave that work to the factory. Check again under the locks.
    check_idle(HARNESS)
    with coordinator_lock(ROOT), source_lock(ROOT), worktree_lock(ROOT):
        check_idle(HARNESS)
        output = None
        if args.apply:
            parent = ROOT / "local-archives"
            parent.mkdir(exist_ok=True)
            prefix = datetime.now(timezone.utc).strftime("cleanup-%Y%m%d-%H%M%S-")
            output = Path(tempfile.mkdtemp(dir=checked_directory(parent), prefix=prefix))
            print(f"Private archive directory: {output}", flush=True)
        else:
            print("Preview only. Use explicit group names and --apply to retire data.")
        for group in dict.fromkeys(args.groups or GROUPS):
            retire(group, output)


if __name__ == "__main__":
    main()
