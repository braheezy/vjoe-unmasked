"""Reproduce scope-wide references, static-dispatch associations and boundary evidence.
Only original DOL, symbol map and saved/generated assembly are read. Writes stay here.
Association edges from data words are not proof of invocation; indirect sites are audited separately.
"""
from pathlib import Path
import json,re,struct,hashlib,collections
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2];A=HERE/'artifacts'
fs=json.loads((A/'inventory.json').read_text());graph=json.loads((A/'call-graph.json').read_text());by={f['address']:f for f in graph};selected={f['address']:f for f in fs}
plan=json.loads((HERE/'proposal.json').read_text())
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256]);sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError((hex(a),n))
def dump(n,x):(A/n).write_text(json.dumps(x,indent=2)+'\n')
symbols={}
for line in (ROOT/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'(\S+) = (\S+):0x([\dA-Fa-f]+);.*?size:0x([\dA-Fa-f]+)',line)
 if m:symbols[m[1]]=dict(name=m[1],section=m[2],address=int(m[3],16),size=int(m[4],16),declaration=line)
bydata={s['address']:s for s in symbols.values() if s['section']!='.text'}
refusers=collections.defaultdict(list)
for f in graph:
 for r in f['references']:
  refusers[r['address']].append(dict(function=f['name'],unit=f['unit'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction'],scoped=f['address'] in selected))
refset={r['address'] for f in fs for r in f['references']}|{0x80225CB0,0x80226908,0x80226998}
tables=[];edges=[]
for a in sorted(refset):
 s=bydata.get(a)
 if not s or s['section']!='.data':continue
 raw=mem(a,s['size']);words=struct.unpack('>'+'I'*(len(raw)//4),raw[:len(raw)//4*4]);entries=[]
 for i,v in enumerate(words):
  if v in by:entries.append(dict(index=i,slot=f'0x{a+i*4:08X}',target=f'0x{v:08X}',function=by[v]['name']))
 if not entries:continue
 users=refusers[a]
 tables.append(dict(address=f'0x{a:08X}',size=s['size'],function_entries=entries,users=users,hex=raw.hex()))
 for f in fs:
  if any(r['address']==a for r in f['references']):
   for e in entries:edges.append(dict(source=f['name'],target=e['function'],table=f'0x{a:08X}',slot=e['slot'],kind='referenced-data-word association'))
dump('tables.json',tables);dump('data-function-associations.json',edges)
# All 50 in-scope indirect sites: preserve the actual load/index window.
indirect=[]
for f in fs:
 for j,i in enumerate(f['instructions']):
  if i['instruction'] not in ('blrl','bctrl'):continue
  window=f['instructions'][max(0,j-16):j+1]
  refs=[r for r in f['references'] if window[0]['pc']<=r['pc']<=i['pc'] and r['address'] in {int(t['address'],16) for t in tables}]
  if f['name']=='fn_800F4AF0':
   refs=[r for r in f['references'] if r['address']==0x80225CB0]
   window=[x for x in f['instructions'] if 0x800F4B1C<=x['pc']<=i['pc']]
  indirect.append(dict(function=f['name'],pc=f'0x{i["pc"]:08X}',tables=sorted({f'0x{r["address"]:08X}' for r in refs}),window=[dict(pc=f'0x{x["pc"]:08X}',instruction=x['instruction']) for x in window]))
dump('indirect-call-audit.json',indirect)
registry=next(t for t in tables if t['address']=='0x80225CB0')
roots=collections.defaultdict(list)
for e in registry['function_entries']:
 if int(e['target'],16) in selected:roots[e['function']].append(e['index'])
adj=collections.defaultdict(set)
for f in fs:
 adj[f['name']].update(c['target'] for c in f['calls'] if c['address'] in selected)
for e in edges:
 if e['table']!='0x80225CB0':adj[e['source']].add(e['target'])
families=collections.defaultdict(set)
for root,ids in roots.items():
 todo=[root];seen=set()
 while todo:
  n=todo.pop()
  if n in seen:continue
  seen.add(n);families[n].update(ids)
  todo+=list(adj[n]-seen)
dump('om-families.json',[dict(function=f['name'],selectors=[f'0x{i:02X}' for i in sorted(families[f['name']])],registry_root=f['name'] in roots,direct_registry_selectors=[f'0x{i:02X}' for i in roots.get(f['name'],[])]) for f in fs if f['address']<0x800F89C4])
# Exact paired player arrays; both are consumed at out-of-scope fn_8010DF1C.
pair=[]
for i,(a,b) in enumerate(zip(struct.unpack('>36I',mem(0x80226908,144)),struct.unpack('>36I',mem(0x80226998,144)))):
 pair.append(dict(index=f'0x{i:02X}',selector_slot=f'0x{0x80226908+i*4:08X}',selector=f'0x{a:08X}',selector_name=by.get(a,{}).get('name'),runner_slot=f'0x{0x80226998+i*4:08X}',runner=f'0x{b:08X}',runner_name=by.get(b,{}).get('name'),selector_scoped=a in selected,runner_scoped=b in selected))
dump('player-action-pairs.json',pair)
def owner(a):return next((s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16)),None)
cross=[dict(caller=f['name'],unit=f['unit'],pc=f'0x{c["pc"]:08X}',callee=c['target'],address=f'0x{c["address"]:08X}',source_group=owner(f['address']),target_group=owner(c['address'])) for f in graph for c in f['calls'] if (owner(f['address']) or owner(c['address'])) and owner(f['address'])!=owner(c['address'])]
dump('cross-boundary-calls.json',cross)
# Current authoritative data:string declarations, not coincidentally printable float bits.
strings=[]
for s in symbols.values():
 if 'data:string' not in s['declaration']:continue
 users=refusers[s['address']]
 raw=mem(s['address'],s['size']);text=raw.split(b'\0')[0].decode('ascii',errors='replace')
 if any(u['scoped'] for u in users) or 'redhot/prog' in text:strings.append(dict(address=f'0x{s["address"]:08X}',text=text,users=users))
dump('string-xrefs.json',strings)
# Keep checked neighboring functions, dispatcher roots and key SDK callees for review.
foreign=[];cache={}
external=[0x800F01B8,0x800F01D8,0x800F01E4,0x800F01F0,0x80108C50,0x8010DF1C,0x8010F614,0x80117E48,0x8019C6E8,0x8019C7CC,0x801A4FD4,0x801C8398,0x801C83C4,0x801C85D8,0x801C86F8,0x801C872C,0x801CF298,0x801CFC0C,0x801CFE10,0x801D0028,0x801D03D4,0x801D03F4]
for a in external:
 f=by.get(a)
 if not f:continue
 unit=f['unit']
 if unit not in cache:cache[unit]=(ROOT/'build/GVJE08/asm'/(unit+'.s')).read_text()
 m=re.search(r'^\.fn '+re.escape(f['name'])+r',.*?^\.endfn '+re.escape(f['name'])+r'\s*$',cache[unit],re.M|re.S)
 if not m:raise ValueError(f['name'])
 raw=b''.join(bytes.fromhex(x) for x in re.findall(r'/\* [\dA-Fa-f]{8} \S+  ([\dA-Fa-f ]+) \*/',m[0]));assert raw==mem(a,f['size'])
 (A/(f['name']+'.s')).write_text(m[0]+'\n');foreign.append(dict(function=f['name'],address=f'0x{a:08X}',size=f['size'],sha256=hashlib.sha256(raw).hexdigest()))
dump('external-functions.json',foreign)
summary=[]
for s in plan['segments']:
 m=[f for f in fs if owner(f['address'])==s['unit']];lr=[f for f in m if any(i['instruction'].startswith('mflr') for i in f['instructions'])]
 summary.append(dict(unit=s['unit'],functions=len(m),bytes=sum(f['size'] for f in m),lr_saving_entries=len(lr),stwu_first=sum(f['instructions'][0]['instruction'].startswith('stwu') for f in lr),indirect_calls=sum(i['instruction'] in ('blrl','bctrl') for f in m for i in f['instructions']),frames=sorted({i['instruction'] for f in m for i in f['instructions'] if i['instruction'].startswith('stwu')})))
dump('classification-survey.json',summary)
print(json.dumps(dict(tables=len(tables),indirects=len(indirect),unresolved_indirects=[i['pc'] for i in indirect if not i['tables']],strict_scoped_strings=sum(any(u['scoped'] for u in s['users']) for s in strings),om_roots=len(roots),om_families_covered=sum(bool(families[f['name']]) for f in fs if f['address']<0x800F89C4),external_bodies=len(foreign))))
