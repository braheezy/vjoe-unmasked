"""Persist a dashboard run independently of the HTTP server's lifetime."""
from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import time
from contextlib import ExitStack, contextmanager
from pathlib import Path

from harness.decompctl import CoordinatorBusy, coordinator_lock, utc_now
from harness.decompctl import in_build_vm
from harness.experiments import read_json
from tools.decomp_progress import atomic_json


def run_directory(root: Path, run_id: str) -> Path:
    return root / "build/GVJE08/harness/dashboard/runs" / run_id


def build_command(root: Path, record: dict) -> list[str]:
    if record['kind'] == 'factory' and record['options'].get('shared_workers'):
        return [sys.executable, '-u', '-m', 'harness.batch_session', '--root', str(root), '--run-id', record['id']]
    if record['kind'] == 'donor':
        return [sys.executable, '-u', '-m', 'harness.donor_session', '--root', str(root), '--run-id', record['id']]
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
        for key in ("remote_workers", "max_blocker_investigations", "blocker_timeout_seconds"):
            if key in options:
                command.extend(["--" + key.replace("_", "-"), str(options[key])])
        if options.get("shared_workers"):
            command.append("--shared-workers")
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


def failure_detail(log: str, root: Path | None = None) -> dict | None:
    """Recover a useful failure description from older, unstructured run logs."""
    failures = list(re.finditer(r"decompctl: integration failed for ([^:\n]+): ([^\n]+)", log))
    if not failures:
        # Worker JSON receipts point to archived provider events. Restrict reads
        # to this repository's artifact directory, including for old run logs.
        from harness.review_recovery import review_diagnostic
        decoder = json.JSONDecoder()
        for match in reversed(list(re.finditer(r"(?m)^\{", log))):
            try:
                entry, _ = decoder.raw_decode(log[match.start():])
            except ValueError:
                continue
            if not isinstance(entry, dict) or not entry.get("task"):
                continue
            if entry.get("failure"):
                return entry["failure"]
            if root is None or entry.get("status") not in {"blocked", "review_retry_pending"}:
                continue
            review = bool(entry.get("review"))
            saved = entry.get("review") or entry.get("result")
            if not isinstance(saved, str):
                continue
            receipt = Path(saved)
            if not receipt.is_absolute():
                receipt = root / receipt
            allowed = (root / "build/GVJE08/harness/artifacts").resolve()
            if not receipt.resolve().is_relative_to(allowed):
                continue
            events = receipt.with_name(receipt.name.replace(
                ".review.json" if review else ".result.json",
                ".review.events.jsonl" if review else ".events.jsonl"))
            if not events.resolve().is_relative_to(allowed):
                continue
            diagnostic = review_diagnostic(events)
            if diagnostic:
                return dict(task=entry["task"], stage="Review" if review else "Matching", message=diagnostic)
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


class BatchCancelled(Exception):
    pass


@contextmanager
def batch_admission(root: Path, record: dict):
    """Wait in dashboard submission order, then hold the real coordinator lock.

    Passing the acquired descriptor into decompctl closes the gap between seeing
    an idle coordinator and launching a child. External CLI runs use this same
    lock, so no agents or preflight work start while another coordinator owns it.
    """
    from harness.dashboard import Dashboard
    dashboard = Dashboard(root)
    stop = run_directory(root, record["id"]) / "stop"
    order = (record["created_at"], record["id"])
    while True:
        if stop.exists():
            raise BatchCancelled()
        earlier = any(
            r["kind"] in {"factory", "preflight"}
            and r["status"] in {"queued", "starting", "running"}
            and (r["created_at"], r["id"]) < order
            and not (r["status"] == "queued" and r["stop_requested"])
            for r in dashboard.runs()
        )
        from harness.region_handoff import ready_regions
        if not earlier and not ready_regions(root):
            with ExitStack() as stack:
                try:
                    descriptor = stack.enter_context(coordinator_lock(root))
                except CoordinatorBusy:
                    pass
                else:
                    if stop.exists():
                        raise BatchCancelled()
                    yield descriptor
                    return
        time.sleep(2)


def execute(root: Path, run_id: str) -> int:
    # Detached/direct SSH launches must find the same guest tools as vm_rpc.
    os.environ["PATH"] = str(Path.home() / ".local/bin") + os.pathsep + os.environ.get("PATH", "")
    directory = run_directory(root, run_id)
    path = directory / "run.json"
    record = read_json(path)
    if in_build_vm():
        record['boot_id'] = Path('/proc/sys/kernel/random/boot_id').read_text().strip()
    concurrent = record['kind']=='factory' and record['options'].get('shared_workers', False)
    if concurrent:
        record['concurrent'] = True
    record.update(pid=os.getpid(), status="queued" if record["kind"] == "factory" and not concurrent else "running")
    if (record["kind"] != "factory" or concurrent) and not record.get("resume_summary"):
        record["started_at"] = utc_now()
    atomic_json(path, record)
    cancelled = False
    with (directory / "output.log").open("ab", buffering=0) as log:
        try:
            with ExitStack() as stack:
                command = build_command(root, record)
                inherited = ()
                if record["kind"] == "factory" and not concurrent:
                    log.write(b"Batch queued. Waiting for earlier batches and the active coordinator; no agents started.\n")
                    descriptor = stack.enter_context(batch_admission(root, record))
                    inherited = (descriptor,)
                    command.extend(["--coordinator-fd", str(descriptor)])
                    record.update(status="running", started_at=utc_now())
                    atomic_json(path, record)
                    log.write(b"Coordinator available. Starting batch.\n")
                if concurrent:
                    log.write(b"Batch admitted to shared machine pool. Matching does not wait for another batch; canonical integration remains serialized.\n")
                result = subprocess.run(command, cwd=root, stdout=log, stderr=subprocess.STDOUT,
                                        pass_fds=inherited)
            code = result.returncode
        except BatchCancelled:
            cancelled = True
            code = 0
            log.write(b"Queued batch cancelled. No agents started.\n")
        except Exception as error:
            log.write(f"Could not run factory: {error}\n".encode())
            code = 1
    # Read only the tail; worker logs may be large.
    with (directory / "output.log").open("rb") as log:
        log.seek(max(0, (directory / "output.log").stat().st_size - 200000))
        output = log.read().decode(errors="replace")
        summary = final_summary(output)
    if cancelled:
        summary = {"final_check": "not started", "stopped": True,
                   "stop_reason": "cancelled before start", "dispatched": 0, "integrated_this_run": 0}
    if code and summary and not summary.get("failure"):
        summary["failure"] = failure_detail(output, root)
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
