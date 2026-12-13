#!/usr/bin/env python3
"""Account for sized functions without requiring a VM, factory ledger or ISO."""
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]


def check(root):
    config = root / "config/GVJE08"
    symbols = []
    unsized = []
    for line in (config / "symbols.txt").read_text().splitlines():
        if not re.search(r"\btype:function\b", line):
            continue
        size = re.search(r"\bsize:(0x[\da-fA-F]+|\d+)", line)
        target = symbols if size and int(size[1], 0) else unsized
        target.append(line.split()[0])
    if not symbols:
        raise ValueError("Empty function inventory")
    compiled = [name for unit in json.loads((config / "functions.json").read_text()).values()
                for name in unit["functions"]]
    retained = []
    listings = root / "asm/generated"
    have_listings = listings.is_dir()
    for unit, rows in json.loads((config / "retained_assembly.json").read_text()).items():
        for name, record in rows.items():
            path = listings / unit / (name + ".s")
            if have_listings and hashlib.sha256(path.read_bytes()).hexdigest() != record["assembly_sha256"]:
                raise ValueError(f"Changed retained listing: {unit}/{name}")
            retained.append(name)
    if retained and not have_listings:
        print("Inventory only. Run task vm-build to generate and check retained listings.")
    records = compiled + retained
    for group in (symbols, records):
        duplicates = sorted(k for k, count in Counter(group).items() if count > 1)
        if duplicates:
            raise ValueError(f"Duplicate functions: {duplicates}")
    missing = set(symbols) - set(records)
    extra = set(records) - set(symbols)
    print(f"{len(symbols)} sized functions, {len(compiled)} compiled, "
          f"{len(retained)} retained, {len(missing)} missing")
    if unsized:
        print("Unsized labels excluded:", ", ".join(unsized))
    if missing or extra:
        raise ValueError(f"Missing {sorted(missing)}, unexpected {sorted(extra)}")


if __name__ == "__main__":
    try:
        check(ROOT)
    except (ValueError, OSError, KeyError) as error:
        sys.exit(str(error))
