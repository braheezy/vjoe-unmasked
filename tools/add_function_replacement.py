#!/usr/bin/env python3
from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.check_replacements import c_function_names, include_asm_names, load_split_units
from tools.function_manifest import load_raw_manifest, write_raw_manifest
from tools.compiler_config import DEFAULT_PRODG_VERSION, SUPPORTED_PRODG


def default_source(unit: str) -> Path:
    return Path("src") / f"{unit}.c"


def add_replacement(
    *,
    manifest_path: Path,
    splits_path: Path,
    unit: str,
    function: str,
    source: Path,
    compiler: str,
    version: str,
    force: bool,
) -> None:
    units = load_split_units(splits_path)
    if unit not in units:
        raise ValueError(f"{unit}: unit is not in {splits_path}")
    if compiler != "prodg":
        raise ValueError(f"{compiler}: unsupported compiler")
    if version not in SUPPORTED_PRODG:
        versions = ", ".join(sorted(SUPPORTED_PRODG))
        raise ValueError(f"{version}: unsupported ProDG version; expected one of {versions}")
    if not source.exists():
        raise ValueError(f"{source}: source file does not exist")

    c_names = c_function_names(source)
    asm_names = include_asm_names(source)
    if function not in c_names:
        raise ValueError(f"{function}: C definition missing in {source}")
    if function in asm_names:
        raise ValueError(f"{function}: still has INCLUDE_ASM in {source}")

    snippet = Path("asm") / "nonmatchings" / unit / f"{function}.s"
    if not snippet.exists():
        raise ValueError(f"{snippet}: nonmatching asm snippet does not exist")

    manifest = load_raw_manifest(manifest_path)
    unit_config = manifest.setdefault(unit, {})
    if not isinstance(unit_config, dict):
        raise ValueError(f"{manifest_path}: {unit} must be an object")
    functions = unit_config.setdefault("functions", {})
    if not isinstance(functions, dict):
        raise ValueError(f"{manifest_path}: {unit}.functions must be an object")
    if function in functions and not force:
        raise ValueError(f"{unit}.{function}: already exists; pass --force to update")

    functions[function] = {
        "source": source.as_posix(),
        "compiler": compiler,
        "version": version,
    }
    write_raw_manifest(manifest_path, manifest)


def main() -> int:
    parser = argparse.ArgumentParser(description="Register a matched C function replacement.")
    parser.add_argument("unit", help="split unit, for example redhot/movie")
    parser.add_argument("function", help="function name, for example fn_800E5E2C")
    parser.add_argument("--source", type=Path, help="C source path; defaults to src/<unit>.c")
    parser.add_argument("--compiler", default="prodg", choices=["prodg"])
    parser.add_argument("--version", default=DEFAULT_PRODG_VERSION, choices=sorted(SUPPORTED_PRODG))
    parser.add_argument("--manifest", default=Path("config/GVJE08/functions.json"), type=Path)
    parser.add_argument("--splits", default=Path("config/GVJE08/splits.txt"), type=Path)
    parser.add_argument("--force", action="store_true", help="update an existing manifest entry")
    args = parser.parse_args()

    try:
        add_replacement(
            manifest_path=args.manifest,
            splits_path=args.splits,
            unit=args.unit,
            function=args.function,
            source=args.source or default_source(args.unit),
            compiler=args.compiler,
            version=args.version,
            force=args.force,
        )
    except ValueError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    print(f"Registered {args.unit}.{args.function} in {args.manifest}.")
    print("Run `python3 tools/build.py build`.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
