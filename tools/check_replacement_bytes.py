#!/usr/bin/env python3
from __future__ import annotations

import argparse
import platform
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.relink import (
    COMPILERS_TAG,
    VERSION,
    WIBO_TAG,
    apply_compiled_relocations,
    compile_c_function,
    ensure_tool,
    read_asm_text_base,
    read_asm_function_bytes,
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


def check_replacement(replacement: FunctionReplacement, context: dict | None = None) -> bool:
    context = {} if context is None else context
    build_dir = Path("build") / VERSION
    asm_path = build_dir / "asm" / f"{replacement.unit}.s"
    obj_path = build_dir / "obj" / f"{replacement.unit}.o"
    if asm_path not in context:
        context[asm_path] = (read_function_metadata(asm_path), read_asm_text_base(asm_path))
    metadata, text_base = context[asm_path]
    if replacement.name not in metadata:
        raise ValueError(f"{replacement.unit}.{replacement.name}: missing from {asm_path}")

    native_tools = Path("build/native-tools")
    wibo = native_tools / "wibo"
    compilers = Path("build") / "tools" / "compilers"
    ensure_tool("wibo", wibo, WIBO_TAG)
    ensure_tool("compilers", compilers, COMPILERS_TAG)

    compiled = build_dir / "obj" / "check" / replacement.unit / f"{replacement.name}.o"
    sources = context.setdefault('source_texts', {})
    if replacement.source not in sources:
        sources[replacement.source] = replacement.source.read_text()
    compile_c_function(
        wibo,
        compilers,
        replacement.source,
        replacement.name,
        replacement.version,
        compiled,
        unit=replacement.unit,
        compiler=replacement.compiler,
        source_text=sources[replacement.source],
    )

    text = bytearray(read_elf_section_data(compiled, ".text"))
    start = metadata[replacement.name]["offset"]
    expected_size = metadata[replacement.name]["size"]
    if "symbols" not in context:
        context["symbols"] = read_symbol_addresses(Path("config") / VERSION / "symbols.txt")
    apply_compiled_relocations(
        compiled,
        text,
        context["symbols"],
        base_address=text_base + start,
        original_object=obj_path,
        original_offset=start,
        original_size=expected_size,
    )

    expected = read_asm_function_bytes(asm_path, replacement.name)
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


def main() -> int:
    parser = argparse.ArgumentParser(description="Compile and byte-check registered replacements.")
    parser.add_argument("--manifest", default=Path("config/GVJE08/functions.json"), type=Path)
    parser.add_argument("--unit")
    parser.add_argument("--function")
    args = parser.parse_args()
    if platform.system() != "Linux" or platform.machine() not in ("x86_64", "amd64"):
        parser.error("Byte checks require x86 Linux; use task replacement-bytes on the host.")

    replacements = selected_replacements(
        load_function_replacements(args.manifest),
        args.unit,
        args.function,
    )
    if not replacements:
        print("No replacements selected.", file=sys.stderr)
        return 1

    ok = True
    context = {}
    for replacement in replacements:
        try:
            ok = check_replacement(replacement, context) and ok
        except subprocess.CalledProcessError:
            print(f"ERROR {replacement.unit}/{replacement.name}: compiler failed; see diagnostics above.", file=sys.stderr)
            return 1
        except (OSError, ValueError) as error:
            print(f"ERROR {replacement.unit}/{replacement.name}: {error}", file=sys.stderr)
            return 1
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
