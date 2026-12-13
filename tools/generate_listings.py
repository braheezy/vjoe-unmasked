"""Materialize local per-function listings from the verified dtk split."""
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from tools.function_manifest import load_function_replacements
from tools.make_include_asm_unit import extract_functions

LISTINGS = Path("asm/generated")


def inventory(root, version):
    config = root / "config" / version
    units = defaultdict(dict)
    for entry in load_function_replacements(config / "functions.json"):
        units[entry.unit][entry.name] = None
    for source in (root / "src").rglob("*.c"):
        unit = source.relative_to(root / "src").with_suffix("").as_posix()
        for name in re.findall(r"^INCLUDE_ASM\((\w+)\)", source.read_text(), re.M):
            units[unit][name] = None
    retained = config / "retained_assembly.json"
    if retained.exists():
        for unit, rows in json.loads(retained.read_text()).items():
            for name, record in rows.items():
                units[unit][name] = record["assembly_sha256"]
    for unit, rows in units.items():
        if not re.fullmatch(r"[\w.-]+(?:/[\w.-]+)*", unit) or ".." in unit.split("/"):
            raise ValueError(f"Invalid unit path: {unit}")
        for name in rows:
            if not re.fullmatch(r"[\w.$]+", name):
                raise ValueError(f"Invalid listing name: {name}")
    return units


def generate(root, version):
    count = 0
    for unit, rows in inventory(root, version).items():
        source = root / "build" / version / "asm" / (unit + ".s")
        functions = extract_functions(source)
        commented = None
        destination = root / LISTINGS / unit
        if destination.resolve() != destination:
            raise ValueError(f"Redirected listing directory: {destination}")
        destination.mkdir(parents=True, exist_ok=True)
        for name, expected in rows.items():
            if name not in functions:
                raise ValueError(f"{source}: missing function {name}")
            data = ("\n".join(functions[name]) + "\n").encode()
            if expected is not None and hashlib.sha256(data).hexdigest() != expected:
                # Early retained listings kept dtk's internal symbol comments.
                if commented is None:
                    commented = extract_functions(source, keep_comments=True)
                data = ("\n".join(commented[name]) + "\n").encode()
                if hashlib.sha256(data).hexdigest() != expected:
                    raise ValueError(f"Retained listing changed: {unit}/{name}")
            path = destination / (name + ".s")
            if path.is_symlink():
                raise ValueError(f"Redirected listing: {path}")
            if not path.exists() or path.read_bytes() != data:
                path.write_bytes(data)
            count += 1
    print(f"Generated or verified {count} local assembly listings")


if __name__ == "__main__":
    generate(ROOT, sys.argv[1])
