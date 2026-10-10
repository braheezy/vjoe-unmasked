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


class Dashboard:
    def __init__(self, root: Path, *, remote: bool = False):
        self.root = root.resolve()
        self.token = secrets.token_urlsafe(32)
        self.lock = threading.RLock()
        self.cached = None
        self.cached_at = 0.0
        self.directory = self.root / "build/GVJE08/harness/dashboard"
        self.vm = BuildVM(self.root)
        self.remote = remote

    def runs(self) -> list[dict]:
        if self.remote:
            return self.vm.request("runs")
        result = []
        for path in (self.directory / "runs").glob("*/run.json"):
            record = read_json(path)
            if not record:
                continue
            if record.get("status") in {"starting", "running"}:
                pid = record.get("pid") or read_json(path.parent / "launch.json").get("pid")
                focused_pid = None
                if record.get("kind") == "focused":
                    pid_file = path.parent / "focused.pid"
                    if pid_file.exists():
                        focused_pid = int(pid_file.read_text().strip())
                age = (datetime.now(timezone.utc) - datetime.fromisoformat(record["created_at"])).total_seconds()
                boot_path = Path("/proc/sys/kernel/random/boot_id")
                rebooted = record.get("boot_id") and boot_path.exists() and record["boot_id"] != boot_path.read_text().strip()
                if rebooted or (pid and not process_exists(pid) and not process_exists(focused_pid)) or (not pid and age > 30):
                    record = {**record, "status": "interrupted"}
                    if record.get("kind") == "focused":
                        from harness.focused import recover
                        recover(self.root, record["id"], record["options"]["unit"], record["options"]["function"])
                        atomic_json(path, record)
            record["stop_requested"] = (path.parent / "stop").exists()
            if record.get("summary"):
                record["summary"] = current_run_summary(record["summary"])
                if record["status"] == "failed" and not record["summary"].get("failure"):
                    record["summary"]["failure"] = failure_detail(text_file(path.parent / "output.log", 60000, tail=True))
            if record.get("options", {}).get("weekly_remaining_min") is not None:
                record["weekly_budget"] = read_json(path.parent / "weekly-budget.json")
            pipeline = read_json(path.parent / "pipeline.json")
            if pipeline:
                record["pipeline"] = pipeline
            result.append(record)
        return sorted(result, key=lambda r: r["created_at"], reverse=True)[:30]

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
            return {**self.cached, "coordinator_busy": coordinator_busy(self.root),
                    "runs": self.runs(), "csrf_token": self.token, "updated_at": utc_now()}

    def remote_snapshot(self, *, fresh: bool = False) -> dict:
        error = None
        if fresh or self.cached is None or time.monotonic() - self.cached_at > 2:
            try:
                self.cached = self.vm.request("snapshot")
                self.cached_at = time.monotonic()
            except (ValueError, RuntimeError, OSError) as exception:
                error = str(exception)
        if error:
            snapshot = self.cached or {**project_snapshot(self.root, ledger_view=({}, [], [])), "runs": [], "progress_history": []}
            runs = [{**run, "status": "interrupted"} if run["status"] in {"starting", "running"} else run for run in snapshot["runs"]]
            return {**snapshot, "runs": runs, "coordinator_busy": False, "factory_available": False,
                    "factory_message": error, "execution": "vm", "csrf_token": self.token, "updated_at": utc_now()}
        return {**self.cached, "factory_available": True, "execution": "vm", "csrf_token": self.token, "updated_at": utc_now()}

    def active(self) -> bool:
        if self.remote:
            return self.vm.request("active")["active"]
        return any(r["status"] in {"starting", "running"} for r in self.runs()) or coordinator_busy(self.root)

    def start(self, body: dict) -> dict:
        if self.remote:
            self.vm.migrate_legacy()
            result = self.vm.request("start", body)
            self.cached = None
            return result
        with self.lock:
            kind = body.get("kind", "factory")
            runs = self.runs()
            live = [r for r in runs if r["status"] in {"starting", "running"}]
            if kind == "focused":
                if any(r["kind"] == "focused" for r in live):
                    raise Conflict("A dedicated attempt is already running; open its log or stop it first")
            elif any(r["kind"] != "focused" for r in live) or coordinator_busy(self.root):
                raise Conflict("A factory or setup check is already running")
            if kind not in {"factory", "preflight", "focused"}:
                raise ValueError("Unknown run type")
            options = {"workers": integer(body.get("workers", 2), "Workers", 1, 4),
                       "max_tasks": integer(body.get("max_tasks", 8), "Attempt budget", 1, 1000),
                       "max_attempts": integer(body.get("max_attempts", 3), "Attempts per function", 1, 20),
                       "agent_timeout_seconds": integer(body.get("agent_timeout_seconds", 900), "Worker time limit", 30, 7200),
                       "max_blocker_investigations": integer(body.get("max_blocker_investigations", 2), "Specialist sessions", 0, 20),
                       "blocker_timeout_seconds": integer(body.get("blocker_timeout_seconds", 1800), "Specialist time limit", 30, 7200),
                       "unit": body.get("unit") or None}
            if body.get("weekly_remaining_min") is not None:
                options["weekly_remaining_min"] = integer(
                    body["weekly_remaining_min"], "Weekly remaining limit", 0, 100,
                )
            available = {u["name"] for u in self.snapshot(fresh=True)["units"] if u["inventory_functions"]
                         and u["name"] != "redhot/snd_seq2"}
            if options["unit"] is not None and options["unit"] not in available:
                raise ValueError("Choose a supported ProDG C unit")
            if kind == "focused":
                from harness.agent_roles import load_role
                role = load_role(self.root, "decomp_focus")
                if not role.get("model"):
                    raise ValueError("Configure the dedicated model in .codex/agents/decomp_focus.toml")
                options.update(function=body.get("function"),
                    max_attempts=integer(body.get("max_attempts", 2), "Dedicated attempts", 1, 20),
                    agent_timeout_seconds=integer(body.get("agent_timeout_seconds", 1800), "Dedicated time limit", 30, 7200),
                    model=role.get("model"), reasoning_effort=role.get("model_reasoning_effort"))
                if not options["unit"] or not isinstance(options["function"], str):
                    raise ValueError("Choose a blocked function")
            run_id = uuid.uuid4().hex
            directory = run_directory(self.root, run_id)
            directory.mkdir(parents=True)
            record = {"id": run_id, "kind": kind, "options": options, "status": "starting", "created_at": utc_now()}
            if Path("/proc/sys/kernel/random/boot_id").exists():
                record.update(execution="vm", boot_id=Path("/proc/sys/kernel/random/boot_id").read_text().strip())
            if kind == "focused":
                from harness.focused import reserve
                reserve(self.root, run_id, options["unit"], options["function"])
            try:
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
                if kind == "focused":
                    from harness.focused import recover
                    recover(self.root, run_id, options["unit"], options["function"])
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
        return {**record, "log": current_run_log(text_file(run_directory(self.root, run_id) / "output.log", 60000, tail=True))}

    def stop(self, body: dict) -> dict:
        if self.remote:
            return self.vm.request("stop", body)
        with self.lock:
            record = self.get_run(body.get("id"))
            if record["kind"] not in {"factory", "focused"} or record["status"] not in {"starting", "running"}:
                raise Conflict("No active factory run to stop")
            (run_directory(self.root, record["id"]) / "stop").touch()
            return {"message": "Stop requested. The current batch and verification will finish first."}

    def mutate_queue(self, action: str, body: dict) -> dict:
        if self.remote:
            result = self.vm.request("mutate", {"action": action, "body": body})
            self.cached = None
            return result
        with self.lock:
            if action == "release":
                # A deferred review request does not change queue/source ownership
                # and can safely be written while a factory owns the coordinator.
                from harness.review_recovery import review_retry_available, queue_review_retry
                queue = Queue(default_db(self.root))
                try:
                    unit, name = body.get("unit"), body.get("function")
                    row = queue.get(unit, name)
                    if review_retry_available(self.root, row):
                        linked = queue.connection.execute("""
                            SELECT 1 FROM task_blockers l JOIN blockers b ON b.key = l.blocker_key
                            WHERE l.unit = ? AND l.function = ? AND b.status = 'open'
                        """, (unit, name)).fetchone()
                        if linked:
                            raise Conflict("Resolve this function's shared blocker before retrying review")
                        result = queue_review_retry(self.root, row)
                        self.cached = None
                        return result
                finally:
                    queue.close()
            if self.active():
                raise Conflict("Wait for the current run to finish before changing the queue")
            with coordinator_lock(self.root):
                queue = Queue(default_db(self.root))
                try:
                    if action == "sync":
                        result = {"discovered": queue.sync(self.root)}
                    elif action == "release":
                        unit, name = body.get("unit"), body.get("function")
                        task = next((f for f in self.snapshot(fresh=True)["functions"] if f["unit"] == unit and f["name"] == name), None)
                        if not task or task["status"] != "blocked" or not task["in_inventory"]:
                            raise ValueError("Only blocked inventory functions can be returned to the queue")
                        row = queue.get(unit, name)
                        if row["status"] != "blocked":
                            raise Conflict("Task status changed; refresh and try again")
                        open_keys = {b["key"] for b in queue.blockers() if b["status"] == "open"}
                        if open_keys & set(task["dependencies"]):
                            raise Conflict("Resolve this function's shared blockers first")
                        from harness.review_recovery import review_retry_available
                        if review_retry_available(self.root, row):
                            queue.retry_review(self.root, unit, name)
                            result = {"message": "Saved match queued for review; no new decomp attempt is needed"}
                        else:
                            queue.release(unit, name, reason="Released from local dashboard")
                            result = {"message": "Function returned to the queue"}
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
            elif parsed.path in {"/", "/index.html", "/app.js", "/layout.js", "/style.css"}:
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
            if not 0 < length <= 16384 or self.headers.get_content_type() != "application/json":
                raise ValueError("Expected a small JSON request")
            body = json.loads(self.rfile.read(length))
            if not isinstance(body, dict):
                raise ValueError("Expected a JSON object")
            actions = {"/api/run/start": self.app.start, "/api/run/stop": self.app.stop,
                       "/api/vm/start": lambda b: self.app.vm.change("up"),
                       "/api/vm/stop": lambda b: self.app.vm.change("down"),
                       "/api/queue/sync": lambda b: self.app.mutate_queue("sync", b),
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
