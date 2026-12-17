#!/usr/bin/env python3
"""Local dashboard. Standard library only; run with python3 harness/dashboard.py."""
from __future__ import annotations

import argparse
import fcntl
import gzip
import hmac
import json
import mimetypes
import os
import re
import secrets
import sqlite3
import subprocess
import sys
import threading
import time
import uuid
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlsplit

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from harness.dashboard_data import coordinator_busy, project_snapshot, task_detail, text_file
from harness.dashboard_runner import run_directory, failure_detail
from harness.dashboard_vm import BuildVM
from harness.decompctl import Queue, coordinator_lock, default_db, utc_now
from harness.experiments import read_json
from tools.decomp_progress import atomic_json

STATIC = Path(__file__).parent / "web"


class Conflict(ValueError):
    pass


def integer(value, name: str, low: int, high: int) -> int:
    if isinstance(value, bool) or not isinstance(value, int) or not low <= value <= high:
        raise ValueError(f"{name} must be an integer from {low} to {high}")
    return value


def current_run_summary(summary: dict) -> dict:
    """Historical blockers belong in history, not in a batch result."""
    result = dict(summary)
    if "blockers" in result:
        result["open_blocker_count"] = sum(b.get("status") == "open" for b in result.pop("blockers"))
    return result


def current_run_log(log: str) -> str:
    # Keep stored logs intact, but omit old blocker dumps from the displayed tail.
    decoder = json.JSONDecoder()
    for position in reversed([i for i, char in enumerate(log) if char == "{" and (i == 0 or log[i - 1] == "\n")]):
        try:
            summary, end = decoder.raw_decode(log[position:])
        except ValueError:
            continue
        if isinstance(summary, dict) and "final_check" in summary and "blockers" in summary:
            return log[:position] + json.dumps(current_run_summary(summary), indent=2) + log[position + end:]
    return log


def recover_interrupted(root, path):
    record = read_json(path)
    if record.get("status") not in {"queued", "starting", "running"}:
        return record
    record["status"] = "interrupted"
    if record.get("concurrent"):
        from harness.batch_session import recover
        recover(root, record)
    if record.get("kind") in {"focused", "submission"}:
        from harness.focused import recover
        recover(root, record["id"], record["options"]["unit"], record["options"].get("function"))
    atomic_json(path, record)
    return record


def process_exists(pid) -> bool:
    if not isinstance(pid, int) or pid <= 0:
        return False
    try:
        os.kill(pid, 0)
        return True
    except ProcessLookupError:
        return False
    except PermissionError:
        return True


def process_elapsed_seconds(pid):
    """Return Linux process runtime, which pauses while the VM is suspended."""
    stat_path = Path(f"/proc/{pid}/stat")
    uptime_path = Path("/proc/uptime")
    if not stat_path.exists() or not uptime_path.exists():
        return None
    try:
        # comm is parenthesized and may contain spaces or ')'; fields after the
        # last ')' begin at proc stat field 3. starttime is field 22 (index 19).
        fields = stat_path.read_text().rsplit(")", 1)[1].split()
        start_ticks = int(fields[19])
        uptime = float(uptime_path.read_text().split()[0])
        return max(0, int(uptime - start_ticks / os.sysconf("SC_CLK_TCK")))
    except (OSError, ValueError, IndexError):
        return None


class Dashboard:
    def __init__(self, root: Path, *, remote: bool = False):
        self.root = root.resolve()
        self.token = secrets.token_urlsafe(32)
        self.lock = threading.RLock()
        self.cached = None
        self.cached_at = 0.0
        self.remote_snapshot_lock = threading.Lock()
        self.sleep_guard_lock = threading.Lock()
        self.sleep_guard = None
        self.directory = self.root / "build/GVJE08/harness/dashboard"
        self.vm = BuildVM(self.root)
        self.defer_recovery = False
        self.remote = remote
        self.analytics_cached = None
        self.analytics_cached_at = 0.0
        self.runner_route_lock = threading.Lock()
        self.runner_route_active = False
        self.runner_route_checked_at = None

    def ensure_base_runner_route(self, snapshot: dict) -> bool:
        """Repair the Mac→Lima→Base SSH route when the runner heartbeat expires."""
        runners = snapshot.get("runner_pool", {}).get("runners", [])
        base = next((runner for runner in runners if runner.get("id") == "base"), None)
        if not base or base.get("online"):
            return False
        now = time.monotonic()
        with self.runner_route_lock:
            if self.runner_route_active or (self.runner_route_checked_at is not None
                                            and now - self.runner_route_checked_at < 60):
                return self.runner_route_active
            self.runner_route_active = True
            self.runner_route_checked_at = now

        def reconnect():
            log_path = self.directory / "runner-route.log"
            try:
                result = subprocess.run([str(self.root / "runner-local/base-connect.sh")],
                    cwd=self.root, capture_output=True, text=True, timeout=60, check=False)
                detail = result.stdout + result.stderr
                if result.returncode:
                    detail += f"\nBase route reconnect exited {result.returncode}.\n"
                else:
                    detail += "\nBase route reconnect succeeded.\n"
                log_path.parent.mkdir(parents=True, exist_ok=True)
                log_path.write_text(detail[-12000:])
            except (OSError, subprocess.SubprocessError) as error:
                log_path.parent.mkdir(parents=True, exist_ok=True)
                log_path.write_text(f"Base route reconnect failed: {error}\n")
            finally:
                with self.runner_route_lock:
                    self.runner_route_active = False

        threading.Thread(target=reconnect, name="base-runner-route", daemon=True).start()
        return True

    def update_host_sleep_guard(self, active: bool) -> bool:
        """Keep macOS awake only while dashboard-managed factory work is active."""
        if not self.remote or sys.platform != "darwin" or not Path("/usr/bin/caffeinate").exists():
            return False
        with self.sleep_guard_lock:
            if active:
                if self.sleep_guard is None or self.sleep_guard.poll() is not None:
                    try:
                        self.sleep_guard = subprocess.Popen(
                            # `-i` alone still allows periodic macOS maintenance
                            # sleep, which suspends Lima and lets remote runner
                            # leases expire. `-s` prevents system sleep while
                            # the dashboard owns active factory work (on AC).
                            ["/usr/bin/caffeinate", "-i", "-s", "-w", str(os.getpid())],
                            stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL, start_new_session=True)
                    except OSError:
                        self.sleep_guard = None
                return self.sleep_guard is not None and self.sleep_guard.poll() is None
            if self.sleep_guard is not None:
                if self.sleep_guard.poll() is None:
                    self.sleep_guard.terminate()
                    try:
                        self.sleep_guard.wait(timeout=2)
                    except subprocess.TimeoutExpired:
                        self.sleep_guard.kill()
                        self.sleep_guard.wait()
                self.sleep_guard = None
            return False

    def analytics(self) -> dict:
        # Deliberately separate from the three-second inventory poll. All saved
        # runs are included, rather than the recent-run list's thirty-row cap.
        with self.lock:
            if self.analytics_cached is None or time.monotonic() - self.analytics_cached_at > 30:
                from harness.analytics import history_snapshot
                self.analytics_cached = self.vm.request("analytics") if self.remote else history_snapshot(self.root)
                self.analytics_cached_at = time.monotonic()
            return self.analytics_cached

    def health(self) -> dict:
        if self.remote:
            return self.vm.request('health')
        from harness.factory_health import health_snapshot
        return health_snapshot(self.root)

    def usage(self) -> dict:
        if self.remote:
            return self.vm.request('usage')
        from harness.weekly_budget import subscription_snapshot
        return subscription_snapshot(self.root)

    def runs(self) -> list[dict]:
        if self.remote:
            return self.vm.request("runs")
        result = []
        for path in (self.directory / "runs").glob("*/run.json"):
            record = read_json(path)
            if not record:
                continue
            if record.get("status") in {"queued", "starting", "running"}:
                pid = record.get("pid") or read_json(path.parent / "launch.json").get("pid")
                focused_pid = None
                if record.get("kind") in {"focused", "submission", "region", "donor"} or record.get('concurrent'):
                    pid_file = path.parent / ('batch.pid' if record.get('concurrent') else
                        "focused.pid" if record["kind"] in {"focused", "submission"} else f'{record["kind"]}.pid')
                    if pid_file.exists():
                        focused_pid = int(pid_file.read_text().strip())
                age = (datetime.now(timezone.utc) - datetime.fromisoformat(record["created_at"])).total_seconds()
                boot_path = Path("/proc/sys/kernel/random/boot_id")
                rebooted = record.get("boot_id") and boot_path.exists() and record["boot_id"] != boot_path.read_text().strip()
                if rebooted or (pid and not process_exists(pid) and not process_exists(focused_pid)) or (not pid and age > 30):
                    if self.defer_recovery:
                        with (path.parent / "recovery.lock").open("a+") as lock:
                            try:
                                fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
                            except BlockingIOError:
                                pass
                            else:
                                with (path.parent / "recovery.log").open("a") as log:
                                    subprocess.Popen(
                                        [sys.executable, "-m", "harness.dashboard_recovery", str(path)],
                                        cwd=self.root, stdin=subprocess.DEVNULL, stdout=log, stderr=log,
                                        start_new_session=True, pass_fds=(lock.fileno(),))
                        record = {**record, "status": "interrupted"}
                    else:
                        with (path.parent / "recovery.lock").open("a+") as lock:
                            fcntl.flock(lock, fcntl.LOCK_EX)
                            record = recover_interrupted(self.root, path)
                elif pid:
                    record["active_elapsed_seconds"] = process_elapsed_seconds(pid)
            record["stop_requested"] = (path.parent / "stop").exists()
            if record.get("summary"):
                record["summary"] = current_run_summary(record["summary"])
                if record["status"] == "failed" and not record["summary"].get("failure"):
                    record["summary"]["failure"] = failure_detail(text_file(path.parent / "output.log", 60000, tail=True), self.root)
            if record.get("options", {}).get("weekly_remaining_min") is not None:
                record["weekly_budget"] = read_json(path.parent / "weekly-budget.json")
            pipeline = read_json(path.parent / "pipeline.json")
            if record.get('kind') == 'donor' and record.get('options',{}).get('discovery') and record['status'] in {'starting','running'}:
                from harness.sdk_discovery import scan_activity
                donors = record['options'].get('donor_snapshots') or {'mkdd':record['options'].get('donor_snapshot')}
                pipeline['sdk_scan'] = {**pipeline.get('sdk_scan',{}), **scan_activity(self.root,path.parent,len(donors),record['options'].get('library_family','sdk'))}
            if pipeline:
                record["pipeline"] = pipeline
            result.append(record)
        ordered = sorted(result, key=lambda r: (r["created_at"], r["id"]), reverse=True)
        queued = [r for r in reversed(ordered) if r["status"] == "queued" and not r["stop_requested"]]
        for position, record in enumerate(queued, 1):
            record["queue_position"] = position
        # Pending batches must stay visible even when more than 30 runs exist.
        recent = {r["id"] for r in ordered[:30]}
        return [r for r in ordered if r["id"] in recent or r["status"] in {"queued", "starting", "running"}]

    def configure_pool(self, body: dict) -> dict:
        if self.remote:
            result = self.vm.request("pool", body)
            self.cached = None
            return result
        from harness.runner_broker import Store, describe
        local = integer(body.get('local_workers'), 'Lima workers', 0, 4)
        requested = body.get('runners', {})
        if not isinstance(requested, dict):
            raise ValueError('Expected machine capacities')
        existing = {r['id']: r for r in describe(self.root)['runners']}
        limits = {}
        for name, value in requested.items():
            if name not in existing or existing[name]['kind'] != 'match':
                raise ValueError('Unknown matching machine: ' + str(name))
            limits[name] = integer(value, 'Machine workers', 0, 32)
        with self.lock:
            store = Store(self.root)
            try:
                with store.db:
                    for name, value in limits.items():
                        store.db.execute('INSERT INTO runner_limits VALUES (?,?) '
                            'ON CONFLICT(id) DO UPDATE SET capacity=excluded.capacity', (name, value))
                    atomic_json(self.root / 'build/GVJE08/harness/worker-pool.json',
                                {'local_workers': local})
            finally:
                store.close()
        return describe(self.root)

    def snapshot(self, *, fresh: bool = False) -> dict:
        with self.lock:
            if self.remote:
                return self.remote_snapshot(fresh=fresh)
            if fresh or self.cached is None or time.monotonic() - self.cached_at > 2:
                snapshot = project_snapshot(self.root)
                history_path = self.directory / "progress.json"
                history = read_json(history_path).get("points", [])
                point = {k: snapshot["totals"][k] for k in ("registered_bytes", "code_bytes", "registered_functions", "source_percent")}
                if not history or any(history[-1].get(k) != v for k, v in point.items()):
                    history.append({**point, "at": utc_now()})
                    atomic_json(history_path, {"points": history[-500:]})
                snapshot["progress_history"] = history[-500:]
                self.cached = snapshot
                self.cached_at = time.monotonic()
            from harness.donor_sources import describe
            from harness.runner_broker import describe as describe_runners
            return {**self.cached, "donor": describe(self.root, local_checkout=False), "coordinator_busy": coordinator_busy(self.root),
                    "runner_pool": describe_runners(self.root),
                    "runs": self.runs(), "csrf_token": self.token, "updated_at": utc_now()}

    def remote_snapshot(self, *, fresh: bool = False) -> dict:
        from harness.donor_sources import describe
        error = None
        if fresh or self.cached is None or time.monotonic() - self.cached_at > 15:
            with self.remote_snapshot_lock:
                if fresh or self.cached is None or time.monotonic() - self.cached_at > 15:
                    try:
                        self.cached = self.vm.request("snapshot")
                        self.cached_at = time.monotonic()
                    except (ValueError, RuntimeError, OSError) as exception:
                        error = str(exception)
        if error:
            if self.cached is not None:
                active = self.cached.get("coordinator_busy", False) or any(
                    run.get("status") in {"queued", "starting", "running"}
                    for run in self.cached.get("runs", []))
                sleep_guard = self.update_host_sleep_guard(active)
                return {**self.cached, "donor": describe(self.root), "snapshot_stale": True,
                        "snapshot_error": error, "factory_available": True, "execution": "vm",
                        "host_sleep_guard_active": sleep_guard,
                        "csrf_token": self.token, "updated_at": utc_now()}
            snapshot = {**project_snapshot(self.root, ledger_view=({}, [], [])), "runs": [], "progress_history": []}
            self.update_host_sleep_guard(False)
            return {**snapshot, "donor": describe(self.root), "coordinator_busy": False,
                    "factory_available": False, "factory_message": error, "execution": "vm",
                    "csrf_token": self.token, "updated_at": utc_now()}
        reconnecting = self.ensure_base_runner_route(self.cached)
        runners = self.cached.get("runner_pool", {}).get("runners", [])
        route_log = text_file(self.directory / "runner-route.log", 4000, tail=True)
        route_error = next((line.strip() for line in reversed(route_log.splitlines())
                            if line.startswith("ssh:") or "reconnect failed:" in line.lower()), None)
        self.cached = {**self.cached, "runner_pool": {**self.cached.get("runner_pool", {}),
            "runners": [{**runner,
                **({"reconnecting": True} if reconnecting and runner.get("id") == "base" else {}),
                **({"connection_error": route_error} if runner.get("id") == "base"
                   and not runner.get("online") and not reconnecting and route_error else {})}
                for runner in runners]}}
        active = self.cached.get("coordinator_busy", False) or any(
            run.get("status") in {"queued", "starting", "running"}
            for run in self.cached.get("runs", []))
        sleep_guard = self.update_host_sleep_guard(active)
        return {**self.cached, "donor": describe(self.root), "factory_available": True, "execution": "vm",
                "host_sleep_guard_active": sleep_guard, "csrf_token": self.token, "updated_at": utc_now()}

    def active(self) -> bool:
        if self.remote:
            return self.vm.request("active")["active"]
        return any(r["status"] in {"queued", "starting", "running"} for r in self.runs()) or coordinator_busy(self.root)

    def start(self, body: dict) -> dict:
        if self.remote:
            self.vm.migrate_legacy()
            if body.get("kind") == "donor":
                from harness.donor_sources import donor_units, discovery_units, snapshots
                saved = body.get('mode') == 'verified_import'
                if body.get('unit') not in (discovery_units(self.root) if body.get('mode') == 'scan' else donor_units(self.root)) and not ((body.get('mode') == 'scan' or saved) and not body.get('unit')):
                    raise ValueError('Select a supported Dolphin SDK module on the code map')
                if not saved:
                    family='runtime' if (body.get('unit') or '').startswith('runtime/') else 'sdk'
                    body = {**body, "donor_snapshots": snapshots(self.root,family), 'library_family':family}
            result = self.vm.request("start", body)
            self.cached = None
            self.update_host_sleep_guard(True)
            return result
        with self.lock:
            kind = body.get("kind", "factory")
            runs = self.runs()
            live = [r for r in runs if r["status"] in {"queued", "starting", "running"}]
            if kind in {"factory", "submission"}:
                # Batches wait for coordinator admission in their detached runner.
                # Reservation below rejects only competing work on this function.
                pass
            elif kind == "donor":
                family='runtime' if (body.get('unit') or '').startswith('runtime/') else 'sdk'
                if any(r["kind"] == "donor" and r.get('options',{}).get('library_family','sdk')==family and bool(r.get("options", {}).get("discovery")) == (body.get("mode") == "scan") for r in live):
                    raise Conflict("An SDK session of this type is already active; open its log first")
            elif kind == "focused":
                # Canonical task reservations below reject overlapping targets.
                # Independent sessions use private ledgers and serial integration.
                pass
            elif kind == "region":
                if any(r["kind"] == "region" for r in live):
                    raise Conflict("A region researcher is already running; open its log first")
                if any(r["kind"] == "preflight" for r in live):
                    raise Conflict("Wait for the setup check before starting region research")
            elif any(r["kind"] not in {"focused", "submission", "region", "donor"} for r in live) or coordinator_busy(self.root):
                raise Conflict("A factory or setup check is already running")
            if kind not in {"factory", "preflight", "focused", "submission", "region", "donor"}:
                raise ValueError("Unknown run type")
            options = {"workers": integer(body.get("workers", 2), "Workers", 1, 4),
                       "remote_workers": integer(body.get("remote_workers", -1), "Remote workers", -1, 32),
                       "max_tasks": integer(body.get("max_tasks", 8), "Attempt budget", 1, 1000),
                       "max_attempts": integer(body.get("max_attempts", 3), "Attempts per function", 1, 20),
                       "agent_timeout_seconds": integer(body.get("agent_timeout_seconds", 900), "Worker time limit", 30, 14400 if kind == "region" else 7200),
                       "max_blocker_investigations": integer(body.get("max_blocker_investigations", 2), "Specialist sessions", 0, 20),
                       "blocker_timeout_seconds": integer(body.get("blocker_timeout_seconds", 1800), "Specialist time limit", 30, 7200),
                       "unit": body.get("unit") or None}
            if not isinstance(body.get('shared_workers', False), bool):
                raise ValueError('Shared machine selection must be boolean')
            options['shared_workers'] = body.get('shared_workers', False)
            if body.get("weekly_remaining_min") is not None:
                options["weekly_remaining_min"] = integer(
                    body["weekly_remaining_min"], "Weekly remaining limit", 0, 100,
                )
            if kind not in {'submission', 'donor'}:
                available = {u["name"] for u in self.snapshot(fresh=True)["units"] if u["inventory_functions"]}
                if kind != "region" and options["unit"] is not None and options["unit"] not in available:
                    raise ValueError("Choose a supported C unit")
            if kind == "donor":
                from harness.donor_sources import donor_units, discovery_units
                from harness.agent_roles import load_role
                discovery = body.get('mode') == 'scan'
                saved = body.get('mode') == 'verified_import'
                if options['unit'] not in (discovery_units(self.root) if discovery else donor_units(self.root)) and not ((discovery or saved) and options['unit'] is None):
                    raise ValueError('Choose an SDK unit with an assigned CodeWarrior profile')
                from harness.donor_sources import DONORS
                identities = body.get('donor_snapshots') or {'mkdd': body.get('donor_snapshot')}
                if saved:
                    from harness.donor_fast import saved_scan
                    original, _, _ = saved_scan(self.root, body.get('scan_run_id'))
                    identities = read_json(original/'run.json')['options']['donor_snapshots']
                    options['scan_run_id'] = body['scan_run_id']
                if not isinstance(identities, dict) or not identities or set(identities) - DONORS.keys():
                    raise ValueError('Choose supported SDK donor snapshots')
                for donor, identity in identities.items():
                    if not isinstance(identity, str) or not re.fullmatch('[a-f0-9]{64}', identity):
                        raise ValueError('Start SDK imports from the host dashboard to snapshot the local checkouts')
                    if not (self.root/'scratch/donor-snapshots'/identity/'snapshot.json').is_file():
                        raise ValueError(f'The {donor} snapshot is unavailable in the VM')
                mode = body.get('mode', 'import')
                if mode not in {'scan', 'import', 'verified_import'}:
                    raise ValueError('Choose scan or import mode')
                role = {} if discovery or saved else load_role(self.root, 'donor_importer')
                options.update(donor_snapshots=identities, mode=mode, discovery=discovery,
                               library_family='runtime' if (options['unit'] or '').startswith('runtime/') else 'sdk',
                               max_functions=integer(body.get('max_functions', 8), 'Import limit', 1, 32),
                               agent_timeout_seconds=integer(body.get('agent_timeout_seconds', 1200), 'Shared import time limit', 60, 3600),
                               model=role.get('model'), reasoning_effort=role.get('model_reasoning_effort'))
            if kind == "submission":
                from harness.submission import validate_input
                submitted = validate_input(body)
                options['function'] = body.get('function')
                if not isinstance(options['unit'], str) or not options['unit'] or not isinstance(options['function'], str):
                    raise ValueError('Choose an unfinished function')
                from tools.function_manifest import load_function_replacements
                registered = any(e.unit == options['unit'] and e.name == options['function']
                    for e in load_function_replacements(self.root/'config/GVJE08/functions.json'))
                if registered:
                    raise ValueError('Choose an unfinished supported C inventory function')
            if kind == "focused":
                from harness.agent_roles import load_role
                role = load_role(self.root, "decomp_focus")
                if not role.get("model"):
                    raise ValueError("Configure the dedicated model in .codex/agents/decomp_focus.toml")
                scope = body.get("scope", "function")
                if scope not in {"function", "unit"}:
                    raise ValueError("Choose function or unit dedicated scope")
                options.update(scope=scope, function=body.get("function") if scope == "function" else None,
                    max_attempts=integer(body.get("max_attempts", 2), "Dedicated attempts", 1, 20),
                    agent_timeout_seconds=integer(body.get("agent_timeout_seconds", 1800), "Dedicated time limit", 30, 7200),
                    model=role.get("model"), reasoning_effort=role.get("model_reasoning_effort"))
                if not options["unit"] or (scope == "function" and not isinstance(options["function"], str)):
                    raise ValueError("Choose a blocked function")
            if kind == "region":
                from harness.regions import scope
                from harness.agent_roles import load_role
                scope(self.root, options["unit"])
                role = load_role(self.root,"region_researcher")
                if not role.get("model"):
                    raise ValueError("Configure the region model in .codex/agents/region_researcher.toml")
                options.update(agent_timeout_seconds=integer(body.get("agent_timeout_seconds",3600),
                    "Region research time limit",60,14400),model=role.get("model"),
                    reasoning_effort=role.get("model_reasoning_effort"))
            run_id = uuid.uuid4().hex
            directory = run_directory(self.root, run_id)
            directory.mkdir(parents=True)
            record = {"id": run_id, "kind": kind, "options": options,
                      "status": "queued" if kind == "factory" else "starting",
                      "created_at": datetime.now(timezone.utc).isoformat(timespec="microseconds")}
            if Path("/proc/sys/kernel/random/boot_id").exists():
                record.update(execution="vm", boot_id=Path("/proc/sys/kernel/random/boot_id").read_text().strip())
            if kind == "focused":
                from harness.focused import reserve
                try:
                    functions = reserve(self.root, run_id, options["unit"], options.get("function"))
                except ValueError as error:
                    directory.rmdir()
                    raise Conflict(str(error)) from error
                if options["scope"] == "unit":
                    options["functions"] = functions
            if kind == 'submission':
                from harness.submission import reserve
                reserve(self.root, run_id, options['unit'], options['function'])
            try:
                if kind == 'submission':
                    (directory/'submission.c').write_text(submitted['source'])
                    (directory/'context.h').write_text(submitted['context'])
                atomic_json(directory / "run.json", record)
                with (directory / "output.log").open("ab") as log:
                    child = subprocess.Popen(
                        [sys.executable, "-u", "-m", "harness.dashboard_runner", "--root", str(self.root), "--run-id", run_id],
                        cwd=self.root, stdout=log, stderr=subprocess.STDOUT, start_new_session=True,
                    )
                # The runner is the only subsequent writer of run.json.
                atomic_json(directory / "launch.json", {"pid": child.pid})
                threading.Thread(target=child.wait, daemon=True).start()
            except OSError as error:
                if kind in {"focused", "submission"}:
                    from harness.focused import recover
                    recover(self.root, run_id, options["unit"], options.get("function"))
                record.update(status="failed", error=str(error), ended_at=utc_now())
                atomic_json(directory / "run.json", record)
                raise
            return record

    def get_run(self, run_id: str) -> dict:
        if self.remote:
            return self.vm.request("run", {"id": run_id})
        if not isinstance(run_id, str) or not re.fullmatch(r"[a-f0-9]{32}", run_id):
            raise ValueError("Invalid run ID")
        record = next((r for r in self.runs() if r["id"] == run_id), None)
        if record is None:
            raise ValueError("Run not found")
        directory = run_directory(self.root, run_id)
        detail = {**record, "log": current_run_log(text_file(directory / "output.log", 60000, tail=True))}
        if record['kind'] == 'submission':
            detail['byte_check'] = read_json(directory/'byte-check.json')
        if record['kind'] == 'donor':
            detail['donor_scan'] = read_json(directory/'scan.json')
            if record.get('options',{}).get('discovery') and not detail['donor_scan']:
                from harness.sdk_discovery import progress
                from harness.donor_sources import discovery_units
                units = [record['options']['unit']] if record['options'].get('unit') else [u for u in discovery_units(self.root) if u.startswith('runtime/' if record['options'].get('library_family')=='runtime' else 'dolphin/')]
                detail['donor_scan'] = progress(directory,units)
            detail['donor_result'] = read_json(directory/'import.json')
            detail['donor_review'] = read_json(directory/'review.json')
            detail['donor_imported'] = read_json(directory.with_name(directory.name+'-names')/'imported.json') or read_json(directory/'imported.json')
            phase = read_json(directory/'pipeline.json').get('stage')
            if phase in {'adapting donor C', 'reviewing donor imports', 'reviewing verified SDK C'}:
                events = 'import.events.jsonl' if phase == 'adapting donor C' else 'review.events.jsonl'
                detail['log'] += '\n' + events + '\n' + text_file(directory/events, 16000, tail=True)
        if record["kind"] == "region":
            slug = record["options"]["unit"].replace("/", "_") + "-" + run_id[:8]
            report = self.root / "research/regions" / slug / "report.md"
            if not report.exists():
                report = directory / "workspace/research/regions" / slug / "report.md"
            phase = read_json(directory/"pipeline.json").get("stage")
            if phase in {"researching region", "reviewing region proposal"}:
                events = "research.events.jsonl" if phase == "researching region" else "review.events.jsonl"
                detail["log"] += "\n" + events + "\n" + text_file(directory/events,16000,tail=True)
            detail.update(report=text_file(report,60000),proposal=read_json(directory/"proposal.json"),
                          region_review=read_json(directory/"review.json"))
        return detail

    def stop(self, body: dict) -> dict:
        if self.remote:
            return self.vm.request("stop", body)
        with self.lock:
            record = self.get_run(body.get("id"))
            if record["kind"] not in {"factory", "focused", "submission", "region", "donor"} or record["status"] not in {"queued", "starting", "running"}:
                raise Conflict("No active factory run to stop")
            (run_directory(self.root, record["id"]) / "stop").touch()
            if record["status"] == "queued":
                return {"message": "Cancellation requested. A waiting batch exits without starting agents."}
            if record['kind'] == 'donor':
                return {'message': 'Stop requested. The current phase will finish; candidates are preserved before integration.'}
            return {"message": "Stop requested. The current research phase will finish; its proposal is preserved."
                    if record["kind"] == "region" else "Stop requested. The current batch and verification will finish first."}

    def mutate_queue(self, action: str, body: dict) -> dict:
        if self.remote:
            result = self.vm.request("mutate", {"action": action, "body": body})
            self.cached = None
            return result
        with self.lock:
            if action in {"retain-assembly", "reopen-assembly"}:
                from harness.retained_assembly import change
                from harness.source_lock import source_lock
                with source_lock(self.root):
                    queue = Queue(default_db(self.root))
                    try:
                        result = change(self.root, queue, unit=body.get('unit'), function=body.get('function'), reason=body.get('reason',''), evidence=body.get('evidence',''), reopen=action == 'reopen-assembly')
                    finally:
                        queue.close()
                self.cached = None
                return result
            if action == "release":
                from harness.review_recovery import review_retry_available, queue_review_retry
                from harness.source_lock import source_lock
                # Release only this blocked task. Source locking and an immediate
                # transaction protect it against concurrent reservations/integration.
                with source_lock(self.root):
                    task = next((f for f in self.snapshot(fresh=True)["functions"]
                                 if f["unit"] == body.get("unit") and f["name"] == body.get("function")), None)
                    if not task or task["status"] != "blocked" or not task["in_inventory"]:
                        raise Conflict("Only blocked inventory functions can be returned to the queue; refresh this function")
                    queue = Queue(default_db(self.root))
                    try:
                        with queue.connection:
                            queue.connection.execute("BEGIN IMMEDIATE")
                            unit, name = task["unit"], task["name"]
                            row = queue.get(unit, name)
                            if row["status"] != "blocked" or row["focused_run_id"]:
                                raise Conflict("This function is already assigned or its status changed; refresh it")
                            linked = queue.connection.execute("""
                                SELECT 1 FROM task_blockers l JOIN blockers b ON b.key = l.blocker_key
                                WHERE l.unit = ? AND l.function = ? AND b.status = 'open'
                            """, (unit, name)).fetchone()
                            if linked:
                                raise Conflict("Resolve this function's shared blockers before returning it to the queue")
                            if review_retry_available(self.root, row):
                                result = queue_review_retry(self.root, row)
                            else:
                                queue.release(unit, name, reason="Released from local dashboard")
                                result = {"message": "Function returned to the queue with its saved candidate and attempt history"}
                    finally:
                        queue.close()
                self.cached = None
                return result
            if self.active():
                raise Conflict("Wait for the current run to finish before changing the queue")
            with coordinator_lock(self.root):
                queue = Queue(default_db(self.root))
                try:
                    if action == "sync":
                        result = {"discovered": queue.sync(self.root)}
                    elif action == "resolve":
                        key, evidence = body.get("key"), body.get("evidence")
                        if not isinstance(key, str) or not isinstance(evidence, str) or not evidence.strip():
                            raise ValueError("A blocker key and resolution evidence are required")
                        result = {"released": queue.resolve_blocker(key, evidence)}
                    elif action == "investigate":
                        from harness.blockers import retry_investigation
                        key = body.get("key")
                        if not isinstance(key, str) or not key.strip():
                            raise ValueError("A blocker key is required")
                        result = retry_investigation(queue, key)
                    else:
                        raise ValueError("Unknown action")
                finally:
                    queue.close()
                self.cached = None
                return result


class Handler(BaseHTTPRequestHandler):
    server_version = "VJoeFactory/1"

    @property
    def app(self) -> Dashboard:
        return self.server.app

    def send(self, status: int, content: bytes, mime: str = "application/json") -> None:
        compressed = len(content) > 1024 and "gzip" in self.headers.get("Accept-Encoding", "")
        if compressed:
            content = gzip.compress(content, compresslevel=3)
        self.send_response(status)
        self.send_header("Content-Type", mime + "; charset=utf-8")
        self.send_header("Content-Length", str(len(content)))
        self.send_header("Vary", "Accept-Encoding")
        if compressed:
            self.send_header("Content-Encoding", "gzip")
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Content-Security-Policy", "default-src 'self'; script-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; frame-ancestors 'none'; base-uri 'none'; form-action 'self'")
        self.end_headers()
        self.wfile.write(content)

    def json(self, value: dict, status: int = 200) -> None:
        self.send(status, json.dumps(value).encode())

    def valid_host(self) -> bool:
        return self.headers.get("Host") in {f"127.0.0.1:{self.server.server_port}", f"localhost:{self.server.server_port}"}

    def do_GET(self):
        if not self.valid_host():
            self.json({"error": "Use the local dashboard address"}, 403)
            return
        parsed = urlsplit(self.path)
        query = parse_qs(parsed.query)
        try:
            if parsed.path == "/api/state":
                self.json(self.app.snapshot())
            elif parsed.path == "/api/analytics":
                self.json(self.app.analytics())
            elif parsed.path == "/api/health":
                self.json(self.app.health())
            elif parsed.path == "/api/usage":
                self.json(self.app.usage())
            elif parsed.path == "/api/vm":
                self.json(self.app.vm.state())
            elif parsed.path == "/api/task":
                body = {"unit": query.get("unit", [""])[0], "function": query.get("function", [""])[0]}
                self.json(self.app.vm.request("task", body) if self.app.remote else task_detail(self.app.root, body["unit"], body["function"]))
            elif parsed.path == "/api/run":
                self.json(self.app.get_run(query.get("id", [""])[0]))
            elif parsed.path == "/api/blocker":
                from harness.dashboard_data import blocker_detail
                body = {"key": query.get("key", [""])[0]}
                self.json(self.app.vm.request("blocker", body) if self.app.remote
                          else blocker_detail(self.app.root, body["key"]))
            elif parsed.path in {"/", "/index.html", "/app.js", "/layout.js", "/analytics.js", "/observatory.js", "/factory-health.js", "/sdk-status.js", "/favicon.svg", "/style.css"}:
                path = STATIC / ("index.html" if parsed.path == "/" else parsed.path[1:])
                self.send(200, path.read_bytes(), mimetypes.guess_type(path.name)[0] or "text/plain")
            else:
                self.json({"error": "Not found"}, 404)
        except ValueError as error:
            self.json({"error": str(error)}, 400)
        except RuntimeError as error:
            self.json({"error": str(error)}, 409)
        except (OSError, sqlite3.Error) as error:
            self.json({"error": f"Could not read factory state: {error}"}, 500)

    def do_POST(self):
        origin = self.headers.get("Origin")
        if (not self.valid_host() or (origin and origin != f"http://{self.headers.get('Host')}")
                or not hmac.compare_digest(self.headers.get("X-Factory-Token", ""), self.app.token)):
            self.json({"error": "Reload the local dashboard before making changes"}, 403)
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            limit = 2_500_000 if urlsplit(self.path).path == '/api/run/start' else 16384
            if not 0 < length <= limit or self.headers.get_content_type() != "application/json":
                raise ValueError("Expected a bounded JSON request")
            body = json.loads(self.rfile.read(length))
            if not isinstance(body, dict):
                raise ValueError("Expected a JSON object")
            actions = {"/api/run/start": self.app.start, "/api/run/stop": self.app.stop,
                       "/api/pool": self.app.configure_pool,
                       "/api/vm/start": lambda b: self.app.vm.change("up"),
                       "/api/vm/stop": lambda b: self.app.vm.change("down"),
                       "/api/queue/sync": lambda b: self.app.mutate_queue("sync", b),
                       "/api/task/retain-assembly": lambda b: self.app.mutate_queue("retain-assembly", b),
                       "/api/task/reopen-assembly": lambda b: self.app.mutate_queue("reopen-assembly", b),
                       "/api/task/release": lambda b: self.app.mutate_queue("release", b),
                       "/api/blocker/investigate": lambda b: self.app.mutate_queue("investigate", b),
                       "/api/blocker/resolve": lambda b: self.app.mutate_queue("resolve", b)}
            action = actions.get(urlsplit(self.path).path)
            if not action:
                self.json({"error": "Not found"}, 404)
                return
            self.json(action(body))
        except (Conflict, RuntimeError) as error:
            self.json({"error": str(error)}, 409)
        except (ValueError, TypeError) as error:
            self.json({"error": str(error)}, 400)
        except (OSError, sqlite3.Error) as error:
            self.json({"error": str(error)}, 500)

    def log_message(self, format, *args):
        if args and str(args[1] if len(args) > 1 else "").startswith(("4", "5")):
            super().log_message(format, *args)


def make_server(root: Path, port: int = 8765, *, remote: bool = False) -> ThreadingHTTPServer:
    server = ThreadingHTTPServer(("127.0.0.1", port), Handler)
    server.daemon_threads = True
    server.app = Dashboard(root, remote=remote)
    return server


def main():
    parser = argparse.ArgumentParser(description="Run the local Viewtiful Joe factory dashboard.")
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--port", type=int, default=8765)
    args = parser.parse_args()
    root = args.root.resolve()
    directory = root / "build/GVJE08/harness/dashboard"
    directory.mkdir(parents=True, exist_ok=True)
    with (directory / "server.lock").open("a+") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            raise SystemExit("A dashboard is already serving this repository")
        server = make_server(root, args.port, remote=True)
        print(f"Factory dashboard: http://127.0.0.1:{server.server_port}", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
        finally:
            server.server_close()


if __name__ == "__main__":
    main()
