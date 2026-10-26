"""Read-only original-binary evidence: tables, callers, strings, fields, boundaries."""
from pathlib import Path
import json,struct,re,hashlib,collections
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts'
START,END=0x8004F998,0x80060094
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',D[:256]);sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return D[off+a-base:off+a-base+n]
 return None
def dump(name,obj):(A/name).write_text(json.dumps(obj,indent=2,allow_nan=False)+'\n')
fs=json.loads((A/'inventory.json').read_text());graph=json.loads((A/'call-graph.json').read_text());byaddr={f['address']:f for f in graph};byname={f['name']:f for f in graph}
specs=[(0x8021405C,49,'common actions (decimal indices), crosses original labels'),
(0x80217118,8,'0D major, left neighbor'),(0x80217138,14,'0D actions, left neighbor'),(0x8021717C,8,'0D major 4 actions'),(0x8021719C,10,'0D major 2 responses'),
(0x80217720,7,'0E/52 major'),
(0x8021773C,7,'10/1F major'),(0x80217758,8,'10/1F actions'),(0x80217778,7,'10/1F responses'),(0x80217794,3,'10/1F terminal actions'),
(0x802178B8,7,'11 major'),(0x802178D4,2,'11 actions'),(0x802178DC,7,'11 responses'),
(0x802179A0,7,'12 major'),(0x802179BC,5,'12 actions'),
(0x80217AB0,7,'13 major'),(0x80217ACC,4,'13 actions'),(0x80217ADC,7,'13 responses'),
(0x80217BE0,9,'common action 31 substages'),
(0x80217E80,7,'15 major'),(0x80217E9C,7,'15 actions, seven-word original data symbol'),(0x80217EB8,2,'15 terminal actions; adjacent after normal actions'),
(0x80218010,7,'16 major, right neighbor')]
tables=[]
for addr,n,role in specs:
 entries=[]
 for i,target in enumerate(struct.unpack('>'+str(n)+'I',mem(addr,n*4))):
  assert target in byaddr,(hex(addr),i,hex(target))
  entries.append(dict(index=i,entry_address=f'0x{addr+4*i:08X}',target=f'0x{target:08X}',function=byaddr[target]['name'],scope=START<=target<END))
 users=[dict(function=f['name'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction']) for f in graph for r in f['references'] if r['address']==addr]
 tables.append(dict(address=f'0x{addr:08X}',entries=n,role=role,function_entries=entries,references=users))
dump('logical-tables.json',tables)
ind=[]
for f in fs:
 for ix,i in enumerate(f['instructions']):
  if i['instruction'] not in ('blrl','bctrl'):continue
  w=f['instructions'][max(0,ix-16):ix+1]
  addr=next((r['address'] for r in reversed(f['references']) if w[0]['pc']<=r['pc']<=i['pc'] and r['address'] in {s[0] for s in specs}),None)
  assert addr is not None,(f['name'],i)
  assert any(x['instruction'].startswith('lbz ') and re.search(r'0x9[012]\(',x['instruction']) for x in w),(f['name'],w)
  role=next(s[2] for s in specs if s[0]==addr)
  ind.append(dict(function=f['name'],pc=f'0x{i["pc"]:08X}',table=f'0x{addr:08X}',role=role,instructions=w))
assert len(ind)==19;dump('indirect-resolution.json',ind)
related_names=['fn_8004D714','fn_8004DB70','fn_8004EB24','fn_8004F710','fn_80060094','fn_800600F4',
 'fn_8009F5E4','fn_8009F984','fn_8009FB28','fn_8000D55C','fn_800FE8C0','fn_800FE8D8',
 'fn_800E90A4','fn_800E93E8','fn_800E9408','fn_800C503C','fn_80129D10','fn_800E348C','fn_800E36CC','fn_800FE808','fn_800DD9A0','fn_8004D6F4','fn_800A402C','fn_8009681C','fn_800C0560']
related=[];receipts=[]
for name in related_names:
 f=byname[name];text=(R/'build/GVJE08/asm'/f'{f["unit"]}.s').read_text();m=re.search(r'^\.fn '+re.escape(name)+r',.*?^\.endfn '+re.escape(name)+r'\s*$',text,re.M|re.S);assert m,name
 body=m[0];raw=b''.join(bytes.fromhex(x) for x in re.findall(r'/\* [0-9A-F]{8} \S+  ([0-9A-F ]+) \*/',body));assert raw==mem(f['address'],f['size']) and len(raw)==f['size'],name
 related.append(f'# {f["unit"]}, {f["size"]} original bytes\n'+body);receipts.append(dict(function=name,address=f'0x{f["address"]:08X}',size=f['size'],sha256=hashlib.sha256(raw).hexdigest(),matches_original_dol=True))
(A/'related.s').write_text('\n\n'.join(related)+'\n');dump('related-validation.json',receipts)
refs={r['address'] for f in fs for r in f['references']};strings=[]
def string_at(a):
 b=mem(a,256)
 if not b:return None
 b=b.split(b'\0',1)[0]
 return b.decode('ascii') if 4<=len(b)<256 and all(32<=x<127 or x in (9,10,13) for x in b) else None
for addr in sorted(refs):
 s=string_at(addr)
 if s:strings.append(dict(address=f'0x{addr:08X}',via='direct symbol start',string=s,users=[dict(function=f['name'],pc=f'0x{r["pc"]:08X}') for f in fs for r in f['references'] if r['address']==addr]))
 b=mem(addr,4)
 if b:
  target=struct.unpack('>I',b)[0];s=string_at(target)
  if s:strings.append(dict(address=f'0x{target:08X}',via=f'word at 0x{addr:08X}',string=s))
dump('string-candidates.json',strings)
plan=json.loads((P/'proposal.json').read_text());segs=plan['segments']
def group(a):return next((s['unit'] for s in segs if int(s['start'],16)<=a<int(s['end'],16)),None)
cross=[dict(function=f['name'],target=c['target'],pc=f'0x{c["pc"]:08X}',from_segment=group(f['address']),to_segment=group(c['address'])) for f in fs for c in f['calls'] if group(c['address']) is not None and group(c['address'])!=group(f['address'])];dump('cross-segment-calls.json',cross)
boundaries=[]
for a in [START]+[int(s['end'],16) for s in segs]:
 left=next((f for f in graph if f['end']==a),None);right=byaddr.get(a)
 boundaries.append(dict(address=f'0x{a:08X}',left=left and dict(name=left['name'],size=left['size'],unit=left['unit']),right=right and dict(name=right['name'],size=right['size'],unit=right['unit'])))
dump('boundaries.json',boundaries)
ops=[]
for f in fs:
 calls=[]
 for c in f['calls']:
  ix=next(i for i,x in enumerate(f['instructions']) if x['pc']==c['pc']);calls.append(dict(target=c['target'],pc=f'0x{c["pc"]:08X}',window=f['instructions'][max(0,ix-7):ix+3]))
 fields=collections.Counter(re.findall(r'\b0x[0-9a-f]+\(r(?:3|30|31)\)','\n'.join(x['instruction'] for x in f['instructions'])))
 ops.append(dict(function=f['name'],size=f['size'],fields=dict(fields),calls=calls,state_stores=[x for x in f['instructions'] if re.search(r'\bstb .*0x9[0123]\(',x['instruction'])],conditionals=[x for x in f['instructions'] if x['instruction'].startswith(('cmpw','cmplw','fcmp'))]))
dump('function-operation-survey.json',ops)
large=['fn_8004F998','fn_80051368','fn_800519CC','fn_80051CE4','fn_80054B8C','fn_80056578','fn_80057A4C','fn_800593B4','fn_8005A660','fn_8005BA48','fn_8005C608','fn_8005EC40','fn_8005F4DC','fn_8005FCF0']
lines=[]
for name in large:
 f=next(f for f in fs if f['name']==name);indexes=set()
 for ix,x in enumerate(f['instructions']):
  s=x['instruction']
  if s.startswith(('bl ','cmpwi ','cmplwi ')) or re.search(r'\bstb .*0x9[0123]\(',s):indexes.update(range(max(0,ix-5),min(len(f['instructions']),ix+2)))
 lines.append(f'\n### {name} ({f["size"]} bytes)')
 last=-2
 for ix in sorted(indexes):
  if ix!=last+1:lines.append('...')
  x=f['instructions'][ix];lines.append(f'{x["pc"]:08X} {x["instruction"]}');last=ix
(A/'large-handler-survey.txt').write_text('\n'.join(lines)+'\n')
dump('evidence-summary.json',dict(functions=len(fs),bytes=END-START,indirect_calls=len(ind),logical_tables=len(tables),related_bodies=len(receipts),referenced_addresses=len(refs),strings=strings,cross_segment_calls=cross,external_asm_duplicates_discarded=len(json.loads((A/'discarded-stale-asm.json').read_text()))))
print(json.dumps(dict(indirect_calls=len(ind),tables=len(tables),related_bodies=len(receipts),string_candidates=strings,cross_segment_calls=cross)))
