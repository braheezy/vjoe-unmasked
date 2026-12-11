"""Find version-sensitive function bodies before testing them individually against retail."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess

from probe import DEST, ROOT, WIBO, compiler_files, compare, original, sha, DOL
from tools.compiler_config import compiler_settings
from tools.relink import (extract_c_function, read_asm_function_bytes, read_elf_sections,
                          read_elf_symbols, read_function_metadata, read_symbol_addresses)


def function_hashes(obj, registered):
    data = obj.read_bytes()
    sections = read_elf_sections(data, obj)
    text = sections[".text"]["offset"]
    result = {}
    for symbol in read_elf_symbols(obj, data, sections):
        if symbol["name"] in registered and symbol["type"] == 2 and symbol["section"] == ".text" and symbol["size"]:
            pos = text + symbol["value"]
            result[symbol["name"]] = sha(data[pos:pos + symbol["size"]])
    return result


def isolated(unit, names, compilers, output):
    directory = output / unit
    directory.mkdir(parents=True, exist_ok=True)
    source = Path("src") / (unit + ".c")
    listing = Path("build/GVJE08/asm") / (unit + ".s")
    metadata = read_function_metadata(listing)
    addresses = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
    dol = DOL.read_bytes()

    def check(name):
        flags = compiler_settings(unit, function=name)["flags"]
        body = extract_c_function(source, name)
        cpp = "-lang=c++" in flags
        expected = read_asm_function_bytes(listing, name)
        assert expected == original(dol, addresses[name], len(expected))
        trials = {}
        for version, (exe, env) in compilers.items():
            where = directory / version
            where.mkdir(exist_ok=True)
            src = where / (name + (".cpp" if cpp else ".c"))
            src.write_text('extern "C" {\n' + body + '\n}\n' if cpp else body)
            trials[version] = compare("prodg", exe, env, flags, src, expected, addresses,
                                      name, unit, metadata[name]["offset"])
        return name, dict(source_sha256=sha(src.read_bytes()), original_sha256=sha(expected),
                          size=len(expected), trials=trials)

    with ThreadPoolExecutor(max_workers=4) as pool:
        rows = dict(pool.map(check, sorted(names)))
    record = json.dumps(rows, indent=2) + "\n"
    (directory / "results.json").write_text(record)
    failed = [name for name, row in rows.items() if any("error" in t for t in row["trials"].values())]
    compared = {name: row for name, row in rows.items() if name not in failed}
    different = [name for name, row in compared.items() if len({t["sha256"] for t in row["trials"].values()}) != 1]
    return dict(compared=len(compared), different=different, errors=failed, receipt_sha256=sha(record.encode()),
                exact_both=sum(all(t["differences"] == 0 for t in r["trials"].values()) for r in compared.values()),
                bytes=sum(r["size"] for r in compared.values()))


def main(resume):
    output = DEST / "unit-screen"
    output.mkdir(parents=True, exist_ok=True)
    manifest = json.loads(Path("config/GVJE08/functions.json").read_text())
    versions = ["3.5", "3.9.3"]
    compilers = {}
    for v in versions:
        exe, env, _ = compiler_files(ROOT / "ProDG" / v / "ngccc.exe", "prodg", output / v)
        compilers[v] = (exe, env)

    def screen(unit):
        flags = compiler_settings(unit)["flags"]
        source = (Path("src") / (unit + ".c")).read_text()
        source = re.sub(r'INCLUDE_ASM\(\w+\)\s*\{\s*#include\s+"[^"]+"\s*\}', "", source)
        source = source.replace('#include "include_asm.h"', "")
        cpp = "-lang=c++" in flags
        stem = unit.replace("/", "_")
        path = output / (stem + (".cpp" if cpp else ".c"))
        path.write_text('extern "C" {\n' + source + '\n}\n' if cpp else source)
        hashes = []
        for v in versions:
            exe, env = compilers[v]
            obj = output / (stem + "-" + v + ".o")
            command = [WIBO, exe, *flags, "-Iinclude", "-o", obj, path]
            run = subprocess.run(command, env={**os.environ, **env}, capture_output=True)
            if run.returncode:
                (output / (stem + ".err")).write_bytes(run.stdout + run.stderr)
                return unit, {"failed_version": v}
            hashes.append(function_hashes(obj, manifest[unit]["functions"]))
        oldest, newest = hashes
        common = sorted(oldest.keys() & newest.keys())
        return unit, dict(compared=len(common), different=[name for name in common if oldest[name] != newest[name]],
                          unmatched_symbols=sorted(oldest.keys() ^ newest.keys()), source_sha256=sha(path.read_bytes()))

    units = [u for u in manifest if u.startswith(("game/", "redhot/", "audio/"))]
    if resume:
        result = json.loads((output / "results.json").read_text())
    else:
        with ThreadPoolExecutor(max_workers=4) as pool:
            result = dict(pool.map(screen, units))
    for unit, row in result.items():
        if row.get("failed_version"):
            row["isolated"] = isolated(unit, manifest[unit]["functions"], compilers, output)
    (output / "results.json").write_text(json.dumps(result, indent=2) + "\n")
    total = sum(r.get("compared", 0) + r.get("isolated", {}).get("compared", 0) for r in result.values())
    print("Compared", total, "registered function bodies")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--resume", action="store_true", help="Reuse the saved whole-unit screen")
    main(parser.parse_args().resume)
