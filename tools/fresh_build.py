#!/usr/bin/env python3
"""Rebuild the game offline from an empty output tree and compiler cache."""
from __future__ import annotations

import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GVJE08"


def compile_unit(replacements):
    # Import the tools copied into the private tree. Cache paths, compiler flags
    # and source extraction must be identical to those of the normal relink.
    from tools.relink import compile_c_function
    sources = {}
    for entry in replacements:
        if entry.source not in sources:
            sources[entry.source] = entry.source.read_text()
        compile_c_function(
            Path("build/native-tools/wibo"), Path("build/tools/compilers"),
            entry.source, entry.name, entry.version,
            Path("build") / VERSION / "obj/src" / entry.unit / (entry.name + ".o"),
            unit=entry.unit, compiler=entry.compiler, source_text=sources[entry.source],
        )
    return len(replacements)


def rebuild(work, jobs):
    for folder in ("src", "include", "tools", "config", "asm"):
        shutil.copytree(ROOT / folder, work / folder, ignore=shutil.ignore_patterns("__pycache__"))
    for folder in ("build/native-tools", "build/tools/compilers"):
        shutil.copytree(ROOT / folder, work / folder)
    shutil.copy2(ROOT / "configure.py", work)
    for name in ("out", "Viewtiful-Joe.iso"):
        (work / name).symlink_to(ROOT / name)
    os.chdir(work)
    sys.path.insert(0, str(work))
    from tools.function_manifest import load_function_replacements

    subprocess.run([sys.executable, "configure.py", "--installed-tools"], check=True)
    ninja = ["ninja", "-f", "build/build.ninja"]
    subprocess.run(ninja + ["setup", "function-check"], check=True)
    entries = load_function_replacements(Path("config") / VERSION / "functions.json")
    if not entries:
        raise ValueError("Empty replacement manifest")
    if jobs > 1:
        # Populate only this run's new cache. Relocation and linking still
        # run through the standard single-writer Ninja graph.
        done = 0
        with ProcessPoolExecutor(jobs) as pool:
            batches = (entries[i:i + 32] for i in range(0, len(entries), 32))
            for count in pool.map(compile_unit, batches):
                done += count
                if done % 512 == 0 or done == len(entries):
                    print(f"Compiled {done}/{len(entries)}", flush=True)
    subprocess.run(ninja + ["diff"], check=True)
    rebuilt = (Path("build") / VERSION / "main.dol").read_bytes()
    if rebuilt != Path("out/P-GVJE/sys/main.dol").read_bytes():
        raise ValueError("Rebuilt DOL differs from the original")
    print(f"Identical DOL, {len(rebuilt)} bytes, SHA-1 {hashlib.sha1(rebuilt).hexdigest()}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=1)
    parser.add_argument("--parent", type=Path, default=ROOT / "build",
                        help="Directory for the disposable Linux checkout")
    args = parser.parse_args()
    if args.jobs < 1 or sys.platform != "linux":
        parser.error("Use a positive job count inside the Linux build VM")
    with tempfile.TemporaryDirectory(dir=args.parent.resolve(), prefix="gvje-") as tmp:
        try:
            rebuild(Path(tmp), args.jobs)
        finally:
            os.chdir(ROOT)


if __name__ == "__main__":
    main()
