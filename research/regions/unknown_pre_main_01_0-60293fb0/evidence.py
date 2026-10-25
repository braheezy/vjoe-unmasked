"""Generate local xref/table/neighbor evidence without changing project inputs."""
from pathlib import Path
import json, struct, re, hashlib
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
OUT=HERE/'artifacts'
TABLES=[(0x80214DA8,7,'02/B2 major'),(0x80214DC4,12,'02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots'),
        (0x80214DE8,3,'02/B2 reactions'),(0x80214F7C,7,'03/B4 major'),
        (0x80214F98,11,'03/B4 actions'),(0x80214FC4,9,'03/B4 reactions'),
        (0x802155F8,8,'04/B5 major'),(0x80215618,25,'04/B5 actions'),
        (0x802156AC,9,'04/B5 reactions'),(0x80215844,8,'05 major'),
        (0x80215864,17,'05 actions')]
NEIGHBORS=['fn_8001EC2C','fn_8001EDFC','fn_8001F030','fn_8001F174','fn_8001FDBC',
           'fn_800300D4','fn_80030FC8','fn_80031700','fn_80031868','fn_80031A20',
           'fn_80032CF8','fn_80032DE0','fn_80032E28','fn_8003BF24','fn_8003C398',
           'fn_8004DFE0','fn_8004F3F0','fn_8009F5E4','fn_8009F984','fn_8009FB28',
           'fn_800A1BEC','fn_800A22D0','fn_800C503C','fn_800DD9A0','fn_800E348C',
           'fn_800E36CC','fn_800FE8C0','fn_800FE8D8','fn_80129E1C',
           'fn_8019D630','fn_801C8A50','fn_801C8C60']

def main():
    fs=json.loads((OUT/'inventory.json').read_text())
    graph=json.loads((OUT/'call-graph.json').read_text())
    by={f['address']:f for f in graph}; named={f['name']:f for f in graph}
    dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
    h=struct.unpack('>64I',dol[:256]); sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
    def mem(a,n):
        for base,size,off in sections:
            if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
        raise ValueError(hex(a))
    def dump(n,obj): (OUT/n).write_text(json.dumps(obj,indent=2,allow_nan=False)+'\n')
    tables=[]
    for a,n,role in TABLES:
        vals=struct.unpack('>'+str(n)+'I',mem(a,4*n))
        assert all(v in by for v in vals)
        tables.append(dict(address=f'0x{a:08X}',role=role,entries=[dict(index=i,slot=f'0x{a+4*i:08X}',target=f'0x{v:08X}',function=by[v]['name'],owner=by[v]['unit'],in_scope=0x800200EC<=v<0x800300D4) for i,v in enumerate(vals)]))
    dump('tables.json',tables)
    registry=[]
    for selector in (0,1,2,3,4,5,6,7,0xb2,0xb3,0xb4,0xb5):
        a=0x8021CFC8+8*selector; v,w=struct.unpack('>2I',mem(a,8))
        registry.append(dict(selector=hex(selector),address=hex(a),update=hex(v),contact=hex(w)))
    dump('registry.json',registry)
    indirect=[]
    for f in fs:
        for j,i in enumerate(f['instructions']):
            if i['instruction'] in ('blrl','bctrl'):
                indirect.append(dict(function=f['name'],pc=hex(i['pc']),setup=f['instructions'][max(0,j-12):j+1]))
    dump('indirect-calls.json',indirect)
    summaries=[]
    for f in fs:
        offsets={}
        for i in f['instructions']:
            for off,reg in re.findall(r'(0x[0-9a-f]+)\((r\d+)\)',i['instruction']):
                offsets[off]=offsets.get(off,0)+1
        summaries.append(dict(function=f['name'],address=hex(f['address']),size=f['size'],
             field_accesses=offsets,static_callbacks=[r for r in f['references'] if r['symbol'].startswith('fn_')],
             calls=f['calls'],references=f['references']))
    dump('function-observations.json',summaries)
    saved=[]
    for name in NEIGHBORS:
        f=named[name]; path=ROOT/'build/GVJE08/asm'/(f['unit']+'.s')
        s=path.read_text(); m=re.search(r'^\.fn '+name+r',.*?^\.endfn '+name+r'\s*$',s,re.M|re.S)
        assert m,name
        text=m[0]+'\n'
        ins=re.findall(r'/\* ([0-9A-F]{8}) \S+  ([0-9A-F ]+) \*/\s*(.*)',text)
        raw=b''.join(bytes.fromhex(x[1]) for x in ins)
        assert len(raw)==f['size'] and raw==mem(f['address'],f['size']),name
        (OUT/(name+'.s')).write_text(text)
        saved.append(dict(function=name,address=hex(f['address']),bytes=f['size'],source=str(path.relative_to(ROOT)),sha256=hashlib.sha256(raw).hexdigest()))
    dump('neighbor-receipts.json',saved)
    dump('coordinate-table.json',dict(address='0x802153E8',interpretation='44 triples; callers form sector*11 + slot with sector 0..3, slot 0..10',triples=[list(struct.unpack('>3f',mem(0x802153E8+12*i,12))) for i in range(44)]))
    groups=json.loads((HERE/'proposal.json').read_text())['segments']
    cross=[]
    for s in groups:
        a,b=int(s['start'],16),int(s['end'],16);names={f['name'] for f in fs if a<=f['address']<b}
        cs=[dict(caller=f['name'],owner=f['unit'],**c) for f in graph for c in f['calls'] if c['target'] in names and not a<=f['address']<b]
        cross.append(dict(unit=s['unit'],external_direct_call_sites=cs))
    dump('cross-boundary-calls.json',cross)
    print(json.dumps(dict(tables=len(tables),indirect=len(indirect),neighbors=len(saved),functions=len(fs))))
if __name__=='__main__': main()
