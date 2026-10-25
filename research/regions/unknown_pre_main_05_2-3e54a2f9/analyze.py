"""Read original split assembly/DOL; write only this session's artifacts."""
from pathlib import Path
import re, json, struct, hashlib, csv, math

ROOT = Path(__file__).resolve().parents[3]
OUT = Path(__file__).resolve().parent / 'artifacts'
START, END = 0x800B1524, 0x800C0264

def main():
    OUT.mkdir(parents=True, exist_ok=True)
    dol = (ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
    h = struct.unpack('>64I', dol[:256])
    sections = [(i,h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
    def mem(a,n):
        for _,base,size,off in sections:
            if base <= a and a+n <= base+size:
                return dol[off+a-base:off+a-base+n]
        return None
    symbols = {}
    for line in (ROOT/'config/GVJE08/symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) = \S+:0x([\dA-Fa-f]+);',line)
        if m: symbols[m[1]]=int(m[2],16)
    functions=[]
    for path in sorted((ROOT/'build/GVJE08/asm').rglob('*.s')):
        unit=path.relative_to(ROOT/'build/GVJE08/asm').with_suffix('').as_posix()
        pending,f=None,None
        for line in path.read_text().splitlines():
            m=re.match(r'# \.text:0x[\dA-Fa-f]+ \| 0x([\dA-Fa-f]+) \| size: 0x([\dA-Fa-f]+)',line)
            if m: pending=tuple(int(v,16) for v in m.groups())
            elif line.startswith('.fn ') and pending:
                a,n=pending
                f=dict(name=line.split()[1].rstrip(','),address=a,end=a+n,size=n,unit=unit,lines=[line],instructions=[],calls=[],references=[])
                functions.append(f); pending=None
            elif line.startswith('.endfn '):
                if f: f['lines'].append(line)
                f=None
            elif f:
                f['lines'].append(line)
                m=re.match(r'/\* ([\dA-Fa-f]{8}) \S+  ([\dA-Fa-f ]+) \*/\s*(.*)',line)
                if not m: continue
                pc,raw,ins=int(m[1],16),bytes.fromhex(m[2]),m[3]
                f['instructions'].append(dict(pc=pc,bytes=raw.hex(),instruction=ins))
                p=ins.split()
                if p[0] in {'bl','b'} and p[1] in symbols:
                    f['calls'].append(dict(pc=pc,target=p[1],address=symbols[p[1]],tail=p[0]=='b'))
                for name in re.findall(r'\b[A-Za-z_][\w]*(?=@)',ins):
                    if name in symbols: f['references'].append(dict(pc=pc,symbol=name,address=symbols[name],instruction=ins))
    # Shared split directories can retain superseded anonymous assembly files.
    # Deduplicate original addresses and prefer the current split owner; never
    # double-count stale callers or silently accept conflicting linked bodies.
    spans=[]; owner=None
    for line in (ROOT/'config/GVJE08/splits.txt').read_text().splitlines():
        if re.match(r'^\S.*:$',line): owner=line[:-1]
        m=re.match(r'\s+\.text\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)',line)
        if m:spans.append((owner,int(m[1],16),int(m[2],16)))
    groups={}
    for f in functions:
        if f['size']>0:groups.setdefault(f['address'],[]).append(f)
    unique=[];stale=[]
    for a,group in sorted(groups.items()):
        owners=[u for u,l,h in spans if l<=a<h]
        assert len(owners)<=1
        if len(group)>1:
            bodies={b''.join(bytes.fromhex(i['bytes']) for i in f['instructions']) for f in group}
            assert len(bodies)==1 and len({f['size'] for f in group})==1
            stale.append(dict(address=hex(a),assemblies=[f['unit'] for f in group],current_owner=owners[0] if owners else None))
        chosen=next((f for f in group if owners and f['unit']==owners[0]),group[0])
        chosen['assembly_unit']=chosen['unit']
        if owners:chosen['unit']=owners[0]
        unique.append(chosen)
    functions=unique
    (OUT/'superseded-assembly.json').write_text(json.dumps(stale,indent=2)+'\n')
    functions.sort(key=lambda f:f['address'])
    selected=[f for f in functions if START<=f['address']<END]
    cursor=START
    for f in selected:
        assert f['address']==cursor
        raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
        assert len(raw)==f['size'] and raw==mem(f['address'],f['size'])
        f['linked_sha256']=hashlib.sha256(raw).hexdigest()
        cursor=f['end']
    assert cursor==END
    names={f['name'] for f in selected}
    refs={r['address'] for f in selected for r in f['references']}
    calls=[dict(function=f['name'],unit=f['unit'],**c) for f in functions for c in f['calls'] if c['target'] in names]
    refusers=[dict(function=f['name'],unit=f['unit'],**r) for f in functions for r in f['references'] if r['address'] in refs]
    data=[]
    for a in sorted(refs):
        b=mem(a,128)
        if b is None: data.append(dict(address=hex(a),backed=False)); continue
        item=dict(address=hex(a),backed=True,hex=b[:32].hex(),u32=[hex(x) for x in struct.unpack('>8I',b[:32])],f32=[v if math.isfinite(v) else str(v) for v in struct.unpack('>8f',b[:32])])
        s=b.split(b'\0',1)[0]
        if len(s)>=3 and all(32<=x<127 or x in (9,10,13) for x in s): item['string']=s.decode('ascii')
        data.append(item)
    pointers=[]
    for i,base,size,off in sections:
        if i<7: continue
        for delta in range(0,size-3,4):
            target=struct.unpack_from('>I',dol,off+delta)[0]
            if START<=target<END: pointers.append(dict(address=hex(base+delta),target=hex(target),function=next((f['name'] for f in selected if f['address']==target),None)))
    def dump(name,obj): (OUT/name).write_text(json.dumps(obj,indent=2,allow_nan=False)+'\n')
    dump('inventory.json',selected)
    dump('call-graph.json',[{k:v for k,v in f.items() if k not in ('lines','instructions')} for f in functions])
    dump('callers.json',calls); dump('shared-data-xrefs.json',refusers)
    dump('referenced-data.json',data); dump('function-pointer-xrefs.json',pointers)
    dump('validation.json',dict(start=hex(START),end=hex(END),functions=len(selected),bytes=END-START,exact_coverage=True,all_assembly_matches_dol=True,dol_sha1=hashlib.sha1(dol).hexdigest()))
    (OUT/'region.s').write_text('\n\n'.join('\n'.join(f['lines']) for f in selected)+'\n')
    with (OUT/'functions.csv').open('w') as stream:
        w=csv.writer(stream); w.writerow(['function','start','end','bytes','calls','data_refs','indirect_calls'])
        for f in selected: w.writerow([f['name'],hex(f['address']),hex(f['end']),f['size'],' '.join(dict.fromkeys(c['target'] for c in f['calls'])),' '.join(hex(a) for a in sorted({r['address'] for r in f['references']})),sum(i['instruction'] in ('bctrl','blrl') for i in f['instructions'])])
    print(json.dumps(dict(functions=len(selected),bytes=END-START,callers=len(calls),referenced_addresses=len(refs),pointers=len(pointers))))

    return functions, sections, mem

if __name__=='__main__': main()
