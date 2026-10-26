"""Give reviewed region promotions an idle, verified coordinator boundary."""
import fcntl
import json
import os
import time


def ready_regions(root):
    result = []
    for path in (root / "build/GVJE08/harness/dashboard/runs").glob("*/region-ready.json"):
        if (path.parent / "stop").exists():
            continue
        try:
            record = json.loads(path.read_text())
            pid = int(record["pid"])
            if pid <= 0:
                continue
            os.kill(pid, 0)
        except (OSError, ValueError, KeyError):
            continue
        result.append(path)
    return result


def yield_coordinator(root, descriptor, stop_requested):
    """All matching/review/integration slots must be drained before entry.

    Dashboard parent and child intentionally share this open file description.
    Restore its lock before returning or propagating an interruption.
    """
    fcntl.flock(descriptor, fcntl.LOCK_UN)
    acquired = False
    try:
        while True:
            if not ready_regions(root) or stop_requested():
                try:
                    fcntl.flock(descriptor, fcntl.LOCK_EX | fcntl.LOCK_NB)
                    acquired = True
                    break
                except BlockingIOError:
                    pass
            time.sleep(1)
    finally:
        if not acquired:
            fcntl.flock(descriptor, fcntl.LOCK_EX)
    # A killed promotion can leave a transaction to recover before resuming.
    from harness.decompctl import coordinator_lock
    with coordinator_lock(root, inherited_fd=descriptor):
        pass
