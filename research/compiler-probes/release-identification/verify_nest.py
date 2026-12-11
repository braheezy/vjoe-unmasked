"""Recompile the Hudson nest decoder against its debug archive and the GVJE08 DOL."""
import argparse
from pathlib import Path
from tempfile import TemporaryDirectory

from archives import members
from probe import DOL, ROOT, WIBO, compare, original, sha
from tools.compiler_config import compiler_command, compiler_settings
from tools.relink import (read_elf_relocations, read_elf_section_data, read_elf_sections,
                          read_elf_symbols, read_function_metadata, read_symbol_addresses,
                          run_c_compiler)


def function_records(obj):
    data = obj.read_bytes()
    sections = read_elf_sections(data, obj)
    assert ".rel.text" not in sections
    code = read_elf_section_data(obj, ".text")
    relocs = read_elf_relocations(obj, ".rela.text")
    result = {}
    for symbol in read_elf_symbols(obj, data, sections):
        if symbol["type"] != 2 or symbol["section"] != ".text":
            continue
        start = symbol["value"]
        end = start + symbol["size"]
        calls = sorted((r["offset"] - start, r["type"], r["symbol_name"], r["addend"])
                       for r in relocs if start <= r["offset"] < end)
        result[symbol["name"]] = (code[start:end], calls)
    return result


def verify(archive, work):
    [(member, body)] = members(archive.read_bytes())
    assert member == "hvqm4dec.o"
    assert sha(body) == "48593a64958364cdfe07f4854a6d54472612aebfe1a85469f4e5189ba91a8068"
    vendor = work / member
    vendor.write_bytes(body)
    unit, name = "dolphin/gx", "fn_801F2F40"
    profile = compiler_settings(unit, function=name)
    compiler, env = compiler_command(ROOT, profile)
    source = work / "hudson-nest.c"
    source.write_bytes(Path(__file__).with_name(source.name).read_bytes())
    obj = source.with_suffix(".o")
    flags = [flag for flag in profile["flags"] if flag != "-O4,p"]
    run_c_compiler(WIBO, compiler, flags + ["-O0", "-inline", "off"], source, obj,
                   compiler=profile["compiler"], env=env)
    expected, generated = function_records(vendor), function_records(obj)
    for symbol in ("MCBlockDecMCNest", "OrgBlock", "_MotionComp"):
        assert generated[symbol] == expected[symbol], symbol
        code, calls = generated[symbol]
        print(f"{symbol} matched {len(code)} instruction bytes and {len(calls)} relocations")

    symbols = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
    asm = Path("build/GVJE08/asm") / (unit + ".s")
    info = read_function_metadata(asm)[name]
    dol = DOL.read_bytes()
    assert sha(dol) == "8d890faa8c3576ae628ff042fbbdf4c6c6afe468c3ba67e8432b304e72eb8fff"
    retail = original(dol, symbols[name], 520)
    result = compare(profile["compiler"], compiler, env, profile["flags"] + ["-DRETAIL_NAMES"],
                     source, retail, symbols, name, unit, info["offset"])
    if "error" in result:
        raise RuntimeError(result["error"])
    print(f"Retail emitted {result['size']} bytes with {result['differences']} differences against the DOL")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("debug_archive", type=Path)
    args = parser.parse_args()
    with TemporaryDirectory(dir="build") as work:
        verify(args.debug_archive, Path(work))
