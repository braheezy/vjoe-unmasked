"""Batch-wide admission and retry backoff for transient provider throttling."""
from __future__ import annotations

import datetime as dt
import json
from pathlib import Path
import random
import re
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
        # Subscription exhaustion also returns 429, but a short backoff cannot
        # replenish it. Preserve its actual error and stop admitting agents.
        if any(term in detail for term in (
            "usage_limit_reached", "insufficient_quota", "quota_exceeded",
            "usage limit", "usage cap", "quota exceeded", "exceeded your current quota",
        )):
            return "quota", message[:1200]
        if re.search(r"\b429\b|too many requests|rate[_ -]?limit", detail):
            return "rate_limit", message[:1200]
        # The final provider failure takes precedence over older reconnects.
        return None
    return None


class RateLimitCooldown:
    """One cooldown shared by matching, review and specialist threads.

    Concurrent failures from the same wave share a backoff step. After recovery,
    launch at most one agent every 30 seconds for ten minutes. Six unsuccessful
    recovery windows stop the batch rather than retrying indefinitely.
    """

    def __init__(self, *, abort_event, halt_event, stop_file=None, budget=None):
        self.abort_event, self.halt_event = abort_event, halt_event
        self.stop_file, self.budget = stop_file, budget
        self.lock = threading.Lock()
        self.until = self.next_launch = self.last_failure = 0.0
        self.retry_at = None
        self.round = self.generation = self.retries = 0
        self.reason = None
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
            if self.round >= 6:
                self.terminal = f"Codex still rate-limited after six cooldowns: {message}"
                print(f"decompctl: {self.terminal}", flush=True)
                return False
            delay = min(300 * 2 ** self.round, 1800) + random.uniform(0, 30)
            self.round += 1
            self.generation += 1
            self.last_failure = now
            self.until = now + delay
            self.retry_at = dt.datetime.fromtimestamp(
                time.time() + delay, dt.timezone.utc).isoformat(timespec="seconds")
            self.next_launch = self.until
            print(f"decompctl: Codex rate-limited; all batch agent launches paused for "
                  f"{delay / 60:.1f} minutes (cooldown {self.round}/6). "
                  f"Active work is retained; retries use the same attempt. {message}", flush=True)
            return True

    def snapshot(self):
        with self.lock:
            remaining = max(0, self.until - time.monotonic())
            return dict(paused=remaining > 0 and not self.terminal,
                        retry_at=self.retry_at if remaining else None,
                        cooldown=self.round, retries=self.retries,
                        reason=self.reason, terminal=self.terminal)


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
            prompt += ("\n\nThe previous invocation was interrupted by a provider rate limit. "
                       "This is the SAME attempt and workspace. Inspect existing source, scratch "
                       "notes, experiments and result receipts first; preserve useful work and "
                       "continue from it. Recheck evidence before reporting a match.\n")
        result = run_once(command, input=prompt, timeout=remaining, **kwargs)
        remaining -= time.monotonic() - started
        events.flush()
        if result.returncode == 0:
            return result
        failure = provider_failure(path, offset)
        if not failure or not cooldown.failed(*failure, generation):
            return result
        if remaining <= 0:
            return result
        if retry >= 6:
            # A long invocation may outlive the shared recovery window. Still
            # bound retries of this specific invocation across such windows.
            return result
        # Avoid accepting a receipt from an earlier failed invocation. Archive
        # it alongside the concatenated event log before asking for a fresh one.
        if "--output-last-message" in command:
            receipt = Path(command[command.index("--output-last-message") + 1])
            if receipt.exists():
                receipt.rename(receipt.with_name(receipt.name + f".rate-limit-{offset}"))
        retry += 1
