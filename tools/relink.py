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


def seed_cached_function(cache: Path, inputs: dict, key: str) -> bool:
    """Copy a verified identical compile from the canonical build into a snapshot.

    Only the checkout location may differ. Path/time macros, directives and
    debug flags require a fresh compile; all source, flags and binary hashes
    remain in the normal cache key. Relocation/byte/full-DOL checks still run.
    """
    code = inputs['source']
    if ('#' in code or re.search(r'\b__(?:FILE|BASE_FILE|DATE|TIME|TIMESTAMP)__\b', code)
            or any(f.startswith(('-g', '-sym')) for f in inputs['flags'])):
        return False
    try:
        seed = json.loads((cache.parents[1]/'compiler-cache-source.json').read_text())
        canonical = Path(seed['root'])
        if not canonical.is_absolute() or canonical.resolve() == Path.cwd().resolve():
            return False
        old_inputs = dict(inputs, cwd=str(canonical))
        source_path = Path(inputs['source_path'])
        if source_path.is_absolute():
            old_inputs['source_path'] = str(canonical/source_path.relative_to(Path.cwd()))
        old_key = hashlib.sha256(json.dumps(old_inputs, sort_keys=True).encode()).hexdigest()
        previous = canonical/'build'/VERSION/'compiler-cache'/f'{old_key}.o'
        receipt = json.loads(previous.with_suffix('.json').read_text())
        data = previous.read_bytes()
        if receipt.get('key') != old_key or hashlib.sha256(data).hexdigest() != receipt.get('object_sha256'):
            return False
        with tempfile.TemporaryDirectory(prefix='seed-', dir=cache) as temporary:
            copied = Path(temporary)/'object.o'; copied.write_bytes(data)
            copied.replace(cache/f'{key}.o')
            saved = Path(temporary)/'receipt.json'
            saved.write_text(json.dumps(dict(receipt, key=key, reused_from=str(previous)))+'\n')
            saved.replace(cache/f'{key}.json')
        return True
    except (OSError, ValueError, KeyError, TypeError):
        return False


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


def map_local_jump_tables(compiled, references, original, function_offset,
                          function_size, addresses, base_address):
    """Reuse an original table only when every relocated branch target agrees.

    Never write new data or borrow expected instruction operands. Both tables
    must consist entirely of ADDR32 entries targeting this function, with a
    unique original table referenced by that function and an identical extent.
    """
    if original is None or function_size <= 0:
        raise ValueError("Local jump tables require original function context")
    if len(read_elf_section_data(compiled, ".text")) != function_size:
        raise ValueError("Local jump tables require matching function extent")

    def symbols(path):
        data = path.read_bytes()
        return read_elf_symbols(path, data, read_elf_sections(data, path))

    compiled_symbols = symbols(compiled)
    original_symbols = symbols(original)
    compiled_entries = read_elf_relocations(compiled, ".rela.data")
    original_entries = read_elf_relocations(original, ".rela.data")
    compiled_pool = read_elf_section_data(compiled, ".data")
    original_pool = read_elf_section_data(original, ".data")

    def targets(symbol, entries, pool, is_compiled):
        start, size = int(symbol["value"]), int(symbol["size"])
        if size <= 0 or size % 4 or start < 0 or start + size > len(pool):
            return None
        selected = [r for r in entries if start <= int(r["offset"]) < start + size]
        selected.sort(key=lambda r: int(r["offset"]))
        if [int(r["offset"]) for r in selected] != list(range(start, start + size, 4)):
            return None
        result = []
        for r in selected:
            if int(r["type"]) != 1 or r["symbol_section"] != ".text":
                return None
            if is_compiled:
                target = base_address + int(r["symbol_value"]) + int(r["addend"])
            else:
                name = str(r["symbol_name"])
                if name not in addresses:
                    return None
                target = addresses[name] + int(r["addend"])
            if not base_address <= target < base_address + function_size or target % 4:
                return None
            result.append(target)
        return result

    originals = []
    for r in read_elf_relocations(original, ".rela.text"):
        if (function_offset <= int(r["offset"]) < function_offset + function_size
                and r["symbol_section"] == ".data" and int(r["addend"]) == 0
                and str(r["symbol_name"]) in addresses):
            symbol = original_symbols[int(r["symbol_index"])]
            values = targets(symbol, original_entries, original_pool, False)
            if values is not None:
                originals.append((addresses[str(r["symbol_name"])], values))
    mapped = {}
    for r in references:
        if int(r["addend"]) != 0:
            raise ValueError("Interior local jump-table references are unsupported")
        symbol = compiled_symbols[int(r["symbol_index"])]
        values = targets(symbol, compiled_entries, compiled_pool, True)
        if values is None:
            # MWCC also references ordinary initialized tables through its
            # synthetic section base. Prove the complete pool and its owner.
            if (r["symbol_name"] == "...data.0" and int(symbol["value"]) == 0
                    and compiled_pool and not compiled_entries
                    and original_pool.count(compiled_pool) == 1):
                start = original_pool.index(compiled_pool)
                owners = {addresses[str(ref["symbol_name"])] for ref in
                          read_elf_relocations(original, ".rela.text")
                          if function_offset <= int(ref["offset"]) < function_offset + function_size
                          and ref["symbol_section"] == ".data" and not ref["addend"]
                          and int(ref["symbol_value"]) == start
                          and str(ref["symbol_name"]) in addresses}
                if len(owners) == 1 and not any(
                        start <= int(entry["offset"]) < start + len(compiled_pool)
                        for entry in original_entries):
                    mapped[int(r["symbol_index"])] = owners.pop()
                    continue
            raise ValueError(f"Unsupported local .data object {r['symbol_name']}: "
                             "not a complete intra-function ADDR32 jump table")
        candidates = {address for address, original_values in originals
                      if values == original_values}
        if len(candidates) != 1:
            raise ValueError(f"Local jump table {r['symbol_name']}: expected one exact original table, found {len(candidates)}")
        mapped[int(r["symbol_index"])] = candidates.pop()
    return mapped


def original_data_pool_address(compiled, original, offset, size, addresses, refs):
    """Identify an intact, relocation-free MWCC data pool by its original owner."""
    if original is None or size <= 0 or not refs:
        return None
    if any(r["type"] not in (4, 6) or r["addend"] or r["symbol_value"] for r in refs):
        return None
    if read_elf_relocations(compiled, ".rela.data"):
        return None
    pool = read_elf_section_data(compiled, ".data")
    if not pool:
        return None
    data = original.read_bytes()
    sections = read_elf_sections(data, original)
    if ".data" not in sections:
        return None
    original_pool = read_elf_section_data(original, ".data")
    original_refs = read_elf_relocations(original, ".rela.text")
    names = {r["symbol_name"] for r in original_refs
             if offset <= r["offset"] < offset + size and r["type"] in (4, 6)
             and not r["addend"] and r["symbol_section"] == ".data"}
    entries = read_elf_relocations(original, ".rela.data")
    matches = set()
    for symbol in read_elf_symbols(original, data, sections):
        name, start = symbol["name"], symbol["value"]
        if (name in names and name in addresses and symbol["section"] == ".data"
                and symbol["type"] == 1 and symbol["size"] == len(pool)
                and original_pool[start:start + len(pool)] == pool
                and not any(start <= r["offset"] < start + len(pool) for r in entries)):
            matches.add(addresses[name])
    return matches.pop() if len(matches) == 1 else None


def single_bss_pool_address(compiled, original, offset, size, addresses, refs):
    """Resolve a zero-addend section anchor to one complete, named retail BSS object."""
    if original is None or not refs or {r["type"] for r in refs} != {4, 6}:
        return None
    if any(r["symbol_value"] or r["addend"] for r in refs):
        return None
    data = compiled.read_bytes()
    sections = read_elf_sections(data, compiled)
    objects = [s for s in read_elf_symbols(compiled, data, sections)
               if s["section"] == ".bss" and s["type"] == 1]
    if len(objects) != 1 or sections[".bss"]["type"] != 8:
        return None
    obj = objects[0]
    name, length = obj["name"], obj["size"]
    if name not in addresses or obj["value"] or not length or length != sections[".bss"]["size"]:
        return None
    original_refs = [r for r in read_elf_relocations(original, ".rela.text")
                     if offset <= r["offset"] < offset + size and r["symbol_name"] == name]
    if {r["type"] for r in original_refs} != {4, 6} or any(r["addend"] for r in original_refs):
        return None
    # The text split may have only an undefined reference. Check the actual
    # storage definition, including its extent, in the original split inventory.
    owners = split_storage_definitions({name})[name]
    return addresses[name] if len(owners) == 1 and owners[0][1:4] == (".bss", 8, length) else None


def sdk_array_pool_address(compiled, original, offset, size, addresses, refs, function):
    """Verify the compiled array layout and its retail BSS owners before resolving the section base."""
    if original is None or not refs:
        return None
    pad_owners = (("lbl_80318E60", 16), ("lbl_80318E70", 112))
    movie_owners = (("lbl_80336928", 512), ("lbl_80336B28", 64), ("lbl_80336B68", 2048))
    layouts = {
        "fn_801CCDF0": ((("lbl_80318C48", 104), ("lbl_80318CB0", 104)),
                        (("dvdReadCommands", 60), (None, 4), ("dvdWorkaroundAlarm", 40),
                         ("dvdTimeoutAlarm", 40), ("dvdBreakAlarm", 40),
                         ("dvdPreviousRead", 12), ("dvdCurrentRead", 12))),
        "fn_801F3EB4": (movie_owners, (("movieClipTable", 512), ("movieDivTable", 64), ("movieMCDivTable", 2048))),
        "fn_801CF7AC": (pad_owners, (("PadType", 16), ("PadOrigin", 48), ("PadProbe", 16))),
        "fn_801CFE10": (pad_owners, (("PADInitType", 16), ("PADInitOrigin", 48), ("PADInitProbe", 16))),
        "fn_801D49A8": ((("lbl_8031C2E0", 0x780),),
                        (("axOutputWords", 0x500), ("axSurroundWords", 0x280))),
        "fn_801D58C4": ((("lbl_80320B40", 0x11400),),
                         (("syncPBs", 0x3B00), ("syncITD", 0x1000), ("syncUpdates", 0x4000))),
    }
    for name, (owners, members) in layouts.items():
        if addresses.get(name) == function:
            break
    else:
        return None
    anchor = owners[0][0]
    if anchor not in addresses:
        return None
    original_refs = [r for r in read_elf_relocations(original, ".rela.text")
                     if offset <= r["offset"] < offset + size and r["symbol_name"] == anchor]
    if (sorted((r["type"], r["addend"]) for r in refs) != [(4, 0), (6, 0)]
            or any(r["symbol_value"] for r in refs)
            or sorted((r["offset"], r["type"], r["addend"]) for r in refs)
            != sorted((r["offset"] - offset, r["type"], r["addend"]) for r in original_refs)):
        return None
    data = compiled.read_bytes()
    sections = read_elf_sections(data, compiled)
    objects = sorted((s["value"], s["name"], s["size"]) for s in read_elf_symbols(compiled, data, sections)
                     if s["section"] == ".bss" and s["type"] == 1)
    expected, position = [], 0
    for name, length in members:
        if name is not None:  # An unnamed span is alignment padding in NOBITS.
            expected.append((position, name, length))
        position += length
    if (sections[".bss"]["type"] != 8 or sections[".bss"]["size"] != position
            or objects != expected or position > sum(length for _, length in owners)):
        return None
    definitions = split_storage_definitions({name for name, _ in owners})
    first = None
    position = 0
    for name, length in owners:
        storage = definitions[name]
        if len(storage) != 1 or storage[0][1:4] != (".bss", 8, length):
            return None
        path, _, _, _, start = storage[0]
        if first is None:
            first = (path, start)
        if (path, start - position) != first or addresses.get(name) != addresses[anchor] + position:
            return None
        position += length
    return addresses[anchor]


def split_storage_definitions(names):
    """Locate named original objects, including definitions owned by other splits."""
    definitions = {name: [] for name in names}
    for unit in json.loads((Path("build") / VERSION / "config.json").read_text())["units"]:
        if not unit.get("object"):
            continue
        path = Path(unit["object"])
        data = path.read_bytes()
        sections = read_elf_sections(data, path)
        for symbol in read_elf_symbols(path, data, sections):
            name, section = symbol["name"], symbol["section"]
            if name in definitions and symbol["type"] == 1 and section:
                definitions[name].append((path, section, sections[section]["type"], symbol["size"], symbol["value"]))
    return definitions


def vi_configure_pools(compiled, original, offset, size, addresses, refs):
    """Verify VI's two MWCC anchors, including the separately owned timing dispatcher."""
    if original is None or size not in (0x4B0, 0x828):
        raise ValueError("Missing original VI initializer or configuration extent")
    data_anchor, bss_anchor = "lbl_8024E858", "lbl_80318D18"
    table, messages, position = "jumptable_8024EA4C", "lbl_8024EAB8", "lbl_80318E08"

    def inventory(path):
        raw = path.read_bytes()
        sections = read_elf_sections(raw, path)
        return sections, read_elf_symbols(path, raw, sections)

    def definition(symbols, name, section, kind):
        matches = [s for s in symbols if (s["name"], s["section"], s["type"]) == (name, section, kind)]
        if len(matches) != 1:
            raise ValueError(f"Ambiguous or missing VI object {name}")
        return matches[0]
    compiled_sections, emitted = inventory(compiled)
    retail_sections, retail = inventory(original)
    if compiled_sections.get(".data", {}).get("type") != 1 or retail_sections.get(".data", {}).get("type") != 1:
        raise ValueError("Missing initialized VI data section")
    original_refs = read_elf_relocations(original, ".rela.text")
    target_refs = [r for r in original_refs if offset <= r["offset"] < offset + size]
    for section, anchor in ((".data", data_anchor), (".bss", bss_anchor)):
        local = [r for r in refs if r["symbol_name"] == ".." + section + ".0"]
        actual = [r for r in target_refs if r["symbol_name"] == anchor]
        if (not all(r["symbol_section"] == section and r["symbol_value"] == 0 for r in local)
                or sorted((r["type"], r["addend"]) for r in local) != [(4, 0), (6, 0)]
                or sorted((r["type"], r["addend"]) for r in actual) != [(4, 0), (6, 0)]):
            raise ValueError(f"Unexpected VI {section} anchor references")
    layout = sorted((s["value"], s["size"], s["name"]) for s in emitted if s["section"] == ".bss" and s["type"] == 1)
    if (layout != [(0, 118, "viConfigureRegs"), (120, 118, "viConfigureShadowRegs"), (240, 88, "viConfigurePosition")]
            or compiled_sections[".bss"]["type"] != 8 or compiled_sections[".bss"]["size"] != 328):
        raise ValueError("Different VI register-shadow or position layout")
    owners = split_storage_definitions({bss_anchor, position})
    if any(len(entries) != 1 for entries in owners.values()):
        raise ValueError("Ambiguous VI BSS ownership")
    first, second = owners[bss_anchor][0], owners[position][0]
    if (first[1:4] != (".bss", 8, 240) or second != (first[0], ".bss", 8, 88, first[4] + 240)
            or addresses[position] != addresses[bss_anchor] + 240):
        raise ValueError("Different retail VI BSS owners")

    # The compiler's last string omits one byte of split-object alignment.
    owners = [definition(retail, name, ".data", 1) for name in (data_anchor, table, messages)]
    start = owners[0]["value"]
    if ([(s["value"] - start, s["size"]) for s in owners] != [(0, 500), (500, 108), (608, 340)]
            or any(addresses[s["name"]] - addresses[data_anchor] != s["value"] - start for s in owners)):
        raise ValueError("Different retail VI initialized-data ownership")
    payload = read_elf_section_data(compiled, ".data")
    # VIInit ends at the timing table. VIConfigure also emits its diagnostic strings.
    extent = 608 if size == 0x4B0 else 948
    valid_sizes = (608,) if size == 0x4B0 else (947, 948)
    if len(payload) not in valid_sizes or payload.ljust(extent, b"\0") != read_elf_section_data(original, ".data")[start:start + extent]:
        raise ValueError("VI version, timings or diagnostic strings differ")
    # Verify all dispatcher instructions and the bindings of its four relocations.
    local = definition(emitted, "viConfigureTimingContext", ".vi_context", 2)
    dispatchers = [s for s in retail if s["section"] == ".text" and s["type"] == 2 and s["size"]
                   and addresses.get(s["name"]) == addresses["fn_801CD8BC"]]
    if len(dispatchers) != 1:
        raise ValueError("Ambiguous or missing retail VI timing dispatcher")
    other = dispatchers[0]
    def body(path, symbol):
        section = read_elf_section_data(path, symbol["section"])
        return section[symbol["value"]:symbol["value"] + symbol["size"]]
    if local["size"] != other["size"] or body(compiled, local) != body(original, other):
        raise ValueError("VI timing dispatcher code differs")
    tables = [s for s in emitted if s["section"] == ".data" and s["type"] == 1
              and (s["value"], s["size"]) == (500, 108)]
    if len(tables) != 1:
        raise ValueError("Ambiguous or missing compiled VI timing table")

    def bindings(relocations, symbol, names):
        return sorted((r["offset"] - symbol["value"], r["type"],
                       names.get((r["symbol_section"], r["symbol_name"], r["symbol_value"])), r["addend"])
                      for r in relocations if symbol["value"] <= r["offset"] < symbol["value"] + symbol["size"])
    expected = [(6, 6, data_anchor, 0), (10, 4, data_anchor, 0), (18, 6, table, 0), (22, 4, table, 0)]
    compiled_names = {(".data", "...data.0", 0): data_anchor, (".data", tables[0]["name"], 500): table}
    original_names = {(".data", data_anchor, start): data_anchor, (".data", table, start + 500): table}
    if (bindings(read_elf_relocations(compiled, ".rela.vi_context"), local,
                 compiled_names) != expected or bindings(original_refs, other, original_names) != expected):
        raise ValueError("VI timing dispatcher references differ")
    def entries(rows, origin, name, section, value):
        result = []
        for r in rows:
            if (r["type"], r["symbol_name"], r["symbol_section"], r["symbol_value"]) != (1, name, section, value):
                raise ValueError("VI timing table target differs")
            if r["addend"] % 4 or not 0 <= r["addend"] < local["size"]:
                raise ValueError("VI timing table entry outside dispatcher")
            result.append((r["offset"] - origin, r["addend"]))
        return sorted(result)
    actual = [r for r in read_elf_relocations(original, ".rela.data") if start <= r["offset"] < start + 948]
    generated = entries(read_elf_relocations(compiled, ".rela.data"), 0, local["name"], local["section"], local["value"])
    if ([off for off, _ in generated] != list(range(500, 608, 4))
            or generated != entries(actual, start, other["name"], ".text", other["value"])):
        raise ValueError("VI timing table entries differ")
    return {"...data.0": addresses[data_anchor], "...bss.0": addresses[bss_anchor]}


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
    # MWCC hoists a single address for GXInit's adjacent static objects.
    # The original object references the named gxData anchor. Only resolve
    # this pool when the standalone compilation reproduces its known layout.
    bss_pool = [r for r in relocations if r["symbol_name"] == "...bss.0"
               and r["symbol_section"] == ".bss"]
    if bss_pool and base_address == symbols.get("GXInit") and original_object is not None:
        data = object_path.read_bytes()
        sections = read_elf_sections(data, object_path)
        layout = {(s["name"], s["value"], s["size"])
                  for s in read_elf_symbols(object_path, data, sections)
                  if s["section"] == ".bss" and s["type"] == 1}
        anchor = symbols.get("gxData")
        if (anchor is not None and original_size == 0x890
                and layout == {("gxData", 0, 0x4F8), ("FifoObj", 0x4F8, 0x80)}
                and sections[".bss"]["size"] == 0x578
                and all(r["symbol_value"] == 0 and r["addend"] in (0, 0x4F8) for r in bss_pool)
                and any(original_offset <= r["offset"] < original_offset + original_size
                        and r["symbol_name"] == f"gxData_{anchor:08X}" and r["addend"] == 0
                        for r in read_elf_relocations(original_object, ".rela.text"))):
            symbols = {**symbols, "...bss.0": anchor}
    local_rodata = [r for r in relocations
                    if r["symbol_section"] in {".rodata", ".sdata", ".sdata2"}
                    and str(r["symbol_name"]) not in symbols]
    # The DVD command queue is the first 60 bytes of a named 104-byte
    # workspace. MWCC uses the section anchor when it sees the definition.
    if (bss_pool and original_object is not None and original_size == 0x84
            and base_address == symbols.get("fn_801CCB6C")):
        data = object_path.read_bytes()
        sections = read_elf_sections(data, object_path)
        objects = [(s["name"], s["value"], s["size"])
                   for s in read_elf_symbols(object_path, data, sections)
                   if s["section"] == ".bss" and s["type"] == 1]
        name = "lbl_80318C48"
        references = read_elf_relocations(original_object, ".rela.text")
        original_kinds = {r["type"] for r in references
                          if original_offset <= r["offset"] < original_offset + original_size
                          and r["symbol_name"] == name and r["addend"] == 0}
        if (objects == [(name, 0, 104)] and sections[".bss"]["size"] == 104
                and {r["type"] for r in bss_pool} == original_kinds == {4, 6}
                and all(r["symbol_value"] == r["addend"] == 0 for r in bss_pool)
                and name in symbols):
            symbols = {**symbols, "...bss.0": symbols[name]}
    if bss_pool and base_address in (symbols.get("VIConfigure"), symbols.get("fn_801CDB5C")):
        symbols = {**symbols, **vi_configure_pools(object_path, original_object, original_offset,
                                                  original_size, symbols, relocations)}
    if bss_pool and "...bss.0" not in symbols:
        address = single_bss_pool_address(object_path, original_object, original_offset,
                                          original_size, symbols, bss_pool)
        if address is None:
            address = sdk_array_pool_address(object_path, original_object, original_offset,
                                             original_size, symbols, bss_pool, base_address)
        if address is not None:
            symbols = {**symbols, "...bss.0": address}
    pool_refs = [r for r in relocations if r["symbol_name"] == "...data.0"
                 and r["symbol_section"] == ".data"]
    if pool_refs:
        address = original_data_pool_address(object_path, original_object, original_offset,
                                             original_size, symbols, pool_refs)
        if address is not None:
            symbols = {**symbols, "...data.0": address}
    local_tables = [r for r in relocations if r["symbol_section"] == ".data"
                    and str(r["symbol_name"]) not in symbols]
    table_targets = map_local_jump_tables(
        object_path, local_tables, original_object, original_offset,
        original_size, symbols, base_address) if local_tables else {}
    literal_targets = {}
    if local_rodata:
        if original_object is None or original_size <= 0:
            raise ValueError(f"Local literals require original function context: {object_path}")
        for section in sorted({str(r["symbol_section"]) for r in local_rodata}):
            mapped = map_local_rodata(
                object_path, [r for r in local_rodata if r["symbol_section"] == section],
                original_object, original_offset, original_size, symbols, pool_section=section)
            literal_targets.update({(section, offset): address for offset, address in mapped.items()})

    def relocation_target(relocation: dict[str, int | str]) -> int:
        symbol_name = str(relocation["symbol_name"])
        if relocation["symbol_section"] == ".data" and symbol_name not in symbols:
            return table_targets[int(relocation["symbol_index"])]
        if relocation["symbol_section"] in {".rodata", ".sdata", ".sdata2"} and symbol_name not in symbols:
            offset = int(relocation["symbol_value"]) + int(relocation["addend"])
            return literal_targets[(str(relocation["symbol_section"]), offset)]
        if symbol_name in symbols:
            return symbols[symbol_name] + int(relocation["addend"])
        if not relocation["symbol_section"]:
            raise ValueError(f"Unknown relocation symbol {symbol_name} in {object_path}")
        raise ValueError(f"Unmapped relocation target {symbol_name} in {object_path}")

    for relocation in relocations:
        offset = int(relocation["offset"])
        relocation_type = int(relocation["type"])
        if relocation_type == 109:
            # GNU points SDA21 at the instruction; MWCC points at its low
            # halfword. Both relocations rewrite RA and the immediate in the
            # same aligned instruction, never the following instruction.
            if offset % 4 not in {0, 2}:
                raise ValueError(f"Unaligned SDA21 relocation in {object_path}: {offset}")
            offset -= offset % 4
            if offset < 0 or offset + 4 > len(text):
                raise ValueError(f"SDA21 relocation outside .text in {object_path}: {offset}")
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
            # This executable uses the established r13 base for its small-data
            # sections, including .sdata2 (confirmed by original linked loads).
            delta = relocation_target(relocation) - SDA_BASE
            if not -32768 <= delta <= 32767:
                raise ValueError(f"SDA21 displacement out of range in {object_path}")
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
        if not {".rodata", ".sdata", ".sdata2"}.intersection(sections):
            continue
        definitions = [s for s in read_elf_symbols(owner, data, sections)
                       if s["name"] in names and s["section"] in {".rodata", ".sdata", ".sdata2"}]
        if not definitions:
            continue
        for symbol in definitions:
            section = str(symbol["section"])
            pool = read_elf_section_data(owner, section)
            relocations = read_elf_relocations(owner, ".rela" + section)
            name = str(symbol["name"])
            if name in owners:
                raise ValueError(f"Ambiguous original literal owner for {name}: "
                                 f"{owners[name]} and {owner}")
            owners[name] = owner
            literals[name] = (symbol, pool, relocations)
    return literals


def takes_absolute_address(text: bytes, references: list[dict[str, int | str]]) -> bool:
    """Recognize the HA/LO address construction used for a read-only table."""
    high_halves = {int(ref["offset"]) - 2 for ref in references if ref["type"] == 6}
    for ref in references:
        pos = int(ref["offset"]) - 2
        if ref["type"] != 4 or pos < 0 or pos % 4 or pos + 4 > len(text):
            continue
        low = struct.unpack_from(">I", text, pos)[0]
        base = (low >> 16) & 31
        if low >> 26 != 14 or base == 0:  # addi
            continue
        # Follow the base back through the straight-line table-copy setup.
        # Only skip instructions known to preserve that register.
        for previous in range(pos - 4, -1, -4):
            word = struct.unpack_from(">I", text, previous)[0]
            opcode = word >> 26
            if opcode in {36, 38, 44}:  # stw, stb, sth, without update
                continue
            if opcode not in {14, 15, 32, 34, 40}:  # addi, addis, lwz, lbz, lhz
                break
            if (word >> 21) & 31 != base:
                continue
            if previous in high_halves and opcode == 15 and (word >> 16) & 31 == 0:
                return True
            break
    return False


def map_local_rodata(
    compiled: Path,
    relocations: list[dict[str, int | str]],
    original: Path,
    function_offset: int,
    function_size: int,
    addresses: dict[str, int],
    *, pool_section: str = ".rodata",
) -> dict[int, int]:
    """Reuse evidenced original literals; never infer addresses from expected opcodes.

    Match relocation-free scalar constants and entire addressed read-only tables
    referenced by this function, including definitions in another split object.
    Equal bytes must identify exactly one linked address. This preserves the
    original data objects while compiling literal C expressions.
    """
    if pool_section not in {".rodata", ".sdata", ".sdata2"}:
        raise ValueError(f"Unsupported literal section: {pool_section}")
    pool = read_elf_section_data(compiled, pool_section)
    if read_elf_relocations(compiled, ".rela" + pool_section):
        raise ValueError(f"Relocatable local {pool_section} is not a literal pool: {compiled}")
    def addressing_mode(relocation):
        kind = int(relocation["type"])
        if kind in {4, 5, 6}:
            return "absolute"
        if kind in {32, 109}:
            return "small-data"
        return f"relocation-{kind}"

    offsets = sorted({int(r["symbol_value"]) + int(r["addend"]) for r in relocations})
    compiled_modes: dict[int, set[str]] = {}
    for relocation in relocations:
        offset = int(relocation["symbol_value"]) + int(relocation["addend"])
        compiled_modes.setdefault(offset, set()).add(addressing_mode(relocation))
    # ProDG can pad a float before a double or at the end of an 8-aligned
    # section. Direct floating-point loads establish the accessed width;
    # other uses retain the strict extent-based mapping below.
    text = read_elf_section_data(compiled, ".text")
    access_widths: dict[int, set[int]] = {}
    for relocation in relocations:
        if int(relocation["type"]) not in {4, 32, 109}:
            continue
        instruction_offset = (int(relocation["offset"]) & ~3 if int(relocation["type"]) == 109
                              else int(relocation["offset"]) - 2)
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
    literal_sections = {".rodata", ".sdata", ".sdata2"}
    original_pools = {section: read_elf_section_data(original, section)
                      for section in literal_sections if section in sections}
    data_relocations = {section: read_elf_relocations(original, ".rela" + section)
                        for section in original_pools}
    references = [r for r in read_elf_relocations(original, ".rela.text")
                  if function_offset <= int(r["offset"]) < function_offset + function_size
                  and r["symbol_section"] in literal_sections | {""}
                  and int(r["addend"]) == 0 and str(r["symbol_name"]) in addresses]
    original_modes: dict[str, set[str]] = {}
    for reference in references:
        original_modes.setdefault(str(reference["symbol_name"]), set()).add(addressing_mode(reference))
    # A large split symbol can contain several constants. A direct original
    # lfs/lfd relocation proves the accessed prefix width without treating the
    # rest of the symbol as alignment padding or copying expected operands.
    original_text = read_elf_section_data(original, ".text")
    original_access_widths: dict[str, set[int]] = {}
    for reference in references:
        if int(reference["type"]) not in {4, 32, 109}:
            continue
        position = (int(reference["offset"]) & ~3 if int(reference["type"]) == 109
                    else int(reference["offset"]) - 2)
        if position < 0 or position % 4 or position + 4 > len(original_text):
            continue
        instruction = struct.unpack_from(">I", original_text, position)[0]
        original_access_widths.setdefault(str(reference["symbol_name"]), set()).add(
            {48: 4, 50: 8}.get(instruction >> 26, 0))
    external_literals = external_rodata_literals(
        original, {str(r["symbol_name"]) for r in references if r["symbol_section"] == ""},
    )
    mapped = {}
    for index, offset in enumerate(offsets):
        limit = offsets[index + 1] if index + 1 < len(offsets) else len(pool)
        widths = access_widths.get(offset, set())
        if len(widths - {0}) > 1:
            raise ValueError(f"Conflicting local literal load widths {pool_section}+0x{offset:X}: {compiled}")
        width = next(iter(widths)) if len(widths) == 1 and 0 not in widths else limit - offset
        end = offset + width
        aggregate = width > 8
        if aggregate:
            uses = [r for r in relocations if int(r["symbol_value"]) + int(r["addend"]) == offset]
            if (pool_section != ".rodata" or widths != {0} or compiled_modes[offset] != {"absolute"}
                    or not takes_absolute_address(text, uses)):
                raise ValueError(f"Unsupported local literal extent {pool_section}+0x{offset:X}: {compiled}")
        if offset < 0 or limit > len(pool) or end > limit or (not aggregate and width not in {4, 8}):
            raise ValueError(f"Unsupported local literal extent {pool_section}+0x{offset:X}: {compiled}")
        if end != limit and (width != 4 or limit != ((end + 7) & ~7) or any(pool[end:limit])):
            raise ValueError(f"Unsupported local literal padding {pool_section}+0x{offset:X}: {compiled}")
        literal = pool[offset:end]
        candidates = set()
        for reference in references:
            # Equal constants in absolute and SDA pools are not interchangeable:
            # require original relocation evidence for every compiled address mode.
            # This selects by relocation semantics, never expected operand bytes.
            if not compiled_modes[offset] <= original_modes[str(reference["symbol_name"])]:
                continue
            if reference["symbol_section"] in literal_sections:
                symbol = original_symbols[int(reference["symbol_index"])]
                section = str(reference["symbol_section"])
                literal_pool, literal_relocations = original_pools[section], data_relocations[section]
            else:
                evidence = external_literals.get(str(reference["symbol_name"]))
                if evidence is None:
                    continue
                symbol, literal_pool, literal_relocations = evidence
            name = str(symbol["name"])
            start = int(symbol["value"])
            if aggregate:
                if symbol["section"] != ".rodata" or symbol["type"] != 1 or int(symbol["size"]) != width:
                    continue
                uses = [r for r in references if r["symbol_name"] == name]
                if not takes_absolute_address(original_text, uses):
                    continue
            # Original split symbols can include the same zero padding (for
            # example movie lbl_80202098). Retain the previous full-symbol
            # match only when the entire padded extent also agrees exactly.
            comparison_width = width
            comparison_literal = literal
            grouped_prefix = (int(symbol["size"]) > 8 and widths == {width}
                              and original_access_widths.get(name) == {width})
            if grouped_prefix:
                # Only the directly referenced first element is eligible.
                # Original and compiled bytes still agree exactly, and both
                # access widths, relocation freedom and address uniqueness
                # must be established below. Interior/addend searches stay off.
                pass
            elif end < limit and int(symbol["size"]) == limit - offset:
                comparison_width = limit - offset
                comparison_literal = pool[offset:limit]
            elif widths == {4} and int(symbol["size"]) == 8 and addresses[name] % 8 == 0:
                # A direct lfs can reference an original float whose symbol
                # includes zero alignment padding absent from the compiled pool.
                # Compare all eight original bytes, including that padding.
                comparison_width = 8
                comparison_literal = literal + bytes(4)
            if (int(reference["addend"]) != 0
                    or (not grouped_prefix and int(symbol["size"]) != comparison_width)
                    or name not in addresses or start + comparison_width > len(literal_pool)):
                continue
            if any(start <= int(r["offset"]) < start + comparison_width for r in literal_relocations):
                continue
            if literal_pool[start:start + comparison_width] == comparison_literal:
                candidates.add(addresses[name])
        if len(candidates) != 1:
            raise ValueError(
                f"Local {pool_section}+0x{offset:X} ({literal.hex()}): "
                f"expected one original literal address, found {len(candidates)} in {original} (compiled {compiled})"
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


def _declarations_with_lines(text: str) -> list[tuple[int, str]]:
    """Collect complete top-level declarations and type definitions around asm stubs."""
    structural = re.sub(
        r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
        lambda match: re.sub(r"[^\n]", " ", match.group()),
        text, flags=re.DOTALL,
    ).splitlines()
    declarations, pending = [], []
    depth = 0
    private_scope = 0
    for index, (line, code) in enumerate(zip(text.splitlines(), structural)):
        # Function-specific helpers travel with their pragma region. Keeping
        # them out of the shared prefix also keeps subsequent extractions clean.
        if private_scope or re.fullmatch(r"#pragma push /\* (?:\w+ context|context for \w+(?: \w+)*) \*/", line):
            if re.match(r"^#pragma push\b", line):
                private_scope += 1
            elif line == "#pragma pop":
                private_scope -= 1
        declaration = re.match(r"^\s*(?:typedef|extern|static\s+inline)\b", code)
        type_definition = (re.match(r"^\s*(?:struct|union|enum)\b", code)
                           and "(" not in code.split("{", 1)[0])
        if depth == 0 and not pending and (declaration or type_definition):
            pending.append(line)
        elif pending:
            pending.append(line)
        depth += code.count("{") - code.count("}")
        closes_inline = (pending and code.strip().endswith("}")
                         and re.match(r"^\s*static\s+inline\b", pending[0]))
        if pending and depth == 0 and (";" in code or closes_inline):
            if not (private_scope and re.match(r"^\s*static\s+inline\b", pending[0])):
                declarations.append((index, "\n".join(pending)))
            pending = []
    return declarations


def c_declarations(text: str) -> list[str]:
    """Collect complete top-level declarations and type definitions around asm stubs."""
    return [declaration for _, declaration in _declarations_with_lines(text)]


@lru_cache(maxsize=64)
def _source_index(text: str):
    # Parse each source generation once, rather than its ever-growing prefix
    # once per replacement. The content and declaration order are unchanged.
    lines = text.splitlines()
    definitions = {}
    shared_context = {}
    for index, line in enumerate(lines):
        if line.startswith("#pragma push /* context for "):
            names = re.fullmatch(r"#pragma push /\* context for ((?:\w+ )*\w+) \*/", line)
            if not names:
                raise ValueError(f"Malformed shared compiler context: {line}")
            depth = 1
            for end in range(index + 1, len(lines)):
                if lines[end].startswith("#pragma push"):
                    depth += 1
                elif lines[end] == "#pragma pop":
                    depth -= 1
                    if depth == 0:
                        break
            else:
                raise ValueError(f"Unclosed shared compiler context: {line}")
            for name in names[1].split():
                # Keep the predecessor's compiler state through the target.
                # The pop scopes the block in the combined source only.
                shared_context[name] = lines[index:end]
        match = FUNCTION_DEFINITION_RE.match(line)
        if (match and not re.match(r"^\s*(?:extern|typedef)\b", line)
                and not line.rstrip().endswith(";")):
            definitions.setdefault(match.group("name"), index)
    return lines, definitions, _declarations_with_lines(text), shared_context


def extract_c_function(source: Path, function_name: str, *, source_text: str | None = None) -> str:
    lines, definitions, declarations, shared_context = _source_index(source.read_text() if source_text is None else source_text)
    if function_name not in definitions:
        raise StopIteration(function_name)
    start_index = definitions[function_name]
    # A file-scope pragma region may contain private MWCC storage and macros
    # used by this definition. Keep the entire region together when extracting.
    marker = f"#pragma push /* {function_name} context */"
    region_start = lines.index(marker) if marker in lines[:start_index] else start_index
    prefix = [declaration for end, declaration in declarations if end < region_start]
    prefix.extend(shared_context.get(function_name, ()))
    prefix.extend(lines[region_start:start_index])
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


def isolated_mwcc_source(code: str) -> str:
    """Materialize marked storage only in the disposable text-replacement input."""
    # Ordinary C points into the split owner's storage. Only the disposable
    # compiler input recreates the original arrays used to form the section base.
    array_marker = "/* Isolated MWCC BSS array"
    if array_marker in code:
        pattern = (r"^/\* Isolated MWCC BSS array \[(0x[\da-fA-F]+|[1-9]\d*)\]\. \*/\n"
                   r"static (\w+) \*const (\w+) = ([^;\n]+);$")
        bindings = {
            "dvdReadCommands": ("DVDQueueCommand", 3, "lbl_80318C48.queue.commands"),
            "dvdWorkaroundAlarm": ("OSAlarm", 1, "&lbl_80318C48.queue.workaroundAlarm"),
            "dvdTimeoutAlarm": ("OSAlarm", 1, "&lbl_80318CB0.timeoutAlarm"),
            "dvdBreakAlarm": ("OSAlarm", 1, "&lbl_80318CB0.breakAlarm"),
            "dvdPreviousRead": ("DVDInterruptBuffer", 1, "&lbl_80318CB0.previous"),
            "dvdCurrentRead": ("DVDInterruptBuffer", 1, "&lbl_80318CB0.current"),
            "movieClipTable": ("u8", 512, "lbl_80336928"),
            "movieDivTable": ("s32", 16, "lbl_80336B28"),
            "movieMCDivTable": ("s32", 512, "lbl_80336B68"),
            "PadType": ("u32", 4, "lbl_80318E60"),
            "PadOrigin": ("PADStatus", 4, "lbl_80318E70.origin"),
            "PadProbe": ("u32", 4, "lbl_80318E70.probe"),
            "axOutputWords": ("u32", 320, "(u32*)lbl_8031C2E0.output"),
            "axSurroundWords": ("u32", 160, "(u32*)lbl_8031C2E0.output+320"),
            "syncPBs": ("AXSyncPB", 64, "(AXSyncPB*)lbl_80320B40"),
            "syncITD": ("u8", 0x1000, "(u8*)lbl_80320B40+0x3B00"),
            "syncUpdates": ("u8", 0x4000, "(u8*)lbl_80320B40+0x4B00"),
        }

        def array_definition(match):
            count, element, name, backing = match.groups()
            key = name.replace("PADInit", "Pad", 1) if name.startswith("PADInit") else name
            if bindings.get(key) != (element, int(count, 0), "".join(backing.split())):
                raise ValueError(f"Unverified MWCC BSS array binding: {name}")
            return f"static {element} {name}[{count}];"

        code = re.sub(pattern, array_definition, code, flags=re.MULTILINE)
        if array_marker in code:
            raise ValueError("Malformed isolated MWCC BSS array")
    marker = "/* Isolated MWCC BSS anchor. */\n"
    if marker not in code:
        return code
    pattern = re.escape(marker) + r"extern (\w+\s+\w+(?:\[\d+\])?;)"
    result, count = re.subn(pattern, r"\1", code)
    if count != 1 or marker in result:
        raise ValueError("Expected one marked external MWCC BSS object")
    return result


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
    source_text: str | None = None,
) -> None:
    settings = compiler_settings(unit, function=function_name, compiler=compiler, version=version)
    executable, env = compiler_command(compilers, settings)
    toolchain = executable.parent
    if compiler == "prodg":
        ensure_prodg_config(toolchain)

    temp_source = output.with_suffix(".cpp" if "-lang=c++" in settings["flags"] else ".c")
    temp_source.parent.mkdir(parents=True, exist_ok=True)
    code = extract_c_function(source, function_name, source_text=source_text)
    if compiler == "mwcc":
        code = isolated_mwcc_source(code)
    if "-lang=c++" in settings["flags"]:
        code = 'extern "C" {\n' + code + '}\n'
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
        if not valid:
            valid = seed_cached_function(cache, inputs, key)
        if valid:
            COMPILE_CACHE_COUNTS["hits"] += 1
        else:
            with tempfile.TemporaryDirectory(prefix="compile-", dir=cache) as directory:
                candidate = Path(directory) / output.name
                run_c_compiler(wibo,executable,flags,temp_source,candidate,compiler=compiler,env=env)
                digest = hashlib.sha256(candidate.read_bytes()).hexdigest()
                candidate.replace(cached_object)
                temporary_receipt = Path(directory) / "receipt.json"
                temporary_receipt.write_text(json.dumps({"key": key, "object_sha256": digest,
                                                       "function": function_name, "compiler": compiler,
                                                       "version": version, "flags": flags}) + "\n")
                temporary_receipt.replace(receipt)
            COMPILE_CACHE_COUNTS["misses"] += 1
        shutil.copy2(cached_object, output)


def run_c_compiler(wibo, executable, flags, source, output, *, compiler, env):
    """Keep legacy compiler/assembler output paths short in nested worktrees."""
    Path('build').mkdir(exist_ok=True)
    descriptor,name=tempfile.mkstemp(prefix=compiler+'-',suffix='.o',dir='build')
    os.close(descriptor)
    temporary=Path(name)
    short=temporary.relative_to(Path.cwd()) if temporary.is_absolute() else temporary
    try:
        run([wibo,executable,*flags,'-o',short,source],env=env)
        shutil.move(str(temporary),str(output))
    finally:
        temporary.unlink(missing_ok=True)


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
    settings = compiler_settings(unit, function=source.stem, compiler=compiler, version=version)
    executable, env = compiler_command(compilers, settings)
    if compiler == "prodg":
        ensure_prodg_config(executable.parent)

    output.parent.mkdir(parents=True, exist_ok=True)
    flags = list(settings["flags"])
    if compiler == "mwcc":
        flags.extend(["-i", str(source.parent), "-i", "include"])
        code = source.read_text()
        isolated = isolated_mwcc_source(code)
        if isolated != code:
            with tempfile.TemporaryDirectory(dir=output.parent) as directory:
                temporary = Path(directory) / source.name
                temporary.write_text(isolated)
                run_c_compiler(wibo, executable, flags, temporary, output, compiler=compiler, env=env)
            return
    if "-lang=c++" in flags:
        with tempfile.TemporaryDirectory(dir=output.parent) as directory:
            wrapper = Path(directory) / "scratch.cpp"
            include_path = os.path.relpath(source, wrapper.parent)
            wrapper.write_text('extern "C" {\n#include "' + include_path + '"\n}\n')
            run_c_compiler(wibo, executable, flags, wrapper, output, compiler=compiler, env=env)
        return
    run_c_compiler(wibo,executable,flags,source,output,compiler=compiler,env=env)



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
        text_base = read_asm_text_base(asm_path)
        # A relink compiles an immutable source snapshot under the coordinator's
        # source lock. Read each unit once instead of rereading large mounted C
        # and assembly files for every replacement. Compiler input bytes and
        # content-addressed cache keys are unchanged.
        source_texts = {source: source.read_text() for source in {entry.source for entry in functions}}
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
                source_text=source_texts[function_config.source],
            )
            text = bytearray(read_elf_section_data(compiled, ".text"))
            expected_size = metadata[function_name]["size"]
            if len(text) != expected_size:
                raise ValueError(
                    f"Unexpected {function_name} size: compiled 0x{len(text):X}, original 0x{expected_size:X}"
                )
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
