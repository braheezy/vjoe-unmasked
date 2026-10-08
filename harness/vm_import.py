"""Import a snapshot of the legacy host queue and evidence into guest build storage."""
from __future__ import annotations

import fcntl
import json
import os
import shutil
import sqlite3
import sys
import tarfile
import tempfile
from pathlib import Path

from harness.decompctl import default_db, in_build_vm, utc_now


def import_queue() -> dict:
    root = Path("/work")
    if not in_build_vm() or not os.path.ismount(root / "build"):
        raise RuntimeError("The guest build mount is not ready")
    database = default_db(root)
    directory = database.parent
    controls = directory / "dashboard"
    controls.mkdir(parents=True, exist_ok=True)
    with (controls / "rpc.lock").open("a+") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if database.exists():
            return {"imported": False}
        with tempfile.TemporaryDirectory(prefix=".host-import-", dir=directory) as temporary:
            staging = Path(temporary)
            with tarfile.open(fileobj=sys.stdin.buffer, mode="r|*") as tar:
                for item in tar:
                    target = staging / item.name
                    if (not item.isfile() or Path(item.name).is_absolute()
                            or not target.resolve().is_relative_to(staging)):
                        raise ValueError("Invalid host factory archive entry")
                    target.parent.mkdir(parents=True, exist_ok=True)
                    with tar.extractfile(item) as source, target.open("wb") as output:
                        shutil.copyfileobj(source, output)
            origin = json.loads((staging / "import-origin.json").read_text())["root"]
            with sqlite3.connect(staging / "queue.sqlite3") as connection:
                for row in connection.execute("PRAGMA table_info(tasks)").fetchall():
                    column = row[1]
                    if column in {"worktree_path", "artifact_path", "result_path", "review_path", "checkpoint_path"}:
                        connection.execute(f'UPDATE tasks SET "{column}" = ? || substr("{column}", ?) WHERE substr("{column}",1,?)=?',
                                           (str(root), len(origin) + 1, len(origin) + 1, origin + "/"))
                counts = dict(connection.execute("SELECT status,COUNT(*) FROM tasks GROUP BY status"))
            for record in (staging / "dashboard/runs").glob("*/run.json"):
                value = json.loads(record.read_text())
                value["execution"] = "host"
                if value.get("status") in {"starting", "running"}:
                    value.update(status="interrupted", ended_at=utc_now())
                record.write_text(json.dumps(value))
            for path in staging.rglob("*"):
                if path.is_file() and path.name != "queue.sqlite3":
                    target = directory / path.relative_to(staging)
                    if not target.resolve().is_relative_to(directory.resolve()):
                        raise ValueError("Guest import destination escapes the factory directory")
                    target.parent.mkdir(parents=True, exist_ok=True)
                    if not target.exists():
                        shutil.copy2(path, target)
            # Install the database last so interrupted imports can be repeated.
            os.replace(staging / "queue.sqlite3", database)
        return {"imported": True, "counts": counts, "database": str(database)}


if __name__ == "__main__":
    try:
        response = {"ok": True, "value": import_queue()}
    except Exception as error:
        response = {"ok": False, "error": str(error)}
    print(json.dumps(response))
