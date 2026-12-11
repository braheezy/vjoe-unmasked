"""Compare newlib's reduction kernels with ProDG libm and verify the retail bias loads."""
import argparse
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from archives import members
from probe import DOL, ROOT, WIBO, original, sha
from tools.compiler_config import compiler_command, compiler_settings
from tools.relink import (SDA_BASE, read_elf_relocations, read_elf_section_data, read_elf_sections,
                          read_function_metadata, read_symbol_addresses, run_c_compiler)


KERNELS = (
    ("k_rem_pio2", "func_801B698C", "lbl_80337CA8", "double",
     "1123eaff975595bf56d5e1ae3c218a6c71dc8709bf86c68bee207ac53221fa16"),
    ("kf_rem_pio2", "func_801B7384", "lbl_80337CF8", "float",
     "ca0521c7d2a745c332832eb8747780b3c87908896ebc4f0c26cf2ef572f8cf53"),
)
UNIT = "runtime/scalar_math"
BIAS = bytes.fromhex("4330000080000000")


def object_contents(obj):
    sections = read_elf_sections(obj.read_bytes(), obj)
    assert ".rel.text" not in sections
    contents = {name: read_elf_section_data(obj, name)
                for name in (".text", ".sdata", ".sdata2", ".rodata", ".data", ".bss")
                if name in sections and sections[name]["size"]}
    relocations = [(r["offset"], r["type"], r["symbol_name"], r["symbol_section"],
                    r["symbol_value"] + r["addend"]) for r in read_elf_relocations(obj, ".rela.text")]
    return contents, relocations


def verify(archive, sources, work):
    data = archive.read_bytes()
    assert sha(data) == "78f2e381836156de441e4a63a5445d4fd4e088f5a3e8dd35b82a38eb0b1f9da3"
    library = dict(members(data))
    dol = DOL.read_bytes()
    assert sha(dol) == "8d890faa8c3576ae628ff042fbbdf4c6c6afe468c3ba67e8432b304e72eb8fff"
    symbols = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
    build = Path("build/GVJE08")
    metadata = read_function_metadata(build / "asm" / (UNIT + ".s"))
    retail_relocs = read_elf_relocations(build / "obj" / (UNIT + ".o"), ".rela.text")

    for stem, function, bias, scalar, source_hash in KERNELS:
        src = sources / (stem + ".c")
        assert sha(src.read_bytes()) == source_hash, src
        # The archive places both constant tables in .sdata2, including the long PIo2 table.
        text, count = re.subn(r'(\b(?:init_jk|PIo2)\[\])\s*=',
                              r'\1 __attribute__((section(".sdata2"))) =', src.read_text())
        assert count == 4  # Both declarations have ANSI and K&R forms.
        source = work / src.name
        source.write_text(text)
        suffix = "f" if scalar == "float" else ""
        (work / "fdlibm.h").write_text(f"typedef int __int32_t;\n"
                                      f"extern {scalar} floor{suffix}({scalar});\n"
                                      f"extern {scalar} scalbn{suffix}({scalar}, int);\n")
        vendor = work / (stem + ".vendor.o")
        vendor.write_bytes(library[stem + ".o"])
        expected, relocations = object_contents(vendor)
        assert set(expected) == {".text", ".sdata", ".sdata2"}
        profile = compiler_settings(UNIT, function=function)
        assert profile["flags"] == ["-c", "-O3", "-msafe-sda"]
        cc, env = compiler_command(ROOT, profile)
        obj = work / (stem + ".o")
        for small_data in (False, True):
            flags = [flag for flag in profile["flags"] if small_data or flag != "-msafe-sda"]
            run_c_compiler(WIBO, cc, flags + ["-I" + str(work)], source, obj,
                           compiler=profile["compiler"], env=env)
            actual, actual_relocs = object_contents(obj)
            if small_data:
                assert (actual, actual_relocs) == (expected, relocations), stem
            else:
                assert actual[".text"] != expected[".text"] and actual_relocs != relocations

        archive_loads = [off for off, kind, _, section, pos in relocations if kind == 109
                         and section == ".sdata" and expected[section][pos:pos + 8] == BIAS]
        offset = metadata[function]["offset"]
        retail = original(dol, symbols[function], metadata[function]["size"])
        retail_loads = [r["offset"] - offset for r in retail_relocs
                        if offset <= r["offset"] < offset + len(retail)
                        and r["type"] == 109 and r["symbol_name"] == bias and r["addend"] == 0]
        assert len(retail_loads) == len(archive_loads) == 6
        assert original(dol, symbols[bias], 8) == BIAS
        for pos in archive_loads:
            assert int.from_bytes(expected[".text"][pos:pos + 4], "big") >> 26 == 50
        for pos in retail_loads:
            word = int.from_bytes(retail[pos:pos + 4], "big")
            assert word >> 26 == 50 and (word >> 16) & 31 == 13  # lfd via r13
            assert SDA_BASE + int.from_bytes(retail[pos + 2:pos + 4], "big", signed=True) == symbols[bias]
        print(f"{stem} matched {len(expected['.text'])} archive text bytes and "
              f"{len(relocations)} relocations. Retail bias loads: "
              + ", ".join(hex(pos) for pos in retail_loads))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("libm", type=Path)
    parser.add_argument("newlib_math", type=Path)
    args = parser.parse_args()
    with TemporaryDirectory(dir="build") as directory:
        verify(args.libm, args.newlib_math, Path(directory))
