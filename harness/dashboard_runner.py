"""Persist a dashboard run independently of the HTTP server's lifetime."""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

from harness.decompctl import utc_now
from harness.decompctl import in_build_vm
from harness.experiments import read_json
from tools.decomp_progress import atomic_json


def run_directory(root: Path, run_id: str) -> Path:
    return root / "build/GVJE08/harness/dashboard/runs" / run_id


def build_command(root: Path, record: dict) -> list[str]:
    if record['kind'] == 'submission':
        return [sys.executable, '-u', '-m', 'harness.submission', '--root', str(root), '--run-id', record['id']]
    if record["kind"] == "region":
        return [sys.executable, "-u", "-m", "harness.region_session", "--root", str(root), "--run-id", record["id"]]
    if record["kind"] == "focused":
        return [sys.executable, "-u", "-m", "harness.focused", "--root", str(root), "--run-id", record["id"]]
    command = [sys.executable, "-u", str(root / "harness/decompctl.py"), "--root", str(root), record["kind"]]
    if record["kind"] == "factory":
        if in_build_vm():
            command.extend(["--sandbox", "danger-full-access"])
        options = record["options"]
        for key in ("workers", "max_tasks", "max_attempts", "agent_timeout_seconds"):
            command.extend(["--" + key.replace("_", "-"), str(options[key])])
        for key in ("max_blocker_investigations", "blocker_timeout_seconds"):
            if key in options:
                command.extend(["--" + key.replace("_", "-"), str(options[key])])
        if options.get("unit"):
            command.extend(["--unit", options["unit"]])
        if options.get("weekly_remaining_min") is not None:
            command.extend(["--weekly-remaining-min", str(options["weekly_remaining_min"])])
        command.extend(["--stop-file", str(run_directory(root, record["id"]) / "stop")])
    return command


def final_summary(log: str) -> dict | None:
    decoder = json.JSONDecoder()
    for position in reversed([i for i, ch in enumerate(log) if ch == "{" and (i == 0 or log[i - 1] == "\n")]):
        try:
            value, _ = decoder.raw_decode(log[position:])
            if isinstance(value, dict) and "final_check" in value:
                return value
        except ValueError:
            continue
    return None


def failure_detail(log: str) -> dict | None:
    """Recover a useful failure description from older, unstructured run logs."""
    failures = list(re.finditer(r"decompctl: integration failed for ([^:\n]+): ([^\n]+)", log))
    if not failures:
        return None
    failure = failures[-1]
    preceding = log[:failure.start()]
    diagnostics = [line.strip() for line in preceding.splitlines()
                   if "dereferencing pointer to incomplete type" in line
                   or re.search(r"\.(?:c|h):.*(?:error:|undefined)", line)]
    diagnostic = diagnostics[-1] if diagnostics else failure.group(2)
    return {"task": failure.group(1),
            "stage": "Compile promoted source" if diagnostics else "Integration",
            "message": "A struct definition is missing from the compiler input."
                       if "dereferencing pointer to incomplete type" in diagnostic else diagnostic,
            "diagnostic": diagnostic}


def execute(root: Path, run_id: str) -> int:
    directory = run_directory(root, run_id)
    path = directory / "run.json"
    record = read_json(path)
    record.update(pid=os.getpid(), status="running", started_at=utc_now())
    atomic_json(path, record)
    with (directory / "output.log").open("ab", buffering=0) as log:
        try:
            result = subprocess.run(build_command(root, record), cwd=root, stdout=log, stderr=subprocess.STDOUT)
            code = result.returncode
        except Exception as error:
            log.write(f"Could not run factory: {error}\n".encode())
            code = 1
    # Read only the tail; worker logs may be large.
    with (directory / "output.log").open("rb") as log:
        log.seek(max(0, (directory / "output.log").stat().st_size - 200000))
        output = log.read().decode(errors="replace")
        summary = final_summary(output)
    if code and summary and not summary.get("failure"):
        summary["failure"] = failure_detail(output)
    if code and record["kind"] in {"focused", "submission"}:
        from harness.focused import recover
        recover(root,run_id,record["options"]["unit"],record["options"].get("function"))
    record.update(status="failed" if code else "stopped" if summary and summary.get("stopped") else "completed",
                  ended_at=utc_now(), exit_code=code, summary=summary)
    atomic_json(path, record)
    return code


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, required=True)
    parser.add_argument("--run-id", required=True)
    args = parser.parse_args()
    raise SystemExit(execute(args.root.resolve(), args.run_id))
