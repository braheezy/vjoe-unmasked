#!/usr/bin/env python3
from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.function_manifest import load_function_replacements


SYMBOL_RE = re.compile(r"^(?P<name>\S+) = \.text:0x[0-9A-F]+; .*size:0x(?P<size>[0-9A-F]+)")
STORE_BYTE_RE = re.compile(r"^stb r0, 0x(?P<offset>[0-9a-fA-F]+)\(r3\)$")
LOAD_BYTE_RE = re.compile(r"^lbz r\d+, 0x(?P<offset>[0-9a-fA-F]+)\(r3\)$")


@dataclass(frozen=True)
class Candidate:
    name: str
    size: int
    lines: list[str]
    kind: str


def symbol_sizes(path: Path) -> dict[str, int]:
    sizes: dict[str, int] = {}
    for line in path.read_text().splitlines():
        match = SYMBOL_RE.match(line)
        if match:
            sizes[match.group("name")] = int(match.group("size"), 16)
    return sizes


def asm_instructions(path: Path) -> list[str]:
    return [
        line.strip()
        for line in path.read_text().splitlines()
        if line.strip() and line.strip() != "nofralloc"
    ]


def classify(lines: list[str]) -> str:
    if lines == ["blr"]:
        return "empty"

    if len(lines) == 3 and lines[0].startswith("li r0, "):
        store = STORE_BYTE_RE.match(lines[1])
        if store and lines[2] == "blr":
            value = lines[0].split(",", 1)[1].strip()
            return f"store u8 {value} at +0x{int(store.group('offset'), 16):X}"

    if len(lines) == 3:
        load = LOAD_BYTE_RE.match(lines[0])
        if load and lines[1].startswith("extsb ") and lines[2] == "blr":
            return f"return s8 at +0x{int(load.group('offset'), 16):X}"

    if len(lines) <= 8:
        return "tiny"
    if len(lines) <= 24:
        return "small"
    return "large"


def candidates_for_unit(
    *,
    unit: str,
    symbols: dict[str, int],
    manifest_path: Path,
    include_large: bool,
) -> list[Candidate]:
    promoted = {
        replacement.name
        for replacement in load_function_replacements(manifest_path)
        if replacement.unit == unit
    }

    asm_dir = Path("asm") / "nonmatchings" / unit
    if not asm_dir.exists():
        raise ValueError(f"{asm_dir}: asm directory does not exist")

    candidates: list[Candidate] = []
    for asm_path in sorted(asm_dir.glob("*.s")):
        name = asm_path.stem
        if name in promoted:
            continue
        lines = asm_instructions(asm_path)
        kind = classify(lines)
        if not include_large and kind == "large":
            continue
        candidates.append(
            Candidate(
                name=name,
                size=symbols.get(name, 0),
                lines=lines,
                kind=kind,
            )
        )
    return sorted(candidates, key=lambda candidate: (candidate.size, candidate.name))


def main() -> int:
    parser = argparse.ArgumentParser(description="List likely next decomp candidates.")
    parser.add_argument("unit", help="split unit, for example redhot/mvpl_sub")
    parser.add_argument("--manifest", default=Path("config/GVJE08/functions.json"), type=Path)
    parser.add_argument("--symbols", default=Path("config/GVJE08/symbols.txt"), type=Path)
    parser.add_argument("--limit", default=40, type=int)
    parser.add_argument("--large", action="store_true", help="include large/unclassified functions")
    parser.add_argument("--snippets", action="store_true", help="print likely C snippets for simple patterns")
    args = parser.parse_args()

    try:
        candidates = candidates_for_unit(
            unit=args.unit,
            symbols=symbol_sizes(args.symbols),
            manifest_path=args.manifest,
            include_large=args.large,
        )
    except ValueError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    for candidate in candidates[: args.limit]:
        print(f"0x{candidate.size:04X}  {candidate.name:<18}  {candidate.kind}")
        if args.snippets:
            if candidate.kind == "empty":
                print(f"    void {candidate.name}(void) {{")
                print("    }")
            elif candidate.kind.startswith("store u8 "):
                value = candidate.kind.split(" ", 3)[2]
                offset = candidate.kind.rsplit("+", 1)[1]
                print(f"    void {candidate.name}(void* obj) {{")
                print(f"        *(u8*)((char*)obj + {offset}) = {value};")
                print("    }")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
