"""Rebuild the ProDG power and square-root controls from the newlib 1.8.2 sources."""
import argparse
import re
import struct
import tarfile
from pathlib import Path
from tempfile import TemporaryDirectory

from archives import members
from probe import DOL, ROOT, WIBO, original, sha
from verify_reduction_kernels import BIAS, object_contents
from tools.compiler_config import compiler_command, compiler_settings
from tools.relink import SDA_BASE, read_elf_relocations, read_function_metadata, read_symbol_addresses, run_c_compiler


HEADER = """
typedef int __int32_t;
typedef unsigned __uint32_t;
typedef union { double value; struct { unsigned msw, lsw; } parts; } DoubleWords;
typedef union { float value; unsigned word; } FloatWord;
#define EXTRACT_WORDS(h,l,x) do { DoubleWords u; u.value=(x); (h)=u.parts.msw; (l)=u.parts.lsw; } while (0)
#define GET_HIGH_WORD(h,x) do { DoubleWords u; u.value=(x); (h)=u.parts.msw; } while (0)
#define SET_HIGH_WORD(x,h) do { DoubleWords u; u.value=(x); u.parts.msw=(h); (x)=u.value; } while (0)
#define SET_LOW_WORD(x,l) do { DoubleWords u; u.value=(x); u.parts.lsw=(l); (x)=u.value; } while (0)
#define INSERT_WORDS(x,h,l) do { DoubleWords u; u.parts.msw=(h); u.parts.lsw=(l); (x)=u.value; } while (0)
#define GET_FLOAT_WORD(w,x) do { FloatWord u; u.value=(x); (w)=u.word; } while (0)
#define SET_FLOAT_WORD(x,w) do { FloatWord u; u.word=(w); (x)=u.value; } while (0)
"""

# The archive calls the external absolute-value routines.
POWER_DECLARATIONS = """
#define fabs library_fabs
#define fabsf library_fabsf
extern double library_fabs(double) asm("fabs");
extern float library_fabsf(float) asm("fabsf");
extern double __ieee754_sqrt(double) asm("sqrt");
extern float __ieee754_sqrtf(float) asm("sqrtf");
extern double scalbn(double, int);
extern float scalbnf(float, int);
"""
POWERS = {
    "e_pow": ("runtime/scalar_math", "func_801B45C0", "lbl_803379F8", 0x534),
    "ef_pow": ("dolphin/gx", "fn_801F5AD8", "lbl_80337FF0", 0x47C),
}


def verify_bias(stem, sections, relocations):
    unit, function, bias, archive_offset = POWERS[stem]
    archive_loads = [off for off, kind, _, section, pos in relocations if kind == 109
                     and section == ".sdata" and sections[section][pos:pos + 8] == BIAS]
    assert archive_loads == [archive_offset]
    build = Path("build/GVJE08")
    fn = read_function_metadata(build / "asm" / (unit + ".s"))[function]
    split = read_elf_relocations(build / "obj" / (unit + ".o"), ".rela.text")
    offsets = [r["offset"] - fn["offset"] for r in split if r["type"] == 109
               and r["symbol_name"] == bias and r["addend"] == 0
               and fn["offset"] <= r["offset"] < fn["offset"] + fn["size"]]
    assert len(offsets) == 1
    symbols = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
    disc = DOL.read_bytes()
    assert original(disc, symbols[bias], 8) == BIAS
    word = original(disc, symbols[function] + offsets[0], 4)
    assert int.from_bytes(word, "big") & 0xfc1f0000 == 0xc80d0000
    assert SDA_BASE + int.from_bytes(word[2:], "big", signed=True) == symbols[bias]
    return offsets[0]


def verify(libm, sources, work):
    archive = libm.read_bytes()
    assert sha(archive) == "78f2e381836156de441e4a63a5445d4fd4e088f5a3e8dd35b82a38eb0b1f9da3"
    assert sha(sources.read_bytes()) == "e52667ed78595dd1919f4a303f8b658b1d57b926e085e8021851b279143cf3ef"
    assert sha(DOL.read_bytes()) == "8d890faa8c3576ae628ff042fbbdf4c6c6afe468c3ba67e8432b304e72eb8fff"
    vendor = dict(members(archive))
    profile = compiler_settings("dolphin/gx", function="fn_801F5AD8")
    assert profile["version"] == "3.9.3" and profile["flags"] == ["-c", "-O3", "-msafe-sda"]
    cc, env = compiler_command(ROOT, profile)
    with tarfile.open(sources) as tar:
        for stem in ("e_sqrt", "ef_sqrt", "e_pow", "ef_pow"):
            text = tar.extractfile("newlib-1.8.2/newlib/libm/math/" + stem + ".c").read().decode()
            header = HEADER
            if stem in POWERS:
                header += POWER_DECLARATIONS
                text, count = re.subn(r'(\b(?:bp|dp_h|dp_l)\[\])\s*=',
                                      r'\1 __attribute__((section(".sdata2"))) =', text)
                assert count == 3
            (work / "fdlibm.h").write_text(header)
            source = work / (stem + ".c")
            source.write_text(text)
            obj = work / (stem + ".o")
            target = work / (stem + ".vendor.o")
            target.write_bytes(vendor[stem + ".o"])
            expected, relocations = object_contents(target)
            run_c_compiler(WIBO, cc, [*profile["flags"], "-I" + str(work)], source, obj,
                           compiler=profile["compiler"], env=env)
            actual, actual_relocs = object_contents(obj)
            assert actual_relocs == relocations
            a, b = actual.pop(".text"), expected[".text"]
            assert actual == {k: v for k, v in expected.items() if k != ".text"}
            assert len(a) == len(b)
            differences = [(i, a[i:i+4], b[i:i+4]) for i in range(0, len(a), 4) if a[i:i+4] != b[i:i+4]]
            if stem == "ef_pow":
                assert [i for i, _, _ in differences] == [0x344, 0x464, 0x484]
                for _, x, y in differences:
                    left, right = (struct.unpack(">I", word)[0] for word in (x, y))
                    assert left & 0xfc0007ff == 0x7c00042e  # lfsx
                    assert (left >> 16) & 31 and (left >> 11) & 31
                    swap = ((left >> 16) ^ (left >> 11)) & 31
                    assert left ^ (swap << 16) ^ (swap << 11) == right
            else:
                assert not differences
            print(f"{stem}  {len(a)} text bytes, {len(differences)} differing instructions, "
                  f"{len(relocations)} matching relocations")
            if stem in POWERS:
                print(f"  signed conversion bias in retail at +{verify_bias(stem, expected, relocations):#x}")
                run_c_compiler(WIBO, cc, ["-c", "-O3", "-I" + str(work)], source, obj,
                               compiler=profile["compiler"], env=env)
                plain, plain_relocs = object_contents(obj)
                assert BIAS in plain[".rodata"] and plain[".text"] != b
                assert {r[1] for r in plain_relocs if r[3] == ".rodata"
                        and plain[".rodata"][r[4]:r[4] + 8] == BIAS} == {4, 6}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("libm", type=Path)
    parser.add_argument("newlib_tar", type=Path)
    args = parser.parse_args()
    with TemporaryDirectory(dir="build") as directory:
        verify(args.libm, args.newlib_tar, Path(directory))
