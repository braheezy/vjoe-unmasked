"""Run in the project VM. Reproduce VIConfigure from the archived MKDD release source."""
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
from harness.donor_sources import compile_flags
from tools.compiler_config import compiler_command, compiler_settings
from tools.relink import (SDA_BASE, read_asm_function_bytes, read_elf_relocations,
                          read_elf_section_data, read_elf_sections, read_elf_symbols,
                          read_symbol_addresses, run_c_compiler)

UNIT = "dolphin/vi_pad_ai_ar_ax_dsp_card"
TARGET = "fn_801CE4D4"
SNAPSHOT = "2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f"
SOURCE_HASH = "a9273b2ddbf71e14f4ded26071377e36de8ca6d5f5182980bd32cc39d2004a33"
BINDINGS = {
    "...data.0": "lbl_8024E858", "...bss.0": "lbl_80318D18",
    "changeMode": "lbl_80338454", "changed": "lbl_80338458",
    "displayOffsetH": "lbl_80338450", "displayOffsetV": "lbl_80338452",
    "encoderType": "lbl_8033844C", "FBSet": "lbl_80338480",
    "OSReport": "debug_printf", "OSPanic": "debug_panic",
    "OSDisableInterrupts": "fn_801C0D3C", "OSRestoreInterrupts": "fn_801C0D64",
    "setVerticalRegs": "fn_801CE334", "getTiming": "fn_801CD8BC", "setFbbRegs": "fn_801CE060",
}


def reduced(source, with_registers):
    """Keep the declarations and actual donor bodies needed for this comparison."""
    keep = {"getTiming", "AdjustPosition", "setInterruptRegs", "setPicConfig",
            "setBBIntervalRegs", "setScalingRegs", "setHorizontalRegs", "PrintDebugPalCaution", "VIConfigure"}
    if with_registers:
        keep.add("VISetRegs")
    boundary = source.index("static void getEncoderType(void)")
    prefix = source[:boundary].replace("static u32 getCurrentFieldEvenOdd();", "extern u32 getCurrentFieldEvenOdd();")
    body = source[boundary:source.index("void VIConfigurePan(")]
    pattern = re.compile(r"^([\w *]+?\b(\w+)\([^;{}]*\))\n\{.*?^\}", re.M | re.S)
    declarations, definitions = [], []
    for m in pattern.finditer(body):
        if m[2] in keep:
            definitions.append(m[0])
        elif m[2] in {"cntlzd", "setFbbRegs", "setVerticalRegs"}:
            declarations.append(m[1].replace("static ", "extern ", 1) + ";")
    return prefix + "\n".join(declarations + definitions) + "\n"


def compare_object(obj):
    addresses = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
    raw = obj.read_bytes()
    symbols = read_elf_symbols(obj, raw, read_elf_sections(raw, obj))
    target, = [s for s in symbols if s["name"] == "VIConfigure" and s["type"] == 2]
    start, size = target["value"], target["size"]
    text = bytearray(read_elf_section_data(obj, ".text")[start:start + size])
    r = [x for x in read_elf_relocations(obj, ".rela.text") if start <= x["offset"] < start + size]
    for ref in r:
        name, offset, kind = ref["symbol_name"], ref["offset"] - start, ref["type"]
        if name.startswith("message$"):
            symbol = "lbl_80338484"
        elif name.startswith("@") and ref["symbol_section"] == ".sdata":
            pos = ref["symbol_value"]
            assert read_elf_section_data(obj, ".sdata")[pos:pos+5] == b"vi.c\0"
            symbol = "lbl_80337E84"
        else:
            symbol = BINDINGS[name]
        address = addresses[symbol] + ref["addend"]
        if kind in (4, 6):
            half = address if kind == 4 else (address + 0x8000) >> 16
            struct.pack_into(">H", text, offset, half & 0xFFFF)
        elif kind == 10:
            word = struct.unpack_from(">I", text, offset)[0]
            disp = address - (addresses[TARGET] + offset)
            assert word >> 26 == 18 and disp % 4 == 0 and -0x2000000 <= disp < 0x2000000
            struct.pack_into(">I", text, offset, (word & 0xFC000003) | (disp & 0x3FFFFFC))
        elif kind == 109:
            assert offset % 4 == 2 and -32768 <= address-SDA_BASE <= 32767
            word = struct.unpack_from(">I", text, offset-2)[0]
            struct.pack_into(">I", text, offset-2, (word & 0xFFE00000) | (13 << 16) | ((address-SDA_BASE) & 0xFFFF))
        else:
            raise ValueError(f"Unexpected donor relocation {kind}")
    aliases = json.loads(Path("config/GVJE08/symbol_aliases.json").read_text())
    expected = read_asm_function_bytes(Path("build/GVJE08/asm") / (UNIT + ".s"), aliases.get(TARGET, TARGET))
    assert len(text) == len(expected) == 2088
    return [i for i in range(0, size, 4) if text[i:i+4] != expected[i:i+4]], hashlib.sha256(text).hexdigest(), len(r)


def main():
    donor = Path("scratch/donor-snapshots") / SNAPSHOT
    vi = donor/"libs/dolphin/vi/vi.c"
    assert hashlib.sha256(vi.read_bytes()).hexdigest() == SOURCE_HASH
    settings = compiler_settings(UNIT)
    exe, env = compiler_command(Path("build/tools/compilers"), settings)
    flags = compile_flags("mkdd", donor.resolve(), settings, vi.resolve())
    source = vi.read_text().replace("OSErrorLine(1908,", "OSErrorLine(1884,")
    for name, body in [("full", source), ("reduced", reduced(source, True)), ("control", reduced(source, False))]:
        output = Path("build/GVJE08/vi-configure-proof") / name
        output.mkdir(parents=True, exist_ok=True)
        src, obj = output/"vi.c", output/"vi.o"
        src.write_text('#line 1 "vi.c"\n' + body)
        run_c_compiler(Path("build/native-tools/wibo"), exe, flags, src, obj, compiler="mwcc", env=env)
        differences, sha, count = compare_object(obj)
        print(name, sha, count, [hex(n) for n in differences], flush=True)
        assert differences == ([4, 12, 28, 32] if name == "control" else [])


if __name__ == "__main__":
    main()
