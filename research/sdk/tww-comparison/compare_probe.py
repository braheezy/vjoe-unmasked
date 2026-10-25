"""Research probe: run inside the Lima VM at /work; see README.md.

Writes only scratch/tww-sdk-comparison. No canonical replacements.
"""
import collections, hashlib, json, struct, sys, time
started = time.monotonic()
from pathlib import Path
sys.path.insert(0, '/work')
from tools.relink import read_elf_sections, read_elf_symbols, read_elf_section_data, read_elf_relocations, ASM_INSTRUCTION_RE, FUNCTION_HEADER_RE, FUNCTION_RE

from harness.donor_scan import c_definition
base=Path('/work/scratch/tww-sdk-comparison')
originals=[]
for p in sorted(Path('/work/build/GVJE08/asm').rglob('*.s')):
    if not (p.parent.name=='dolphin' or p.name=='msl.s'): continue
    f=None
    for line in p.read_text().splitlines():
        h=FUNCTION_HEADER_RE.match(line)
        if h:
            f={'unit':str(p.relative_to('/work/build/GVJE08/asm').with_suffix('')), 'address':int(line.split('|')[1].strip(),16),'size':int(h[2],16),'name':'','code':bytearray()}
            originals.append(f)
        n=FUNCTION_RE.match(line)
        if n and f is not None: f['name']=n[1]
        m=ASM_INSTRUCTION_RE.search(line)
        if m and f is not None and len(f['code'])<f['size']: f['code'].extend(bytes.fromhex(m[2]))
originals=[f for f in originals if len(f['code'])==f['size'] and f['size']]
dol=Path('/work/out/P-GVJE/sys/main.dol').read_bytes()
text_segments=[(struct.unpack_from('>I',dol,0x48+4*i)[0],struct.unpack_from('>I',dol,4*i)[0],struct.unpack_from('>I',dol,0x90+4*i)[0]) for i in range(7)]
for f in originals:
    segment=next((s for s in text_segments if s[0]<=f['address'] and f['address']+f['size']<=s[0]+s[2]),None)
    assert segment is not None, f
    offset=segment[1]+f['address']-segment[0]
    assert dol[offset:offset+f['size']]==f['code'], f['name']
by_size=collections.defaultdict(list)
for f in originals: by_size[f['size']].append(f)

def normalize(code, relocs, start):
    out=bytearray(code)
    for r in relocs:
        off=r['offset']-start; t=r['type']
        if t==1: out[off:off+4]=b'\0'*4
        elif t in (3,4,5,6,32): out[off:off+2]=b'\0'*2
        elif t in (10,109):
            mask=0x03fffffc if t==10 else 0x001fffff
            out[off:off+4]=(int.from_bytes(out[off:off+4],'big') & ~mask).to_bytes(4,'big')
        else: raise ValueError(t)
    return out

rows=[]; unknown=collections.Counter(); compiled={}
for p in sorted((base/'objects').rglob('*.o')):
    data=p.read_bytes(); sections=read_elf_sections(data,p)
    if '.text' not in sections: continue
    code=read_elf_section_data(p,'.text'); relocs=read_elf_relocations(p,'.rela.text')
    for s in read_elf_symbols(p,data,sections):
        if s['type']!=2 or s['section']!='.text' or not s['size']:continue
        start=s['value']; size=s['size']; c=code[start:start+size]
        rs=[r for r in relocs if start<=r['offset']<start+size]
        row={'source':str(p.relative_to(base/'objects').with_suffix('.c')),'name':s['name'],'size':size,'relocations':len(rs),'compiled_sha256':hashlib.sha256(c).hexdigest(),'candidates':[]}
        try: normalized=normalize(c,rs,start)
        except ValueError as e: unknown[str(e)]+=1;continue
        for o in by_size[size]:
            if normalize(o['code'],rs,start)==normalized:
                row['candidates'].append({'unit':o['unit'],'name':o['name'],'address':hex(o['address']),'raw_exact':c==o['code'],'original_sha256':hashlib.sha256(o['code']).hexdigest()})
        source = base/'upstream/src'/row['source']
        row['c_source'] = c_definition(source.read_text(), row['name'])
        # These C wrappers inline handwritten paired-single assembly helpers.
        helper_map = {'GXLoadPosMtxImm': ['WriteMTXPS4x3'],
                      'GXLoadNrmMtxImm': ['WriteMTXPS3x3'],
                      'GXLoadTexMtxImm': ['WriteMTXPS4x3', 'WriteMTXPS4x2']}
        row['inline_assembly_helpers'] = helper_map.get(row['name'], []) if row['source'] == 'dolphin/gx/GXTransform.c' else []
        rows.append(row)
        compiled[(row['source'],row['name'])]=(c,rs,start)
# Strict follow-up: resolve calls only to functions independently verified byte-exact.
# No expected relocation immediate is copied into a candidate.
verified={}
for row in rows:
    if len(row['candidates'])==1 and row['candidates'][0]['raw_exact'] and not row['relocations']:
        verified[(row['source'],row['name'])]=int(row['candidates'][0]['address'],16)
        row['exact_check']='raw bytes, no relocations'
changed=True
while changed:
    changed=False
    names=collections.defaultdict(set)
    for (src,name),address in verified.items(): names[name].add(address)
    for row in rows:
        key=(row['source'],row['name'])
        if key in verified or len(row['candidates'])!=1:continue
        c,rs,start=compiled[key]
        if not rs or any(r['type']!=10 for r in rs):continue
        address=int(row['candidates'][0]['address'],16); out=bytearray(c); targets=[]
        for r in rs:
            sym=r['symbol_name']; dest=verified.get((row['source'],sym))
            if dest is None and len(names[sym])==1: dest=next(iter(names[sym]))
            if dest is None:break
            off=r['offset']-start; delta=dest+r['addend']-(address+off)
            if delta%4 or not -(1<<25)<=delta<(1<<25):break
            word=int.from_bytes(out[off:off+4],'big')
            out[off:off+4]=((word & ~0x03fffffc)|(delta & 0x03fffffc)).to_bytes(4,'big')
            targets.append({'offset':off,'symbol':sym,'target':hex(dest),'addend':r['addend']})
        else:
            o=next(o for o in by_size[row['size']] if o['address']==address)
            if out==o['code']:
                verified[key]=address; changed=True
                row['exact_check']='all bytes after REL24 calls to independently byte-verified functions'
                row['resolved_calls']=targets
result={'seconds': round(time.monotonic()-started, 3), 'original_dol_sha1':hashlib.sha1(dol).hexdigest(),'original_functions':len(originals),'compiled_functions':len(rows),'unsupported_relocation_functions':dict(unknown),'rows':rows}
(base/'comparison.json').write_text(json.dumps(result,indent=2)+'\n')
print('Originals',len(originals),'compiled',len(rows),'unsupported',unknown)
matches=[r for r in rows if r['candidates']]
print('Matches',len(matches),'unique',sum(len(r['candidates'])==1 for r in matches),'raw',sum(any(c['raw_exact'] for c in r['candidates']) for r in matches))
print('Strict independently verified functions',len(verified))
for r in rows:
    if r.get('resolved_calls'):print('RESOLVED EXACT',r['name'],r['size'],r['candidates'][0]['address'])
for group in sorted(set(r['source'].split('/')[1] for r in rows)):
    rr=[r for r in rows if r['source'].split('/')[1]==group]
    print(group, len(rr),sum(bool(r['candidates']) for r in rr), 'raw',sum(any(c['raw_exact'] for c in r['candidates']) for r in rr))
