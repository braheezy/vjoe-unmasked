#!/usr/bin/env python3
from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.docker_link import (
    ASM_INSTRUCTION_RE,
    COMPILERS_TAG,
    VERSION,
    WIBO_TAG,
    apply_compiled_relocations,
    compile_prodg_function,
    ensure_tool,
    read_asm_text_base,
    read_elf_section_data,
    read_function_metadata,
    read_symbol_addresses,
)
from tools.function_manifest import FunctionReplacement, load_function_replacements


def selected_replacements(
    replacements: list[FunctionReplacement],
    unit: str | None,
    function: str | None,
) -> list[FunctionReplacement]:
    selected = replacements
    if unit:
        selected = [replacement for replacement in selected if replacement.unit == unit]
    if function:
        selected = [replacement for replacement in selected if replacement.name == function]
    return selected


def check_replacement(replacement: FunctionReplacement) -> bool:
    build_dir = Path("build") / VERSION
    asm_path = build_dir / "asm" / f"{replacement.unit}.s"
    obj_path = build_dir / "obj" / f"{replacement.unit}.o"
    metadata = read_function_metadata(asm_path)
    if replacement.name not in metadata:
        raise ValueError(f"{replacement.unit}.{replacement.name}: missing from {asm_path}")

    docker_tools = Path("build") / "docker-tools"
    wibo = docker_tools / "wibo"
    compilers = Path("build") / "tools" / "compilers"
    ensure_tool("wibo", wibo, WIBO_TAG)
    ensure_tool("compilers", compilers, COMPILERS_TAG)

    compiled = build_dir / "obj" / "check" / replacement.unit / f"{replacement.name}.o"
    compile_prodg_function(
        wibo,
        compilers,
        replacement.source,
        replacement.name,
        replacement.version,
        compiled,
    )

    text = bytearray(read_elf_section_data(compiled, ".text"))
    text_base = read_asm_text_base(asm_path)
    start = metadata[replacement.name]["offset"]
    expected_size = metadata[replacement.name]["size"]
    apply_compiled_relocations(
        compiled,
        text,
        read_symbol_addresses(Path("config") / VERSION / "symbols.txt"),
        base_address=text_base + start,
    )

    expected = read_expected_function_bytes(asm_path, replacement.name)
    label = f"{replacement.unit}.{replacement.name}"
    if bytes(text) == expected:
        print(f"MATCH {label} size=0x{len(expected):X}", flush=True)
        return True

    print(f"DIFF  {label} expected=0x{len(expected):X} compiled=0x{len(text):X}", flush=True)
    if len(text) == len(expected):
        mismatches = [
            offset
            for offset, (expected_byte, actual_byte) in enumerate(zip(expected, text))
            if expected_byte != actual_byte
        ]
        print(f"      mismatched bytes: {len(mismatches)}", flush=True)
        for offset in mismatches[:12]:
            print(f"      +0x{offset:04X}: expected {expected[offset]:02X}, got {text[offset]:02X}", flush=True)
    return False


def read_expected_function_bytes(asm_path: Path, function_name: str) -> bytes:
    in_function = False
    chunks: list[bytes] = []
    for line in asm_path.read_text().splitlines():
        if line.startswith(f".fn {function_name},"):
            in_function = True
            continue
        if in_function and line.startswith(".endfn "):
            break
        if not in_function:
            continue
        match = ASM_INSTRUCTION_RE.search(line)
        if match:
            chunks.append(bytes.fromhex(match.group(2)))
    if not chunks:
        raise ValueError(f"{function_name}: no instruction bytes found in {asm_path}")
    return b"".join(chunks)


def main() -> int:
    parser = argparse.ArgumentParser(description="Compile and byte-check registered replacements.")
    parser.add_argument("--manifest", default=Path("config/GVJE08/functions.json"), type=Path)
    parser.add_argument("--unit")
    parser.add_argument("--function")
    args = parser.parse_args()

    replacements = selected_replacements(
        load_function_replacements(args.manifest),
        args.unit,
        args.function,
    )
    if not replacements:
        print("No replacements selected.", file=sys.stderr)
        return 1

    ok = True
    for replacement in replacements:
        ok = check_replacement(replacement) and ok
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
