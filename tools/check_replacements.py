#!/usr/bin/env python3
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.function_manifest import FunctionReplacement, load_function_replacements
from tools.compiler_config import compiler_settings


INCLUDE_ASM_RE = re.compile(r"^\s*INCLUDE_ASM\((?P<name>[A-Za-z_]\w*)\)")
FUNCTION_NAME_RE = re.compile(r"\b(?P<name>[A-Za-z_]\w*)\s*\(")
CONTROL_KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof"}
NON_CODE_RE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)


def c_code_text(text: str) -> str:
    """Mask comments/literals while preserving source lines and token spacing."""
    return NON_CODE_RE.sub(lambda match: ''.join('\n' if c == '\n' else ' ' for c in match[0]), text)


def load_split_units(path: Path) -> set[str]:
    units: set[str] = set()
    for line in path.read_text().splitlines():
        if not line or line.startswith((" ", "\t", "#")):
            continue
        if not line.endswith(":"):
            continue
        name = line[:-1]
        if name != "Sections":
            units.add(name)
    return units


def c_function_names(path: Path, text: str | None = None) -> set[str]:
    names: set[str] = set()
    pending_signature = ""
    brace_depth = 0
    source = path.read_text() if text is None else text
    private_region = context_code = False
    pragma_stack = []
    for original, raw_line in zip(source.splitlines(), c_code_text(source).splitlines()):
        if brace_depth > 0:
            brace_depth += raw_line.count("{")
            brace_depth -= raw_line.count("}")
            continue

        line = raw_line.strip()
        if line.startswith("#pragma"):
            if line == "#pragma push":
                pragma_stack.append((private_region, context_code))
                if re.fullmatch(r"#pragma push /\* (?:\w+ context|context for \w+(?: \w+)*) \*/", original.strip()):
                    private_region = True
            elif line == "#pragma pop" and pragma_stack:
                private_region, context_code = pragma_stack.pop()
            elif line.startswith("#pragma section code_type"):
                # Only .text is installed. The VI relinker verifies the timing
                # dispatcher emitted in this private companion section.
                context_code = private_region and original.strip() == '#pragma section code_type ".vi_context"'
        if not line or line.startswith("#"):
            pending_signature = ""
            continue
        if raw_line[:1].isspace() and not pending_signature:
            continue
        if line.startswith(("typedef ", "extern ", "asm ", "INCLUDE_ASM(")):
            pending_signature = ""
            continue
        if line.endswith(";"):
            pending_signature = ""
            continue

        pending_signature = f"{pending_signature} {line}".strip()
        if "{" not in line:
            continue

        signature = pending_signature.split("{", 1)[0]
        pending_signature = ""
        if "=" in signature:
            continue
        match = FUNCTION_NAME_RE.search(signature)
        if match and match.group("name") not in CONTROL_KEYWORDS:
            if not (re.match(r"^static\s+inline\b", signature)
                    or (context_code and signature.startswith("static "))):
                names.add(match.group("name"))
            brace_depth += raw_line.count("{")
            brace_depth -= raw_line.count("}")
    return names


def include_asm_names(path: Path, text: str | None = None) -> set[str]:
    names: set[str] = set()
    for line in c_code_text(path.read_text() if text is None else text).splitlines():
        match = INCLUDE_ASM_RE.match(line)
        if match:
            names.add(match.group("name"))
    return names


class Inspection:
    """Cache parsed files for one validation transaction, never across edits."""
    def __init__(self):
        self.sources = {}
        self.assembly = {}

    def source(self, path):
        if path not in self.sources:
            text = path.read_text()
            self.sources[path] = c_function_names(path, text), include_asm_names(path, text)
        return self.sources[path]

    def asm(self, path):
        if path not in self.assembly:
            self.assembly[path] = set(re.findall(r"(?m)^\.fn\s+(\w+),", path.read_text()))
        return self.assembly[path]


def validate_replacement(
    replacement: FunctionReplacement,
    *,
    root: Path,
    units: set[str],
    inspection: Inspection | None = None,
) -> list[str]:
    errors: list[str] = []
    source = root / replacement.source
    asm_unit = root / "build" / "GVJE08" / "asm" / f"{replacement.unit}.s"
    snippet = root / "asm" / "generated" / replacement.unit / f"{replacement.name}.s"

    if replacement.unit not in units:
        errors.append(f"{replacement.unit}.{replacement.name}: unit is not in splits.txt")
    try:
        compiler_settings(replacement.unit, function=replacement.name, compiler=replacement.compiler, version=replacement.version)
    except ValueError as error:
        errors.append(f"{replacement.unit}.{replacement.name}: {error}")

    if not source.exists():
        errors.append(f"{replacement.unit}.{replacement.name}: source missing: {replacement.source}")
        return errors

    inspection = inspection or Inspection()
    c_names, asm_names = inspection.source(source)
    if replacement.name not in c_names:
        errors.append(f"{replacement.unit}.{replacement.name}: C definition missing in {replacement.source}")
    if replacement.name in asm_names:
        errors.append(f"{replacement.unit}.{replacement.name}: still has INCLUDE_ASM in {replacement.source}")

    if not asm_unit.exists():
        errors.append(f"{replacement.unit}.{replacement.name}: split asm missing, run `ninja -v split`")
    elif replacement.name not in inspection.asm(asm_unit):
        errors.append(f"{replacement.unit}.{replacement.name}: function missing in {asm_unit}")

    if not snippet.exists():
        errors.append(f"{replacement.unit}.{replacement.name}: generated listing missing: {snippet}")

    return errors


def source_unit(source: Path) -> str | None:
    try:
        relative = source.relative_to(Path("src"))
    except ValueError:
        return None
    return relative.with_suffix("").as_posix()


def validate_sources(
    *,
    root: Path,
    replacements: list[FunctionReplacement],
    inspection: Inspection | None = None,
    unit_filter: str | None = None,
) -> list[str]:
    errors: list[str] = []
    manifest_names = {
        (replacement.unit, replacement.name)
        for replacement in replacements
    }

    inspection = inspection or Inspection()
    sources = [root / "src" / f"{unit_filter}.c"] if unit_filter else sorted((root / "src").glob("**/*.c"))
    for source in sources:
        unit = source_unit(source.relative_to(root))
        if unit is None:
            continue
        c_names, asm_names = inspection.source(source)
        for name in sorted(c_names):
            if name in asm_names:
                errors.append(f"{unit}.{name}: both C definition and INCLUDE_ASM exist in {source}")
            if (unit, name) not in manifest_names:
                errors.append(f"{unit}.{name}: C definition missing from function manifest")

    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description="Validate configured C function replacements.")
    parser.add_argument("--manifest", default=Path("config/GVJE08/functions.json"), type=Path)
    parser.add_argument("--splits", default=Path("config/GVJE08/splits.txt"), type=Path)
    parser.add_argument("--unit", help="validate only a changed source unit; full builds validate all units")
    args = parser.parse_args()

    root = Path.cwd()
    replacements = load_function_replacements(args.manifest)
    units = load_split_units(args.splits)
    if args.unit:
        if args.unit not in units:
            parser.error("unit is not in splits.txt")
        replacements = [r for r in replacements if r.unit == args.unit]
    inspection = Inspection()

    errors: list[str] = []
    registry = args.manifest.with_name("retained_assembly.json")
    if registry.exists():
        for unit, rows in json.loads(registry.read_text()).items():
            if args.unit and unit != args.unit:
                continue
            for name, record in rows.items():
                path = root / "asm/generated" / unit / (name + ".s")
                if not path.is_file() or hashlib.sha256(path.read_bytes()).hexdigest() != record["assembly_sha256"]:
                    errors.append(f"{unit}.{name}: missing or changed retained listing")
    for replacement in replacements:
        errors.extend(validate_replacement(replacement, root=root, units=units, inspection=inspection))
    errors.extend(validate_sources(root=root, replacements=replacements, inspection=inspection, unit_filter=args.unit))

    if errors:
        for error in errors:
            print(f"error: {error}", file=sys.stderr)
        return 1

    print(f"Validated {len(replacements)} function replacement(s).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
