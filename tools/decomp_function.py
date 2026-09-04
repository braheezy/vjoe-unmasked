#!/usr/bin/env python3
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.add_function_replacement import add_replacement, default_source
from tools.check_replacements import include_asm_names
from tools.docker_link import (
    apply_compiled_relocations,
    compile_prodg_source,
    ensure_tool,
    read_asm_text_base,
    read_elf_section_data,
    read_function_metadata,
    read_symbol_addresses,
)


VERSION = "GVJE08"
WIBO_TAG = "1.0.0"
COMPILERS_TAG = "20251118"
SUPPORTED_PRODG = {"3.5", "3.7", "3.9.3"}
FUNCTION_DEFINITION_RE = __import__("re").compile(r"^[A-Za-z_][\w\s\*]*\b(?P<name>[A-Za-z_]\w*)\s*\(")


def source_path(unit: str) -> Path:
    return default_source(unit)


def scratch_path(unit: str, function: str) -> Path:
    return Path("scratch") / unit / f"{function}.c"


def notes_path(unit: str, function: str) -> Path:
    return Path("scratch") / unit / f"{function}.notes.md"


def scratch_header_path(unit: str, function: str) -> Path:
    return Path("scratch") / unit / f"{function}.h"


def objdiff_config_path(unit: str, function: str) -> Path:
    return Path("scratch") / unit / function / "objdiff.json"


def objdiff_build_script_path(unit: str, function: str) -> Path:
    return Path("scratch") / unit / function / "build.sh"


def objdiff_target_path(unit: str, function: str) -> Path:
    return Path("build") / VERSION / "objdiff" / unit / function / f"{function}.o"


def relative_to(path: Path, start: Path) -> str:
    return os.path.relpath(path, start)


def asm_path(unit: str, function: str) -> Path:
    return Path("asm") / "nonmatchings" / unit / f"{function}.s"


def split_asm_path(unit: str) -> Path:
    return Path("build") / VERSION / "asm" / f"{unit}.s"


def split_object_path(unit: str) -> Path:
    return Path("build") / VERSION / "obj" / f"{unit}.o"


def resolve_unit(function: str, unit: str | None = None) -> str:
    if unit:
        return unit

    matches = sorted(
        path.parent.relative_to(Path("asm") / "nonmatchings").as_posix()
        for path in (Path("asm") / "nonmatchings").glob(f"**/{function}.s")
    )
    if not matches:
        raise ValueError(f"{function}: no asm snippet found under asm/nonmatchings")
    if len(matches) > 1:
        choices = ", ".join(matches)
        raise ValueError(f"{function}: found in multiple units: {choices}; pass --unit")
    return matches[0]


def read_prefix(source: Path, function: str) -> list[str]:
    prefix: list[str] = []
    seen_declarations: set[str] = set()
    for line in source.read_text().splitlines():
        definition = FUNCTION_DEFINITION_RE.match(line)
        if line.startswith("INCLUDE_ASM(") or (definition and definition.group("name") == function):
            break
        if line.startswith("#include"):
            continue
        if line.startswith("typedef ") or line.startswith("extern "):
            if line in seen_declarations:
                continue
            seen_declarations.add(line)
            prefix.append(line)
        elif prefix and not line.strip():
            prefix.append(line)
    return prefix


def dedupe_scratch_header_declarations(header: Path) -> None:
    if not header.exists():
        return

    lines = header.read_text().splitlines()
    seen_declarations: set[str] = set()
    filtered: list[str] = []
    changed = False
    for line in lines:
        if line.startswith("typedef ") or line.startswith("extern "):
            if line in seen_declarations:
                changed = True
                continue
            seen_declarations.add(line)
        filtered.append(line)

    if changed:
        header.write_text("\n".join(filtered) + "\n")
        print(f"Removed duplicate declarations from {header}")


def write_scratch(unit: str, function: str, *, force: bool) -> None:
    src = source_path(unit)
    snippet = asm_path(unit, function)
    if not src.exists():
        raise ValueError(f"{src}: source file does not exist")
    if not snippet.exists():
        raise ValueError(f"{snippet}: asm snippet does not exist")
    if function not in include_asm_names(src):
        raise ValueError(f"{function}: expected INCLUDE_ASM in {src}")

    out = scratch_path(unit, function)
    notes = notes_path(unit, function)
    header = scratch_header_path(unit, function)
    if out.exists() and not force:
        raise ValueError(f"{out}: already exists; pass --force to overwrite")

    out.parent.mkdir(parents=True, exist_ok=True)
    prefix = read_prefix(src, function)
    asm_lines = snippet.read_text().rstrip().splitlines()
    asm_comment = "\n".join(f" * {line}" for line in asm_lines)
    header_body = "\n".join(
        [
            "#pragma once",
            "",
        ]
        + prefix
        + [
            "",
        ]
    )
    if force or not header.exists():
        header.write_text(header_body)
    else:
        dedupe_scratch_header_declarations(header)

    body = "\n".join(
        [
            f'#include "{function}.h"',
        ]
        + [
            "",
            f"/*",
            f" * Original asm: {snippet.as_posix()}",
            asm_comment,
            f" */",
            f"void {function}(void) {{",
            "}",
            "",
        ]
    )
    out.write_text(body)
    notes.write_text(
        "\n".join(
            [
                f"# {unit}.{function}",
                "",
                f"- Scratch C: `{out.as_posix()}`",
                f"- Scratch header: `{header.as_posix()}`",
                f"- Source unit: `{src.as_posix()}`",
                f"- Original asm: `{snippet.as_posix()}`",
                f"- Split asm: `{split_asm_path(unit).as_posix()}`",
                "",
                "Workflow:",
                "",
                f"```sh",
                f"python3 tools/decomp_function.py try {unit} {function}",
                f"python3 tools/decomp_function.py promote {unit} {function}",
                f"ninja -v function-check",
                f"ninja -v docker-diff",
                f"```",
                "",
            ]
        )
    )
    print(f"Wrote {out}")
    print(f"Wrote {header}")
    print(f"Wrote {notes}")


def ensure_scratch_context(unit: str, function: str) -> None:
    header = scratch_header_path(unit, function)
    if header.exists():
        dedupe_scratch_header_declarations(header)
        return

    src = source_path(unit)
    if not src.exists():
        raise ValueError(f"{src}: source file does not exist")

    prefix = read_prefix(src, function)
    header_body = "\n".join(
        [
            "#pragma once",
            "",
        ]
        + prefix
        + [
            "",
        ]
    )
    header.write_text(header_body)
    print(f"Wrote {header}")


def write_objdiff_sandbox(unit: str, function: str, *, version: str, force: bool) -> None:
    if not scratch_path(unit, function).exists():
        write_scratch(unit, function, force=force)
    else:
        ensure_scratch_context(unit, function)

    config = objdiff_config_path(unit, function)
    build_script = objdiff_build_script_path(unit, function)
    if config.exists() and not force:
        raise ValueError(f"{config}: already exists; pass --force to overwrite")

    sandbox_dir = config.parent
    sandbox_dir.mkdir(parents=True, exist_ok=True)
    build_script.write_text(
        "\n".join(
            [
                "#!/usr/bin/env bash",
                "set -euo pipefail",
                'root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../../.." && pwd)"',
                'cd "$root"',
                'export VJOE_USE_COMPILER_CONTAINER=1',
                f'python3 tools/decomp_function.py objdiff-build "{unit}" "{function}" --version "{version}"',
                "",
            ]
        )
    )
    build_script.chmod(0o755)

    unit_name = f"{unit}/{function}"
    rel = lambda path: relative_to(path, sandbox_dir)
    config.write_text(
        json.dumps(
            {
                "min_version": "2.0.0-beta.5",
                "custom_make": "./build.sh",
                "build_target": False,
                "watch_patterns": [
                    "../*.c",
                    "../*.h",
                    f"{rel(Path('tools'))}/**/*.py",
                    f"{rel(Path('tools'))}/**/*.sh",
                ],
                "units": [
                    {
                        "name": unit_name,
                        "target_path": rel(objdiff_target_path(unit, function)),
                        "base_path": rel(split_object_path(unit)),
                        "scratch": {
                            "platform": "gc_wii",
                            "compiler": f"prodg_{version}",
                            "c_flags": "-O3",
                            "ctx_path": rel(scratch_header_path(unit, function)),
                            "source_path": rel(scratch_path(unit, function)),
                        },
                        "metadata": {
                            "source_path": rel(scratch_path(unit, function)),
                            "complete": False,
                            "auto_generated": False,
                        },
                    }
                ],
                "progress_categories": [],
            },
            indent=2,
        )
        + "\n"
    )
    print(f"Wrote {config}")
    print(f"Wrote {build_script}")
    print("Open objdiff with project directory:")
    print(f"  {sandbox_dir}")


def extract_function_text(source: Path, function: str) -> str:
    lines = source.read_text().splitlines()
    start = None
    for index, line in enumerate(lines):
        match = FUNCTION_DEFINITION_RE.match(line)
        if match and match.group("name") == function:
            start = index
            break
    if start is None:
        raise ValueError(f"{function}: C definition missing in {source}")

    body: list[str] = []
    depth = 0
    saw_open = False
    for line in lines[start:]:
        body.append(line)
        depth += line.count("{")
        if "{" in line:
            saw_open = True
        depth -= line.count("}")
        if saw_open and depth == 0:
            return "\n".join(body) + "\n"
    raise ValueError(f"{function}: unterminated C function in {source}")


def replace_include_asm(source: Path, function: str, c_function: str) -> None:
    lines = source.read_text().splitlines()
    start = None
    for index, line in enumerate(lines):
        if line.strip() == f"INCLUDE_ASM({function})":
            start = index
            break
    if start is None:
        raise ValueError(f"{function}: INCLUDE_ASM block missing in {source}")

    end = start + 1
    depth = 0
    saw_open = False
    for index in range(start + 1, len(lines)):
        line = lines[index]
        depth += line.count("{")
        if "{" in line:
            saw_open = True
        depth -= line.count("}")
        if saw_open and depth == 0:
            end = index + 1
            break
    else:
        raise ValueError(f"{function}: unterminated INCLUDE_ASM block in {source}")

    replacement = c_function.rstrip().splitlines()
    source.write_text("\n".join(lines[:start] + replacement + lines[end:]) + "\n")


def promote(unit: str, function: str, *, compiler: str, version: str, force: bool) -> None:
    scratch = scratch_path(unit, function)
    src = source_path(unit)
    c_function = extract_function_text(scratch, function)
    replace_include_asm(src, function, c_function)
    add_replacement(
        manifest_path=Path("config") / VERSION / "functions.json",
        splits_path=Path("config") / VERSION / "splits.txt",
        unit=unit,
        function=function,
        source=src,
        compiler=compiler,
        version=version,
        force=force,
    )
    print(f"Promoted {scratch} into {src}")
    print(f"Registered {unit}.{function} in config/{VERSION}/functions.json")


def docker_try(unit: str, function: str, *, version: str) -> int:
    scratch = scratch_path(unit, function)
    if not scratch.exists():
        raise ValueError(f"{scratch}: scratch file does not exist")
    asm_unit = split_asm_path(unit)
    obj_unit = split_object_path(unit)
    if not asm_unit.exists() or not obj_unit.exists():
        raise ValueError("split output missing; run `ninja -v split` first")

    metadata = read_function_metadata(asm_unit)
    if function not in metadata:
        raise ValueError(f"{function}: not found in {asm_unit}")

    build_dir = Path("build") / VERSION
    docker_tools = Path("build") / "docker-tools"
    wibo = docker_tools / "wibo"
    compilers = Path("build") / "tools" / "compilers"
    ensure_tool("wibo", wibo, WIBO_TAG)
    ensure_tool("compilers", compilers, COMPILERS_TAG)

    compiled = build_dir / "obj" / "scratch" / unit / f"{function}.o"
    compile_prodg_source(wibo, compilers, scratch, version, compiled)
    compiled_text = bytearray(read_elf_section_data(compiled, ".text"))
    text_base = read_asm_text_base(asm_unit)
    apply_compiled_relocations(
        compiled,
        compiled_text,
        read_symbol_addresses(Path("config") / VERSION / "symbols.txt"),
        base_address=text_base + metadata[function]["offset"],
    )

    expected_size = metadata[function]["size"]
    unit_text = read_elf_section_data(obj_unit, ".text")
    start = metadata[function]["offset"]
    expected_text = unit_text[start : start + expected_size]

    print(f"{unit}.{function}")
    print(f"expected size: 0x{len(expected_text):X}")
    print(f"compiled size: 0x{len(compiled_text):X}")
    if bytes(compiled_text) == expected_text:
        print("MATCH")
        return 0

    print("DIFF")
    if len(compiled_text) != len(expected_text):
        return 1

    mismatches = [
        offset
        for offset, (expected, actual) in enumerate(zip(expected_text, compiled_text))
        if expected != actual
    ]
    print(f"mismatched bytes: {len(mismatches)}")
    for offset in mismatches[:32]:
        print(f"  +0x{offset:04X}: expected {expected_text[offset]:02X}, got {compiled_text[offset]:02X}")
    return 1


def docker_objdiff_build(unit: str, function: str, *, version: str) -> int:
    scratch = scratch_path(unit, function)
    if not scratch.exists():
        raise ValueError(f"{scratch}: scratch file does not exist")
    build_dir = Path("build") / VERSION
    docker_tools = Path("build") / "docker-tools"
    wibo = docker_tools / "wibo"
    compilers = Path("build") / "tools" / "compilers"
    ensure_tool("wibo", wibo, WIBO_TAG)
    ensure_tool("compilers", compilers, COMPILERS_TAG)
    compile_prodg_source(wibo, compilers, scratch, version, objdiff_target_path(unit, function))
    return 0


def run_in_docker(command: str, unit: str, function: str, *, version: str, build_image: bool) -> int:
    image = "vjoe-unmasked-gc-amd64"
    if build_image:
        subprocess.run(
            ["docker", "build", "--platform", "linux/amd64", "-t", image, "-f", "docker/amd64/Dockerfile", "."],
            check=True,
        )
    docker_command = [
        "docker",
        "run",
        "--rm",
        "--platform",
        "linux/amd64",
        "-u",
        f"{os.getuid()}:{os.getgid()}",
        "-v",
        f"{Path.cwd()}:/work",
    ]
    shared_build = os.environ.get("VJOE_SHARED_BUILD")
    if shared_build:
        docker_command.extend(["-v", f"{Path(shared_build).resolve()}:/work/build"])
    docker_command.extend(
        [
            "-w",
            "/work",
            image,
            "python3",
            "tools/decomp_function.py",
            command,
            unit,
            function,
            "--version",
            version,
        ]
    )
    return subprocess.run(
        docker_command,
        check=False,
    ).returncode


def run_in_compiler_container(command: str, unit: str, function: str, *, version: str, build_image: bool) -> int:
    helper = Path("tools") / "compiler_container.sh"
    if build_image:
        subprocess.run([helper, "build"], check=True)
    subprocess.run([helper, "start"], check=True)
    return subprocess.run(
        [
            helper,
            "exec",
            "python3",
            "tools/decomp_function.py",
            command,
            unit,
            function,
            "--version",
            version,
        ],
        check=False,
    ).returncode


def run_try_in_docker(unit: str, function: str, *, version: str) -> int:
    return run_in_docker("_docker_try", unit, function, version=version, build_image=True)


def run_objdiff_build_in_docker(unit: str, function: str, *, version: str, build_image: bool) -> int:
    return run_in_compiler_container(
        "_docker_objdiff_build",
        unit,
        function,
        version=version,
        build_image=build_image,
    )


def open_objdiff(unit: str, function: str, *, version: str, force: bool) -> int:
    write_objdiff_sandbox(unit, function, version=version, force=force)
    build_result = run_objdiff_build_in_docker(unit, function, version=version, build_image=True)
    if build_result != 0:
        return build_result
    sandbox = Path("scratch") / unit / function
    open_result = subprocess.run([Path("tools") / "open_objdiff.sh", sandbox], check=False).returncode
    subprocess.run([Path("tools") / "print_scratch_paths.sh", unit, function], check=False)
    return open_result


def main() -> int:
    parser = argparse.ArgumentParser(description="Scratch-first single-function decomp helper.")
    subparsers = parser.add_subparsers(dest="command", required=True)

    init_parser = subparsers.add_parser("init", help="create a scratch C file for one function")
    init_parser.add_argument("unit")
    init_parser.add_argument("function")
    init_parser.add_argument("--force", action="store_true")

    try_parser = subparsers.add_parser("try", help="compile and compare a scratch C file")
    try_parser.add_argument("unit")
    try_parser.add_argument("function")
    try_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))

    objdiff_parser = subparsers.add_parser("setup-objdiff", help="create an objdiff sandbox for one scratch function")
    objdiff_parser.add_argument("unit")
    objdiff_parser.add_argument("function")
    objdiff_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))
    objdiff_parser.add_argument("--force", action="store_true")

    objdiff_build_parser = subparsers.add_parser("objdiff-build", help="compile one objdiff sandbox target object")
    objdiff_build_parser.add_argument("unit")
    objdiff_build_parser.add_argument("function")
    objdiff_build_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))
    objdiff_build_parser.add_argument("--build-image", action="store_true")

    open_objdiff_parser = subparsers.add_parser("open-objdiff", help="set up, build, and open objdiff for one function")
    open_objdiff_parser.add_argument("function")
    open_objdiff_parser.add_argument("--unit")
    open_objdiff_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))
    open_objdiff_parser.add_argument("--force", action="store_true")

    promote_parser = subparsers.add_parser("promote", help="copy matched scratch C into src and register it")
    promote_parser.add_argument("unit")
    promote_parser.add_argument("function")
    promote_parser.add_argument("--compiler", default="prodg", choices=["prodg"])
    promote_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))
    promote_parser.add_argument("--force", action="store_true")

    docker_parser = subparsers.add_parser("_docker_try", help=argparse.SUPPRESS)
    docker_parser.add_argument("unit")
    docker_parser.add_argument("function")
    docker_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))

    docker_objdiff_parser = subparsers.add_parser("_docker_objdiff_build", help=argparse.SUPPRESS)
    docker_objdiff_parser.add_argument("unit")
    docker_objdiff_parser.add_argument("function")
    docker_objdiff_parser.add_argument("--version", default="3.9.3", choices=sorted(SUPPORTED_PRODG))

    args = parser.parse_args()
    try:
        if args.command == "init":
            write_scratch(args.unit, args.function, force=args.force)
            return 0
        if args.command == "try":
            return run_try_in_docker(args.unit, args.function, version=args.version)
        if args.command == "setup-objdiff":
            write_objdiff_sandbox(args.unit, args.function, version=args.version, force=args.force)
            return 0
        if args.command == "objdiff-build":
            return run_objdiff_build_in_docker(
                args.unit,
                args.function,
                version=args.version,
                build_image=args.build_image,
            )
        if args.command == "open-objdiff":
            return open_objdiff(
                resolve_unit(args.function, args.unit),
                args.function,
                version=args.version,
                force=args.force,
            )
        if args.command == "promote":
            promote(args.unit, args.function, compiler=args.compiler, version=args.version, force=args.force)
            return 0
        if args.command == "_docker_try":
            return docker_try(args.unit, args.function, version=args.version)
        if args.command == "_docker_objdiff_build":
            return docker_objdiff_build(args.unit, args.function, version=args.version)
    except (ValueError, subprocess.CalledProcessError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    raise AssertionError(args.command)


if __name__ == "__main__":
    raise SystemExit(main())
