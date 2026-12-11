"""Identify original HVQM4 functions by complete linked bytes and read their producer records."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re
import struct
from tempfile import TemporaryDirectory

from archives import members
from probe import DOL, original, sha
from tools.relink import (read_elf_relocations, read_elf_section_data, read_elf_sections,
                          read_elf_symbols)


def match_archive(path, dol, targets, obj):
    data = path.read_bytes()
    [(member, body)] = members(data)
    obj.write_bytes(body)
    sections = read_elf_sections(body, obj)
    functions = [s for s in read_elf_symbols(obj, body, sections)
                 if s["section"] == ".text" and s["type"] == 2 and s["size"] >= 32]
    code = read_elf_section_data(obj, ".text")
    comment = read_elf_section_data(obj, ".comment")
    assert comment.startswith(b"CodeWarrior")
    relocs = read_elf_relocations(obj, ".rela.text")
    assert ".rel.text" not in sections
    found = {}
    while True:
        before = len(found)
        for sym in functions:
            name, start, size = sym["name"], sym["value"], sym["size"]
            if name in found:
                continue
            calls = [r for r in relocs if start <= r["offset"] < start + size]
            if any(r["type"] != 10 or r["symbol_name"] not in found for r in calls):
                continue
            matches = []
            for address in targets[size]:
                candidate = bytearray(code[start:start + size])
                for r in calls:
                    off = r["offset"] - start
                    target = int(found[r["symbol_name"]]["address"], 16) + r["addend"]
                    delta = target - (address + off)
                    if delta % 4 or not -(1 << 25) <= delta < (1 << 25):
                        break
                    word = int.from_bytes(candidate[off:off + 4], "big")
                    candidate[off:off + 4] = ((word & ~0x03fffffc) | (delta & 0x03fffffc)).to_bytes(4, "big")
                else:
                    if candidate == original(dol, address, size):
                        matches.append(address)
            if len(matches) == 1:
                addr = matches[0]
                found[name] = dict(address=hex(addr), size=size, sha256=sha(original(dol, addr, size)),
                                   resolved_calls=[r["symbol_name"] for r in calls])
        if before == len(found):
            break
    lines = {}
    if ".line" in sections:
        records = read_elf_section_data(obj, ".line")
        bases = read_elf_relocations(obj, ".rela.line")
        assert len(bases) == 1 and bases[0]["offset"] == 4 and bases[0]["symbol_section"] == ".text"
        assert bases[0]["addend"] == bases[0]["symbol_value"] == 0
        assert struct.unpack_from(">II", records) == (len(records), 0)
        entries = list(struct.iter_unpack(">IHI", records[8:]))
        for sym in functions:
            name, start, size = sym["name"], sym["value"], sym["size"]
            if name not in found or not name.startswith("_MotionComp_"):
                continue
            positions = [(line, pc - start) for line, _, pc in entries if start <= pc < start + size]
            assert [pc for _, pc in positions] == list(range(0, size, 4))
            assert len(set(line for line, _ in positions)) == len(positions)
            lines[name] = dict(first_line=positions[0][0], last_line=positions[-1][0],
                               distinct_instruction_lines=len(positions))
    return dict(debug_instruction_lines=lines, archive_sha256=sha(data), member=member, member_sha256=sha(body),
                comment_format=comment[11], compiler_version=list(comment[12:16]),
                matches=found)


def main(paths):
    dol = DOL.read_bytes()
    assert sha(dol) == "8d890faa8c3576ae628ff042fbbdf4c6c6afe468c3ba67e8432b304e72eb8fff"
    targets = defaultdict(list)
    symbols = Path("config/GVJE08/symbols.txt").read_text()
    for addr, size in re.findall(r"^\w+ = \.text:(0x\w+); // type:function size:(0x\w+)", symbols, re.M):
        targets[int(size, 16)].append(int(addr, 16))
    with TemporaryDirectory() as tmp:
        result = {p.name: match_archive(p, dol, targets, Path(tmp) / "hvqm4dec.o") for p in paths}
    print(json.dumps({"dol_sha256": sha(dol), "archives": result}, indent=2))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archives", nargs="+", type=Path)
    main(parser.parse_args().archives)
