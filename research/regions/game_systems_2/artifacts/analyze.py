"""Reproduce the region inventory and symbolic xrefs from the original split asm.

Run in /work in the build VM. This reads the original DOL and existing split
assembly; it does not run the build or alter canonical symbols/splits.
"""
import bisect
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path
import re
import struct

ROOT = Path.cwd()
OUT = ROOT / "research/regions/game_systems_2/artifacts"
START, END = 0x8011C894, 0x8012005C
dol = (ROOT / "out/P-GVJE/sys/main.dol").read_bytes()
header = struct.unpack(">64I", dol[:256])
sections = [(header[i + 18], header[i + 36], header[i]) for i in range(18) if header[i + 36]]


def memory(address, size):
    for base, length, offset in sections:
        if base <= address and address + size <= base + length:
            return dol[offset + address - base:offset + address - base + size]
    return b""


strings = []
for base, length, offset in sections:
    for match in re.finditer(rb"[\x20-\x7e\t\r\n]{4,}\x00", dol[offset:offset + length]):
        strings.append((base + match.start(), match.group()[:-1].decode("ascii")))
strings.sort()
string_starts = [address for address, _ in strings]


def string_at(address):
    i = bisect.bisect_right(string_starts, address) - 1
    if i >= 0:
        base, text = strings[i]
        if base <= address < base + len(text):
            return text[address - base:]
    return None


symbols = {}
for line in (ROOT / "config/GVJE08/symbols.txt").read_text().splitlines():
    match = re.match(r"(\S+) = \S+:0x([0-9A-Fa-f]+);", line)
    if match:
        symbols[match[1]] = int(match[2], 16)

functions = []
unit_text = {}
for path in sorted((ROOT / "build/GVJE08/asm").rglob("*.s")):
    unit = path.relative_to(ROOT / "build/GVJE08/asm").with_suffix("").as_posix()
    text = path.read_text()
    unit_text[unit] = text
    pending, function = None, None
    for line in text.splitlines():
        match = re.match(r"# \.text:0x[0-9A-Fa-f]+ \| 0x([0-9A-Fa-f]+) \| size: 0x([0-9A-Fa-f]+)", line)
        if match:
            pending = tuple(int(value, 16) for value in match.groups())
        elif line.startswith(".fn ") and pending:
            address, size = pending
            name = line.split()[1].rstrip(",")
            function = dict(name=name, address=address, end=address + size, size=size,
                            unit=unit, lines=[], instructions=[], calls=[], references=[])
            functions.append(function)
            pending = None
        elif line.startswith(".endfn "):
            function = None
        elif function:
            function["lines"].append(line)
            match = re.match(r"/\* ([0-9A-Fa-f]{8}) .*?\*/\s*(.*)", line)
            if not match:
                continue
            pc, instruction = int(match[1], 16), match[2]
            function["instructions"].append((pc, instruction))
            opcode = instruction.split()[0]
            if opcode in {"b", "bl"}:
                target = instruction.split()[1]
                if target in symbols:
                    function["calls"].append(dict(pc=pc, target=target, address=symbols[target], tail=opcode == "b"))
            for name in re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b(?=@|(?:\+0x[0-9A-Fa-f]+)?@)", instruction):
                if name in symbols:
                    address = symbols[name]
                    function["references"].append(dict(pc=pc, symbol=name, address=address,
                                                      instruction=instruction, string=string_at(address)))

functions.sort(key=lambda function: function["address"])
selected = [function for function in functions if START <= function["address"] < END]
selected_names = {function["name"] for function in selected}
region_refs = {ref["address"] for function in selected for ref in function["references"]}
generic_refs = {0x803381B0, 0x802C6280, 0x8026E940}
specific_refs = region_refs - generic_refs
region_calls = {call["address"] for function in selected for call in function["calls"]}
neighbors = [function for function in functions if START - 0x1000 <= function["address"] < END + 0x500]
related = [function for function in functions if function["address"] in region_calls or
           any(call["target"] in selected_names for call in function["calls"]) or
           any(ref["address"] in specific_refs for ref in function["references"])]
detail_addresses = region_calls | {function["address"] for function in neighbors}


def serialize(function):
    return {key: value for key, value in function.items() if key != "lines"}


OUT.mkdir(parents=True, exist_ok=True)
payload = dict(dol_sha1=hashlib.sha1(dol).hexdigest(), start=START, end=END,
               functions=[serialize(function) for function in selected],
               neighbors=[serialize(function) for function in neighbors],
               related=[serialize(function) for function in related if function["address"] in detail_addresses],
               crossrefs=[dict(name=function["name"], address=function["address"], size=function["size"],
                              unit=function["unit"],
                              calls=[call for call in function["calls"] if call["target"] in selected_names],
                              references=[ref for ref in function["references"] if ref["address"] in specific_refs])
                          for function in related],
               common_context_users=[dict(function=function["name"], unit=function["unit"],
                                          load_sites=sum(ref["address"] == 0x803381B0 for ref in function["references"]))
                                     for function in functions
                                     if any(ref["address"] == 0x803381B0 for ref in function["references"])],
               other_shared_globals={hex(address): dict(Counter(
                   function["unit"] for function in functions for ref in function["references"]
                   if ref["address"] == address)) for address in generic_refs - {0x803381B0}},
               strings=[dict(address=address, text=text) for address, text in strings
                        if 0x80204EC8 <= address < 0x802054C0 or address in region_refs])
(OUT / "inventory.json").write_text(json.dumps(payload, indent=2) + "\n")
pointer_xrefs = []
target_names = {function["address"]: function["name"] for function in selected}
for i in range(7, 18):  # DOL data sections only; exclude instruction words.
    offset, base, size = header[i], header[i + 18], header[i + 36]
    for relative in range(0, size - 3, 4):
        value = struct.unpack_from(">I", dol, offset + relative)[0]
        if value in target_names:
            pointer_xrefs.append(dict(address=base + relative, target=value, name=target_names[value]))
(OUT / "function-pointer-xrefs.json").write_text(json.dumps(pointer_xrefs, indent=2) + "\n")
(OUT / "region.s").write_text(unit_text["unknown/game_systems_2"])
(OUT / "related.s").write_text("\n\n".join(
    f"# {function['unit']} {function['name']} 0x{function['address']:08X} size 0x{function['size']:X}\n"
    + "\n".join(function["lines"]) for function in related + neighbors
    if function["name"] not in selected_names and function["address"] in detail_addresses))
with (OUT / "functions.csv").open("w") as stream:
    writer = csv.writer(stream)
    writer.writerow(["function", "start", "end", "size", "calls", "globals", "strings"])
    for function in selected:
        writer.writerow([function["name"], f"0x{function['address']:08X}", f"0x{function['end']:08X}",
                         f"0x{function['size']:X}", " ".join(sorted({call["target"] for call in function["calls"]})),
                         " ".join(sorted({ref["symbol"] for ref in function["references"]})),
                         " | ".join(sorted({ref["string"] for ref in function["references"] if ref["string"]}))])
print("DOL SHA1", payload["dol_sha1"])
print("Functions", len(selected), "covered bytes", hex(sum(function["size"] for function in selected)))
print((OUT / "functions.csv").read_text())
print("STRINGS", json.dumps(payload["strings"], indent=2))
