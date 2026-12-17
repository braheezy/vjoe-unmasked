#!/usr/bin/env python3
"""Build and verify the project directly on x86 Linux, without Docker."""
from __future__ import annotations

import argparse
import hashlib
import os
import platform
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def extract_dol(iso: Path, dol: Path, expected: str) -> None:
    # The GVJE08 r0 filesystem begins 64 bytes past the end of the executable.
    with iso.open("rb") as disc:
        disc.seek(0x420)
        offset = int.from_bytes(disc.read(4), "big")
        disc.seek(offset)
        data = disc.read(2_452_928)
    if hashlib.sha1(data).hexdigest() != expected:
        raise SystemExit("Unexpected executable in Viewtiful-Joe.iso. Use GVJE08 revision 0.")
    if dol.exists():
        if dol.read_bytes() != data:
            raise SystemExit(f"{dol} differs from the verified ISO. Move it aside before retrying.")
        return
    dol.parent.mkdir(parents=True, exist_ok=True)
    with dol.open("xb") as output:
        output.write(data)
    print(f"Extracted {dol}", flush=True)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["toolchain", "decomp", "build", "check", "versions", "replacement-bytes"], default="build", nargs="?")
    args, extra = parser.parse_known_args()
    if extra and args.action != "replacement-bytes":
        parser.error(f"Unexpected arguments: {' '.join(extra)}")
    if platform.system() != "Linux" or platform.machine() not in ("x86_64", "amd64"):
        parser.error("This build needs x86 Linux; use task vm-build on the host.")
    os.chdir(ROOT)
    try:
        if args.action == "decomp":
            print("Configuring the build…", flush=True)
        subprocess.run([sys.executable, "configure.py"], check=True)
        command = ["ninja", "-f", "build/build.ninja"]
        if args.action == "toolchain":
            subprocess.run(command + ["toolchain"], check=True)
            print("Toolchain ready. Place Viewtiful-Joe.iso in the checkout and run task decomp.")
        elif args.action == "decomp":
            print("Checking the ISO and extracting the original executable…", flush=True)
            subprocess.run(command + ["verify-iso"], check=True)
            original = Path("out/P-GVJE/sys/main.dol")
            expected = Path("config/GVJE08/build.sha1").read_text().split()[0]
            extract_dol(Path("Viewtiful-Joe.iso"), original, expected)
            print("Checking function replacements, rebuilding and comparing main.dol…", flush=True)
            subprocess.run(command + ["setup", "function-check", "diff"], check=True)
            rebuilt = Path("build/GVJE08/main.dol")
            if rebuilt.read_bytes() != original.read_bytes():
                raise SystemExit(f"{rebuilt} differs from the original executable.")
            print("Build verified.", flush=True)
        elif args.action == "versions":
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
