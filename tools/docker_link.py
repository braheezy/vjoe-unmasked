#!/usr/bin/env python3
from __future__ import annotations

import argparse
import json
import re
import shutil
import struct
import subprocess
from pathlib import Path


VERSION = "GVJE08"
DTK_TAG = "v1.7.6"
WIBO_TAG = "1.0.0"
COMPILERS_TAG = "20251118"
LINKER_VERSION = Path("GC") / "1.3.2"
ASM_INSTRUCTION_RE = re.compile(
    r"/\*\s*([0-9A-F]{8})\s+[0-9A-F]{8}\s+((?:[0-9A-F]{2}\s+){3}[0-9A-F]{2})\s*\*/"
)


def run(args: list[str | Path]) -> None:
    subprocess.run([str(arg) for arg in args], check=True)


def ensure_tool(tool: str, path: Path, tag: str) -> None:
    if path.exists():
        return
    run(["python3", "tools/download_tool.py", tool, path, "--tag", tag])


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


def read_relocation_offsets(source: Path, section_name: str, relocation_types: set[int]) -> set[int]:
    data = source.read_bytes()
    sections = read_elf_sections(data, source)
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


def main() -> None:
    parser = argparse.ArgumentParser(description="Relink inside the amd64 Docker container.")
    parser.add_argument("target", choices=["relink"])
    parser.parse_args()

    build_dir = Path("build") / VERSION
    docker_tools = Path("build") / "docker-tools"
    dtk = docker_tools / "dtk"
    wibo = docker_tools / "wibo"
    compilers = Path("build") / "tools" / "compilers"

    ensure_tool("dtk", dtk, DTK_TAG)
    ensure_tool("wibo", wibo, WIBO_TAG)
    ensure_tool("compilers", compilers, COMPILERS_TAG)

    config_path = build_dir / "config.json"
    config = json.loads(config_path.read_text())
    objects = [unit["object"] for unit in config["units"] if unit.get("object")]
    sdk_msl = build_dir / "obj" / "runtime" / "sdk_msl.o"
    sdk_msl_sda21_offsets = read_relocation_offsets(sdk_msl, ".rela.text", {109})
    sdk_msl_sda21_patches = read_asm_instruction_patches(
        build_dir / "asm" / "runtime" / "sdk_msl.s",
        0x801B02AC,
        sdk_msl_sda21_offsets,
    )

    object_patches = {
        "build/GVJE08/obj/runtime/init.o": (
            build_dir / "docker-obj" / "runtime" / "init.o",
            {
                ".init": {
                    0x08: bytes.fromhex("3c4080346042f660"),
                    0x60: bytes.fromhex("60a58710"),
                }
            },
            {".rela.init": {0x0A, 0x0E, 0x62}},
        ),
        "build/GVJE08/obj/runtime/sdk_msl.o": (
            build_dir / "docker-obj" / "runtime" / "sdk_msl.o",
            {".text": sdk_msl_sda21_patches},
            {".rela.text": sdk_msl_sda21_offsets},
        ),
    }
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
    ldscript = build_dir / "docker.ldscript.lcf"
    write_linker_script(Path(config["ldscript"]), ldscript)

    run([wibo, linker, "-lcf", ldscript, "-o", elf, f"@{rsp}"])
    run([dtk, "elf2dol", elf, dol])


if __name__ == "__main__":
    main()
