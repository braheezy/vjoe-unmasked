"""Read-only original-data interpretation; writes only this session's artifacts."""
from pathlib import Path
import re,json,struct,collections,hashlib
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent/'artifacts'
START,END=0x800B1524,0x800C0264
f=json.loads((OUT/'inventory.json').read_text())
graph=json.loads((OUT/'call-graph.json').read_text())
byname={x['name']:x for x in graph}; byaddr={x['address']:x for x in graph}
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes(); h=struct.unpack('>64I',dol[:256]); sections=[(i,h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for _,base,size,off in sections:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 return None
symbols={}
for line in (ROOT/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'(\S+) = (\S+):0x([\dA-Fa-f]+);(.*)',line)
 if m:
  n,sec,a,comment=m.groups(); sz=re.search(r'size:0x([\dA-Fa-f]+)',comment)
  symbols[n]=dict(address=int(a,16),section=sec,size=int(sz[1],16) if sz else None)
def dump(n,x):(OUT/n).write_text(json.dumps(x,indent=2)+'\n')
registry=[]
for i in range(256):
 a=0x8021CFC8+i*8; b=mem(a,8)
 if b is None:break
 u,c=struct.unpack('>2I',b)
 registry.append(dict(selector=hex(i),address=hex(a),update=hex(u),contact=hex(c),update_function=byaddr.get(u,{}).get('name'),contact_function=byaddr.get(c,{}).get('name'),in_scope=START<=u<END or START<=c<END))
dump('actor-registry.json',registry)
refs={r['symbol'] for x in f for r in x['references']} | {'lbl_8021E36C','lbl_8021E3D8'}
tables=[]
for n in sorted(refs,key=lambda n:symbols[n]['address']):
 s=symbols[n]; a,sz=s['address'],s['size']; b=mem(a,sz) if sz and sz<8192 else None
 if b is None or len(b)%4:continue
 words=struct.unpack('>'+str(len(b)//4)+'I',b)
 targets=[w for w in words if w in byaddr]
 if not targets:continue
 users=[dict(function=x['name'],unit=x['unit'],pc=hex(r['pc']),instruction=r['instruction']) for x in graph for r in x['references'] if r['symbol']==n]
 tables.append(dict(symbol=n,address=hex(a),section=s['section'],size=sz,users=users,words=[hex(w) for w in words],function_entries=[dict(index=i,entry_address=hex(a+i*4),target=hex(w),function=byaddr[w]['name'],unit=byaddr[w]['unit']) for i,w in enumerate(words) if w in byaddr]))
dump('referenced-tables.json',tables)
# Some guessed string extracts were float bit patterns. Require actual ASCII runs
# >=8 chars at object start, and retain symbol extent and actual referencing PCs.
strings=[]
for n in sorted(refs,key=lambda n:symbols[n]['address']):
 s=symbols[n]; b=mem(s['address'],s['size']) if s['size'] and s['size']<=2048 else None
 if b:
  raw=b.split(b'\0')[0]
  if len(raw)>=8 and all(32<=c<127 or c in (9,10,13) for c in raw):
   strings.append(dict(symbol=n,**s,text=raw.decode('ascii'),users=[dict(function=x['name'],pc=hex(r['pc'])) for x in f for r in x['references'] if r['symbol']==n]))
dump('scoped-string-xrefs.json',strings)
# Trace known embedded source paths in original inputs, without proximity attribution.
paths=[]
for a in [0x801F6BA0,0x80201CF8,0x80201D30,0x80201F70,0x80202104,0x80205440]:
 text=mem(a,128).split(b'\0')[0].decode('ascii')
 users=[dict(function=x['name'],unit=x['unit'],pc=hex(r['pc']),instruction=r['instruction']) for x in graph for r in x['references'] if r['address']==a]
 paths.append(dict(address=hex(a),text=text,users=users))
dump('source-path-xrefs.json',paths)
indirect=[]
for x in f:
 for k,i in enumerate(x['instructions']):
  if i['instruction'] in ('blrl','bctrl'):
   indirect.append(dict(function=x['name'],pc=hex(i['pc']),preceding_instructions=x['instructions'][max(0,k-16):k]))
dump('indirect-sites.json',indirect)
# Preserve full related functions, but no full-game instruction dump.
names={c['target'] for x in f for c in x['calls']} | {'fn_8009F5E4','fn_8009F984','fn_8009FB28','fn_800FE8C0','fn_800FE8D8','fn_800B1524','fn_800AB208','fn_800A8F44','fn_800AC5D4','fn_800AD3DC','fn_800AD3DC','fn_800AD870','fn_800ADA58','fn_800ADB88','fn_800B1444','fn_800C0264','fn_800C02B4','fn_800C04B4','fn_800C04B8','fn_800C04BC','fn_800A28EC','fn_800A402C','fn_800A3EB0','fn_800A270C','fn_8019CAC0','fn_8019C5C0','fn_800DD9A0'}
names.update(x['name'] for x in graph if x['end']==START or x['address']==END)
names.update(x['function'] for x in json.loads((OUT/'callers.json').read_text()) if x['unit']!='unknown/pre_main_05_2')
units={byname[n].get('assembly_unit',byname[n]['unit']) for n in names if n in byname}; related=[]
for u in sorted(units):
 text=(ROOT/'build/GVJE08/asm'/f'{u}.s').read_text()
 for n in sorted(names):
  if byname.get(n,{}).get('assembly_unit',byname.get(n,{}).get('unit'))!=u:continue
  m=re.search(r'^\.fn '+re.escape(n)+r',.*?^\.endfn '+re.escape(n)+r'\s*$',text,re.M|re.S)
  if m: related.append(m[0])
(OUT/'related.s').write_text('\n\n'.join(related)+'\n')
# Concise whole-scope survey records calls, state offsets and written actor fields.
summary=[]
for x in f:
 ins=x['instructions']; writes=[]; reads=[]
 for i in ins:
  m=re.search(r'^([a-z]+) .*?, (-?0x[0-9a-f]+)\((r\d+)\)',i['instruction'])
  if m and m[3]!='r1':
   row=dict(pc=hex(i['pc']),offset=m[2],base=m[3],instruction=i['instruction'])
   (writes if m[1].startswith('st') else reads).append(row)
 summary.append(dict(name=x['name'],start=hex(x['address']),end=hex(x['end']),size=x['size'],calls=x['calls'],writes=writes,reads=reads))
dump('function-survey.json',summary)
print(json.dumps(dict(functions=len(f),registry_members=sum(x['in_scope'] for x in registry),tables=len(tables),indirect=len(indirect),strings=len(strings),related=len(related))))
for t in tables:
 print(t['symbol'],t['size'],[(e['index'],e['function']) for e in t['function_entries']])
print('ADJACENT REGISTRY:')
for x in registry:
 if x['in_scope']:print(x)
