"""Extend the byte-checked census with exact symbol extents, tables, and closure.
Read only original inputs; write only this session's generated artifacts.
"""
from pathlib import Path
import re,json,struct,hashlib
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts'
def dump(n,x): (A/n).write_text(json.dumps(x,indent=2)+'\n')
F=json.loads((A/'inventory.json').read_text());G=json.loads((A/'call-graph.json').read_text());B={f['address']:f for f in F};N={f['name']:f for f in F}
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();H=struct.unpack('>64I',D[:256]);SECTIONS=[(H[i+18],H[i+36],H[i]) for i in range(18) if H[i+36]]
def mem(a,n):
 for b,s,o in SECTIONS:
  if b<=a and a+n<=b+s:return D[o+a-b:o+a-b+n]
 return None
S={}
for l in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'(\S+) = (\S+):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)',l)
 if m:S[m[1]]=dict(name=m[1],section=m[2],address=int(m[3],16),size=int(m[4],16))
OWN=[];unit=None
for l in (R/'config/GVJE08/splits.txt').read_text().splitlines():
 m=re.match(r'(\S+):$',l)
 if m:unit=m[1]
 m=re.match(r'\s+(\S+)\s+start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)',l)
 if m:OWN.append((m[1],int(m[2],16),int(m[3],16),unit))
def owners(sec,a,n=1):return [u for s,b,e,u in OWN if sec==s and b<=a and a+n<=e]
REF={}
for f in F:
 for r in f['references']:REF.setdefault(r['symbol'],[]).append(dict(function=f['name'],**r))
DATA=[];TABLE=[];STR=[];REJECT=[]
for name,refs in sorted(REF.items(),key=lambda it:it[1][0]['address']):
 s=S.get(name)
 if not s:continue
 a,n=s['address'],s['size']; raw=mem(a,n)
 item=dict(**s,owners=owners(s['section'],a,n),references=refs,backed=raw is not None)
 if raw is not None:
  item.update(hex=raw.hex(),sha256=hashlib.sha256(raw).hexdigest())
  callbacks=[]
  for k in range(0,n-3,4):
   w=struct.unpack_from('>I',raw,k)[0]
   if w in B:callbacks.append(dict(address=hex(a+k),function=B[w]['name'],target=hex(w)))
  if callbacks:
   t=dict(symbol=name,address=hex(a),size=n,owners=item['owners'],users=sorted(set(r['function'] for r in refs)),entries=callbacks)
   TABLE.append(t)
  st=raw.split(b'\0',1)[0]
  if len(st)>=3 and all(32<=x<127 or x in (9,10,13) for x in st):
   direct=[r for r in refs if not r['instruction'].startswith(('lfs ','lfd '))]
   floatloads=[r for r in refs if r['instruction'].startswith(('lfs ','lfd '))]
   stringitem=dict(symbol=name,address=hex(a),size=n,candidate=st.decode('ascii'),references=refs)
   if floatloads:REJECT.append(dict(**stringitem,reason='Direct floating load(s) and numeric symbol bytes; incidental printable prefix is not a string.'))
   elif len(st)>=6 and len(st)<n:STR.append(stringitem)
   else:REJECT.append(dict(**stringitem,reason='Short printable prefix without demonstrated string consumer.'))
 DATA.append(item)
REGRAW=mem(0x802495cc,0x478);REG=[]
for k in range(0,len(REGRAW),4):
 w=struct.unpack_from('>I',REGRAW,k)[0]
 if w in B:REG.append(dict(selector=hex(k//4),address=hex(0x802495cc+k),function=B[w]['name'],target=hex(w)))
EDGES={f['name']:[] for f in F}
for f in F:
 for c in f['calls']:
  if c['target'] in N:EDGES[f['name']].append(dict(target=c['target'],kind='direct',pc=hex(c['pc'])))
for t in TABLE:
 for u in t['users']:
  EDGES[u].extend(dict(target=e['function'],kind='referenced-static-table',table=t['address'],slot=e['address']) for e in t['entries'])
roots={r['function'] for r in REG};seen=set(roots);pending=list(seen)
while pending:
 for e in EDGES[pending.pop()]:
  if e['target'] not in seen: seen.add(e['target']);pending.append(e['target'])
PATHS={r:dict(root=r,path=[]) for r in roots};pending=list(roots)
while pending:
 u=pending.pop(0)
 for e in EDGES[u]:
  if e['target'] not in PATHS:
   PATHS[e['target']]=dict(root=PATHS[u]['root'],path=PATHS[u]['path']+[dict(source=u,**e)]);pending.append(e['target'])
dump('referenced-symbols.json',DATA);dump('static-callback-tables.json',TABLE);dump('direct-strings.json',STR);dump('rejected-ascii.json',REJECT);dump('event-registry.json',REG)
dump('event-reachability.json',dict(roots=sorted(roots),root_count=len(roots),covered=len(seen),unexplained=sorted(set(N)-seen),edges=EDGES,paths=PATHS))
FUN=A/'functions';FUN.mkdir(exist_ok=True)
for f in F:(FUN/(f['name']+'.s')).write_text('\n'.join(f['lines'])+'\n')
RELATED=[]
s=(A/'related.s').read_text()
for m in re.finditer(r'^\.fn (\S+),.*?^\.endfn \1$',s,re.M|re.S):
 text=m.group();inst=re.findall(r'/\* ([0-9A-Fa-f]{8}) \S+  ([0-9A-Fa-f ]+) \*/',text);raw=b''.join(bytes.fromhex(x[1]) for x in inst)
 if inst:
  a=int(inst[0][0],16);assert mem(a,len(raw))==raw
  RELATED.append(dict(function=m[1],address=hex(a),bytes=len(raw),sha256=hashlib.sha256(raw).hexdigest()))
  if m[1] not in N:(FUN/(m[1]+'.s')).write_text(text+'\n')
dump('related-byte-validation.json',dict(functions=len(RELATED),bytes=sum(f['bytes'] for f in RELATED),all_assembly_matches_dol=True,bodies=RELATED))
CENSUS=[]
for f in F:
 ins=[i['instruction'] for i in f['instructions']];frames=[re.search(r'-0x([0-9a-f]+)',x) for x in ins if x.startswith('stwu r1,')]
 CENSUS.append(dict(function=f['name'],size=f['size'],frame=int(frames[0][1],16) if frames else 0,indirect_calls=sum(x in ('blrl','bctrl') for x in ins),float_instructions=sum(x.startswith(('lf','sf','stf','fc','fm','fa','fs','fr','fn')) for x in ins),context_user=any(r['address']==0x803381b0 for r in f['references']),shared_actor_user=any(r['address']==0x802c6280 for r in f['references'])))
dump('codegen-census.json',CENSUS)
print(json.dumps(dict(functions=len(F),registry_roots=len(roots),closure=len(seen),unexplained=sorted(set(N)-seen),tables=len(TABLE),data_symbols=len(DATA),candidate_strings=len(STR),rejected_ascii=len(REJECT),related_bodies=len(RELATED))))
