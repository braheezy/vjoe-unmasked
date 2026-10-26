"""Read saved timing/outcome receipts without changing the factory ledger.

Missing clocks stay missing. Shared passes are never charged to each function,
and run durations are not inferred from file modification times.
"""
from __future__ import annotations

from collections import Counter
from datetime import datetime, timezone
import math
import os
from pathlib import Path
import re

from harness.dashboard_data import read_ledger
from harness.experiments import read_json
from tools.function_manifest import load_function_replacements


def number(value):
    return value if (isinstance(value, (int, float)) and not isinstance(value, bool)
                     and math.isfinite(value) and value >= 0) else None


def duration(start, end):
    if not start or not end:
        return None
    try:
        return number((datetime.fromisoformat(end) - datetime.fromisoformat(start)).total_seconds())
    except (ValueError, TypeError):
        return None


def token_usage(value):
    if not isinstance(value, dict):
        return None
    result = {key: number(value.get(key)) for key in
              ("input_tokens", "cached_input_tokens", "output_tokens")}
    return result if any(v is not None for v in result.values()) else None


def region_size(plan):
    segments = plan.get("segments")
    if not isinstance(segments, list) or not segments:
        return None
    try:
        spans = sorted((int(str(s["start"]), 0), int(str(s["end"]), 0)) for s in segments)
        if any(end <= start for start, end in spans):
            return None
        if any(left[1] > right[0] for left, right in zip(spans, spans[1:])):
            return None
        return sum(end - start for start, end in spans)
    except (KeyError, ValueError, TypeError):
        return None


def history_snapshot(root: Path) -> dict:
    directory = root / "build/GVJE08/harness"
    ledger, _, _ = read_ledger(root)
    registered = {(r.unit, r.name) for r in load_function_replacements(root / "config/GVJE08/functions.json")}
    aliases = read_json(root / "config/GVJE08/symbol_aliases.json")
    by_name = {}
    for key in ledger:
        by_name.setdefault(key[1], []).append(key)

    def canonical(unit, name):
        visited = set()
        while name in aliases and name not in visited:
            visited.add(name)
            name = aliases[name]
        key = unit, name
        # A named region may have moved; only recover unambiguous identities.
        if key not in ledger and len(by_name.get(name, [])) == 1:
            key = by_name[name][0]
        return key

    attempts = {}
    shared = {}
    unreadable = 0
    for base, dirs, files in os.walk(directory / "artifacts", followlinks=False):
        dirs[:] = [d for d in dirs if not d.endswith(".checkpoint")]
        for name in files:
            match = re.fullmatch(r"attempt-(\d+)\.result\.json", name)
            if not match:
                continue
            path = Path(base) / name
            result = read_json(path)
            if not isinstance(result.get("unit"), str) or not isinstance(result.get("function"), str):
                unreadable += 1
                continue
            unit, function = canonical(result["unit"], result["function"])
            row = ledger.get((unit, function), {})
            session = result.get("shared_session")
            elapsed = number(result.get("elapsed_seconds"))
            # Legacy group receipts deliberately wrote zero per function.
            elapsed = elapsed if not session and elapsed and elapsed > 0 else None
            kind = result.get("attempt_kind") or ("dedicated" if session else "unrecorded")
            attempt = dict(unit=unit, function=function, attempt=int(match[1]),
                           size=number(result.get("function_size", row.get("size"))), kind=kind,
                           status=result.get("status", "unknown"),
                           matched=result.get("status") == "matched" and result.get("byte_check") == "MATCH",
                           failure_kind=result.get("failure_kind", "unrecorded"),
                           work_method=result.get("work_method", "agent"),
                           timings_seconds=result.get("timings_seconds") or {},
                           current_status="integrated" if (unit, function) in registered else row.get("status", "unknown"),
                           elapsed_seconds=elapsed, shared_session=session,
                           usage=token_usage(result.get("usage")),
                           compiler=result.get("compiler", row.get("compiler")),
                           version=result.get("compiler_version", row.get("version")))
            key = unit, function, attempt["attempt"], session
            # Prefer the canonical directory if old receipts were copied on rename.
            if key not in attempts or path.parent.name == function:
                attempts[key] = attempt
            if session:
                shared[session] = max(shared.get(session, 0), number(result.get("shared_elapsed_seconds")) or 0)

    runs = []
    for path in (directory / "dashboard/runs").glob("*/run.json"):
        record = read_json(path)
        if not record.get("id") or record.get("kind") == "preflight":
            continue
        options, summary = record.get("options") or {}, record.get("summary") or {}
        run = dict(id=record["id"], kind=record.get("kind"), status=record.get("status"),
                   unit=options.get("unit"), created_at=record.get("created_at"),
                   started_at=record.get("started_at"), ended_at=record.get("ended_at"),
                   wall_seconds=duration(record.get("started_at"), record.get("ended_at")),
                   queue_seconds=duration(record.get("created_at"), record.get("started_at")),
                   workers=options.get("workers"), model=options.get("model"),
                   scope="group" if options.get("functions") else "function" if options.get("function") else "unit",
                   function=options.get("function"), final_check=summary.get("final_check"),
                   integrated=number(summary.get("integrated_this_run")),
                   dispatched=number(summary.get("dispatched")),
                   pipeline=summary.get("pipeline") or {}, usage=token_usage(summary.get("usage")))
        run["timings_seconds"] = summary.get("timings_seconds") or run["pipeline"].get("timings_seconds") or {}
        if run["kind"] == "region":
            run.update(scope_bytes=region_size(read_json(path.parent / "proposal.json")),
                       new_functions=number(summary.get("new_functions")),
                       new_units=summary.get("new_units") or [],
                       unprepared_functions=number(summary.get("unprepared_functions")))
        elif run["kind"] == "donor":
            scan = read_json(path.parent / "scan.json")
            context = read_json(path.parent / "context.json")
            # The shortlist, not all discovered candidates, was assigned to the
            # importer. An unselected candidate is not a failed import.
            selected = context.get("candidates")
            run.update(mode=options.get("mode"),
                       candidates=number(summary.get("candidates", len(scan["candidates"]) if "candidates" in scan else None)),
                       exact_candidates=number(summary.get("exact_candidates", scan.get("exact_candidates"))),
                       selected=len(selected) if isinstance(selected, list) else None,
                       imported=number(summary.get("imported")),
                       compiled_files=number(summary.get("compiled_files", scan.get("compiled_files"))),
                       compile_failures=number(summary.get("compile_failures")),
                       proposed=len(read_json(path.parent / "import.json").get("imports", [])))
        runs.append(run)
    rows = sorted(attempts.values(), key=lambda a: (a["unit"], a["function"], a["attempt"]))
    return dict(generated_at=datetime.now(timezone.utc).isoformat(timespec="seconds"),
                attempts=rows, runs=sorted(runs, key=lambda r: r["created_at"] or "", reverse=True),
                coverage=dict(attempts=len(rows), timed_attempts=sum(a["elapsed_seconds"] is not None for a in rows),
                              shared_attempts=sum(bool(a["shared_session"]) for a in rows),
                              shared_passes=len(shared),
                              untimed_attempts=sum(a["elapsed_seconds"] is None and not a["shared_session"] for a in rows),
                              usage_attempts=sum(a["usage"] is not None for a in rows),
                              missing_size=sum(a["size"] is None for a in rows),
                              unreadable_receipts=unreadable,
                              runs_by_kind=dict(Counter(r["kind"] for r in runs))))
