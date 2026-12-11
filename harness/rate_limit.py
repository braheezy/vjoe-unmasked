"""Batch-wide admission and retry backoff for transient provider failures."""
from __future__ import annotations

import datetime as dt
import json
from pathlib import Path
import random
import re
import subprocess
import threading
import time


def provider_failure(path: Path, offset: int) -> tuple[str, str] | None:
    """Read only this invocation's provider errors, never agent/tool messages."""
    with path.open("rb") as stream:
        stream.seek(max(offset, path.stat().st_size - 64000))
        lines = stream.read().decode(errors="replace").splitlines()
    for line in reversed(lines):
        try:
            item = json.loads(line)
        except ValueError:
            continue
        if not isinstance(item, dict) or item.get("type") not in {"error", "turn.failed"}:
            continue
        error = item.get("error", item)
        message = error.get("message", "") if isinstance(error, dict) else str(error)
        detail = json.dumps(error).lower()
        # Malformed model tool arguments are not a provider outage, even when
        # the SDK reports them as a disconnected stream. Do not pause all workers.
        if 'error parsing tool call' in detail or 'invalid_tool_arguments' in detail:
            return None
        # Subscription exhaustion also returns 429, but a short backoff cannot
        # replenish it. Preserve its actual error and stop admitting agents.
        if any(term in detail for term in (
            "usage_limit_reached", "insufficient_quota", "quota_exceeded",
            "usage limit", "usage cap", "quota exceeded", "exceeded your current quota",
        )):
            return "quota", message[:1200]
        if re.search(r"\b429\b|too many requests|rate[_ -]?limit", detail):
            return "rate_limit", message[:1200]
        if re.search(r"\b(?:408|500|502|503|504|529)\b|at capacity|overloaded|server_error|"
                     r"internal server error|service unavailable|temporarily unavailable|"
                     r"upstream.*(?:timeout|reset|closed)|connection (?:reset|closed)|"
                     r"stream disconnected|error sending request|transport error|connection timed out|request timed out", detail):
            return "provider_unavailable", message[:1200]
        # The final provider failure takes precedence over older reconnects.
        return None
    return None


class RateLimitCooldown:
    """One cooldown shared by matching, review and specialist threads.

    Concurrent failures from the same wave share a backoff step. After recovery,
    launch at most one agent every 30 seconds for ten minutes. Transient outages
    keep retrying at the capped interval until stopped or the usage floor is hit.
    """

    def __init__(self, *, abort_event, halt_event, stop_file=None, budget=None):
        self.abort_event, self.halt_event = abort_event, halt_event
        self.stop_file, self.budget = stop_file, budget
        self.lock = threading.Lock()
        self.until = self.next_launch = self.last_failure = 0.0
        self.retry_at = None
        self.round = self.generation = self.retries = 0
        self.reason = None
        self.kind = None
        self.terminal = None

    def cancelled(self):
        return (self.abort_event.is_set() or self.halt_event.is_set()
                or (self.stop_file and Path(self.stop_file).exists())
                or (self.budget and self.budget.stop_requested.is_set()))

    def wait(self):
        while True:
            if self.cancelled():
                raise OSError("Agent admission cancelled; saved work will be retained")
            with self.lock:
                if self.terminal:
                    raise OSError(self.terminal)
                now = time.monotonic()
                if now >= max(self.until, self.next_launch):
                    if self.last_failure and now - max(self.until, self.last_failure) < 600:
                        self.next_launch = now + 30
                    else:
                        self.round = 0
                        self.next_launch = 0
                    return self.generation
            self.abort_event.wait(1)

    def failed(self, kind, message, generation):
        with self.lock:
            if self.terminal:
                return False
            self.reason = message
            self.kind = kind
            if kind == "quota":
                self.terminal = f"Codex usage exhausted: {message}"
                print(f"decompctl: {self.terminal}; preserving active work", flush=True)
                return False
            self.retries += 1
            now = time.monotonic()
            # Other in-flight calls from before this cooldown do not compound
            # the delay or reset its clock.
            if generation != self.generation:
                return not self.terminal
            delay = min(300 * 2 ** min(self.round, 3), 1800) + random.uniform(0, 30)
            self.round += 1
            self.generation += 1
            self.last_failure = now
            self.until = now + delay
            self.retry_at = dt.datetime.fromtimestamp(
                time.time() + delay, dt.timezone.utc).isoformat(timespec="seconds")
            self.next_launch = self.until
            print(f"decompctl: Codex provider unavailable; all batch agent launches paused for "
                  f"{delay / 60:.1f} minutes (cooldown {self.round}). "
                  f"Active work is retained; retries use the same attempt. {message}", flush=True)
            return True

    def snapshot(self):
        with self.lock:
            remaining = max(0, self.until - time.monotonic())
            return dict(paused=remaining > 0 and not self.terminal,
                        retry_at=self.retry_at if remaining else None,
                        cooldown=self.round, retries=self.retries,
                        reason=self.reason, kind=self.kind, terminal=self.terminal)


def run_with_backoff(run_once, command, *, input, timeout, cooldown, **kwargs):
    """Retry in the same checkout; keep all event output and receipt history."""
    events = kwargs["stdout"]
    path = Path(events.name)
    remaining = float(timeout)
    retry = 0
    while True:
        generation = cooldown.wait()
        events.flush()
        offset = path.stat().st_size
        started = time.monotonic()
        prompt = input
        if retry:
            print(f"decompctl: retrying saved agent invocation after cooldown: {path}", flush=True)
            prompt += ("\n\nThe previous invocation was interrupted by a temporary provider failure. "
                       "This is the SAME attempt and workspace. Inspect existing source, scratch "
                       "notes, experiments and result receipts first; preserve useful work and "
                       "continue from it. Recheck evidence before reporting a match.\n")
        expired = None
        try:
            result = run_once(command, input=prompt, timeout=remaining, **kwargs)
        except subprocess.TimeoutExpired as error:
            # The CLI can spend its whole allowance reconnecting. Only retry
            # when its own error events identify a transient provider failure.
            expired = error
            result = subprocess.CompletedProcess(command, 124)
        elapsed = time.monotonic() - started
        events.flush()
        if result.returncode == 0:
            return result
        failure = provider_failure(path, offset)
        if not failure or not cooldown.failed(*failure, generation):
            if expired is not None:
                raise expired
            return result
        # Failed connections before any agent work must not consume the function's
        # work allowance. Charge invocations that actually emitted item activity;
        # an oversized log is conservatively treated as productive work.
        with path.open("rb") as stream:
            stream.seek(offset)
            output = stream.read(64001)
        productive = len(output) > 64000
        for line in output.decode(errors="replace").splitlines():
            try:
                event = json.loads(line)
            except ValueError:
                continue
            if isinstance(event, dict) and event.get("type", "").startswith("item."):
                productive = True
        if productive:
            remaining -= elapsed
        if remaining <= 0:
            raise subprocess.TimeoutExpired(command, timeout)
        # Avoid accepting a receipt from an earlier failed invocation. Archive
        # it alongside the concatenated event log before asking for a fresh one.
        if "--output-last-message" in command:
            receipt = Path(command[command.index("--output-last-message") + 1])
            if receipt.exists():
                receipt.rename(receipt.with_name(receipt.name + f".rate-limit-{offset}"))
        retry += 1
