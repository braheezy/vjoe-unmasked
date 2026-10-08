#!/usr/bin/env python3
"""Small Lima lifecycle and SSH helpers for the local project VM."""
from __future__ import annotations

import argparse
import json
import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))


def run(*args: str | Path, **kwargs) -> subprocess.CompletedProcess:
    return subprocess.run([str(arg) for arg in args], check=True, **kwargs)


def instances() -> list[dict]:
    result = run("limactl", "list", "--json", capture_output=True, text=True)
    return [json.loads(line) for line in result.stdout.splitlines() if line.strip()]


def ssh_config(name: str, *, require_running: bool = False) -> Path:
    for instance in instances():
        if instance["name"] == name:
            if instance.get("param", {}).get("projectRoot") != str(ROOT):
                raise ValueError(f"{name} belongs to another checkout; choose VM=<name>")
            if require_running and instance["status"].lower() != "running":
                raise ValueError(f"{name} is not running; run task vm-up")
            return Path(instance["sshConfigFile"])
    raise ValueError(f"VM {name!r} does not exist; run task vm-up")


def format_ssh_command(name: str, config: str | Path) -> str:
    return shlex.join(["ssh", "-F", str(config), f"lima-{name}"])


def ssh(name: str, command: list[str] | None = None, *, interactive: bool = False) -> None:
    args = ["ssh", "-F", str(ssh_config(name, require_running=True))]
    if interactive:
        args.append("-t")
    args.append(f"lima-{name}")
    if command is not None:
        args.append('cd /work && PATH="$HOME/.local/bin:$PATH" ' + shlex.join(command))
    run(*args)


def up(name: str) -> None:
    existing = next((item for item in instances() if item["name"] == name), None)
    if existing is None:
        config = ROOT / "build" / "vm" / "lima.yaml"
        config.parent.mkdir(parents=True, exist_ok=True)
        config.write_text((ROOT / "vm" / "lima.yaml").read_text().replace(
            "__PROJECT_ROOT__", json.dumps(str(ROOT))))
        run("limactl", "validate", config)
        run("limactl", "start", "--yes", "--name", name, config)
    else:
        # Don't accidentally run another checkout in an existing named VM.
        if existing.get("param", {}).get("projectRoot") != str(ROOT):
            raise ValueError(f"{name} belongs to another checkout; choose VM=<name>")
        run("limactl", "start", "--yes", name)
    actual = run("limactl", "shell", "--workdir", "/", name,
                 "cat", "/var/lib/vjoe/project-root", capture_output=True, text=True)
    if actual.stdout.strip() != str(ROOT):
        raise ValueError(f"{name} belongs to another checkout; choose VM=<name>")
    ssh(name, ["bash", "vm/prepare.sh"])


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["up", "down", "status", "ssh", "exec", "build", "check", "versions", "ssh-config", "migrate"])
    parser.add_argument("--name", default=os.environ.get("VJOE_VM", "vjoe-factory"))
    parser.add_argument("command", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    if shutil.which("limactl") is None:
        parser.error("limactl is missing; install it with brew install lima")
    command = args.command[1:] if args.command[:1] == ["--"] else args.command
    try:
        if args.action == "up":
            up(args.name)
        elif args.action == "down":
            from harness.dashboard_vm import BuildVM
            vm = BuildVM(ROOT)
            vm.name = args.name
            current = vm.state(fresh=True)
            if current["status"] == "running" and vm.request("active")["active"]:
                raise RuntimeError("Stop the factory batch and wait for it to finish before stopping the VM.")
            run("limactl", "stop", args.name)
        elif args.action == "status":
            run("limactl", "list", args.name)
        elif args.action == "ssh-config":
            print(format_ssh_command(args.name, ssh_config(args.name)))
        elif args.action == "migrate":
            from harness.dashboard_vm import BuildVM
            vm = BuildVM(ROOT)
            vm.name = args.name
            print(json.dumps(vm.migrate_legacy()))
        elif args.action == "ssh":
            ssh(args.name, ["bash", "-l"], interactive=True)
        elif args.action == "exec":
            if not command:
                parser.error("exec requires a command after --")
            ssh(args.name, command)
        else:
            ssh(args.name, ["python3", "tools/build.py", args.action])
    except (ValueError, RuntimeError, subprocess.CalledProcessError) as error:
        parser.exit(1, f"error: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
