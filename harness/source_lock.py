"""Serialize source snapshots across coordinators and dedicated function runs."""
from pathlib import Path
import fcntl
import threading

_guard = threading.Lock()
_locks = {}

class SourceLock:
    def __init__(self, path):
        self.path = path
        self.lock = threading.RLock()
        self.depth = 0
        self.stream = None

    def __enter__(self):
        self.lock.acquire()
        try:
            if not self.depth:
                self.path.parent.mkdir(parents=True, exist_ok=True)
                self.stream = self.path.open('a+')
                fcntl.flock(self.stream, fcntl.LOCK_EX)
            self.depth += 1
            return self
        except BaseException:
            if self.stream:
                self.stream.close()
                self.stream = None
            self.lock.release()
            raise

    def __exit__(self, *exc):
        self.depth -= 1
        if not self.depth:
            self.stream.close()
            self.stream = None
        self.lock.release()


def source_lock(root: Path):
    path = root.resolve() / 'build/GVJE08/harness/source.lock'
    with _guard:
        return _locks.setdefault(str(path), SourceLock(path))
