#!/usr/bin/env python3
"""Build and verify the project directly on x86 Linux, without Docker."""
from __future__ import annotations

import argparse
import os
import platform
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["build", "check", "versions", "replacement-bytes"], default="build", nargs="?")
    args, extra = parser.parse_known_args()
    if extra and args.action != "replacement-bytes":
        parser.error(f"Unexpected arguments: {' '.join(extra)}")
    if platform.system() != "Linux" or platform.machine() not in ("x86_64", "amd64"):
        parser.error("This build needs x86 Linux; use task vm-build on the host.")
    os.chdir(ROOT)
    try:
        subprocess.run([sys.executable, "configure.py"], check=True)
        command = ["ninja", "-f", "build/build.ninja"]
        if args.action == "versions":
            subprocess.run(command + ["prodg-versions"], check=True)
        elif args.action == "replacement-bytes":
            subprocess.run(command + ["split", "function-check"], check=True)
            subprocess.run([sys.executable, "tools/check_replacement_bytes.py", *extra], check=True)
        else:
            targets = ["setup", "function-check", "diff"] if args.action == "check" else ["function-check", "diff"]
            subprocess.run(command + targets, check=True)
    except subprocess.CalledProcessError as error:
        return error.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
