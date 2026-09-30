#!/usr/bin/env python3
"""Pure, fail-closed planning for the paced Paperclip decomp routines.

The routine agent collects live Paperclip and harness state, passes one JSON
snapshot to this program, and applies the returned operations serially.  This
module deliberately performs no control-plane writes, which makes dry-runs and
retry/idempotency tests safe.
"""

from __future__ import annotations

import argparse
import json
import sys
from datetime import date, datetime, timedelta
from pathlib import Path
from typing import Any
from zoneinfo import ZoneInfo


SCHEMA_VERSION = 1
TIMEZONE = "America/Los_Angeles"
MAX_BATCHES_PER_WEEK = 3
MAX_ATTEMPTS_PER_BATCH = 4
MAX_WORKERS = 2
MAX_ATTEMPTS_PER_FUNCTION = 1
WORKER_TIMEOUT_SECONDS = 900
ALLOWED_UNITS = ("redhot/main_or_core", "redhot/main_sub", "redhot/movie", "redhot/mvpl_sub")
ACTIVE_BATCH_STATUSES = {"todo", "in_progress", "in_review"}
UNFINISHED_BATCH_STATUSES = {"backlog", "todo", "in_progress", "in_review", "blocked"}
REQUIRED_USAGE_SOURCES = {"paperclip", "harness_worker", "harness_reviewer"}


class SnapshotError(ValueError):
    """A live input is absent, unknown, or unsafe to use."""


def _integer(value: Any, name: str, *, minimum: int = 0) -> int:
    if isinstance(value, bool) or not isinstance(value, int) or value < minimum:
        raise SnapshotError(f"{name} must be an integer >= {minimum}")
    return value


def _local_date(snapshot: dict[str, Any]) -> date:
    if snapshot.get("timezone") != TIMEZONE:
        raise SnapshotError(f"timezone must be {TIMEZONE}")
    try:
        instant = datetime.fromisoformat(snapshot["now"])
    except (KeyError, TypeError, ValueError) as error:
        raise SnapshotError("now must be an ISO-8601 timestamp") from error
    if instant.tzinfo is None:
        raise SnapshotError("now must include a UTC offset")
    return instant.astimezone(ZoneInfo(TIMEZONE)).date()


def week_key_for_planning(local_day: date) -> str:
    """Return the ISO week containing the Monday after the planning Sunday."""
    planning_week_day = local_day + timedelta(days=1) if local_day.weekday() == 6 else local_day
    year, week, _ = planning_week_day.isocalendar()
    return f"{year}-W{week:02d}"


def _accounting(snapshot: dict[str, Any], week_key: str) -> tuple[int, int, int]:
    accounting = snapshot.get("accounting")
    if not isinstance(accounting, dict) or accounting.get("available") is not True:
        raise SnapshotError("allowance accounting is unavailable")
    if accounting.get("week_key") != week_key:
        raise SnapshotError(f"accounting week_key must be {week_key}")

    allowance = _integer(accounting.get("weekly_allowance_cents"), "weekly_allowance_cents", minimum=1)
    sources = accounting.get("sources")
    if not isinstance(sources, list):
        raise SnapshotError("accounting sources are unavailable")

    by_name: dict[str, dict[str, Any]] = {}
    for source in sources:
        if not isinstance(source, dict) or not isinstance(source.get("name"), str):
            raise SnapshotError("every accounting source must be named")
        by_name[source["name"]] = source
    if set(by_name) != REQUIRED_USAGE_SOURCES:
        missing = sorted(REQUIRED_USAGE_SOURCES - set(by_name))
        extra = sorted(set(by_name) - REQUIRED_USAGE_SOURCES)
        raise SnapshotError(f"accounting source mismatch; missing={missing}, extra={extra}")

    spent = 0
    for name in sorted(REQUIRED_USAGE_SOURCES):
        source = by_name[name]
        if source.get("available") is not True or source.get("complete") is not True:
            raise SnapshotError(f"{name} accounting is unavailable or incomplete")
        if source.get("cost_status") != "reported":
            raise SnapshotError(f"{name} usage is unpriced")
        spent += _integer(source.get("cost_cents"), f"{name}.cost_cents")

    batch_reserve = _integer(accounting.get("batch_reserve_cents"), "batch_reserve_cents", minimum=1)
    return allowance, spent, batch_reserve


def _batches(snapshot: dict[str, Any]) -> list[dict[str, Any]]:
    batches = snapshot.get("batches")
    if not isinstance(batches, list):
        raise SnapshotError("batches must be a live list")
    seen: set[str] = set()
    for batch in batches:
        if not isinstance(batch, dict):
            raise SnapshotError("every batch must be an object")
        key = batch.get("batch_key")
        if not isinstance(key, str) or not key:
            raise SnapshotError("every batch must have a durable batch_key")
        if key in seen:
            raise SnapshotError(f"duplicate batch_key: {key}")
        seen.add(key)
        if batch.get("status") not in UNFINISHED_BATCH_STATUSES | {"done", "cancelled"}:
            raise SnapshotError(f"unknown status for {key}")
        if batch.get("status") in UNFINISHED_BATCH_STATUSES:
            _integer(batch.get("reserved_cost_cents"), f"{key}.reserved_cost_cents", minimum=1)
    return batches


def _preflight(snapshot: dict[str, Any]) -> None:
    preflight = snapshot.get("preflight")
    if not isinstance(preflight, dict) or preflight.get("available") is not True:
        raise SnapshotError("preflight result is unavailable")
    if preflight.get("passed") is not True:
        raise SnapshotError("preflight did not pass")
    checks = preflight.get("checks")
    required = {"docker", "compiler", "input", "queue", "artifacts", "baseline_diff"}
    if not isinstance(checks, dict) or set(checks) != required or not all(checks.values()):
        raise SnapshotError("preflight checks are incomplete or failed")


def _readiness(snapshot: dict[str, Any]) -> tuple[int, int, int]:
    frontier = snapshot.get("frontier")
    if not isinstance(frontier, dict) or frontier.get("available") is not True:
        raise SnapshotError("live frontier is unavailable")
    if frontier.get("dependencies_ready") is not True:
        raise SnapshotError("dependencies are not ready")
    if frontier.get("compiler") != "prodg-c":
        raise SnapshotError("frontier is not the approved ProDG C lane")
    units = frontier.get("units")
    if not isinstance(units, list) or not units or any(unit not in ALLOWED_UNITS for unit in units):
        raise SnapshotError("frontier contains an unavailable or unapproved unit")
    eligible = _integer(frontier.get("eligible_attempts"), "frontier.eligible_attempts")

    outcomes = snapshot.get("outcomes")
    if not isinstance(outcomes, dict) or outcomes.get("complete") is not True:
        raise SnapshotError("accepted-byte and failure history is unavailable")
    accepted_bytes = _integer(outcomes.get("accepted_bytes"), "outcomes.accepted_bytes")
    failures = _integer(outcomes.get("failed_attempts"), "outcomes.failed_attempts")
    return eligible, accepted_bytes, failures


def _reserved_cents(batches: list[dict[str, Any]]) -> int:
    return sum(
        batch["reserved_cost_cents"]
        for batch in batches
        if batch["status"] in UNFINISHED_BATCH_STATUSES
    )


def _factory_command(unit: str) -> list[str]:
    return [
        "python3",
        "harness/decompctl.py",
        "factory",
        "--unit",
        unit,
        "--workers",
        str(MAX_WORKERS),
        "--max-tasks",
        str(MAX_ATTEMPTS_PER_BATCH),
        "--max-attempts",
        str(MAX_ATTEMPTS_PER_FUNCTION),
        "--agent-timeout-seconds",
        str(WORKER_TIMEOUT_SECONDS),
    ]


def _base_result(action: str, local_day: date, week_key: str) -> dict[str, Any]:
    return {
        "schema_version": SCHEMA_VERSION,
        "action": action,
        "local_date": local_day.isoformat(),
        "week_key": week_key,
        "fail_closed": False,
        "operations": [],
    }


def decide(snapshot: dict[str, Any]) -> dict[str, Any]:
    action = snapshot.get("action")
    if action not in {"plan", "release"}:
        raise SnapshotError("action must be plan or release")
    local_day = _local_date(snapshot)
    week_key = week_key_for_planning(local_day)
    result = _base_result(action, local_day, week_key)

    allowance, spent, batch_reserve = _accounting(snapshot, week_key)
    batches = _batches(snapshot)
    _preflight(snapshot)
    eligible, accepted_bytes, failures = _readiness(snapshot)
    committed = _reserved_cents(batches)
    remaining = allowance - spent - committed
    result["evidence"] = {
        "accepted_bytes": accepted_bytes,
        "failed_attempts": failures,
        "eligible_attempts": eligible,
        "weekly_allowance_cents": allowance,
        "reported_spend_cents": spent,
        "committed_cents": committed,
        "uncommitted_cents": remaining,
    }

    if spent + committed > allowance:
        raise SnapshotError("reported spend plus committed batch reserves exceeds allowance")

    if action == "plan":
        carryover = [batch for batch in batches if batch["status"] in UNFINISHED_BATCH_STATUSES]
        current = [batch for batch in carryover if batch.get("week_key") == week_key]
        capacity = max(0, MAX_BATCHES_PER_WEEK - len(carryover))
        affordable = max(0, remaining // batch_reserve)
        attempt_limited = (eligible + MAX_ATTEMPTS_PER_BATCH - 1) // MAX_ATTEMPTS_PER_BATCH
        count = min(capacity, affordable, attempt_limited)
        existing_keys = {batch["batch_key"] for batch in batches}
        next_slots = [slot for slot in range(1, MAX_BATCHES_PER_WEEK + 1) if f"{week_key}-B{slot:02d}" not in existing_keys]
        release_offsets = (1, 3, 5)
        unit = snapshot["frontier"]["units"][0]
        for slot in next_slots[:count]:
            key = f"{week_key}-B{slot:02d}"
            result["operations"].append(
                {
                    "op": "create_backlog_batch",
                    "idempotency_key": f"weekly-decomp:{key}",
                    "week_key": week_key,
                    "batch_key": key,
                    "intended_release_date": (local_day + timedelta(days=release_offsets[slot - 1])).isoformat(),
                    "reserved_cost_cents": batch_reserve,
                    "unit": unit,
                    "limits": {
                        "attempts_per_batch": MAX_ATTEMPTS_PER_BATCH,
                        "workers": MAX_WORKERS,
                        "attempts_per_function": MAX_ATTEMPTS_PER_FUNCTION,
                        "worker_timeout_seconds": WORKER_TIMEOUT_SECONDS,
                    },
                    "factory_command": _factory_command(unit),
                    "workflow": "Forge integrates serially; Gauge verifies; bounded compiler mismatches route to Trace.",
                }
            )
        result["carried_batch_keys"] = [batch["batch_key"] for batch in carryover]
        result["existing_current_week_batch_keys"] = [batch["batch_key"] for batch in current]
        if not result["operations"]:
            result["reason"] = "no planning capacity, affordable reserve, or eligible ProDG C attempts"
        return result

    if any(batch["status"] in ACTIVE_BATCH_STATUSES for batch in batches):
        result["reason"] = "a decomp batch is active"
        return result
    if snapshot.get("active_verification") is True:
        result["reason"] = "batch verification is active"
        return result
    if snapshot.get("active_verification") is not False:
        raise SnapshotError("active verification state is unavailable")

    eligible_batches = sorted(
        (
            batch
            for batch in batches
            if batch["status"] == "backlog"
            and isinstance(batch.get("intended_release_date"), str)
            and date.fromisoformat(batch["intended_release_date"]) <= local_day
        ),
        key=lambda batch: (batch["intended_release_date"], batch["batch_key"]),
    )
    if not eligible_batches:
        result["reason"] = "no backlog batch is eligible on its intended date"
        return result
    batch = eligible_batches[0]
    result["operations"].append(
        {
            "op": "promote_batch_to_todo",
            "idempotency_key": f"weekly-decomp:release:{batch['batch_key']}",
            "batch_key": batch["batch_key"],
        }
    )
    return result


def fail_closed(action: Any, error: Exception) -> dict[str, Any]:
    return {
        "schema_version": SCHEMA_VERSION,
        "action": action,
        "fail_closed": True,
        "operations": [],
        "reason": str(error),
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("snapshot", type=Path, help="JSON live-state snapshot or fixture")
    args = parser.parse_args(argv)
    try:
        snapshot = json.loads(args.snapshot.read_text())
        if not isinstance(snapshot, dict):
            raise SnapshotError("snapshot must be a JSON object")
        result = decide(snapshot)
    except (OSError, json.JSONDecodeError, SnapshotError, KeyError, ValueError) as error:
        action = locals().get("snapshot", {}).get("action") if isinstance(locals().get("snapshot"), dict) else None
        result = fail_closed(action, error)
    json.dump(result, sys.stdout, indent=2, sort_keys=True)
    sys.stdout.write("\n")
    return 2 if result["fail_closed"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
