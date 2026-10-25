"""Reproduce logical table, strings, callers, large-handler and boundary evidence.
All inputs are read-only; generated output stays in this session's artifacts.
"""
from pathlib import Path
import json,struct,re,hashlib,collections
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts';START,END=0x80070094,0x800800A8
DOL=(R/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',DOL[:256]);sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return DOL[off+a-base:off+a-base+n]
 return None
def dump(n,obj):(A/n).write_text(json.dumps(obj,indent=2,allow_nan=False)+'\n')
fs=json.loads((A/'inventory.json').read_text());graph=json.loads((A/'call-graph.json').read_text());byaddr={f['address']:f for f in graph};byname={f['name']:f for f in graph};users=collections.defaultdict(list)
for f in graph:
 for r in f['references']:users[r['address']].append(dict(function=f['name'],unit=f['unit'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction']))
# Logical array lengths are supported by consumers/state indexing and consecutive
# function entries. Symbol sizes can combine arrays and unrelated numeric data.
major=[(0x80219598,'26'),(0x802195B4,'27'),(0x802195D0,'29'),(0x80219694,'2A'),(0x80219790,'2C'),(0x802197AC,'2D/2F/BB/D6'),(0x80219A68,'2E'),(0x80219B64,'30/31'),(0x80219D08,'32/43/98'),(0x80219EE4,'33/34'),(0x8021A0DC,'37/92'),(0x8021A0F8,'38/39'),(0x8021A218,'3A'),(0x8021A2C0,'3B'),(0x8021A464,'3E'),(0x8021A560,'3F/5C'),(0x8021A588,'42'),(0x8021A7A0,'45'),(0x8021A864,'46'),(0x8021A928,'47'),(0x8021AA24,'48/49'),(0x8021AA78,'4A'),(0x8021AA94,'4B')]
specs=[(a,7,role+' major') for a,role in major]+[(0x80219FE0,7,'dormant major-like array; no direct symbol-start consumer established'),(0x8021A114,2,'38/39 major-1 actions'),(0x8021A11C,7,'kind 39 major-2 actions'),(0x8021A234,7,'3A actions, all entries same terminal transition'),(0x8021A57C,3,'3F/5C subtype actions'),(0x8021A5A4,1,'42 major-1 action'),(0x8021AAB0,9,'common action 27 substages'),(0x8021405C,40,'common actions, outside consumer')]
tables=[]
for addr,n,role in specs:
 entries=[]
 for idx,target in enumerate(struct.unpack('>'+str(n)+'I',mem(addr,4*n))):
  assert target in byaddr,(hex(addr),idx,hex(target))
  entries.append(dict(index=idx,entry_address=f'0x{addr+4*idx:08X}',target=f'0x{target:08X}',function=byaddr[target]['name']))
 tables.append(dict(address=f'0x{addr:08X}',role=role,entries=n,function_entries=entries,references=users[addr]))
dump('logical-tables.json',tables)
indirect=[]
for f in fs:
 for ix,ins in enumerate(f['instructions']):
  if ins['instruction'] not in ('blrl','bctrl'):continue
  window=f['instructions'][max(0,ix-14):ix+1]
  refs=[r for r in f['references'] if window[0]['pc']<=r['pc']<=ins['pc'] and r['address'] in {s[0] for s in specs}]
  assert refs,(f['name'],hex(ins['pc']))
  addr=refs[-1]['address'];table=next(t for t in tables if int(t['address'],16)==addr)
  indirect.append(dict(function=f['name'],pc=f'0x{ins["pc"]:08X}',table=table['address'],role=table['role'],source='static global array, not actor vtable',instructions=window))
assert len(indirect)==29
dump('indirect-resolution.json',indirect)
related_names=['fn_80070090','fn_8006FD88','fn_800800A8','fn_80080BF4','fn_80080DB4','fn_80080E3C','fn_800811B0','fn_8000D55C','fn_8009F5E4','fn_8009F984','fn_8009FB28','fn_800FE8C0','fn_800FE8D8','fn_800C503C','fn_800DD9A0','fn_800C2560','fn_800C25B8','fn_8019D610','fn_800E348C','fn_800E36CC']
related=[];receipts=[];cache={}
for name in related_names:
 f=byname[name];path=R/'build/GVJE08/asm'/f'{f["unit"]}.s'
 if path not in cache:cache[path]=path.read_text()
 m=re.search(r'^\.fn '+re.escape(name)+r',.*?^\.endfn '+re.escape(name)+r'\s*$',cache[path],re.M|re.S);assert m
 body=m.group(0);raw=b''.join(bytes.fromhex(x) for x in re.findall(r'/\* [0-9A-F]{8} \S+  ([0-9A-F ]+) \*/',body));assert raw==mem(f['address'],f['size']) and len(raw)==f['size']
 related.append(f'# {f["unit"]}, {f["size"]} original bytes\n'+body);receipts.append(dict(function=name,address=f'0x{f["address"]:08X}',size=f['size'],sha256=hashlib.sha256(raw).hexdigest(),matches_original_dol=True))
(A/'related.s').write_text('\n\n'.join(related)+'\n');dump('related-validation.json',receipts)
refs={r['address'] for f in fs for r in f['references']};strings=[]
def string_at(a):
 b=mem(a,256)
 if not b:return None
 b=b.split(b'\0',1)[0]
 return b.decode('ascii') if 4<=len(b)<256 and all(32<=x<127 or x in (9,10,13) for x in b) else None
for a in sorted(refs):
 s=string_at(a)
 if s:strings.append(dict(address=f'0x{a:08X}',via='direct symbol start',string=s,users=[x for x in users[a] if START<=byname[x['function']]['address']<END]))
 b=mem(a,4)
 if b:
  target=struct.unpack('>I',b)[0];s=string_at(target)
  if s:strings.append(dict(address=f'0x{target:08X}',via=f'word at 0x{a:08X}',string=s))
dump('string-candidates.json',strings)
paths=[]
for addr in (0x801F6BA0,0x80201CF8,0x80201D30,0x80201F70,0x80202104,0x80205440):paths.append(dict(address=f'0x{addr:08X}',string=string_at(addr),references=users[addr]))
dump('source-path-xrefs.json',paths)
cut=0x8007C9D8
bounds=[START,cut,END]
def group(a):return next((i for i,(lo,hi) in enumerate(zip(bounds,bounds[1:])) if lo<=a<hi),None)
cross=[dict(function=f['name'],unit=f['unit'],target=c['target'],pc=f'0x{c["pc"]:08X}',from_segment=group(f['address']),to_segment=group(c['address'])) for f in graph for c in f['calls'] if (group(f['address']) is not None or group(c['address']) is not None) and group(c['address'])!=group(f['address'])]
dump('cross-segment-calls.json',cross)
profile=[];lines=[]
for f in fs:
 ins=f['instructions'];stores=[i for i in ins if i['instruction'].split()[0].startswith(('stb','sth','stw','stfs')) and '(r1)' not in i['instruction']];branches=[i for i in ins if i['instruction'].startswith(('cmpw','cmplw','fcmp','bl '))]
 profile.append(dict(function=f['name'],size=f['size'],stores=stores,comparisons_and_calls=branches,references=f['references'],indirect_calls=[x for x in indirect if x['function']==f['name']]))
 lines += ['\n### '+f['name']+' ('+str(f['size'])+' bytes)']
 lines += [f'0x{i["pc"]:08X} {i["instruction"]}' for i in ins if i in stores or i in branches or '@' in i['instruction'] or i['instruction'] in ('blrl','bctrl')]
dump('function-operation-survey.json',profile);(A/'operation-survey.txt').write_text('\n'.join(lines)+'\n')
regs=json.loads((A/'actor-registry.json').read_text());selected=[r for r in regs if START<=int(r['update'],16)<END or START<=int(r['response'],16)<END]
dump('evidence-summary.json',dict(functions=len(fs),bytes=END-START,indirect_calls=len(indirect),all_indirect_sites_resolved=True,logical_tables=len(tables),registered_selectors=len(selected),unique_scoped_updates=len({r['update'] for r in selected}),referenced_addresses=len(refs),string_candidates=len(strings),external_bodies=len(receipts),incoming_direct_sites=sum(x['from_segment'] is None for x in cross),outgoing_direct_sites=sum(x['to_segment'] is None for x in cross),between_proposed_segments=sum(x['from_segment'] is not None and x['to_segment'] is not None for x in cross),cross_segment_direct_sites=len(cross),groups=[dict(start=f'0x{lo:08X}',end=f'0x{hi:08X}',functions=sum(lo<=f['address']<hi for f in fs),bytes=hi-lo) for lo,hi in zip(bounds,bounds[1:])]))
print((A/'evidence-summary.json').read_text())
