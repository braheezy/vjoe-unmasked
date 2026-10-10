#!/usr/bin/env python3
"""Apply the two researched game units once the canonical coordinator is idle."""
from __future__ import annotations

import argparse
import json
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT))

from harness.decompctl import Queue, coordinator_lock, default_db
from harness.source_lock import source_lock
from tools.function_manifest import load_function_replacements
from tools.make_include_asm_unit import extract_functions, write_unit

UNITS = {"game/entity_lookup": 1, "game/upgrade_shop": 17}
OLD = "unknown/game_systems_2:\n\t.text       start:0x8011C894 end:0x8012005C\n\t.rodata     start:0x80204EC8 end:0x8020525C"
NEW = """# Reconstructed responsibilities; see research/regions/game_systems_2.md.
game/entity_lookup:
\t.text       start:0x8011C894 end:0x8011C8E8

game/upgrade_shop:
\t.text       start:0x8011C8E8 end:0x8011FD08
\t.rodata     start:0x80204EC8 end:0x802051A8

# Audio remainder awaits complete boundaries and compiler classification.
unknown/game_systems_2:
\t.text       start:0x8011FD08 end:0x8012005C
\t.rodata     start:0x802051A8 end:0x8020525C"""


def build(*targets: str) -> None:
    subprocess.run([sys.executable, "configure.py"], cwd=ROOT, check=True)
    subprocess.run(["ninja", "-f", "build/build.ninja", *targets], cwd=ROOT, check=True)


def apply() -> dict:
    splits = ROOT / "config/GVJE08/splits.txt"
    original = splits.read_text()
    if OLD not in original:
        raise RuntimeError("Original region no longer matches the proposal; inspect before applying")
    queue = Queue(default_db(ROOT))
    try:
        if queue.connection.execute("SELECT 1 FROM tasks WHERE unit = ?", ("unknown/game_systems_2",)).fetchone():
            raise RuntimeError("Old region has task history; migrate it before applying")
        if any(r.unit == "unknown/game_systems_2" for r in load_function_replacements(ROOT / "config/GVJE08/functions.json")):
            raise RuntimeError("Old region has replacements; migrate them before applying")
        if (ROOT / "src/unknown/game_systems_2.c").exists():
            raise RuntimeError("Old region already has source; preserve and migrate it before applying")
        for unit in UNITS:
            if (ROOT / "src" / f"{unit}.c").exists() or (ROOT / "asm/nonmatchings" / unit).exists():
                raise RuntimeError(f"Existing scaffold for {unit}; refusing to overwrite")
        print("Verifying existing full DOL baseline", flush=True)
        build("function-check", "diff")
        all_functions = extract_functions(ROOT / "build/GVJE08/asm/unknown/game_systems_2.s")
        created = []
        try:
            splits.write_text(original.replace(OLD, NEW, 1))
            build("split")
            discovered = set()
            for unit, count in UNITS.items():
                asm = ROOT / "build/GVJE08/asm" / f"{unit}.s"
                functions = extract_functions(asm)
                if len(functions) != count or not set(functions) <= set(all_functions):
                    raise RuntimeError(f"Unexpected function ownership for {unit}")
                if discovered & set(functions):
                    raise RuntimeError("Overlapping game function ownership")
                discovered.update(functions)
                created.append(unit)
                write_unit(unit, asm, ROOT / "src", ROOT / "asm/nonmatchings")
            remainder = extract_functions(ROOT / "build/GVJE08/asm/unknown/game_systems_2.s")
            if len(remainder) != 4 or discovered & set(remainder) or discovered | set(remainder) != set(all_functions):
                raise RuntimeError("New units and audio remainder do not preserve the original functions")
            print("Verifying promoted split full DOL", flush=True)
            build("function-check", "diff")
        except BaseException:
            splits.write_text(original)
            for unit in created:
                (ROOT / "src" / f"{unit}.c").unlink(missing_ok=True)
                shutil.rmtree(ROOT / "asm/nonmatchings" / unit, ignore_errors=True)
            print("Restoring and verifying original split", flush=True)
            build("function-check", "diff")
            raise
        counts = {unit: queue.sync(ROOT, unit) for unit in UNITS}
        for unit, count in counts.items():
            rows = queue.connection.execute("SELECT status, compiler, version FROM tasks WHERE unit = ?", (unit,)).fetchall()
            if count != UNITS[unit] or len(rows) != count or any(r["status"] != "ready" or r["compiler"] != "prodg" for r in rows):
                raise RuntimeError(f"Unexpected inventory admission for {unit}")
        return {"status": "applied", "units": counts, "new_functions": sum(counts.values()), "full_dol": "passed", "audio": "left unscaffolded in unknown/game_systems_2"}
    finally:
        queue.connection.close()


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wait-seconds", type=int, default=0)
    args = parser.parse_args()
    if sys.platform != "linux" or ROOT != Path("/work"):
        parser.error("Run inside the project VM at /work")
    deadline = time.monotonic() + args.wait_seconds
    print("Waiting for the canonical coordinator", flush=True)
    while True:
        lock = coordinator_lock(ROOT)
        try:
            lock.__enter__()
            break
        except RuntimeError:
            if time.monotonic() >= deadline:
                raise
            time.sleep(5)
    try:
        with source_lock(ROOT):
            result = apply()
        destination = ROOT / "build/GVJE08/harness/game-units-promotion.json"
        destination.write_text(json.dumps(result, indent=2) + "\n")
        print(json.dumps(result, indent=2), flush=True)
    finally:
        lock.__exit__(None, None, None)


if __name__ == "__main__":
    main()
