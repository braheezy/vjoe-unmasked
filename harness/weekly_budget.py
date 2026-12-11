"""Optional subscription quota checks; never starts a Codex agent turn."""
from __future__ import annotations

import datetime as dt
import fcntl
import json
import math
import os
import select
import signal
import subprocess
import threading
import time
from pathlib import Path

from tools.decomp_progress import atomic_json

CHECK_INTERVAL_SECONDS = 60
WEEK_MINUTES = 7 * 24 * 60


def read_weekly_usage(codex: str, root: Path, *, timeout_seconds: float = 20) -> dict:
    """Query the signed-in CLI's documented App Server rate-limit RPC."""
    process = subprocess.Popen(
        [codex, "app-server", "--listen", "stdio://"], cwd=root,
        stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
        start_new_session=True,
    )
    pending = b""
    deadline = time.monotonic() + timeout_seconds

    def send(value: dict) -> None:
        process.stdin.write((json.dumps(value) + "\n").encode())
        process.stdin.flush()

    def response(request_id: int) -> dict:
        nonlocal pending
        while time.monotonic() < deadline:
            while b"\n" in pending:
                line, pending = pending.split(b"\n", 1)
                try:
                    value = json.loads(line)
                except ValueError:
                    continue
                if isinstance(value, dict) and value.get("id") == request_id:
                    if "error" in value:
                        raise RuntimeError(value["error"].get("message", "Codex usage request failed"))
                    return value.get("result", {})
            ready, _, _ = select.select(
                [process.stdout], [], [], max(0, deadline - time.monotonic()),
            )
            if not ready:
                break
            chunk = os.read(process.stdout.fileno(), 65536)
            if not chunk:
                raise RuntimeError("Codex usage reader exited without a response")
            pending += chunk
        raise RuntimeError("Codex usage request timed out")

    try:
        send({"id": 1, "method": "initialize", "params": {"clientInfo": {
            "name": "vjoe_factory", "title": "VJoe factory", "version": "0.1.0",
        }}})
        response(1)
        send({"method": "initialized", "params": {}})
        send({"id": 2, "method": "account/rateLimits/read", "params": {}})
        result = response(2)
    finally:
        try:
            os.killpg(process.pid, signal.SIGTERM)
        except ProcessLookupError:
            pass
        try:
            process.communicate(timeout=2)
        except subprocess.TimeoutExpired:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            process.communicate()

    bucket = (result.get("rateLimitsByLimitId") or {}).get("codex") or result.get("rateLimits")
    if not isinstance(bucket, dict) or bucket.get("limitId", "codex") != "codex":
        raise RuntimeError("Codex did not return its subscription quota")
    # Weekly can be primary or secondary; do not assume its position.
    window = next((bucket.get(key) for key in ("primary", "secondary")
                   if isinstance(bucket.get(key), dict)
                   and bucket[key].get("windowDurationMins") == WEEK_MINUTES), None)
    if window is None:
        raise RuntimeError("Codex did not return a weekly quota window")
    used, resets_at = window.get("usedPercent"), window.get("resetsAt")
    if (isinstance(used, bool) or not isinstance(used, (int, float))
            or not math.isfinite(used) or not 0 <= used <= 100
            or isinstance(resets_at, bool) or not isinstance(resets_at, int)
            or resets_at <= time.time()):
        raise RuntimeError("Codex returned an invalid or expired weekly quota reading")
    short = next((bucket.get(key) for key in ('primary', 'secondary')
                  if isinstance(bucket.get(key), dict)
                  and isinstance(bucket[key].get('windowDurationMins'), (int, float))
                  and 0 < bucket[key]['windowDurationMins'] < WEEK_MINUTES), None)
    short_window = None
    if short is not None:
        short_used, reset = short.get('usedPercent'), short.get('resetsAt')
        if (isinstance(short_used, (int, float)) and not isinstance(short_used, bool)
                and math.isfinite(short_used) and 0 <= short_used <= 100
                and isinstance(reset, int) and not isinstance(reset, bool) and reset > time.time()):
            short_window = dict(remaining_percent=100-short_used, resets_at=reset,
                                duration_minutes=short['windowDurationMins'])
    return {"remaining_percent": 100 - used, "used_percent": used, "resets_at": resets_at,
            "short_window": short_window}


def subscription_snapshot(root: Path, *, codex: str = 'codex') -> dict:
    """Independent display cache. Never creates a budget latch or agent turn."""
    directory = root/'build/GVJE08/harness/dashboard'
    directory.mkdir(parents=True, exist_ok=True)
    path = directory/'codex-usage.json'
    with (directory/'codex-usage.lock').open('a+') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        try:
            cached = json.loads(path.read_text())
        except (OSError, ValueError):
            cached = {}
        now = time.time()
        if 0 <= now-cached.get('attempted_at', 0) < CHECK_INTERVAL_SECONDS:
            return cached
        value = {**cached, 'attempted_at':now}
        try:
            value.update(read_weekly_usage(codex, root, timeout_seconds=12),
                         checked_at=dt.datetime.now(dt.timezone.utc).isoformat(timespec='seconds'), error=None)
        except Exception as error:
            # Preserve the last successful number and its actual age.
            value['error'] = str(error)
        atomic_json(path, value)
        return value


class WeeklyBudget:
    """Latch a batch stop while its existing agents finish and save results."""

    def __init__(self, codex: str, root: Path, minimum_remaining: float, status_path: Path):
        if not math.isfinite(minimum_remaining) or not 0 <= minimum_remaining <= 100:
            raise ValueError("--weekly-remaining-min must be from 0 to 100")
        self.codex, self.root, self.status_path = codex, root, status_path
        self.stop_requested = threading.Event()
        self.closed = threading.Event()
        self.lock = threading.Lock()
        self.thread: threading.Thread | None = None
        self.state = {
            "minimum_remaining_percent": minimum_remaining,
            "check_interval_seconds": CHECK_INTERVAL_SECONDS,
            "initial_remaining_percent": None, "remaining_percent": None,
            "checked_at": None, "stop_reason": None, "error": None,
        }

    def snapshot(self) -> dict:
        with self.lock:
            return dict(self.state)

    def check(self) -> None:
        if self.stop_requested.is_set():
            return
        try:
            usage = read_weekly_usage(self.codex, self.root)
            error = None
        except Exception as exception:
            usage, error = {}, str(exception)
        with self.lock:
            self.state.update(usage, checked_at=dt.datetime.now(dt.timezone.utc).isoformat(timespec="seconds"), error=error)
            if error:
                self.state["stop_reason"] = "weekly usage unavailable"
            else:
                if self.state["initial_remaining_percent"] is None:
                    self.state["initial_remaining_percent"] = usage["remaining_percent"]
                if usage["remaining_percent"] <= self.state["minimum_remaining_percent"]:
                    self.state["stop_reason"] = "weekly budget reached"
            if self.state["stop_reason"]:
                self.stop_requested.set()
            snapshot = dict(self.state)
        # A status-file failure must also prevent additional agents launching.
        try:
            atomic_json(self.status_path, snapshot)
        except OSError as exception:
            with self.lock:
                self.state.update(stop_reason="weekly usage unavailable", error=f"Could not save usage reading: {exception}")
                self.stop_requested.set()
                snapshot = dict(self.state)
        if snapshot["error"]:
            print(f"decompctl: pausing batch: {snapshot['error']}", flush=True)
        else:
            print(f"decompctl: weekly remaining {snapshot['remaining_percent']:g}% "
                  f"(stop at {snapshot['minimum_remaining_percent']:g}%)", flush=True)
        if self.stop_requested.is_set():
            print(f"decompctl: {snapshot['stop_reason']}; active agents will finish, "
                  "unreviewed matches will be saved for the next batch", flush=True)

    def start(self) -> None:
        self.check()
        if not self.stop_requested.is_set():
            self.thread = threading.Thread(target=self._watch, name="weekly-budget", daemon=True)
            self.thread.start()

    def _watch(self) -> None:
        while not self.closed.wait(CHECK_INTERVAL_SECONDS):
            self.check()
            if self.stop_requested.is_set():
                break

    def close(self) -> None:
        self.closed.set()
        if self.thread is not None:
            self.thread.join()
