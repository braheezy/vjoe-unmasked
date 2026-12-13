#!/usr/bin/env python3
from __future__ import annotations

import argparse
import re
from pathlib import Path


FUNCTION_RE = re.compile(r"^\.fn\s+([^,\s]+)")
COMMENTED_INSTRUCTION_RE = re.compile(r"^/\*\s*[0-9A-F]{8}\s+[0-9A-F]{8}\s+(?:[0-9A-F]{2}\s+){3}[0-9A-F]{2}\s*\*/\s*(.*)$")


def extract_functions(asm_path: Path, *, keep_comments: bool = False) -> dict[str, list[str]]:
    functions: dict[str, list[str]] = {}
    current_name: str | None = None
    current_lines: list[str] = []

    for raw_line in asm_path.read_text().splitlines():
        line = raw_line.rstrip()
        match = FUNCTION_RE.match(line)
        if match:
            current_name = match.group(1)
            current_lines = ["nofralloc"]
            continue
        if current_name is None:
            continue
        if line.startswith(".endfn"):
            functions[current_name] = current_lines
            current_name = None
            current_lines = []
            continue
        if line.startswith("#") and not keep_comments:
            continue

        instruction = COMMENTED_INSTRUCTION_RE.match(line)
        if instruction:
            current_lines.append(instruction.group(1).strip())
        elif line:
            current_lines.append(line)
        else:
            current_lines.append("")

    return functions


def write_unit(unit: str, asm_path: Path, src_dir: Path, snippets_dir: Path) -> None:
    functions = extract_functions(asm_path)
    if not functions:
        raise ValueError(f"No functions found in {asm_path}")

    unit_dir = snippets_dir / unit
    unit_dir.mkdir(parents=True, exist_ok=True)
    for name, lines in functions.items():
        (unit_dir / f"{name}.s").write_text("\n".join(lines) + "\n")

    src_path = src_dir / f"{unit}.c"
    src_path.parent.mkdir(parents=True, exist_ok=True)
    blocks = [
        '#include "include_asm.h"',
        "",
    ]
    for name in functions:
        blocks.extend(
            [
                f"INCLUDE_ASM({name})",
                "{",
                f'#include "asm/generated/{unit}/{name}.s"',
                "}",
                "",
            ]
        )
    src_path.write_text("\n".join(blocks))


def main() -> None:
    parser = argparse.ArgumentParser(description="Create a C INCLUDE_ASM unit from dtk assembly.")
    parser.add_argument("unit", help="unit path, for example redhot/movie")
    parser.add_argument("--asm", required=True, type=Path, help="source dtk assembly file")
    parser.add_argument("--src-dir", default=Path("src"), type=Path)
    parser.add_argument("--snippets-dir", default=Path("asm/generated"), type=Path)
    args = parser.parse_args()

    write_unit(args.unit, args.asm, args.src_dir, args.snippets_dir)


if __name__ == "__main__":
    main()
