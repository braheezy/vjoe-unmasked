"""Run from /work in the build VM. Writes isolated inputs and receipts under build/."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from tools.compiler_config import compiler_settings
from tools.relink import (apply_compiled_relocations, ensure_prodg_config, extract_c_function,
                          read_asm_function_bytes, read_elf_section_data, read_function_metadata,
                          read_symbol_addresses, run_c_compiler)

DEST = Path("build/GVJE08/release-identification")
ROOT = Path("build/tools/compilers")
WIBO = Path("build/native-tools/wibo")
DOL = Path("out/P-GVJE/sys/main.dol")
UNITS = {
    "dolphin/gx": {
        "decoder": "fn_801EFF7C fn_801F001C fn_801F0DB0 fn_801F2DB4 fn_801F40FC fn_801F4C7C",
        "sdk": "GXSetCopyClear", "runtime": "fn_801F678C fn_801F6908 fn_801F69E8",
    },
    "dolphin/os_exi": {"sdk": "fn_801C0028 fn_801C1214"},
    "dolphin/vi_pad_ai_ar_ax_dsp_card": {"sdk": "ClampStick __CARDCheckSum bitrev"},
    "redhot/movie": {"game": "fn_800E5ED0 fn_800E73B0"},
    "redhot/mvpl_sub": {"game": "fn_800EB188 fn_800ED9EC"},
    "game/upgrade_shop": {"game": "fn_8011E47C fn_8011D378"},
    "redhot/snd_seq2": {"sound_cpp": "fn_801218F8 fn_80123CA8 fn_8012282C"},
    "runtime/scalar_math": {"runtime": "func_801B4340 func_801B40E4"},
    "runtime/c_library_support": {"runtime": "func_801BC1A4 func_801BC768"},
}

EXTENDED = {
    "game/camera_and_stage_coordinates": {"game": "fn_80004214 fn_80006260 fn_80007034"},
    "game/contact_collision_service": {"game": "fn_800DA3EC fn_800DBE2C fn_800DDE20"},
    "game/wrapped_actor_geometry": {"game": "fn_8003307C fn_80032D24 fn_80032FC0"},
    "game/save_card_service": {"game": "fn_80007B0C fn_80009384 fn_80009728"},
    "redhot/main_or_core": {"game": "fn_800E01F8 fn_800E1090 fn_800E1758"},
    "game/actor_model_render": {"game": "fn_801A5F10 fn_801A7560 fn_801A6E94"},
    "game/debug_text_format_queue": {"game": "fn_800C2790 fn_800C2ED4 fn_800C3194"},
    "audio/stream_and_sound_support": {"game": "fn_80125390 fn_801263E4 fn_80125724"},
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def original(dol, address, size):
    words = struct.unpack_from(">54I", dol)
    for offset, start, length in zip(words[:18], words[18:36], words[36:54]):
        if start <= address and address + size <= start + length:
            pos = offset + address - start
            return dol[pos:pos + size]
    raise ValueError(hex(address))


def compiler_files(installed, family, directory):
    if family == "mwcc":
        return installed, {}, [installed]
    binaries = directory / "bin"
    shutil.copytree(installed.parent, binaries, dirs_exist_ok=True)
    ensure_prodg_config(binaries)
    return binaries / installed.name, {"SN_NGC_PATH": str(binaries)}, sorted(installed.parent.glob("*.exe"))


def mw_version_macro(directory, exe):
    src = directory / "macro.c"
    obj = directory / "macro.o"
    src.write_text("unsigned int compiler_marker(void) { return __MWERKS__; }\n")
    run_c_compiler(WIBO, exe, ["-c", "-O4,p"], src, obj, compiler="mwcc", env={})
    code = read_elf_section_data(obj, ".text")
    assert len(code) == 8 and code[:2] == bytes.fromhex("3860") and code[4:] == bytes.fromhex("4e800020")
    return hex(int.from_bytes(code[2:4], "big"))


def compare(family, exe, env, flags, src, expected, symbols, name, unit, offset):
    obj = src.with_suffix(".o")
    try:
        run_c_compiler(WIBO, exe, flags, src, obj, compiler=family, env=env)
        data = bytearray(read_elf_section_data(obj, ".text"))
        apply_compiled_relocations(
            obj, data, symbols, base_address=symbols[name],
            original_object=Path("build/GVJE08/obj") / (unit + ".o"),
            original_offset=offset, original_size=len(expected),
        )
    except (subprocess.CalledProcessError, ValueError, KeyError) as error:
        return {"error": str(error)}
    diff = abs(len(data) - len(expected)) + sum(a != b for a, b in zip(data, expected))
    return {"size": len(data), "differences": diff, "sha256": sha(data)}


def run_release(family, exe, env, directory, key, units, results, symbols, dol):
    scores = {}
    for unit, groups in units.items():
        asm = Path("build/GVJE08/asm") / (unit + ".s")
        meta = read_function_metadata(asm)
        for group, names in groups.items():
            for name in names.split():
                settings = compiler_settings(unit, function=name)
                if settings["compiler"] != family:
                    continue
                flags = settings["flags"]
                body = extract_c_function(Path("src") / (unit + ".c"), name)
                cpp = "-lang=c++" in flags
                src = directory / (name + (".cpp" if cpp else ".c"))
                src.write_text('extern "C" {\n' + body + '}\n' if cpp else body)
                expected = read_asm_function_bytes(asm, name)
                assert expected == original(dol, symbols[name], len(expected))
                info = dict(unit=unit, group=group, flags=flags, source_sha256=sha(src.read_bytes()),
                            size=len(expected), original_sha256=sha(expected))
                row = results["functions"].setdefault(name, {**info, "results": {}})
                assert all(row[field] == value for field, value in info.items())
                outcome = compare(family, exe, env, flags, src, expected, symbols,
                                  name, unit, meta[name]["offset"])
                row["results"][key] = outcome
                scores.setdefault(group, []).append(outcome.get("differences"))
    print(key, {group: values.count(0) for group, values in scores.items()}, flush=True)


def main(extended):
    units = EXTENDED if extended else UNITS
    output = DEST / ("extended" if extended else "baseline")
    output.mkdir(parents=True, exist_ok=True)
    dol = DOL.read_bytes()
    assert hashlib.sha1(dol).hexdigest() == "d146bb1d3ee33a3350a5c22117f64b65cd19296d"
    symbols = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
    results = {"dol_sha256": sha(dol), "tools": {}, "functions": {}}
    families = [("prodg", "ProDG", "ngccc.exe")]
    if not extended:
        families.insert(0, ("mwcc", "GC", "mwcceppc.exe"))
    for family, folder, name in families:
        for installed in sorted((ROOT / folder).glob("*/" + name)):
            key = folder + "/" + installed.parent.name
            directory = output / key
            directory.mkdir(parents=True, exist_ok=True)
            exe, env, files = compiler_files(installed, family, directory)
            tool = {p.name: sha(p.read_bytes()) for p in files}
            if family == "mwcc":
                tool["__MWERKS__"] = mw_version_macro(directory, exe)
            results["tools"][key] = tool
            run_release(family, exe, env, directory, key, units, results, symbols, dol)
            (output / "results.json").write_text(json.dumps(results, indent=2) + "\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--extended", action="store_true")
    main(parser.parse_args().extended)
