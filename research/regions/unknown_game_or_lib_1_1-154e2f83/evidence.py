# Adapted from ../unknown_game_or_lib_1_1-a83df1d0/evidence.py; regenerated against current original inputs.
"""Additional original-DOL evidence. Outputs stay in this session directory."""
from pathlib import Path
import json,re,struct,hashlib
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent/'artifacts'
START,END=0x8017B1BC,0x80180030
scope=json.loads((OUT/'inventory.json').read_text())
graph=json.loads((OUT/'whole-game-graph.json').read_text())
byname={f['name']:f for f in graph}; byaddr={f['address']:f for f in graph}
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes(); h=struct.unpack('>64I',dol[:256])
sections=[(i,h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for _,base,size,off in sections:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 return None
def dump(n,x):(OUT/n).write_text(json.dumps(x,indent=2)+'\n')
symbols={}
for line in (ROOT/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'(\S+) = (\S+):0x([\dA-Fa-f]+);(.*)',line)
 if m:
  n,sec,a,tail=m.groups(); sz=re.search(r'size:0x([\dA-Fa-f]+)',tail)
  symbols[n]=dict(address=int(a,16),section=sec,size=int(sz[1],16) if sz else None)
registry=[]
for i in range(286):
 a=0x802495CC+4*i; target=struct.unpack('>I',mem(a,4))[0]
 registry.append(dict(selector=hex(i),entry=hex(a),target=hex(target),function=byaddr.get(target,{}).get('name'),in_scope=START<=target<END))
dump('event-registry.json',registry)
roots={r['function'] for r in registry if r['in_scope']}
reachable=set(roots); todo=list(roots)
while todo:
 f=byname[todo.pop()]
 for c in f['calls']:
  if START<=c['address']<END and c['target'] not in reachable:
   reachable.add(c['target']); todo.append(c['target'])
dump('event-reachability.json',dict(roots=sorted(roots),reachable=sorted(reachable),unexplained=[f['name'] for f in scope if f['name'] not in reachable],internal_edges=[dict(caller=f['name'],pc=hex(c['pc']),callee=c['target']) for f in scope for c in f['calls'] if START<=c['address']<END]))
# Save directly reached callees plus neighbors and callback dispatcher/reset.
names={c['target'] for f in scope for c in f['calls']} | {'fn_80189D78','fn_8019CF9C','fn_801920F4','fn_8018B2E8','fn_8018F640','fn_80190690','fn_801908C8','fn_8009F3C4','fn_8009F76C','fn_8009F844','fn_8011C894'}
names.update(f['name'] for f in graph if 0x80179FB0<=f['address']<START or END<=f['address']<0x80180900)
cache={}; related=[]; checks=[]
(OUT/'related-functions').mkdir(exist_ok=True)
for n in sorted(names,key=lambda n:byname.get(n,{}).get('address',0)):
 if n not in byname:continue
 f=byname[n]; u=f['unit']
 if u not in cache:cache[u]=(ROOT/'build/GVJE08/asm'/f'{u}.s').read_text()
 match=re.search(r'^\.fn '+re.escape(n)+r',.*?^\.endfn '+re.escape(n)+r'\s*$',cache[u],re.M|re.S)
 assert match,n
 text=match[0]; (OUT/'related-functions'/(n+'.s')).write_text(text+'\n')
 raw=b''.join(bytes.fromhex(m[1]) for line in text.splitlines() if (m:=re.match(r'/\* [\dA-Fa-f]{8} \S+  ([\dA-Fa-f ]+) \*/',line)))
 assert len(raw)==f['size'] and raw==mem(f['address'],f['size']),n
 checks.append(dict(function=n,address=hex(f['address']),size=f['size'],matches_dol=True,sha256=hashlib.sha256(raw).hexdigest()))
 related.append(text)
(OUT/'related.s').write_text('\n\n'.join(related)+'\n')
dump('related-byte-validation.json',checks)
dump('call-graph.json',[f for f in graph if f['name'] in names | reachable])
# Keep full symbol-sized constants/tables. Numeric bytes are not diagnostic strings.
refs={r['symbol'] for f in scope for r in f['references']}; constants=[]; strings=[]
for name in sorted(refs,key=lambda n:symbols[n]['address']):
 s=symbols[name]; a,sz=s['address'],s['size']; b=mem(a,sz) if sz and sz<=8192 else None
 users=[dict(function=f['name'],pc=hex(r['pc']),instruction=r['instruction']) for f in scope for r in f['references'] if r['symbol']==name]
 item=dict(symbol=name,**s,users=users,backed=b is not None)
 if b is not None:
  item['hex']=b.hex()
  if len(b)%4==0:
   item['u32']=[hex(w) for w in struct.unpack('>'+str(len(b)//4)+'I',b)]
   if len(b)<=128:item['f32']=list(struct.unpack('>'+str(len(b)//4)+'f',b))
  raw=b.split(b'\0')[0]
  if len(raw)>=8 and all(32<=c<127 or c in (9,10,13) for c in raw):
   strings.append(dict(symbol=name,address=hex(a),text=raw.decode('ascii'),users=users))
 constants.append(item)
dump('symbol-data.json',constants);dump('scoped-string-xrefs.json',strings)
transitive=[]
for f in graph:
 if f['name'] not in names:continue
 for r in f['references']:
  s=symbols[r['symbol']]; a,sz=s['address'],s['size']; b=mem(a,sz) if sz and sz<=2048 else None
  if b:
   raw=b.split(b'\0')[0]
   if len(raw)>=8 and all(32<=c<127 or c in (9,10,13) for c in raw):transitive.append(dict(function=f['name'],pc=hex(r['pc']),symbol=r['symbol'],address=hex(a),text=raw.decode('ascii')))
dump('transitive-strings.json',transitive)
# Some table descriptors contain pointers to other data; decode one pointer hop.
tables=[]
for c in constants:
 if c['section']!='.data' or not c.get('u32'):continue
 targets=[]
 for i,w in enumerate(c['u32']):
  a=int(w,16); b=mem(a,32)
  if b is not None:targets.append(dict(index=i,address=hex(a),hex=b.hex(),u32=[hex(v) for v in struct.unpack('>8I',b)]))
 tables.append(dict(symbol=c['symbol'],address=hex(c['address']),size=c['size'],u32=c['u32'],pointer_targets=targets,users=c['users']))
dump('referenced-tables.json',tables)
summary=dict(functions=len(scope),bytes=END-START,registered_roots=len(roots),unexplained_functions=len(set(f['name'] for f in scope)-reachable),incoming_direct_sites=len(json.loads((OUT/'callers.json').read_text())),scoped_strings=len(strings),transitive_string_sites=len(transitive),related_functions=len(checks),all_related_assembly_matches_dol=True)
dump('analysis-summary.json',summary); print(json.dumps(summary))
print('Registration neighborhood:',[(r['selector'],r['function']) for r in registry if 0xf4<=int(r['selector'],16)<=0x106])
print('Transitive strings:',transitive)
