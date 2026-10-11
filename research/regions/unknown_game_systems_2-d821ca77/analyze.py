"""Read-only original assembly/DOL investigation; write this session only."""
from pathlib import Path
import csv
import hashlib
import json
import re
import struct

ROOT = Path(__file__).resolve().parents[3]
OUT = Path(__file__).resolve().parent / "artifacts"
START, END = 0x8011FD08, 0x8012005C

def dump(name, value):
    (OUT / name).write_text(json.dumps(value, indent=2) + "\n")

def main():
    OUT.mkdir(parents=True, exist_ok=True)
    dol = (ROOT / "out/P-GVJE/sys/main.dol").read_bytes()
    header = struct.unpack(">64I", dol[:256])
    sections = [(i, header[i + 18], header[i + 36], header[i])
                for i in range(18) if header[i + 36]]

    def memory(address, size):
        for _, base, length, offset in sections:
            if base <= address and address + size <= base + length:
                return dol[offset + address - base:offset + address - base + size]
        raise ValueError(hex(address))

    def string(address):
        result = bytearray()
        for i in range(256):
            b = memory(address + i, 1)[0]
            if not b:
                return result.decode("ascii")
            result.append(b)
        raise ValueError("Unterminated string")

    symbols = {}
    for line in (ROOT / "config/GVJE08/symbols.txt").read_text().splitlines():
        m = re.match(r"(\S+) = \S+:0x([0-9A-Fa-f]+);", line)
        if m:
            symbols[m[1]] = int(m[2], 16)
    functions = []
    for path in sorted((ROOT / "build/GVJE08/asm").rglob("*.s")):
        unit = path.relative_to(ROOT / "build/GVJE08/asm").with_suffix("").as_posix()
        pending, f = None, None
        for line in path.read_text().splitlines():
            m = re.match(r"# \.text:0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)", line)
            if m:
                pending = tuple(int(x, 16) for x in m.groups())
            elif line.startswith(".fn ") and pending:
                address, size = pending
                f = dict(name=line.split()[1].rstrip(","), address=address,
                         end=address + size, size=size, unit=unit,
                         lines=[line], calls=[], references=[], instructions=[])
                functions.append(f)
                pending = None
            elif line.startswith(".endfn "):
                if f:
                    f["lines"].append(line)
                f = None
            elif f:
                f["lines"].append(line)
                m = re.match(r"/\* ([0-9A-Fa-f]{8}) \S+  ([0-9A-Fa-f ]+) \*/\s*(.*)", line)
                if not m:
                    continue
                pc, raw, instruction = int(m[1], 16), bytes.fromhex(m[2]), m[3]
                f["instructions"].append(dict(pc=pc, bytes=raw.hex(), instruction=instruction))
                parts = instruction.split()
                if parts[0] in {"bl", "b"} and parts[1] in symbols:
                    f["calls"].append(dict(pc=pc, target=parts[1], address=symbols[parts[1]], tail=parts[0] == "b"))
                for name in re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*(?=@)", instruction):
                    if name in symbols:
                        f["references"].append(dict(pc=pc, symbol=name, address=symbols[name], instruction=instruction))
    functions.sort(key=lambda f: f["address"])
    selected = [f for f in functions if START <= f["address"] < END]
    assert [(f["address"], f["size"]) for f in selected] == [
        (0x8011FD08, 80), (0x8011FD58, 380), (0x8011FED4, 196), (0x8011FF98, 196)]
    assert sum(f["size"] for f in selected) == END - START
    for f in selected:
        raw = b"".join(bytes.fromhex(i["bytes"]) for i in f["instructions"])
        assert raw == memory(f["address"], f["size"])
        f["linked_sha256"] = hashlib.sha256(raw).hexdigest()
    names = {f["name"] for f in selected}
    refs = {r["symbol"] for f in selected for r in f["references"]}
    refs |= {"lbl_80205440", "fn_801202D4"}
    # Include interior/second-bus aliases, not merely the array base symbol.
    refs |= {name for name, address in symbols.items()
             if 0x802D9664 <= address < 0x802D9664 + 2 * 0x6A8}
    callers = [dict(function=f["name"], address=f["address"], unit=f["unit"],
                    calls=[c for c in f["calls"] if c["target"] in names])
               for f in functions if any(c["target"] in names for c in f["calls"])]
    crossrefs = [dict(function=f["name"], address=f["address"], unit=f["unit"],
                     references=[r for r in f["references"] if r["symbol"] in refs])
                for f in functions if any(r["symbol"] in refs for r in f["references"])]
    direct_callees = {c["address"] for f in selected for c in f["calls"]}
    related_addresses = direct_callees | {c["address"] for c in callers} | {
        0x8011FADC, 0x801202D4, 0x8012032C, 0x8012034C,
        0x80128FBC, 0x801230C4, 0x80123300, 0x801235EC,
        0x80122610, 0x80122650,
        0x801D72C8, 0x801D847C, 0x801D8EB4}
    related = [f for f in functions if f["address"] in related_addresses]
    # Save every function naming an interior alias of the AUX record array.
    related += [f for f in functions if f not in related and any(
        0x802D9664 <= r["address"] < 0x802D9664 + 2 * 0x6A8
        for r in f["references"])]
    related.sort(key=lambda f: f["address"])
    clean = lambda f: {k: v for k, v in f.items() if k != "lines"}
    dump("inventory.json", dict(dol_sha1=hashlib.sha1(dol).hexdigest(),
         scope=dict(start=START, end=END), functions=[clean(f) for f in selected],
         callers=callers, crossrefs=crossrefs,
         related_functions=[dict(name=f["name"], address=f["address"], end=f["end"], unit=f["unit"]) for f in related]))
    (OUT / "region.s").write_text("\n\n".join("\n".join(f["lines"]) for f in selected) + "\n")
    (OUT / "related.s").write_text("\n\n".join("\n".join(f["lines"]) for f in related) + "\n")
    tables = []
    for address, count, role in [(0x80337830, 2, "AUX label pointers"), (0x8023B804, 8, "Effect label pointers")]:
        data = memory(address, count * 4)
        pointers = struct.unpack(">" + "I" * count, data)
        tables.append(dict(address=hex(address), role=role, bytes=data.hex(),
                      entries=[dict(index=i, target=hex(p), text=string(p)) for i, p in enumerate(pointers)]))
    strings = [dict(address=hex(a), text=string(a)) for a in [
        0x80205220, 0x80205244, 0x80205248, 0x80205258, 0x8020525C, 0x80205440]]
    pointer_xrefs = []
    targets = {f["address"]: f["name"] for f in selected}
    targets[0x801202D4] = "fn_801202D4"
    for index, base, length, offset in sections:
        if index < 7:
            continue
        for j in range(0, length - 3, 4):
            target = struct.unpack_from(">I", dol, offset + j)[0]
            if target in targets:
                pointer_xrefs.append(dict(address=hex(base + j), function=targets[target]))
    dump("tables.json", dict(tables=tables, strings=strings, static_data_pointer_xrefs=pointer_xrefs))
    with (OUT / "functions.csv").open("w") as stream:
        writer = csv.writer(stream)
        writer.writerow(["function", "start", "end", "size", "direct_calls", "linked_sha256"])
        for f in selected:
            writer.writerow([f["name"], hex(f["address"]), hex(f["end"]), f["size"],
                             ";".join(c["target"] for c in f["calls"]), f["linked_sha256"]])
    print(json.dumps(dict(functions=len(selected), bytes=END-START, dol_sha1=hashlib.sha1(dol).hexdigest(),
          callers=callers, source_path_xrefs=[x for x in crossrefs if any(r["symbol"] == "lbl_80205440" for r in x["references"])],
          static_data_pointer_xrefs=pointer_xrefs), indent=2))

if __name__ == "__main__":
    main()
