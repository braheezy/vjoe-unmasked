"""Monotonic phase clocks; cumulative slot time is distinct from run wall time."""
from contextlib import contextmanager
import threading
import time


class Timings:
    def __init__(self):
        self.values = {}
        self.lock = threading.Lock()

    def add(self, name, seconds):
        with self.lock:
            self.values[name] = self.values.get(name, 0.0) + seconds

    def snapshot(self):
        with self.lock:
            return {k: round(v, 3) for k, v in self.values.items()}


@contextmanager
def phase(timings, name):
    started = time.monotonic()
    try:
        yield
    finally:
        timings.add(name, time.monotonic() - started)


@contextmanager
def timed_lock(lock, timings, name):
    with phase(timings, name + "_wait"):
        lock.__enter__()
    try:
        with phase(timings, name + "_held"):
            yield
    finally:
        lock.__exit__(None, None, None)
