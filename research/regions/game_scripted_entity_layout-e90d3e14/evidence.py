"""Reproduce the region inventory/xrefs from read-only split asm and original DOL.

Writes only artifacts/ beside this generator. No builds or split regeneration.
"""
from pathlib import Path
import hashlib
import json
import re
import struct

ROOT = Path(__file__).resolve().parents[3]
OUT = Path(__file__).resolve().parent / "artifacts"
START, END = 0x801AF590, 0x801B02AC
UNIT = "game/scripted_entity_layout"


def main():
    OUT.mkdir(exist_ok=True)
    dol = (ROOT / "out/P-GVJE/sys/main.dol").read_bytes()
    header = struct.unpack(">64I", dol[:256])
    sections = [(i, header[18+i], header[36+i], header[i])
                for i in range(18) if header[36+i]]

    def memory(address, size):
        for _, base, length, offset in sections:
            if base <= address and address + size <= base + length:
                return dol[offset+address-base:offset+address-base+size]
        raise ValueError(f"Not DOL-backed: {address:#x}+{size:#x}")

    def dump(name, value):
        (OUT / name).write_text(json.dumps(value, indent=2) + "\n")

    symbol_text = (ROOT / "config/GVJE08/symbols.txt").read_text()
    symbols = {m[1]: int(m[2], 16) for m in re.finditer(
        r"^(\S+) = \S+:0x([0-9A-Fa-f]+);", symbol_text, re.M)}
    functions = []
    active_units = {line[:-1] for line in (ROOT / "config/GVJE08/splits.txt").read_text().splitlines()
                    if line and not line.startswith((" ", "\t", "#")) and line.endswith(":")}
    keep_names = {"fn_801AF590", "fn_801AF594", "fn_801AF4E4", "func_801B02AC", "func_801B02C4",
                  "func_801B0340", "fn_801B03B8", "memset_like", "fn_800C5228", "fn_80129D10",
                  "fn_80193110", "fn_8019494C", "fn_80195060", "fn_80195404", "fn_8019610C",
                  "fn_8019837C", "fn_8019916C", "fn_8019A054", "fn_8019A36C"}
    for path in sorted((ROOT / "build/GVJE08/asm").rglob("*.s")):
        unit = path.relative_to(ROOT / "build/GVJE08/asm").with_suffix("").as_posix()
        if unit not in active_units:
            continue
        pending = current = None
        for line in path.read_text().splitlines():
            match = re.match(r"# \.text:0x\w+ \| 0x(\w+) \| size: 0x(\w+)", line)
            if match:
                pending = [int(x, 16) for x in match.groups()]
            elif line.startswith(".fn ") and pending:
                address, size = pending
                current = dict(name=line.split()[1].rstrip(","), unit=unit,
                               address=address, end=address+size, size=size,
                               lines=[line], instructions=[], calls=[], references=[])
                functions.append(current)
                pending = None
            elif line.startswith(".endfn "):
                if current:
                    current["lines"].append(line)
                current = None
            elif current:
                keep = current["name"] in keep_names
                if keep:
                    current["lines"].append(line)
                match = re.match(r"/\* (\w{8}) \S+  ([0-9A-Fa-f ]+) \*/\s*(.*)", line)
                if not match:
                    continue
                pc, encoded, instruction = int(match[1], 16), bytes.fromhex(match[2]), match[3]
                if keep:
                    current["instructions"].append(dict(pc=pc, bytes=encoded.hex(), instruction=instruction))
                call = re.fullmatch(r"(bl|b) (\w+)", instruction)
                if call and call[2] in symbols:
                    current["calls"].append(dict(pc=pc, target=call[2], address=symbols[call[2]],
                                                 tail=call[1] == "b"))
                for name in re.findall(r"\b[A-Za-z_]\w*(?=@)", instruction):
                    if name in symbols:
                        current["references"].append(dict(pc=pc, symbol=name,
                                                          address=symbols[name], instruction=instruction))
    functions.sort(key=lambda f: f["address"])
    selected = [f for f in functions if START <= f["address"] < END]
    selected_names = {f["name"] for f in selected}
    by_name = {f["name"]: f for f in functions}
    incoming = [dict(caller=f["name"], unit=f["unit"], **call)
                for f in functions for call in f["calls"] if call["target"] in selected_names]
    callees = {call["target"] for f in selected for call in f["calls"]}
    related_names = callees | {c["caller"] for c in incoming} | {
        "fn_801AF4E4", "func_801B0340", "fn_801B03B8"}
    checked = []
    cursor = START
    for f in selected:
        assert f["address"] == cursor
        cursor = f["end"]
    assert cursor == END
    for f in selected + [f for f in functions if f["name"] in related_names]:
        raw = b"".join(bytes.fromhex(i["bytes"]) for i in f["instructions"])
        assert len(raw) == f["size"] and raw == memory(f["address"], f["size"]), f["name"]
        checked.append(dict(name=f["name"], unit=f["unit"], start=f"0x{f['address']:08X}",
                            end=f"0x{f['end']:08X}", bytes=len(raw), sha256=hashlib.sha256(raw).hexdigest()))
        (OUT / (f["name"] + ".s")).write_text("\n".join(f["lines"]) + "\n")
    dump("inventory.json", selected)
    dump("callers.json", incoming)
    dump("callee-map.json", [dict(name=name, address=f"0x{symbols[name]:08X}",
                                   unit=by_name[name]["unit"], size=by_name[name]["size"],
                                   call_pcs=[f"0x{c['pc']:08X}" for f in selected
                                             for c in f["calls"] if c["target"] == name])
                              for name in sorted(callees)])
    windows = []
    for call in incoming:
        f = by_name[call["caller"]]
        index = next(i for i, ins in enumerate(f["instructions"]) if ins["pc"] == call["pc"])
        prefix = f["instructions"][max(0, index-64):index]
        selector = selector_pc = None
        for ins in reversed(prefix):
            if ins["instruction"].startswith("bl "):
                break
            if ins["instruction"].startswith("li r3, "):
                selector = int(ins["instruction"].split(", ")[1], 0)
                selector_pc = f"0x{ins['pc']:08X}"
                break
        windows.append(dict(**call, selector=selector, selector_setup_pc=selector_pc,
                            instructions=prefix + f["instructions"][index:index+5]))
    dump("caller-windows.json", windows)

    tables = []
    for address in [0x8020DFD8, 0x8020DFF4, 0x8020E010] + list(range(0x8020E02C, 0x8020E0EC, 32)):
        resources = address < 0x8020E02C
        count = 7 if resources else 8
        raw = memory(address, 4*count)
        refs = [r for f in selected for r in f["references"] if r["address"] == address]
        tables.append(dict(address=f"0x{address:08X}", bytes=len(raw), encoded=raw.hex(),
                           values=list(struct.unpack(f">{count}{'i' if resources else 'f'}", raw)),
                           role="signed resources" if resources else "float parameter component",
                           references=refs))
    dump("tables.json", tables)
    constants = [dict(address=f"0x{address:08X}", value=struct.unpack(">f", memory(address, 4))[0],
                      references=[r for f in selected for r in f["references"] if r["address"] == address])
                 for address in range(0x8020E0EC, 0x8020E150, 4)]
    dump("constants.json", constants)
    references = [dict(function=f["name"], **r) for f in selected for r in f["references"]]
    data_addresses = {r["address"] for r in references}
    dump("data-xrefs.json", [dict(function=f["name"], unit=f["unit"], **r)
                              for f in functions for r in f["references"] if r["address"] in data_addresses])
    pointers = []
    for i, base, size, offset in sections:
        if i < 7:
            continue
        for delta in range(0, size-3, 4):
            target = struct.unpack_from(">I", dol, offset+delta)[0]
            if START <= target < END:
                pointers.append(dict(address=f"0x{base+delta:08X}", target=f"0x{target:08X}"))
    dump("initialized-function-pointers.json", pointers)
    string_references = []
    for r in references:
        value = memory(r["address"], 80).split(b"\0", 1)[0]
        if len(value) >= 4 and all(32 <= c < 127 or c in (9, 10, 13) for c in value):
            string_references.append(dict(**r, string=value.decode()))
    dump("strings.json", dict(direct_scope_strings=string_references,
         allocator_diagnostic=dict(address="0x80200890", text=memory(0x80200890, 80).split(b"\0", 1)[0].decode(),
                                   reference_pcs=["0x800C52CC", "0x800C52D4"], printf_pc="0x800C52E0"),
         limits="Only direct named-address references and aligned initialized data pointers; computed/indirect references can be missed."))
    validation = dict(unit=UNIT, start=f"0x{START:08X}", end=f"0x{END:08X}",
                      functions=len(selected), bytes=END-START, exact_coverage=True,
                      all_inspected_assembly_matches_original_dol=True,
                      dol_sha1=hashlib.sha1(dol).hexdigest(), inspected_functions=checked,
                      layout_call_sites=sum(c["target"] == "fn_801AF594" for c in incoming),
                      hook_call_sites=sum(c["target"] == "fn_801AF590" for c in incoming),
                      initialized_scope_pointers=len(pointers))
    dump("coverage.json", validation)
    print(json.dumps({k: v for k, v in validation.items() if k != "inspected_functions"}, indent=2))


if __name__ == "__main__":
    main()
