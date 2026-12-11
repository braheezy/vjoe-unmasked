"""Local Lima status and background power controls for the dashboard."""
from __future__ import annotations

import json
import os
import shutil
import shlex
import sqlite3
import subprocess
import sys
import threading
import time
import tarfile
import tempfile
from pathlib import Path

from harness.dashboard_data import text_file
from tools.vm import format_ssh_command


class BuildVM:
    def __init__(self, root: Path):
        self.root = root.resolve()
        self.name = os.environ.get("VJOE_VM", "vjoe-factory")
        self.lock = threading.RLock()
        self.cached = None
        self.cached_at = 0.0
        self.operation = None
        self.error = None
        self.read_slots = threading.BoundedSemaphore(2)
        self.log = self.root / "build/GVJE08/harness/dashboard/vm.log"

    def state(self, *, fresh: bool = False) -> dict:
        with self.lock:
            if fresh or self.cached is None or time.monotonic() - self.cached_at > 2:
                value = {"name": self.name, "status": "unavailable", "available": False,
                         "exists": False, "ssh_command": "", "error": None}
                if shutil.which("limactl") is None:
                    value["error"] = "Lima is not installed on the dashboard host. Install it with brew install lima qemu."
                else:
                    try:
                        result = subprocess.run(["limactl", "list", "--json"], cwd=self.root,
                                                capture_output=True, text=True, check=True, timeout=5)
                        instances = [json.loads(line) for line in result.stdout.splitlines() if line.strip()]
                        instance = next((item for item in instances if item["name"] == self.name), None)
                        value.update(available=True, status="missing")
                        if instance:
                            value.update(exists=True, status=instance["status"].lower())
                            if instance.get("param", {}).get("projectRoot") != str(self.root):
                                value.update(available=False, status="unavailable",
                                             error="This VM belongs to another checkout. Set VJOE_VM to this project's VM name.")
                            else:
                                value["ssh_config"] = instance["sshConfigFile"]
                                value["ssh_command"] = format_ssh_command(self.name, instance["sshConfigFile"])
                                if instance.get("errors") or value["status"] == "broken":
                                    value["error"] = "; ".join(instance.get("errors") or []) or result.stderr.strip() or "Lima reports a broken VM."
                    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as error:
                        detail = (error.stderr or "").strip() if isinstance(error, subprocess.CalledProcessError) else str(error)
                        value.update(available=False, status="unavailable",
                                     error=f"Could not read Lima status: {detail}")
                self.cached = value
                self.cached_at = time.monotonic()
            value = {**self.cached, "operation": self.operation,
                     "error": self.error or self.cached["error"]}
            if self.operation or self.error:
                value["log"] = text_file(self.log, 12000, tail=True)
            else:
                value["log"] = ""
            return value

    def ssh_arguments(self, module: str) -> list[str]:
        current = self.state()
        if not current["available"] or current["status"] != "running" or current["operation"]:
            raise RuntimeError(current["error"] or "Start the build VM and wait for it to be ready.")
        return ["ssh", "-F", current["ssh_config"], "-o", "BatchMode=yes", "-o", "ConnectTimeout=5",
                f"lima-{self.name}", "cd /work && " + shlex.join(["python3", "-m", module])]

    def request(self, action: str, body: dict | None = None) -> dict | list:
        read_only = action not in {'start', 'stop', 'mutate', 'pool'}
        # This tiny preflight belongs to explicit start requests. Background
        # polls must not make a user launch fail before it reaches admission.
        poll_slot = read_only and action != 'queue-present'
        if poll_slot and not self.read_slots.acquire(blocking=False):
            raise RuntimeError('VM status refresh is busy; retry shortly.')
        try:
            command = self.ssh_arguments("harness.vm_rpc")
            if read_only:
                # Killing the local SSH client does not terminate its guest Python
                # process. Bound reads inside the guest so timed-out polls cannot
                # accumulate and starve factory work.
                command[-1] = 'cd /work && timeout --kill-after=5s 35s nice -n 10 python3 -m harness.vm_rpc'
            result = subprocess.run(command,
                                    input=json.dumps({"action": action, "body": body or {}}),
                                    capture_output=True, text=True, timeout=45, cwd=self.root)
            return self._response(result)
        except (OSError, subprocess.SubprocessError) as error:
            raise RuntimeError(f"Could not contact the VM: {error}") from error
        finally:
            if poll_slot:
                self.read_slots.release()

    @staticmethod
    def _response(result: subprocess.CompletedProcess):
        if result.returncode:
            raise RuntimeError(f"VM request failed: {result.stderr.strip() or result.stdout.strip()}")
        try:
            response = json.loads(result.stdout)
            if not isinstance(response, dict) or "ok" not in response:
                raise ValueError("Missing RPC response envelope")
        except ValueError as error:
            raise RuntimeError(f"Invalid VM response: {result.stderr.strip() or result.stdout[-1000:]}") from error
        if not response["ok"]:
            raise RuntimeError(response["error"])
        return response["value"]

    def migrate_legacy(self) -> dict:
        """Copy the legacy ledger/evidence once; never replace an existing guest ledger."""
        from harness.decompctl import coordinator_lock, default_db
        if self.request("queue-present")["exists"] or not default_db(self.root).exists():
            return {"imported": False}
        source = default_db(self.root).parent
        with coordinator_lock(self.root), tempfile.TemporaryDirectory(prefix="vjoe-vm-import-") as temporary:
            backup = Path(temporary) / "queue.sqlite3"
            with sqlite3.connect(default_db(self.root).resolve().as_uri() + "?mode=ro", uri=True) as database:
                if database.execute("SELECT COUNT(*) FROM tasks WHERE status='claimed'").fetchone()[0]:
                    raise RuntimeError("Recover the host's unfinished claims before moving its queue into the VM.")
                with sqlite3.connect(backup) as destination:
                    database.backup(destination)
            archive = Path(temporary) / "factory.tar"
            with tarfile.open(archive, "w") as tar:
                tar.add(backup, arcname="queue.sqlite3")
                metadata = Path(temporary) / "import-origin.json"
                metadata.write_text(json.dumps({"root": str(self.root)}))
                tar.add(metadata, arcname="import-origin.json")
                for path in source.rglob("*"):
                    relative = path.relative_to(source)
                    if (relative.parts[0] == "worktrees" or path.is_symlink() or not path.is_file()
                            or not path.resolve().is_relative_to(source.resolve())
                            or path.name.endswith((".lock", ".sqlite3", ".sqlite3-wal", ".sqlite3-shm"))):
                        continue
                    tar.add(path, arcname=relative.as_posix(), recursive=False)
            try:
                with archive.open("rb") as stream:
                    result = subprocess.run(self.ssh_arguments("harness.vm_import"), stdin=stream,
                                            capture_output=True, timeout=60, cwd=self.root)
            except (OSError, subprocess.SubprocessError) as error:
                raise RuntimeError(f"Could not import host history into the VM: {error}") from error
            result.stdout = result.stdout.decode(errors="replace")
            result.stderr = result.stderr.decode(errors="replace")
            return self._response(result)

    def change(self, action: str) -> dict:
        if action not in {"up", "down"}:
            raise ValueError("Unknown VM action")
        with self.lock:
            if self.operation:
                raise RuntimeError("Wait for the current VM operation to finish")
            current = self.state(fresh=True)
            if not current["available"]:
                raise ValueError(current["error"] or "Lima is unavailable")
            if action == "down" and not current["exists"]:
                raise ValueError("The VM has not been created yet")
            if action == "down" and current["status"] == "stopped":
                return current
            if action == "down" and current["status"] == "running" and self.request("active")["active"]:
                raise RuntimeError("Stop the factory batch and wait for it to finish before stopping the VM.")
            self.log.parent.mkdir(parents=True, exist_ok=True)
            self.error = None
            with self.log.open("w") as log:
                child = subprocess.Popen(
                    [sys.executable, "-u", str(self.root / "tools/vm.py"), "--name", self.name, action],
                    cwd=self.root, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
            self.operation = "starting" if action == "up" else "stopping"
            threading.Thread(target=self._finish, args=(child,), daemon=True).start()
            return self.state()

    def _finish(self, child: subprocess.Popen) -> None:
        code = child.wait()
        with self.lock:
            self.error = f"VM {self.operation} failed (exit {code}). See the activity log." if code else None
            self.operation = None
            self.cached = None
