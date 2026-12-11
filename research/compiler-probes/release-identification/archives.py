"""Compare self-contained functions from ProDG archives with sized retail symbols."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[3]))
from probe import DOL, original, sha
from tools.relink import (apply_compiled_relocations, read_elf_relocations,
                          read_elf_section_data, read_elf_sections, read_elf_symbols)


def members(archive):
    assert archive.startswith(b"!<arch>\n")
    offset = 8
    names = b""
    while offset < len(archive):
        header = archive[offset:offset + 60]
        assert header[58:] == b"`\n"
        name = header[:16].decode().strip()
        size = int(header[48:58])
        body = archive[offset + 60:offset + 60 + size]
        assert len(body) == size
        offset += 60 + size + size % 2
        if name == "//":
            names = body
        elif body.startswith(b"\x7fELF"):
            if name.startswith("/"):
                name = names[int(name[1:]):].split(b"/\n", 1)[0].decode()
            yield name.rstrip("/"), body


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archives", type=Path, nargs="+")
    args = parser.parse_args()
    dol = DOL.read_bytes()
    assert hashlib.sha1(dol).hexdigest() == "d146bb1d3ee33a3350a5c22117f64b65cd19296d"
    targets = defaultdict(list)
    pattern = r"^(\w+) = \.\w+:(0x\w+); // type:function size:(0x\w+)"
    symbols = Path("config/GVJE08/symbols.txt").read_text()
    for name, addr, length in re.findall(pattern, symbols, re.MULTILINE):
        address, size = int(addr, 16), int(length, 16)
        if size >= 32:
            targets[original(dol, address, size)].append([addr, name])

    receipt = {"original_sha256": sha(dol), "archives": {}}
    with TemporaryDirectory() as temp:
        obj = Path(temp) / "member.o"
        for archive in args.archives:
            data = archive.read_bytes()
            matches = []
            eligible = 0
            for member, body in members(data):
                sections = read_elf_sections(body, obj)
                if ".text" not in sections or ".symtab" not in sections:
                    continue
                obj.write_bytes(body)
                if ".rel.text" in sections:
                    continue
                rels = read_elf_relocations(obj, ".rela.text")
                if any(r["symbol_section"] != ".text" or r["type"] not in (10, 11)
                       for r in rels):
                    continue
                linked = bytearray(read_elf_section_data(obj, ".text"))
                apply_compiled_relocations(obj, linked, {})
                for sym in read_elf_symbols(obj, body, sections):
                    if sym["section"] != ".text" or sym["type"] != 2 or sym["size"] < 32:
                        continue
                    code = bytes(linked[sym["value"]:sym["value"] + sym["size"]])
                    assert len(code) == sym["size"]
                    eligible += 1
                    if len(targets.get(code, [])) == 1:
                        target, _ = targets[code][0]
                        matches.append(dict(member=member, symbol=sym["name"], address=target,
                                            bytes=len(code), sha256=sha(code)))
            receipt["archives"][archive.name] = dict(sha256=sha(data), eligible=eligible,
                                                      matches=matches)
    print(json.dumps(receipt, indent=2))


if __name__ == "__main__":
    main()
