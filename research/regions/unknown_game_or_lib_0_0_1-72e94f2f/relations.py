"""Trace original registry/tables/symbol extents, with no canonical writes."""
from pathlib import Path
import bisect, collections, hashlib, json, re, struct

P = Path(__file__).resolve().parent
R = P.parents[2]
A = P / 'artifacts'
START, END = 0x80129E1C, 0x8013C228
REG, REG_SIZE = 0x802495CC, 0x478

def dump(name, value):
    (A/name).write_text(json.dumps(value, indent=2) + '\n')

def main():
    dol = (R/'out/P-GVJE/sys/main.dol').read_bytes()
    h = struct.unpack('>64I', dol[:256])
    sections = [(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
    def mem(address, size):
        for base, length, off in sections:
            if base <= address and address+size <= base+length:
                return dol[off+address-base:off+address-base+size]
        return None

    all_f = json.loads((A/'all-functions.json').read_text())
    # One zero-size runtime gap shares a real function's address. Exclude gaps.
    all_f = [f for f in all_f if not f['name'].startswith('gap_')]
    by_name = {f['name']:f for f in all_f}
    by_addr = {f['address']:f for f in all_f}
    fs = json.loads((A/'inventory.json').read_text())
    names = {f['name'] for f in fs}
    symbols = {}
    for line in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) = (\S+):0x([\dA-Fa-f]+);(.*)', line)
        if not m: continue
        size = re.search(r'\bsize:0x([\dA-Fa-f]+)', m[4])
        symbols[m[1]] = dict(name=m[1], section=m[2], address=int(m[3],16),
                                size=int(size[1],16) if size else None, metadata=m[4].strip())
    owners = []
    unit = None
    for line in (R/'config/GVJE08/splits.txt').read_text().splitlines():
        m = re.match(r'^([^#\s].*):\s*$', line)
        if m: unit=m[1]
        m = re.match(r'\s+(\.\w+)\s+start:0x([\dA-Fa-f]+) end:0x([\dA-Fa-f]+)', line)
        if m: owners.append((unit,m[1],int(m[2],16),int(m[3],16)))
    refs = sorted({r['symbol'] for f in fs for r in f['references']})
    data, tables = [], []
    for name in refs:
        if name not in symbols: continue
        s = dict(symbols[name]); address,size=s['address'],s['size']
        if s['section'] in ('.text','.init','ABS'): continue
        s['owners'] = [u for u,sec,lo,hi in owners if sec==s['section'] and lo<=address<hi]
        raw = mem(address,size) if size is not None else None
        s['file_backed'] = raw is not None
        s['xrefs'] = [dict(function=f['name'],pc=hex(r['pc']),instruction=r['instruction']) for f in fs for r in f['references'] if r['symbol']==name]
        if raw is not None:
            s['sha256']=hashlib.sha256(raw).hexdigest()
            s['hex']=raw.hex()
            if size <= 32:
                s['u32']=[hex(x[0]) for x in struct.iter_unpack('>I',raw[:len(raw)//4*4])]
            # Demand symbol metadata, an actual NUL-terminated symbol and >=5
            # printable characters; float bytes are not source/debug strings.
            text = raw.split(b'\0',1)[0]
            if not any(t in s['metadata'] for t in ('data:float','data:double')) and len(text)>=5 and b'\0' in raw and all(32<=c<127 or c in (9,10,13) for c in text):
                s['possible_string']=text.decode('ascii')
            ptrs = [dict(address=hex(address+i),target=by_addr[v]['name'],target_address=hex(v)) for i in range(0,len(raw)-3,4) if (v:=struct.unpack_from('>I',raw,i)[0]) in by_addr]
            if ptrs:
                tables.append(dict(symbol=name,address=hex(address),size=size,entries=ptrs,xrefs=s['xrefs']))
        data.append(s)
    dump('referenced-symbols.json',data)
    dump('tables.json',tables)
    by_table = {t['symbol']:t for t in tables}
    registry = [dict(selector=hex(i),address=hex(REG+4*i),target=by_addr[v]['name'],target_address=hex(v),in_scope=START<=v<END) for i in range(REG_SIZE//4) if (v:=struct.unpack_from('>I',mem(REG,REG_SIZE),i*4)[0]) in by_addr]
    dump('event-registry.json',registry)
    pointer_sites=json.loads((A/'function-pointer-xrefs.json').read_text())
    external_tables=[]
    for site in pointer_sites:
        addr=int(site['address'],16)
        if REG<=addr<REG+REG_SIZE or any(int(t['address'],16)<=addr<int(t['address'],16)+t['size'] for t in tables): continue
        owner=next((s for s in symbols.values() if s['section'] in ('.data','.rodata') and s['size'] and s['address']<=addr<s['address']+s['size']),None)
        if owner:
            xrefs=[dict(function=f['name'],pc=hex(r['pc']),instruction=r['instruction']) for f in all_f for r in f['references'] if r['symbol']==owner['name']]
            external_tables.append(dict(pointer_site=site,owner=owner,code_xrefs=xrefs))
    dump('external-callback-tables.json',external_tables)
    edges = {}
    for f in fs:
        direct = {c['target'] for c in f['calls'] if c['target'] in names}
        static = {e['target'] for ref in f['references'] if ref['symbol'] in by_table for e in by_table[ref['symbol']]['entries'] if e['target'] in names}
        addresses = {r['symbol'] for r in f['references'] if r['symbol'] in names}
        edges[f['name']] = dict(direct=sorted(direct),static=sorted(static),address_references=sorted(addresses))
    roots=[r for r in registry if r['in_scope']]
    memberships=collections.defaultdict(list)
    root_closure=[]
    for root in roots:
        seen=set(); todo=[root['target']]
        while todo:
            name=todo.pop()
            if name in seen: continue
            seen.add(name)
            todo += edges[name]['direct'] + edges[name]['static'] + edges[name]['address_references']
        for name in seen: memberships[name].append(root['selector'])
        root_closure.append(dict(**root,closure=sorted(seen,key=lambda n:by_name[n]['address'])))
    unexplained = sorted(names-set(memberships))
    reached = len(memberships)
    dump('event-reachability.json',dict(roots=root_closure,edges=edges,
        memberships={n:memberships[n] for n in sorted(names,key=lambda n:by_name[n]['address'])},
        reachable_from_registry=reached,unexplained_functions=unexplained))
    # Read and validate actual caller/callee and neighboring bodies, not inferred
    # decompiler identities. Include dispatcher, reset, and PRNG explicitly.
    selected={c['target'] for f in fs for c in f['calls']} | {f['name'] for f in all_f if any(c['target'] in names for c in f['calls'])}
    selected |= {'fn_8016A20C','fn_80189D78','fn_8019CF9C','fn_8019D630','fn_8019D6A4','fn_8019D704','fn_8013C030','fn_8013C06C','fn_8014EDB4','fn_8014FF04','fn_8018D1FC','fn_8018CA28','fn_8019CF1C'}
    related=[f for f in all_f if f['name'] in selected and f['name'] not in names]
    checks=[]
    for f in related:
        raw=b''.join(bytes.fromhex(i['bytes']) for i in f['instructions'])
        assert len(raw)==f['size'] and raw==mem(f['address'],f['size']), f['name']
        checks.append(dict(function=f['name'],address=hex(f['address']),bytes=len(raw),sha256=hashlib.sha256(raw).hexdigest()))
    dump('related-byte-validation.json',checks)
    (A/'related.s').write_text('\n\n'.join('\n'.join(f['lines']) for f in related)+'\n')
    (A/'functions').mkdir(exist_ok=True)
    for f in fs+related:
        (A/'functions'/(f['name']+'.s')).write_text('\n'.join(f['lines'])+'\n')
    # Roots and table entries are gameplay registrations, not virtual methods.
    indirect=[dict(function=f['name'],pc=hex(i['pc']),instruction=i['instruction']) for f in fs for i in f['instructions'] if i['instruction'] in ('blrl','bctrl','bctr')]
    strings=[s for s in data if s.get('possible_string')]
    summary=dict(functions=len(fs),bytes=END-START,all_function_bodies_in_active_splits=len(all_f),registry_roots=len(roots),registry_selectors=[r['selector'] for r in roots],function_pointer_tables=len(tables),indirect_sites=len(indirect),referenced_symbols=len(data),possible_strings=len(strings),related_bodies_validated=len(checks),unexplained_functions=unexplained)
    dump('indirect-sites.json',indirect);dump('string-inventory.json',strings);dump('analysis-summary.json',summary)
    print(json.dumps(summary,indent=2))

if __name__=='__main__': main()
