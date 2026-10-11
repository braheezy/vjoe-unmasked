#!/usr/bin/env python3
from __future__ import annotations

import argparse
import fcntl
import hashlib
from functools import lru_cache
import platform
import os
import json
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.function_manifest import FunctionReplacement, load_function_replacements
from tools.compiler_config import compiler_command, compiler_settings


VERSION = "GVJE08"
DTK_TAG = "v1.8.3"
WIBO_TAG = "1.0.0"
COMPILERS_TAG = "20251118"
LINKER_VERSION = Path("GC") / "1.3.2"
ASM_INSTRUCTION_RE = re.compile(
    r"/\*\s*([0-9A-F]{8})\s+[0-9A-F]{8}\s+((?:[0-9A-F]{2}\s+){3}[0-9A-F]{2})\s*\*/"
)
FUNCTION_HEADER_RE = re.compile(
    r"^# \.text:0x([0-9A-F]+) \| 0x[0-9A-F]+ \| size: 0x([0-9A-F]+)$"
)
FUNCTION_RE = re.compile(r"^\.fn\s+([^,\s]+)")
FUNCTION_DEFINITION_RE = re.compile(r"^[A-Za-z_][\w\s\*]*\b(?P<name>[A-Za-z_]\w*)\s*\(")
SYMBOL_ADDRESS_RE = re.compile(r"^(\S+) = \.\w+:0x([0-9A-F]+);")
SDA_BASE = 0x8033F660
COMPILE_CACHE_COUNTS = {"hits": 0, "misses": 0}


@lru_cache(maxsize=256)
def _tool_digest(path: str, size: int, mtime_ns: int) -> str:
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def tool_digest(path: Path) -> str:
    stat = path.stat()
    return _tool_digest(str(path.resolve()), stat.st_size, stat.st_mtime_ns)


def run(args: list[str | Path], *, env: dict[str, str] | None = None, check: bool = True) -> subprocess.CompletedProcess[str]:
    merged_env = os.environ.copy()
    if env:
        merged_env.update(env)
    return subprocess.run([str(arg) for arg in args], check=check, env=merged_env, text=True)


def run_output(args: list[str | Path], *, env: dict[str, str] | None = None) -> str:
    merged_env = os.environ.copy()
    if env:
        merged_env.update(env)
    result = subprocess.run(
        [str(arg) for arg in args],
        check=False,
        env=merged_env,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    return result.stdout


def ensure_tool(tool: str, path: Path, tag: str) -> None:
    if path.exists():
        return
    run(["python3", "tools/download_tool.py", tool, path, "--tag", tag])


def ensure_prodg_config(path: Path) -> Path:
    path.mkdir(parents=True, exist_ok=True)
    sn_ini = path / "sn.ini"
    content = "assembler_name=ngcasm.exe\nopt_assembler_name=ngcasm.exe\n"
    if not sn_ini.exists() or sn_ini.read_text() != content:
        sn_ini.write_text(content)
    return path


def print_prodg_versions(wibo: Path, compilers: Path) -> None:
    sn_path = ensure_prodg_config(Path("build") / "prodg")
    env = {"SN_NGC_PATH": sn_path.as_posix()}

    for version in ("3.5", "3.7", "3.9.3"):
        prodg = compilers / "ProDG" / version
        print(f"ProDG {version}")
        for line in run_output([wibo, prodg / "ngccc.exe", "-v"], env=env).splitlines():
            if line.startswith("NGCCC v"):
                print(line)
        for line in run_output([wibo, prodg / "NgcAs.exe", "-v"], env=env).splitlines():
            if line.startswith("ngcas version"):
                print(line)
                break
        print()


def write_linker_script(source: Path, output: Path) -> None:
    text = source.read_text()
    extra = "    lbl_80338710 = 0x80338710;\n"
    if "lbl_80338710" not in text:
        text = text.replace("    _stack_end =", extra + "    _stack_end =", 1)
    output.write_text(text)


def read_elf_sections(data: bytes | bytearray, source: Path) -> dict[str, dict[str, int | str]]:
    if data[:4] != b"\x7fELF" or data[5] != 2:
        raise ValueError(f"Expected big-endian ELF object: {source}")

    header = struct.unpack_from(">16sHHIIIIIHHHHHH", data, 0)
    e_shoff = header[6]
    e_shentsize = header[11]
    e_shnum = header[12]
    e_shstrndx = header[13]

    sections: list[dict[str, int | str]] = []
    for index in range(e_shnum):
        off = e_shoff + index * e_shentsize
        fields = struct.unpack_from(">IIIIIIIIII", data, off)
        sections.append(
            {
                "header_offset": off,
                "name_offset": fields[0],
                "type": fields[1],
                "offset": fields[4],
                "size": fields[5],
                "entsize": fields[9],
            }
        )

    shstr = sections[e_shstrndx]
    shstr_data = data[int(shstr["offset"]) : int(shstr["offset"]) + int(shstr["size"])]
    for section in sections:
        start = int(section["name_offset"])
        end = shstr_data.index(0, start)
        section["name"] = shstr_data[start:end].decode("ascii")

    return {str(section["name"]): section for section in sections}


def read_elf_section_data(source: Path, section_name: str) -> bytes:
    data = source.read_bytes()
    sections = read_elf_sections(data, source)
    section = sections[section_name]
    start = int(section["offset"])
    end = start + int(section["size"])
    return data[start:end]


def read_elf_symbols(source: Path, data: bytes | bytearray, sections: dict[str, dict[str, int | str]]) -> list[dict[str, int | str]]:
    symtab = sections[".symtab"]
    strtab = sections[".strtab"]
    sym_offset = int(symtab["offset"])
    sym_size = int(symtab["size"])
    sym_entsize = int(symtab["entsize"])
    str_data = data[int(strtab["offset"]) : int(strtab["offset"]) + int(strtab["size"])]
    section_by_index = {
        index: str(section["name"])
        for index, section in enumerate(sections.values())
    }

    symbols: list[dict[str, int | str]] = []
    for off in range(sym_offset, sym_offset + sym_size, sym_entsize):
        name_offset, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", data, off)
        if name_offset:
            end = str_data.index(0, name_offset)
            name = str_data[name_offset:end].decode("ascii")
        else:
            name = ""
        symbols.append(
            {
                "name": name,
                "value": value,
                "size": size,
                "type": info & 0xF,
                "section": section_by_index.get(shndx, ""),
            }
        )
    return symbols


def read_elf_relocations(source: Path, section_name: str) -> list[dict[str, int | str]]:
    data = source.read_bytes()
    sections = read_elf_sections(data, source)
    if section_name not in sections:
        return []
    symbols = read_elf_symbols(source, data, sections)
    rela = sections[section_name]
    rela_offset = int(rela["offset"])
    rela_size = int(rela["size"])
    rela_entsize = int(rela["entsize"])

    relocations: list[dict[str, int | str]] = []
    for off in range(rela_offset, rela_offset + rela_size, rela_entsize):
        r_offset, r_info, r_addend = struct.unpack_from(">IIi", data, off)
        relocations.append(
            {
                "offset": r_offset,
                "type": r_info & 0xFF,
                "symbol_index": r_info >> 8,
                "addend": r_addend,
                "symbol_name": str(symbols[r_info >> 8]["name"]),
                "symbol_section": str(symbols[r_info >> 8]["section"]),
                "symbol_value": int(symbols[r_info >> 8]["value"]),
            }
        )
    return relocations


def read_relocation_offsets(source: Path, section_name: str, relocation_types: set[int]) -> set[int]:
    data = source.read_bytes()
    sections = read_elf_sections(data, source)
    if section_name not in sections:
        return set()
    rela = sections[section_name]
    rela_offset = int(rela["offset"])
    rela_size = int(rela["size"])
    rela_entsize = int(rela["entsize"])

    offsets: set[int] = set()
    for off in range(rela_offset, rela_offset + rela_size, rela_entsize):
        r_offset, r_info = struct.unpack_from(">II", data, off)
        if r_info & 0xFF in relocation_types:
            offsets.add(r_offset)
    return offsets


def read_asm_text_base(asm_path: Path) -> int:
    for line in asm_path.read_text().splitlines():
        match = FUNCTION_HEADER_RE.match(line)
        if match:
            offset = int(match.group(1), 16)
            address = int(line.split("|")[1].strip(), 16)
            return address - offset
    raise ValueError(f"No .text functions found in {asm_path}")


def read_symbol_addresses(path: Path) -> dict[str, int]:
    symbols: dict[str, int] = {}
    for line in path.read_text().splitlines():
        match = SYMBOL_ADDRESS_RE.match(line)
        if match:
            symbols[match.group(1)] = int(match.group(2), 16)
    # Saved candidates may predate a verified symbol rename. Resolve their old
    # references to the same address without adding duplicate dtk definitions.
    aliases_path = path.with_name("symbol_aliases.json")
    if aliases_path.exists():
        aliases = json.loads(aliases_path.read_text())
        if not isinstance(aliases, dict):
            raise ValueError(f"{aliases_path}: expected old-name to current-name mappings")
        for old, current in aliases.items():
            if not isinstance(current, str) or current not in symbols:
                raise ValueError(f"{aliases_path}: unknown current symbol {current!r}")
            if old in symbols and symbols[old] != symbols[current]:
                raise ValueError(f"{aliases_path}: conflicting address for {old}")
            symbols[old] = symbols[current]
    return symbols


def apply_compiled_relocations(
    object_path: Path,
    text: bytearray,
    symbols: dict[str, int],
    *,
    base_address: int = 0,
    original_object: Path | None = None,
    original_offset: int = 0,
    original_size: int = 0,
) -> None:
    relocations = read_elf_relocations(object_path, ".rela.text")
    local_rodata = [r for r in relocations
                    if r["symbol_section"] == ".rodata"
                    and str(r["symbol_name"]) not in symbols]
    literal_targets = {}
    if local_rodata:
        if original_object is None or original_size <= 0:
            raise ValueError(f"Local .rodata requires original function context: {object_path}")
        literal_targets = map_local_rodata(
            object_path, local_rodata, original_object, original_offset, original_size, symbols,
        )

    def relocation_target(relocation: dict[str, int | str]) -> int:
        symbol_name = str(relocation["symbol_name"])
        if relocation["symbol_section"] == ".rodata" and symbol_name not in symbols:
            offset = int(relocation["symbol_value"]) + int(relocation["addend"])
            return literal_targets[offset]
        if symbol_name in symbols:
            return symbols[symbol_name] + int(relocation["addend"])
        if not relocation["symbol_section"]:
            raise ValueError(f"Unknown relocation symbol {symbol_name} in {object_path}")
        raise ValueError(f"Unmapped relocation target {symbol_name} in {object_path}")

    for relocation in relocations:
        offset = int(relocation["offset"])
        relocation_type = int(relocation["type"])
        # ADDR16 relocations point at the halfword, including the last two bytes
        # of a function. Do not read a full instruction from that address.
        instruction = (struct.unpack_from(">I", text, offset)[0]
                       if relocation_type not in {4, 5, 6, 32} else 0)

        if relocation["symbol_section"] == ".text" and relocation_type == 11:  # R_PPC_REL14
            target = int(relocation["symbol_value"]) + int(relocation["addend"])
            delta = target - offset
            instruction = (instruction & 0xFFFF0003) | (delta & 0xFFFC)
        elif relocation_type == 10:  # R_PPC_REL24
            if relocation["symbol_section"] == ".text":
                target = int(relocation["symbol_value"]) + int(relocation["addend"])
                delta = target - offset
            else:
                target = relocation_target(relocation)
                delta = target - (base_address + offset)
            instruction = (instruction & 0xFC000003) | (delta & 0x03FFFFFC)
        elif relocation_type == 4:  # R_PPC_ADDR16_LO
            target = relocation_target(relocation)
            struct.pack_into(">H", text, offset, target & 0xFFFF)
            continue
        elif relocation_type == 6:  # R_PPC_ADDR16_HA
            target = relocation_target(relocation)
            struct.pack_into(">H", text, offset, ((target + 0x8000) >> 16) & 0xFFFF)
            continue
        elif relocation_type == 5:  # R_PPC_ADDR16_HI
            target = relocation_target(relocation)
            struct.pack_into(">H", text, offset, (target >> 16) & 0xFFFF)
            continue
        elif relocation_type == 32:  # R_PPC_SDAREL16 (CodeWarrior r13 accesses)
            delta = relocation_target(relocation) - SDA_BASE
            if not -32768 <= delta <= 32767:
                raise ValueError(f"SDA displacement out of range in {object_path}")
            struct.pack_into(">H", text, offset, delta & 0xFFFF)
            continue
        elif relocation_type == 109:  # R_PPC_EMB_SDA21
            symbol_name = str(relocation["symbol_name"])
            if symbol_name not in symbols:
                raise ValueError(f"Unknown SDA21 symbol {symbol_name} in {object_path}")
            delta = symbols[symbol_name] + int(relocation["addend"]) - SDA_BASE
            instruction = (instruction & 0xFFE00000) | (13 << 16) | (delta & 0xFFFF)
        else:
            raise ValueError(f"Unsupported local relocation type {relocation_type} in {object_path}")
        struct.pack_into(">I", text, offset, instruction)


def external_rodata_literals(
    original: Path,
    names: set[str],
) -> dict[str, tuple[dict[str, int | str], bytes, list[dict[str, int | str]]]]:
    """Find definitions only in the original objects used by this split build."""
    literals = {}
    owners: dict[str, Path] = {}
    if not names:
        return literals
    config_path = Path("build") / VERSION / "config.json"
    config = json.loads(config_path.read_text())
    for unit in config["units"]:
        if not unit.get("object"):
            continue
        owner = Path(unit["object"])
        if owner.resolve() == original.resolve():
            continue
        data = owner.read_bytes()
        sections = read_elf_sections(data, owner)
        if ".rodata" not in sections:
            continue
        definitions = [s for s in read_elf_symbols(owner, data, sections)
                       if s["name"] in names and s["section"] == ".rodata"]
        if not definitions:
            continue
        pool = read_elf_section_data(owner, ".rodata")
        relocations = read_elf_relocations(owner, ".rela.rodata")
        for symbol in definitions:
            name = str(symbol["name"])
            if name in owners:
                raise ValueError(f"Ambiguous original .rodata owner for {name}: "
                                 f"{owners[name]} and {owner}")
            owners[name] = owner
            literals[name] = (symbol, pool, relocations)
    return literals


def map_local_rodata(
    compiled: Path,
    relocations: list[dict[str, int | str]],
    original: Path,
    function_offset: int,
    function_size: int,
    addresses: dict[str, int],
) -> dict[int, int]:
    """Reuse evidenced original literals; never infer addresses from expected opcodes.

    Only relocation-free 4/8-byte constants referenced by this original function
    are eligible, including definitions in another original split object.
    Equal bytes must identify exactly one linked address. This preserves the
    original data objects while compiling literal C expressions.
    """
    pool = read_elf_section_data(compiled, ".rodata")
    if read_elf_relocations(compiled, ".rela.rodata"):
        raise ValueError(f"Relocatable local .rodata is not a literal pool: {compiled}")
    offsets = sorted({int(r["symbol_value"]) + int(r["addend"]) for r in relocations})
    # ProDG can pad a float before a double or at the end of an 8-aligned
    # section. Direct floating-point loads establish the accessed width;
    # other uses retain the strict extent-based mapping below.
    text = read_elf_section_data(compiled, ".text")
    access_widths: dict[int, set[int]] = {}
    for relocation in relocations:
        if int(relocation["type"]) != 4:  # R_PPC_ADDR16_LO
            continue
        instruction_offset = int(relocation["offset"]) - 2
        if (instruction_offset < 0 or instruction_offset % 4
                or instruction_offset + 4 > len(text)):
            raise ValueError(f"Invalid local literal load relocation: {compiled}")
        instruction = struct.unpack_from(">I", text, instruction_offset)[0]
        width = {48: 4, 50: 8}.get(instruction >> 26, 0)  # lfs / lfd
        offset = int(relocation["symbol_value"]) + int(relocation["addend"])
        access_widths.setdefault(offset, set()).add(width)
    original_data = original.read_bytes()
    sections = read_elf_sections(original_data, original)
    original_symbols = read_elf_symbols(original, original_data, sections)
    original_pool = read_elf_section_data(original, ".rodata") if ".rodata" in sections else b""
    data_relocations = read_elf_relocations(original, ".rela.rodata")
    references = [r for r in read_elf_relocations(original, ".rela.text")
                  if function_offset <= int(r["offset"]) < function_offset + function_size
                  and r["symbol_section"] in {"", ".rodata"}
                  and int(r["addend"]) == 0 and str(r["symbol_name"]) in addresses]
    external_literals = external_rodata_literals(
        original, {str(r["symbol_name"]) for r in references if r["symbol_section"] == ""},
    )
    mapped = {}
    for index, offset in enumerate(offsets):
        limit = offsets[index + 1] if index + 1 < len(offsets) else len(pool)
        widths = access_widths.get(offset, set())
        if len(widths - {0}) > 1:
            raise ValueError(f"Conflicting local literal load widths .rodata+0x{offset:X}: {compiled}")
        width = next(iter(widths)) if len(widths) == 1 and 0 not in widths else limit - offset
        end = offset + width
        if offset < 0 or limit > len(pool) or end > limit or width not in {4, 8}:
            raise ValueError(f"Unsupported local literal extent .rodata+0x{offset:X}: {compiled}")
        if end != limit and (width != 4 or limit != ((end + 7) & ~7) or any(pool[end:limit])):
            raise ValueError(f"Unsupported local literal padding .rodata+0x{offset:X}: {compiled}")
        literal = pool[offset:end]
        candidates = set()
        for reference in references:
            if reference["symbol_section"] == ".rodata":
                symbol = original_symbols[int(reference["symbol_index"])]
                literal_pool, literal_relocations = original_pool, data_relocations
            else:
                evidence = external_literals.get(str(reference["symbol_name"]))
                if evidence is None:
                    continue
                symbol, literal_pool, literal_relocations = evidence
            name = str(symbol["name"])
            start = int(symbol["value"])
            # Original split symbols can include the same zero padding (for
            # example movie lbl_80202098). Retain the previous full-symbol
            # match only when the entire padded extent also agrees exactly.
            comparison_width = width
            comparison_literal = literal
            if end < limit and int(symbol["size"]) == limit - offset:
                comparison_width = limit - offset
                comparison_literal = pool[offset:limit]
            elif widths == {4} and int(symbol["size"]) == 8 and addresses[name] % 8 == 0:
                # A direct lfs can reference an original float whose symbol
                # includes zero alignment padding absent from the compiled pool.
                # Compare all eight original bytes, including that padding.
                comparison_width = 8
                comparison_literal = literal + bytes(4)
            if (int(reference["addend"]) != 0 or int(symbol["size"]) != comparison_width
                    or name not in addresses or start + comparison_width > len(literal_pool)):
                continue
            if any(start <= int(r["offset"]) < start + comparison_width for r in literal_relocations):
                continue
            if literal_pool[start:start + comparison_width] == comparison_literal:
                candidates.add(addresses[name])
        if len(candidates) != 1:
            raise ValueError(
                f"Local .rodata+0x{offset:X} ({literal.hex()}): "
                f"expected one original literal address, found {len(candidates)} in {original}"
            )
        mapped[offset] = candidates.pop()
    return mapped


def read_function_metadata(asm_path: Path) -> dict[str, dict[str, int]]:
    metadata: dict[str, dict[str, int]] = {}
    pending: tuple[int, int] | None = None
    for line in asm_path.read_text().splitlines():
        header = FUNCTION_HEADER_RE.match(line)
        if header:
            pending = (int(header.group(1), 16), int(header.group(2), 16))
            continue
        function = FUNCTION_RE.match(line)
        if function and pending:
            metadata[function.group(1)] = {"offset": pending[0], "size": pending[1]}
            pending = None
    return metadata


def read_asm_function_bytes(asm_path: Path, function_name: str) -> bytes:
    """Read the final linked instruction bytes emitted in a dtk asm function."""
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


def c_declarations(text: str) -> list[str]:
    """Collect complete top-level declarations and type definitions around asm stubs."""
    structural = re.sub(
        r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
        lambda match: re.sub(r"[^\n]", " ", match.group()),
        text, flags=re.DOTALL,
    ).splitlines()
    declarations, pending = [], []
    depth = 0
    for line, code in zip(text.splitlines(), structural):
        declaration = re.match(r"^\s*(?:typedef|extern)\b", code)
        type_definition = (re.match(r"^\s*(?:struct|union|enum)\b", code)
                           and "(" not in code.split("{", 1)[0])
        if depth == 0 and not pending and (declaration or type_definition):
            pending.append(line)
        elif pending:
            pending.append(line)
        depth += code.count("{") - code.count("}")
        if pending and depth == 0 and ";" in code:
            declarations.append("\n".join(pending))
            pending = []
    return declarations


def extract_c_function(source: Path, function_name: str) -> str:
    lines = source.read_text().splitlines()
    start_index = next(
        index
        for index, line in enumerate(lines)
        if (match := FUNCTION_DEFINITION_RE.match(line)) and match.group("name") == function_name
        and not re.match(r"^\s*(?:extern|typedef)\b", line)
        and not line.rstrip().endswith(";")
    )
    prefix = c_declarations("\n".join(lines[:start_index]))
    body: list[str] = []
    brace_depth = 0
    saw_open = False
    for line in lines[start_index:]:
        body.append(line)
        brace_depth += line.count("{")
        if "{" in line:
            saw_open = True
        brace_depth -= line.count("}")
        if saw_open and brace_depth == 0:
            break

    return "\n".join(prefix + [""] + body) + "\n"


def compile_c_function(
    wibo: Path,
    compilers: Path,
    source: Path,
    function_name: str,
    version: str,
    output: Path,
    *,
    unit: str = "",
    compiler: str = "prodg",
) -> None:
    settings = compiler_settings(unit, compiler=compiler, version=version)
    executable, env = compiler_command(compilers, settings)
    toolchain = executable.parent
    if compiler == "prodg":
        ensure_prodg_config(toolchain)

    temp_source = output.with_suffix(".c")
    temp_source.parent.mkdir(parents=True, exist_ok=True)
    code = extract_c_function(source, function_name)
    if not temp_source.exists() or temp_source.read_text() != code:
        temp_source.write_text(code)
    flags = settings["flags"]
    inputs = {
        "schema": 1, "source": code, "source_path": temp_source.as_posix(),
        "cwd": str(Path.cwd()), "compiler": compiler, "version": version, "flags": flags,
        "wibo": tool_digest(wibo),
        "toolchain": {path.relative_to(toolchain).as_posix(): tool_digest(path)
                      for path in sorted(toolchain.rglob("*")) if path.is_file()},
    }
    if compiler == "prodg":
        # The old cache already identifies ProDG through its toolchain hashes.
        inputs.pop("compiler")
    key = hashlib.sha256(json.dumps(inputs, sort_keys=True).encode()).hexdigest()
    cache = Path("build") / VERSION / "compiler-cache"
    cache.mkdir(parents=True, exist_ok=True)
    cached_object = cache / f"{key}.o"
    receipt = cache / f"{key}.json"
    # Identical inputs may be requested concurrently. Publish complete objects
    # and receipts only after successful compilation; corrupt objects are misses.
    with (cache / f"{key}.lock").open("a+") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        valid = False
        try:
            saved = json.loads(receipt.read_text())
            valid = (isinstance(saved, dict) and saved.get("key") == key and
                     hashlib.sha256(cached_object.read_bytes()).hexdigest() == saved.get("object_sha256"))
        except (OSError, ValueError):
            pass
        if valid:
            COMPILE_CACHE_COUNTS["hits"] += 1
        else:
            with tempfile.TemporaryDirectory(prefix="compile-", dir=cache) as directory:
                candidate = Path(directory) / output.name
                run([wibo, executable, *flags, "-o", candidate, temp_source], env=env)
                digest = hashlib.sha256(candidate.read_bytes()).hexdigest()
                candidate.replace(cached_object)
                temporary_receipt = Path(directory) / "receipt.json"
                temporary_receipt.write_text(json.dumps({"key": key, "object_sha256": digest,
                                                       "function": function_name, "compiler": compiler,
                                                       "version": version, "flags": flags}) + "\n")
                temporary_receipt.replace(receipt)
            COMPILE_CACHE_COUNTS["misses"] += 1
        shutil.copy2(cached_object, output)


def compile_c_source(
    wibo: Path,
    compilers: Path,
    source: Path,
    version: str,
    output: Path,
    *,
    unit: str = "",
    compiler: str = "prodg",
) -> None:
    settings = compiler_settings(unit, compiler=compiler, version=version)
    executable, env = compiler_command(compilers, settings)
    if compiler == "prodg":
        ensure_prodg_config(executable.parent)

    output.parent.mkdir(parents=True, exist_ok=True)
    run(
        [
            wibo,
            executable,
            *settings["flags"],
            *(["-i", str(source.parent), "-i", "include"] if compiler == "mwcc" else []),
            "-o",
            output,
            source,
        ],
        env=env,
    )


# Compatibility for existing explicitly ProDG callers.
def compile_prodg_function(wibo, compilers, source, function_name, version, output):
    compile_c_function(wibo, compilers, source, function_name, version, output)


def compile_prodg_source(wibo, compilers, source, version, output):
    compile_c_source(wibo, compilers, source, version, output)


def compile_function_replacements(
    *,
    wibo: Path,
    compilers: Path,
    build_dir: Path,
    replacements: list[FunctionReplacement],
) -> dict[str, tuple[Path, dict[str, dict[int, bytes]], dict[str, set[int]]]]:
    object_patches: dict[str, tuple[Path, dict[str, dict[int, bytes]], dict[str, set[int]]]] = {}
    symbols = read_symbol_addresses(Path("config") / VERSION / "symbols.txt")
    replacements_by_unit: dict[str, list[FunctionReplacement]] = {}
    for replacement in replacements:
        replacements_by_unit.setdefault(replacement.unit, []).append(replacement)

    for unit, functions in replacements_by_unit.items():
        asm_path = build_dir / "asm" / f"{unit}.s"
        metadata = read_function_metadata(asm_path)
        section_patches: dict[int, bytes] = {}
        for function_config in functions:
            function_name = function_config.name
            if function_name not in metadata:
                raise ValueError(f"{function_name} not found in {asm_path}")
            compiled = build_dir / "obj" / "src" / unit / f"{function_name}.o"
            compile_c_function(
                wibo,
                compilers,
                function_config.source,
                function_name,
                function_config.version,
                compiled,
                unit=unit,
                compiler=function_config.compiler,
            )
            text = bytearray(read_elf_section_data(compiled, ".text"))
            expected_size = metadata[function_name]["size"]
            if len(text) != expected_size:
                raise ValueError(
                    f"Unexpected {function_name} size: compiled 0x{len(text):X}, original 0x{expected_size:X}"
                )
            text_base = read_asm_text_base(asm_path)
            apply_compiled_relocations(
                compiled,
                text,
                symbols,
                base_address=text_base + metadata[function_name]["offset"],
                original_object=build_dir / "obj" / f"{unit}.o",
                original_offset=metadata[function_name]["offset"],
                original_size=expected_size,
            )
            section_patches[metadata[function_name]["offset"]] = bytes(text)

        object_path = Path("build") / VERSION / "obj" / f"{unit}.o"
        patched_path = build_dir / "replacement-obj" / f"{unit}.o"
        object_patches[object_path.as_posix()] = (patched_path, {".text": section_patches}, {})
    return object_patches


def read_asm_instruction_patches(asm_path: Path, text_base: int, offsets: set[int]) -> dict[int, bytes]:
    patches: dict[int, bytes] = {}
    for line in asm_path.read_text().splitlines():
        match = ASM_INSTRUCTION_RE.search(line)
        if not match:
            continue
        address = int(match.group(1), 16)
        offset = address - text_base
        if offset in offsets:
            patches[offset] = bytes.fromhex(match.group(2))
    missing = offsets - patches.keys()
    if missing:
        missing_text = ", ".join(f"0x{offset:X}" for offset in sorted(missing)[:8])
        raise ValueError(f"Missing asm bytes in {asm_path} for offsets: {missing_text}")
    return patches


def patch_object(
    source: Path,
    output: Path,
    *,
    section_patches: dict[str, dict[int, bytes]],
    relocation_drops: dict[str, set[int]],
) -> None:
    output.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, output)

    data = bytearray(output.read_bytes())
    sections_by_name = read_elf_sections(data, source)
    for section_name, patches in section_patches.items():
        section = sections_by_name[section_name]
        section_offset = int(section["offset"])
        for patch_offset, patch_bytes in patches.items():
            start = section_offset + patch_offset
            data[start : start + len(patch_bytes)] = patch_bytes

    for section_name, drop_offsets in relocation_drops.items():
        rela = sections_by_name[section_name]
        rela_offset = int(rela["offset"])
        rela_size = int(rela["size"])
        rela_entsize = int(rela["entsize"])

        kept = bytearray()
        for off in range(rela_offset, rela_offset + rela_size, rela_entsize):
            r_offset = struct.unpack_from(">I", data, off)[0]
            if r_offset not in drop_offsets:
                kept.extend(data[off : off + rela_entsize])

        data[rela_offset : rela_offset + len(kept)] = kept
        struct.pack_into(">I", data, int(rela["header_offset"]) + 20, len(kept))
    output.write_bytes(data)


def add_object_patch(
    patches: dict[str, tuple[Path, dict[str, dict[int, bytes]], dict[str, set[int]]]],
    source_name: str,
    patched_object: Path,
    *,
    section_patches: dict[str, dict[int, bytes]],
    relocation_drops: dict[str, set[int]],
) -> None:
    if source_name not in patches:
        patches[source_name] = (patched_object, section_patches, relocation_drops)
        return

    existing_object, existing_sections, existing_relocations = patches[source_name]
    if existing_object != patched_object:
        raise ValueError(f"Conflicting patched object path for {source_name}")
    for section_name, section_data in section_patches.items():
        existing_sections.setdefault(section_name, {}).update(section_data)
    for section_name, drop_offsets in relocation_drops.items():
        existing_relocations.setdefault(section_name, set()).update(drop_offsets)


def main() -> None:
    parser = argparse.ArgumentParser(description="Relink with wibo and the pinned GameCube compilers.")
    parser.add_argument("target", choices=["relink", "prodg-versions"])
    parser.add_argument("--tools-dir", type=Path, default=Path("build/native-tools"))
    args = parser.parse_args()
    if platform.system() != "Linux" or platform.machine() not in ("x86_64", "amd64"):
        parser.error("Relinking requires x86 Linux; use task vm-build on the host.")

    build_dir = Path("build") / VERSION
    native_tools = args.tools_dir
    dtk = native_tools / "dtk"
    wibo = native_tools / "wibo"
    compilers = Path("build") / "tools" / "compilers"

    ensure_tool("wibo", wibo, WIBO_TAG)
    ensure_tool("compilers", compilers, COMPILERS_TAG)

    if args.target == "prodg-versions":
        print_prodg_versions(wibo, compilers)
        return

    ensure_tool("dtk", dtk, DTK_TAG)

    config_path = build_dir / "config.json"
    config = json.loads(config_path.read_text())
    objects = [unit["object"] for unit in config["units"] if unit.get("object")]
    replacement_patches = compile_function_replacements(
        wibo=wibo,
        compilers=compilers,
        build_dir=build_dir,
        replacements=load_function_replacements(Path("config") / VERSION / "functions.json"),
    )
    print(f"Replacement compiler cache: {COMPILE_CACHE_COUNTS['hits']} reused, "
          f"{COMPILE_CACHE_COUNTS['misses']} compiled", flush=True)

    object_patches = {
        "build/GVJE08/obj/runtime/init.o": (
            build_dir / "replacement-obj" / "runtime" / "init.o",
            {
                ".init": {
                    0x08: bytes.fromhex("3c4080346042f660"),
                    0x60: bytes.fromhex("60a58710"),
                }
            },
            {".rela.init": {0x0A, 0x0E, 0x62}},
        )
    }
    for object_name in objects:
        source_object = Path(object_name)
        sda21_offsets = read_relocation_offsets(source_object, ".rela.text", {109})
        if not sda21_offsets:
            continue

        relative_object = source_object.relative_to(build_dir / "obj")
        asm_path = build_dir / "asm" / relative_object.with_suffix(".s")
        sda21_patches = read_asm_instruction_patches(
            asm_path,
            read_asm_text_base(asm_path),
            sda21_offsets,
        )
        add_object_patch(
            object_patches,
            object_name,
            build_dir / "replacement-obj" / relative_object,
            section_patches={".text": sda21_patches},
            relocation_drops={".rela.text": sda21_offsets},
        )
    for source_name, (patched_object, section_patches, relocation_drops) in replacement_patches.items():
        add_object_patch(
            object_patches,
            source_name,
            patched_object,
            section_patches=section_patches,
            relocation_drops=relocation_drops,
        )
    for source_name, (patched_object, section_patches, relocation_drops) in object_patches.items():
        patch_object(
            Path(source_name),
            patched_object,
            section_patches=section_patches,
            relocation_drops=relocation_drops,
        )
    objects = [object_patches[obj][0].as_posix() if obj in object_patches else obj for obj in objects]

    rsp = build_dir / "main.elf.rsp"
    rsp.write_text("\n".join(objects) + "\n")

    elf = build_dir / "main.elf"
    dol = build_dir / "main.dol"
    linker = compilers / LINKER_VERSION / "mwldeppc.exe"
    ldscript = build_dir / "relink.ldscript.lcf"
    write_linker_script(Path(config["ldscript"]), ldscript)

    run([wibo, linker, "-lcf", ldscript, "-o", elf, f"@{rsp}"])
    run([dtk, "elf2dol", elf, dol])


if __name__ == "__main__":
    main()
