"""Reproduce registry/table, indirect-call and boundary evidence from local inputs."""
from pathlib import Path
from collections import Counter
import hashlib, json, re, struct

O = Path(__file__).resolve().parent
R = O.parents[2]
A = O/'artifacts'
START, END = 0x800300D4, 0x80040494
TABLES = [
    (0x80215844,8,'05 major',0x8002DECC,'+0x90'),
    (0x80215864,17,'05 actions',0x8002E500,'+0x91'),
    (0x802158D0,9,'05 reactions',0x80030FEC,'+0x91'),
    (0x802158F4,8,'05 secondary reactions',0x80031830,'+0x91'),
    (0x80216898,10,'06/0C/DA major',0x8003350C,'+0x90'),
    (0x802168C0,20,'06/0C/DA actions',0x80033FEC,'+0x91'),
    (0x80216910,5,'06/0C/DA action-1 substages',0x80034428,'+0x92'),
    (0x80216924,9,'06/0C/DA reactions',0x80034F64,'+0x91'),
    (0x80216948,3,'06/0C/DA major-9 actions',0x80035888,'+0x91'),
    (0x80216960,3,'06/0C/DA action-5 substages',0x8003913C,'+0x92'),
    (0x802169BC,7,'07/E9 major',0x8003D4D8,'+0x90'),
    (0x802169D8,6,'07/E9 actions',0x8003D910,'+0x91'),
    (0x8021405C,17,'global common actor actions (17-word prefix)',0x8000D700,'+0x91'),
    (0x80217068,9,'later variant major view; consumer unresolved',None,''),
    (0x8021708C,15,'later variant actions',0x8004CA3C,'+0x91'),
    (0x802170C8,5,'later variant substages',0x8004CDC4,'+0x92'),
    (0x802170DC,9,'later variant reactions',0x8004D4F4,'+0x91'),
    (0x8021E3D8,41,'later controller A9 actions',0x800ADBB4,'+0x91'),
]
NEIGHBORS = [
    'fn_8002DDA0','fn_8002DDC0','fn_8002E06C','fn_8002E330',
    'fn_8002E4B0','fn_8002F080','fn_8002F854',
    'fn_8000D55C','fn_8000C4E0','fn_80040494','fn_80040C80',
    'fn_8004C8B8','fn_8004CA10','fn_8004D1B0','fn_8004D508','fn_8004D6D4',
    'fn_8009F5E4','fn_8009F984','fn_8009FB28','fn_800C3358',
    'fn_800C503C','fn_800C513C','fn_800C52FC','fn_800EA618',
    'fn_800A214C','fn_800A270C','fn_800A42C4','fn_800E348C',
    'fn_800E36CC','fn_800E90A4','fn_800E9358','fn_800E91BC','fn_800E93E8',
    'fn_800E9408','fn_800E9F74','fn_800FE8C0','fn_800FE8D8',
    'fn_8019D610','fn_8019D630','fn_8019D6A4','fn_8019CAC0',
    'fn_80018CF0','fn_8005D564','fn_801C8C84','fn_801C8C60','fn_801C8D08',
    'fn_801C8CA8','fn_801C8A50','fn_801C8C60','fn_801C8D4C',
    'fn_801208B0','fn_80185454','fn_800ADB88','func_801B5D1C',
    'fn_8009F4E8','fn_800F47C8','fn_800F4578','fn_800F4974','fn_800AE3B4',
]

def main():
    fs = json.loads((A/'inventory.json').read_text())
    graph = json.loads((A/'call-graph.json').read_text())
    by = {f['address']:f for f in graph}
    named = {f['name']:f for f in graph}
    dol = (R/'out/P-GVJE/sys/main.dol').read_bytes()
    h = struct.unpack('>64I',dol[:256])
    def mem(a,n):
        for i in range(18):
            if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:
                return dol[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
        raise ValueError(hex(a))
    def dump(name,value):
        (A/name).write_text(json.dumps(value,indent=2,allow_nan=False)+'\n')
    tables=[]
    for a,n,role,pc,index in TABLES:
        words=struct.unpack('>'+str(n)+'I',mem(a,4*n))
        assert all(v in by for v in words),(role,[hex(v) for v in words if v not in by])
        tables.append(dict(address=f'0x{a:08X}',role=role,consumer_pc=hex(pc) if pc else None,
            index=index,entries=[dict(index=i,slot=f'0x{a+i*4:08X}',target=f'0x{v:08X}',
                function=by[v]['name'],owner=by[v]['unit'],in_scope=START<=v<END)
                for i,v in enumerate(words)]))
    dump('tables.json',tables)
    registry=[]
    for selector in range(256):
        a=0x8021CFC8+selector*8
        update,contact=struct.unpack('>2I',mem(a,8))
        if START<=update<END or START<=contact<END or selector==5:
            registry.append(dict(selector=f'0x{selector:02X}',address=f'0x{a:08X}',
                update=f'0x{update:08X}',contact=f'0x{contact:08X}'))
    dump('registry.json',registry)
    indirect=[]
    for f in fs:
        for j,i in enumerate(f['instructions']):
            if i['instruction'] in ('blrl','bctrl'):
                indirect.append(dict(function=f['name'],pc=hex(i['pc']),
                    setup=f['instructions'][max(0,j-14):j+1]))
    dump('indirect-calls.json',indirect)
    saved=[]
    for name in dict.fromkeys(NEIGHBORS):
        f=named[name]; path=R/'build/GVJE08/asm'/(f['unit']+'.s')
        s=path.read_text();m=re.search(r'^\.fn '+name+r',.*?^\.endfn '+name+r'\s*$',s,re.M|re.S)
        assert m,name
        ins=re.findall(r'/\* ([0-9A-F]{8}) \S+  ([0-9A-F ]+) \*/\s*(.*)',m[0])
        raw=b''.join(bytes.fromhex(x[1]) for x in ins)
        assert len(raw)==f['size'] and raw==mem(f['address'],f['size']),name
        (A/(name+'.s')).write_text(m[0]+'\n')
        saved.append(dict(function=name,address=hex(f['address']),bytes=f['size'],
            source=str(path.relative_to(R)),sha256=hashlib.sha256(raw).hexdigest()))
    dump('neighbor-receipts.json',saved)
    observations=[]
    for f in fs:
        offsets=Counter()
        for i in f['instructions']:
            for off,reg in re.findall(r'(0x[0-9a-f]+)\((r\d+)\)',i['instruction']): offsets[off]+=1
        observations.append(dict(function=f['name'],address=hex(f['address']),size=f['size'],
            memory_offsets=dict(offsets),static_code_references=[r for r in f['references'] if r['address'] in by],
            comparisons=[i for i in f['instructions'] if i['instruction'].startswith(('cmpwi','cmplwi'))],
            calls=f['calls']))
    dump('function-observations.json',observations)
    groups=json.loads((O/'proposal.json').read_text())['segments']
    cross=[]
    for g in groups:
        a,b=int(g['start'],16),int(g['end'],16)
        members={f['name'] for f in fs if a<=f['address']<b}
        incoming=[dict(caller=f['name'],owner=f['unit'],**c) for f in graph
            for c in f['calls'] if c['target'] in members and not a<=f['address']<b]
        cross.append(dict(unit=g['unit'],external_direct_call_sites=incoming))
    dump('cross-boundary-calls.json',cross)
    # Meaningful literal string needs referencing code, not just printable float bits.
    strings=[]
    for d in json.loads((A/'referenced-data.json').read_text()):
        if 'string' not in d: continue
        a=int(d['address'],16)
        strings.append(dict(address=hex(a),text=d['string'],references=[dict(function=f['name'],**r)
            for f in fs for r in f['references'] if r['address']==a]))
    dump('ascii-prefix-xrefs.json',strings)
    print(json.dumps(dict(tables=len(tables),registry_entries=len(registry),
        scoped_indirect_calls=len(indirect),verified_neighbors=len(saved))))

if __name__=='__main__': main()
