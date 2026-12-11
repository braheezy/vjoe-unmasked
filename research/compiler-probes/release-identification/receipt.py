"""Compact the detailed VM results, preserving every trial's byte distance or error."""
import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import re
import struct
import subprocess

from probe import DEST, ROOT, WIBO, sha
from tools.relink import read_elf_section_data


def identity(label, info):
    family, version = label.split("/")
    exe = ROOT / label / ("mwcceppc.exe" if family == "GC" else "cc1.exe")
    data = exe.read_bytes()
    assert sha(data) == info[exe.name]
    pe = struct.unpack_from("<I", data, 60)[0]
    timestamp = struct.unpack_from("<I", data, pe + 8)[0]
    ident = {"pe_date_utc": datetime.fromtimestamp(timestamp, timezone.utc).date().isoformat()}
    if family == "GC":
        msg = subprocess.run([WIBO, exe, "-version"], stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT).stdout.decode("latin1")
        ident["compiler"] = re.search(r"Version ([^\r\n]+)", msg).group(1).strip()
        ident["macro"] = info["__MWERKS__"]
        obj = DEST / "baseline" / label / "macro.o"
        ident["comment_prefix"] = read_elf_section_data(obj, ".comment")[:16].hex()
        ident["compiler_sha256"] = info[exe.name]
    else:
        ident["compiler"] = re.search(rb"2\.95\.[23] (?:GameCube|SN) BUILD [^\0\r\n]+", data)[0].decode()
        ident["executables"] = info
        wd = DEST / "baseline" / label
        ident["driver_backends"] = {}
        for ext, name in (("c", "C"), ("cpp", "C++")):
            src = wd / ("identity." + ext)
            src.write_text("char producer[] = __VERSION__;\n")
            language = ["-lang=c++"] if ext == "cpp" else []
            cmd = [WIBO, wd / "bin/ngccc.exe", "-v", "-c", *language, "-O3",
                   "-o", wd / "identity.o", src]
            run = subprocess.run(cmd, env={**os.environ, "SN_NGC_PATH": str(wd / "bin")},
                                 check=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
            msg = run.stdout.decode("latin1")
            ident["driver_backends"][name] = next(line.strip() for line in msg.splitlines()
                                                   if line.startswith("GNU " + name + " version"))

    return ident


def main(paths):
    receipts = [json.loads(p.read_text()) for p in paths]
    dol = receipts[0]["dol_sha256"]
    tools = {}
    functions = {}
    for result in receipts:
        assert result["dol_sha256"] == dol
        for label, info in result["tools"].items():
            assert tools.setdefault(label, info) == info
        for name, row in result["functions"].items():
            assert name not in functions
            functions[name] = row
    groups = {family: [k for k in tools if k.startswith(family + "/")] for family in ["GC", "ProDG"]}
    rows = {}
    for name, values in functions.items():
        prefix = next(iter(values["results"])).split("/")[0]
        labels = groups[prefix]
        assert set(labels) == set(values["results"])
        scores = []
        for label in labels:
            trial = values["results"][label]
            if "error" in trial:
                scores.append(trial["error"].split(": build/")[0])
            else:
                score = trial["differences"]
                assert (score == 0) == (trial["sha256"] == values["original_sha256"])
                scores.append(score)
        rows[name] = {k: v for k, v in values.items() if k not in ("results", "flags")}
        rows[name].update(family=prefix, flags=values["flags"], distances=scores)
    output = dict(dol_sha256=dol, version_order=groups, tools={k: identity(k, v) for k, v in tools.items()},
                  functions=rows)
    print(json.dumps(output, indent=2))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("results", type=Path, nargs="+")
    main(parser.parse_args().results)
