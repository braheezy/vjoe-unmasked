"""One bounded dashboard request over SSH; coordinators run independently in the VM."""
from __future__ import annotations

import fcntl
import json
import os
import sys
from pathlib import Path

from harness.dashboard import Dashboard
from harness.dashboard_data import task_detail, blocker_detail
from harness.decompctl import default_db, in_build_vm


def main() -> None:
    root = Path("/work")
    try:
        if not in_build_vm() or not os.path.ismount(root / "build"):
            raise RuntimeError("The project VM build mount is not ready. Run task vm-up.")
        os.environ["PATH"] = str(Path.home() / ".local/bin") + os.pathsep + os.environ.get("PATH", "")
        request = json.loads(sys.stdin.read(2_500_001))
        action, body = request["action"], request.get("body", {})
        app = Dashboard(root)
        app.defer_recovery = action in {"snapshot", "runs", "active"}
        actions = {
            "snapshot": app.snapshot, "runs": app.runs,
            "analytics": app.analytics,
            "health": app.health,
            "usage": app.usage,
            "active": lambda: {"active": app.active()},
            "queue-present": lambda: {"exists": default_db(root).exists()},
            "task": lambda: task_detail(root, body["unit"], body["function"]),
            "blocker": lambda: blocker_detail(root, body["key"]),
            "run": lambda: app.get_run(body["id"]),
            "pool": lambda: app.configure_pool(body),
            "start": lambda: app.start(body), "stop": lambda: app.stop(body),
            "mutate": lambda: app.mutate_queue(body["action"], body["body"]),
        }
        if action not in actions:
            raise ValueError("Unknown VM dashboard request")
        directory = app.directory
        directory.mkdir(parents=True, exist_ok=True)
        with (directory / "rpc.lock").open("a+") as lock:
            # Serialize starts/queue edits across independent SSH processes.
            if action in {"start", "stop", "mutate", "pool"}:
                fcntl.flock(lock, fcntl.LOCK_EX)
            value = actions[action]()
        response = {"ok": True, "value": value}
    except Exception as error:
        response = {"ok": False, "error": str(error)}
    print(json.dumps(response))


if __name__ == "__main__":
    main()
