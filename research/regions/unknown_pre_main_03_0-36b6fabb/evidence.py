"""Reproduce table, neighboring-boundary, string and call evidence from the DOL."""
from pathlib import Path
import json, struct, re, hashlib, collections
P=Path(__file__).resolve().parent; R=P.parents[2]; A=P/'artifacts'
START,END=0x80060094,0x80070094
DOL=(R/'out/P-GVJE/sys/main.dol').read_bytes(); h=struct.unpack('>64I',DOL[:256])
sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return DOL[off+a-base:off+a-base+n]
 return None
def dump(name,obj):(A/name).write_text(json.dumps(obj,indent=2,allow_nan=False)+'\n')
fs=json.loads((A/'inventory.json').read_text()); graph=json.loads((A/'call-graph.json').read_text())
byaddr={f['address']:f for f in graph}; byname={f['name']:f for f in graph}
# These are logical function-pointer arrays confirmed by the consuming instructions.
# Extra left/right neighbor arrays establish continuity. They are not data split requests.
table_specs=[
(0x80217E80,7,'15 major, left neighbor'),(0x80217E9C,9,'15 actions, left neighbor'),
(0x80218010,7,'16 major'),(0x8021802C,4,'16 actions'),(0x8021803C,2,'16 substages'),(0x80218044,10,'16 responses'),
(0x80218504,7,'17/D1 major'),(0x80218520,8,'17/D1 parent actions'),
(0x80218540,4,'17/D1 child slot 1068 actions'),(0x80218550,4,'17/D1 child slot 106C actions'),
(0x80218560,4,'17/D1 child slot 1078 actions'),(0x80218570,4,'17/D1 child slot 1074 actions'),(0x80218580,2,'17/D1 major 6 actions'),
(0x80218908,7,'18/97 major'),(0x80218924,13,'18/97 actions'),(0x80218958,5,'18/97 major 6 actions'),
(0x802189A4,7,'1A major'),(0x80218AD8,7,'1B major'),(0x80218AF4,7,'1C major'),
(0x80218B10,3,'1C actions'),(0x80218B1C,7,'1C responses'),(0x80218DD8,7,'1D major'),(0x80218DF4,6,'1E major'),
(0x8021934C,7,'21/22/23 major'),(0x801FBE10,5,'kind 1F..23 release effects, local copy'),
(0x802194F0,7,'24 major'),(0x80219544,7,'25/28/2B major'),(0x80219598,7,'26 major, right neighbor')]
tables=[]
for addr,n,role in table_specs:
 entries=[]
 for i,target in enumerate(struct.unpack('>'+str(n)+'I',mem(addr,n*4))):
  assert target in byaddr,(hex(addr),i,hex(target))
  entries.append(dict(index=i,entry_address=f'0x{addr+4*i:08X}',target=f'0x{target:08X}',function=byaddr[target]['name']))
 users=[dict(function=f['name'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction']) for f in graph for r in f['references'] if r['address']==addr]
 tables.append(dict(address=f'0x{addr:08X}',entries=n,role=role,function_entries=entries,references=users))
dump('logical-tables.json',tables)
indirect=[]
for f in fs:
 for ix,ins in enumerate(f['instructions']):
  if ins['instruction'] not in ('blrl','bctrl'): continue
  window=f['instructions'][max(0,ix-14):ix+1]
  addr=next((r['address'] for r in reversed(f['references']) if ix and window[0]['pc']<=r['pc']<=ins['pc'] and any(r['address']==x[0] for x in table_specs)),None)
  if f['name']=='fn_8006CCA4':addr=0x801FBE10
  assert addr is not None,(f['name'],ins)
  t=next(t for t in tables if int(t['address'],16)==addr)
  indirect.append(dict(function=f['name'],pc=f'0x{ins["pc"]:08X}',table=t['address'],role=t['role'],instructions=window))
assert len(indirect)==29
dump('indirect-resolution.json',indirect)
# Exact external bodies, including both sides of the scoped boundary, registry
# consumers, ABI callees, state writers and selector-15 action-table consumer.
related_names=['fn_8005D778','fn_8005DBC0','fn_8005FCF0','fn_80060088','fn_8006008C','fn_80060090',
 'fn_80070094','fn_80070130','fn_80070184','fn_8009F5E4','fn_8009F984','fn_8009FB28',
 'fn_800FE8C0','fn_800FE8D8','fn_800C503C','fn_800F89C4','fn_801C8A50','fn_800E9730','fn_8019C5C0']
related=[]; receipts=[]
for name in related_names:
 f=byname[name]; text=(R/'build/GVJE08/asm'/f'{f["unit"]}.s').read_text()
 m=re.search(r'^\.fn '+re.escape(name)+r',.*?^\.endfn '+re.escape(name)+r'\s*$',text,re.M|re.S); assert m
 body=m.group(0); raw=b''.join(bytes.fromhex(x) for x in re.findall(r'/\* [0-9A-F]{8} \S+  ([0-9A-F ]+) \*/',body))
 assert raw==mem(f['address'],f['size']) and len(raw)==f['size'],name
 related.append(f'# {f["unit"]}, {f["size"]} original bytes\n'+body)
 receipts.append(dict(function=name,address=f'0x{f["address"]:08X}',size=f['size'],sha256=hashlib.sha256(raw).hexdigest(),matches_original_dol=True))
(A/'related.s').write_text('\n\n'.join(related)+'\n');dump('related-validation.json',receipts)
# Direct symbol-start strings and one-level data-pointer string candidates.
# Arbitrary short printable float bytes remain candidates, not identities.
refs={r['address'] for f in fs for r in f['references']}; strings=[]
def string_at(a):
 b=mem(a,256)
 if not b:return None
 b=b.split(b'\0',1)[0]
 return b.decode('ascii') if 4<=len(b)<256 and all(32<=x<127 or x in (9,10,13) for x in b) else None
for a in sorted(refs):
 s=string_at(a)
 if s:strings.append(dict(address=f'0x{a:08X}',via='direct symbol start',string=s,users=[dict(function=f['name'],pc=f'0x{r["pc"]:08X}') for f in fs for r in f['references'] if r['address']==a]))
 b=mem(a,4)
 if b:
  target=struct.unpack('>I',b)[0]; s=string_at(target)
  if s:strings.append(dict(address=f'0x{target:08X}',via=f'word at 0x{a:08X}',string=s))
dump('string-candidates.json',strings)
bounds=[START,0x800619F0,0x80065A98,0x80069AC8,END]
def group(addr):return next((i for i,(lo,hi) in enumerate(zip(bounds,bounds[1:])) if lo<=addr<hi),None)
cross=[dict(function=f['name'],target=c['target'],pc=f'0x{c["pc"]:08X}',from_segment=group(f['address']),to_segment=group(c['address'])) for f in fs for c in f['calls'] if group(c['address']) is not None and group(c['address'])!=group(f['address'])]
dump('cross-segment-calls.json',cross)
profile=[]
for f in fs:
 fields=collections.Counter(re.findall(r'\b0x[0-9a-f]+\(r(?:3|30|31)\)', '\n'.join(i['instruction'] for i in f['instructions'])))
 profile.append(dict(function=f['name'],size=f['size'],fields=dict(fields),calls=f['calls'],branches=[dict(pc=f'0x{i["pc"]:08X}',instruction=i['instruction']) for i in f['instructions'] if i['instruction'].startswith(('cmpw','cmplw','fcmp','bl '))]))
dump('function-operation-survey.json',profile)
dump('evidence-summary.json',dict(functions=len(fs),bytes=END-START,indirect_calls=len(indirect),scoped_logical_tables=len(tables)-3,related_bodies=len(receipts),referenced_addresses=len(refs),strings=strings,cross_segment_calls=cross,external_asm_duplicates_discarded=len(json.loads((A/'discarded-stale-asm.json').read_text()))))
print(json.dumps(dict(indirect_calls=len(indirect),logical_tables=len(tables),related_bodies=len(receipts),string_candidates=len(strings),cross_segment_calls=len(cross))))
