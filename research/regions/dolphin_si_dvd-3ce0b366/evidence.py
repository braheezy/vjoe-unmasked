#!/usr/bin/env python3
"""Read-only original/DOL investigation; writes only this report's artifacts.

Run from any cwd: PYTHONDONTWRITEBYTECODE=1 python3 <this-file>
No compiler, splitter, linker, queue, network, or factory mutation is invoked.
"""
import collections
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
OUT = HERE / 'artifacts'
START, END = 0x801C6B10, 0x801CD8BC
UNIT = 'dolphin/si_dvd'
sys.path.insert(0, str(ROOT))
from tools.relink import read_elf_sections, read_elf_symbols, read_elf_relocations

HEX = lambda a: f'0x{a:08X}'
sha256 = lambda b: hashlib.sha256(b).hexdigest()
OUT.mkdir(exist_ok=True)

def save(name, value):
    (OUT / name).write_text(json.dumps(value, indent=2) + '\n')

dol = (ROOT / 'out/P-GVJE/sys/main.dol').read_bytes()
assert hashlib.sha1(dol).hexdigest() == 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'
segments = []
for kind, count, offsets, addresses, sizes in [('text', 7, 0, 0x48, 0x90), ('data', 11, 0x1C, 0x64, 0xAC)]:
    for i in range(count):
        off, addr, size = (struct.unpack_from('>I', dol, base + 4*i)[0] for base in (offsets, addresses, sizes))
        if size:
            segments.append(dict(kind=kind, offset=off, address=addr, size=size))

def memory(address, size):
    for s in segments:
        if s['address'] <= address and address + size <= s['address'] + s['size']:
            off = s['offset'] + address - s['address']
            return dol[off:off+size]
    raise ValueError(f'Address outside initialized DOL: {HEX(address)}, {size}')

instruction = re.compile(r'/\* ([0-9A-F]{8}) [0-9A-F]{8}  ((?:[0-9A-F]{2} ){3}[0-9A-F]{2}) \*/\s*(.*)')
functions = []
split_text = (ROOT / 'config/GVJE08/splits.txt').read_text()
current_unit = None
text_owners = {}
for line in split_text.splitlines():
    h = re.match(r'^([^\s#][^:]*):$',line)
    if h:
        current_unit = h[1]
    r = re.match(r'\s+\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)',line)
    if r:
        text_owners[current_unit] = tuple(int(x,16) for x in r.groups())
for p in sorted((ROOT / 'build/GVJE08/asm').rglob('*.s')):
    unit = p.relative_to(ROOT / 'build/GVJE08/asm').with_suffix('').as_posix()
    if unit not in text_owners:
        continue  # Stale generated asm can overlap newer split units.
    current = None
    for line in p.read_text().splitlines():
        h = re.match(r'# \.text:0x[0-9A-F]+ \| (0x[0-9A-F]+) \| size: (0x[0-9A-F]+)', line)
        if h:
            current = dict(unit=unit, start=int(h[1],16), size=int(h[2],16), instructions=[], name='')
            if text_owners[unit][0] <= current['start'] < text_owners[unit][1]:
                functions.append(current)
            else:
                current = None
        n = re.match(r'\.fn ([^,]+),', line)
        if n and current is not None:
            current['name'] = n[1]
        m = instruction.match(line)
        if m and current is not None and int(m[1],16) < current['start'] + current['size']:
            current['instructions'].append((int(m[1],16), bytes.fromhex(m[2]), m[3]))
        if line.startswith('.endfn'):
            current = None

symbol_text = (ROOT / 'config/GVJE08/symbols.txt').read_text()
function_names = set(re.findall(r'^(\S+) = \.text:0x[0-9A-F]+;[^\n]*type:function',symbol_text,re.M))
functions = [f for f in functions if f['name'] in function_names]
scoped = [f for f in functions if START <= f['start'] < END]
assert len(scoped) == 141
cursor = START
for f in scoped:
    assert f['start'] == cursor, f
    assert len(f['instructions'])*4 == f['size'], f['name']
    code = b''.join(i[1] for i in f['instructions'])
    assert memory(cursor, f['size']) == code, f['name']
    f['sha256'] = sha256(code)
    cursor += f['size']
assert cursor == END
by_addr = {f['start']: f for f in functions}
counts = collections.Counter(f['start'] for f in functions)
assert len(by_addr) == len(functions), [(HEX(a),[(f['unit'],f['name']) for f in functions if f['start']==a]) for a,n in counts.items() if n>1][:10]
scoped_names = {f['name'] for f in scoped}
external_anchors = []
for a in [0x801C6AB4,0x801C6AD4,0x801CDB5C,0x801CD8BC,0x80052C64]:
    f = by_addr[a]
    raw = b''.join(i[1] for i in f['instructions'])
    assert len(raw) == f['size'] and raw == memory(a,len(raw)), f['name']
    external_anchors.append(dict(address=HEX(a),function=f['name'],unit=f['unit'],bytes=len(raw),sha256=sha256(raw),original_bytes_equal=True))
save('external-anchors.json',external_anchors)

symbol_rows = []
for name, section, addr, comment in re.findall(r'^(\S+) = (\.\w+|ABS):0x([0-9A-F]+);([^\n]*)',symbol_text,re.M):
    sz = re.search(r'size:0x([0-9A-F]+)', comment)
    symbol_rows.append(dict(name=name, section=section, address=int(addr,16), size=int(sz[1],16) if sz else 0, comment=comment))
symbols = {s['name']:s for s in symbol_rows}
for f in scoped:
    s = symbols[f['name']]
    assert s['address'] == f['start'] and s['size'] == f['size']

calls, references, mmio = [], [], []
for f in functions:
    for pc, raw, asm in f['instructions']:
        word = int.from_bytes(raw, 'big')
        # Decode actual linked branch instruction; don't rely on printed target names.
        if word >> 26 == 18:
            disp = word & 0x03FFFFFC
            if disp & 0x02000000:
                disp -= 0x04000000
            target = (disp if word & 2 else pc + disp) & 0xFFFFFFFF
            if target in by_addr and (START <= pc < END or START <= target < END):
                assert memory(pc,4) == raw
                calls.append(dict(pc=HEX(pc), caller=f['name'], caller_unit=f['unit'], target=HEX(target), callee=by_addr[target]['name'], kind='call' if word & 1 else 'branch'))
        for name in re.findall(r'([\w]+)@(?:ha|l|sda21)', asm):
            if START <= pc < END or name in scoped_names:
                s = symbols.get(name)
                references.append(dict(pc=HEX(pc), function=f['name'], unit=f['unit'], symbol=name, address=HEX(s['address']) if s else None, instruction=asm))
        if START <= pc < END and ('0xcc00' in asm or re.search(r'0x(?:6[04][0-9a-f]{2}|20[0-9a-f]{2})\(', asm)):
            mmio.append(dict(pc=HEX(pc), function=f['name'], instruction=asm))

pointers = []
targets = {f['start'] for f in scoped}
for s in segments:
    if s['kind'] != 'data':
        continue
    for o in range(0, s['size']-3, 4):
        target = struct.unpack_from('>I',dol,s['offset']+o)[0]
        if target in targets:
            pointers.append(dict(address=HEX(s['address']+o), target=HEX(target), function=by_addr[target]['name'], limitation='Aligned data word equal to function start; use, ownership and type require a consumer.'))

strings = []
for lo, hi in [(0x8024DAC0,0x8024EC00),(0x80337DD8,0x80337E80)]:
    for m in re.finditer(rb'[\x20-\x7e\n\t]{4,}\x00', memory(lo,hi-lo)):
        strings.append(dict(address=HEX(lo+m.start()), text=m[0][:-1].decode('ascii')))

rows = []
for f in scoped:
    refs = list(dict.fromkeys(r['symbol'] for r in references if r['function'] == f['name']))
    rows.append(dict(name=f['name'], start=HEX(f['start']), end=HEX(f['start']+f['size']), size=f['size'], sha256=f['sha256'], callees=list(dict.fromkeys(c['callee'] for c in calls if c['caller']==f['name'])), symbolic_references=refs, paired_single_instructions=sum(i[2].startswith(('ps_', 'psq_')) for i in f['instructions'])))
save('inventory.json',rows)
save('call-edges.json',calls)
save('symbolic-references.json',references)
save('pointer-candidates.json',pointers)
save('strings.json',strings)
save('mmio-instructions.json',mmio)
(OUT/'disassembly.s').write_text((ROOT/'build/GVJE08/asm/dolphin/si_dvd.s').read_text())

# Curated string starts avoid the false strings an undifferentiated ASCII scan
# can create from adjacent pointer bytes. Reference PCs are manually traced in
# report.md; they are not inferred merely from table adjacency.
selected_strings = []
for a in [0x8024DAC0,0x8024DC38,0x8024DC70,0x80337E00,0x8024DD60,0x8024DD98,0x8024E088,0x8024E0D0,0x8024E0DC,0x80337E14,0x8024E7E8,0x8024E858]:
    b = bytearray()
    while memory(a+len(b),1) != b'\0':
        b.extend(memory(a+len(b),1))
    selected_strings.append(dict(address=HEX(a),bytes=b.hex(),text=b.decode('ascii')))
save('selected-strings.json',selected_strings)
tables = []
for a,n,role in [(0x8024E110,16,'stateBusy command dispatch'),(0x8024E1A0,13,'DVDCancelAsync state dispatch'),(0x8024E1D4,13,'DVDCheckDisk state dispatch'),(0x8024E370,18,'DVD error-code conversion'),(0x8020E328,3,'quaternion matrix index cycle')]:
    vals = struct.unpack('>'+str(n)+'I',memory(a,n*4))
    tables.append(dict(address=HEX(a),role=role,words=[HEX(v) for v in vals],owners=[next((f['name'] for f in scoped if f['start']<=v<f['start']+f['size']),None) for v in vals]))
for a,role in [(0x80337DD8,'SI version pointer'),(0x80337E08,'DVD version pointer'),(0x80337E10,'optional command checker pointer')]:
    tables.append(dict(address=HEX(a),role=role,words=[HEX(int.from_bytes(memory(a,4),'big'))]))
save('selected-tables.json',tables)
groups = json.loads((HERE/'proposal.json').read_text())['segments']
call_summary = []
for s in groups:
    lo,hi = int(s['start'],16),int(s['end'],16)
    incoming=[e for e in calls if lo<=int(e['target'],16)<hi and not lo<=int(e['pc'],16)<hi]
    outgoing=[e for e in calls if lo<=int(e['pc'],16)<hi and not lo<=int(e['target'],16)<hi]
    call_summary.append(dict(unit=s['unit'],incoming_direct_edges=len(incoming),outgoing_direct_edges=len(outgoing),incoming_by_unit=dict(collections.Counter(e['caller_unit'] for e in incoming)),outgoing_by_callee=dict(collections.Counter(e['callee'] for e in outgoing)),limitation='Direct linked call/tail-branch edges only. Callback installation/address loads are in symbolic-references.json. Only current canonical text owners and function symbols are scanned.'))
save('call-summary.json',call_summary)

# Recheck old donor-object equality without compiling or trusting old verdicts.
# Masked patterns are explicitly discovery-only, never counted as exact code.
def normalize(code, relocs, start):
    out = bytearray(code)
    for r in relocs:
        o, t = r['offset']-start, r['type']
        if t == 1:
            out[o:o+4] = b'\0'*4
        elif t in (3,4,5,6,32):
            out[o:o+2] = b'\0'*2
        elif t in (10,109):
            mask = 0x03FFFFFC if t == 10 else 0x001FFFFF
            out[o:o+4] = (int.from_bytes(out[o:o+4],'big') & ~mask).to_bytes(4,'big')
        else:
            return None
    return bytes(out)

donor_rows = []
for donor, folder, sources in [('mkdd', Path('/work/scratch/mkdd-sdk-comparison'), 'libs'), ('tww',Path('/work/scratch/tww-sdk-comparison'),'src')]:
    for component in ['si','db','mtx','dvd','vi']:
        for p in sorted((folder/'objects/dolphin'/component).glob('*.o')):
            data = p.read_bytes()
            sec = read_elf_sections(data,p)
            if '.text' not in sec:
                continue
            ts = sec['.text']
            text = data[ts['offset']:ts['offset']+ts['size']]
            relocs = read_elf_relocations(p,'.rela.text')
            source = p.relative_to(folder/'objects').with_suffix('.c')
            source_path = folder/'upstream'/sources/source
            for s in read_elf_symbols(p,data,sec):
                if s['section'] != '.text' or s['type'] != 2 or not s['size']:
                    continue
                lo, size = s['value'],s['size']
                code = text[lo:lo+size]
                rs = [r for r in relocs if lo <= r['offset'] < lo+size]
                norm = normalize(code,rs,lo)
                if norm is None:
                    continue
                matches = []
                for f in scoped:
                    if f['size'] != size:
                        continue
                    raw = memory(f['start'],size)
                    if norm == normalize(raw,rs,lo):
                        matches.append(dict(address=HEX(f['start']),name=f['name'],raw_exact=raw==code and not rs))
                if matches:
                    donor_rows.append(dict(donor=donor, source=str(source), source_path=str(source_path), source_sha256=sha256(source_path.read_bytes()) if source_path.exists() else None, object=str(p),object_sha256=sha256(data),function=s['name'],size=size,object_function_offset=lo,compiled_sha256=sha256(code),relocations=rs,candidates=matches,limitation='Fresh cached-object comparison, no recompile. Pattern equality excludes relocation fields and does not establish symbol identity. Raw equality requires zero relocations.'))
save('cached-donor-comparison.json',donor_rows)

proof = dict(original_dol_sha1=hashlib.sha1(dol).hexdigest(), original_dol_sha256=sha256(dol),unit=UNIT,start=HEX(START),end=HEX(END),functions=len(scoped),bytes=END-START,all_instructions_equal_original=True,all_symbol_extents_agree=True,exact_contiguous_coverage=True,external_anchors=external_anchors,all_direct_edge_instructions_equal_original=True,compiler_config_sha256=sha256((ROOT/'config/GVJE08/compiler.json').read_bytes()),original_asm_sha256=sha256((ROOT/'build/GVJE08/asm/dolphin/si_dvd.s').read_bytes()),scope_code_sha256=sha256(memory(START,END-START)),generated_artifact_directory=str(OUT),compilers_invoked=0,builds_run=0)
(HERE/'proof.json').write_text(json.dumps(proof,indent=2)+'\n')
print(json.dumps(proof,indent=2))
print('Cached donor comparison rows:',len(donor_rows))
