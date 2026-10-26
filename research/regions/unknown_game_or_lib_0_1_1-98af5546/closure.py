"""Complete event ownership through original direct calls and referenced static tables."""
from pathlib import Path
import collections,hashlib,json,re,struct
P=Path(__file__).resolve().parent
R=P.parents[2]
A=P/'artifacts'
START,END=0x8014EDB4,0x80152B30

def main():
    all_f=json.loads((A/'all-functions.json').read_text())
    by_name={f['name']:f for f in all_f if not f['name'].startswith('gap_')}
    by_addr={f['address']:f for f in by_name.values()}
    fs=json.loads((A/'inventory.json').read_text())
    names={f['name'] for f in fs}
    dol=(R/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256])
    def mem(a,n):
        for i in range(18):
            base,size,off=h[18+i],h[36+i],h[i]
            if size and base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
        return None
    symbols={}
    for line in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
        m=re.match(r'(\S+) = (\S+):0x([\dA-Fa-f]+);.*\bsize:0x([\dA-Fa-f]+)',line)
        if m: symbols[m[1]]=dict(name=m[1],section=m[2],address=int(m[3],16),size=int(m[4],16))
    def tables(f):
        result=[]
        for name in sorted({r['symbol'] for r in f['references']}):
            s=symbols.get(name)
            if not s or s['section'] not in ('.rodata','.data'):continue
            raw=mem(s['address'],s['size'])
            if raw is None:continue
            entries=[dict(site=hex(s['address']+d),target=by_addr[v]['name']) for d in range(0,len(raw)-3,4) if (v:=struct.unpack_from('>I',raw,d)[0]) in by_addr]
            if entries:result.append(dict(**s,entries=entries,xrefs=[dict(pc=hex(r['pc']),instruction=r['instruction']) for r in f['references'] if r['symbol']==name]))
        return result
    # Include only the known event families here. Do not traverse common game
    # services as if their helper implementations belonged to this bank.
    boundary={'fn_8014E988','fn_8014E9E8','fn_8014EBE0','fn_80152B30','fn_80153A54','fn_80153DAC'}
    universe=names|boundary
    edges={};table_map={}
    for name in universe:
        f=by_name[name]
        ts=tables(f)
        table_map[name]=ts
        direct=[dict(pc=hex(c['pc']),target=c['target'],kind='call') for c in f['calls'] if c['target'] in universe]
        static=[dict(pc=e['site'],target=e['target'],kind='table',table=t['name']) for t in ts for e in t['entries'] if e['target'] in universe]
        edges[name]=direct+static
    registry=json.loads((A/'event-registry.json').read_text())
    roots=[r for r in registry if r['in_scope'] or r['selector']=='0x54']
    memberships=collections.defaultdict(list);closures=[]
    for root in roots:
        todo=[root['target']];seen=set()
        while todo:
            n=todo.pop()
            if n in seen:continue
            seen.add(n);todo.extend(e['target'] for e in edges[n])
        scoped=sorted(seen&names,key=lambda n:by_name[n]['address'])
        for n in scoped:memberships[n].append(root['selector'])
        closures.append(dict(**root,scoped_members=scoped,outside_members=sorted(seen-names,key=lambda n:by_name[n]['address'])))
    unexplained=sorted(names-set(memberships))
    assert not unexplained,unexplained
    pointers=json.loads((A/'function-pointer-xrefs.json').read_text())
    assert all(p['function'] for p in pointers)
    census=[]
    for f in fs:
        ins=[i['instruction'] for i in f['instructions']]
        census.append(dict(function=f['name'],bytes=f['size'],context=any(r['address']==0x803381B0 for r in f['references']),shared_actor=any(r['address']==0x802C6280 for r in f['references']),float_ops=any(re.match(r'(f[a-z]+|lfs|lfd|stfs|stfd)\b',i) for i in ins),indirect=[hex(i['pc']) for i in f['instructions'] if i['instruction'] in ('blrl','bctrl','bctr')],frame=ins[0] if ins[0].startswith('stwu') else None))
    # Direct and transitive strings are kept separate. Require symbol extent and
    # metadata to exclude accidental printable IEEE float bytes.
    transitive=[]
    scoped_callees={c['target'] for f in fs for c in f['calls']}
    for name in sorted(scoped_callees):
        f=by_name.get(name)
        if not f:continue
        for sn in sorted({r['symbol'] for r in f['references']}):
            s=symbols.get(sn)
            if not s or s['section'] not in ('.rodata','.data','.sdata'):continue
            raw=mem(s['address'],s['size'])
            if not raw:continue
            txt=raw.split(b'\0',1)[0]
            if len(txt)>=5 and b'\0' in raw and all(32<=c<127 or c in (9,10,13) for c in txt):
                transitive.append(dict(function=name,symbol=sn,address=hex(s['address']),text=txt.decode('ascii'),referencing_pcs=[hex(r['pc']) for r in f['references'] if r['symbol']==sn]))
    summary=dict(functions=len(fs),bytes=END-START,scoped_registry_roots=sum(r['in_scope'] for r in roots),outside_parent='fn_8014E988',selectors=[r['selector'] for r in roots],explained_functions=len(memberships),unexplained_functions=unexplained,pointer_sites=len(pointers),indirect_calls=sum(len(c['indirect']) for c in census),context_users=sum(c['context'] for c in census),shared_actor_users=sum(c['shared_actor'] for c in census),float_bodies=sum(c['float_ops'] for c in census))
    def dump(name,data):(A/name).write_text(json.dumps(data,indent=2)+'\n')
    dump('complete-event-closure.json',dict(summary=summary,roots=closures,edges=edges,memberships=dict(memberships)))
    dump('boundary-tables.json',{n:table_map[n] for n in sorted(boundary)})
    dump('codegen-census.json',census);dump('transitive-strings.json',transitive)
    print(json.dumps(summary,indent=2))
if __name__=='__main__': main()
