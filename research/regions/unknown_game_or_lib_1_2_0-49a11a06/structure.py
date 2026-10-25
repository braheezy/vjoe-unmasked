"""Resolve scope relationships and codegen observations from saved original evidence."""
from pathlib import Path
import json,struct,re,collections
P=Path(__file__).resolve().parent;A=P/'artifacts'
fs=json.loads((A/'inventory.json').read_text());graph=json.loads((A/'whole-game-graph.json').read_text());data=json.loads((A/'symbol-data.json').read_text());registry=json.loads((A/'event-registry.json').read_text());pointers=json.loads((A/'function-pointer-xrefs.json').read_text())
byaddr={f['address']:f for f in fs};byname={f['name']:f for f in fs};names=set(byname)
def dump(n,x):(A/n).write_text(json.dumps(x,indent=2)+'\n')
tables=[];edges=[]
for d in data:
 targets=[byaddr[int(w,16)]['name'] for w in d.get('u32',[]) if int(w,16) in byaddr]
 if not targets:continue
 tables.append(dict(symbol=d['symbol'],address=hex(d['address']),bytes=d['size'],targets=targets,users=d['users']))
 for u in d['users']:
  for t in targets:edges.append(dict(function=u['function'],pc=u['pc'],table=hex(d['address']),target=t))
dump('callback-table-edges.json',tables)
def closure(members,roots):
 seen=set(roots); todo=list(roots)
 while todo:
  n=todo.pop();f=byname[n]
  nexts={c['target'] for c in f['calls']}|{e['target'] for e in edges if e['function']==n}
  for t in nexts & members-seen:seen.add(t);todo.append(t)
 return seen
first={f['name'] for f in fs if f['address']<0x80188D68};second=names-first
firstroots={r['function'] for r in registry if r['function'] in first}|{'fn_80185454'}
firstseen=closure(first,firstroots)
external=[dict(caller=f['name'],unit=f['unit'],pc=hex(c['pc']),target=c['target']) for f in graph if f['name'] not in names for c in f['calls'] if c['target'] in names]
secondroots={e['target'] for e in external if e['target'] in second}|{c['target'] for f in fs if f['name'] in first for c in f['calls'] if c['target'] in second}|{p['function'] for p in pointers if p['function'] in second}
secondseen=closure(second,secondroots)
dump('group-reachability.json',dict(first=dict(roots=sorted(firstroots),reachable=sorted(firstseen),unexplained=sorted(first-firstseen)),second=dict(roots=sorted(secondroots),reachable=sorted(secondseen),unexplained=sorted(second-secondseen)),first_incoming_external=[e for e in external if e['target'] in first],external_incoming_sites=len(external),external_callers=len({e['caller'] for e in external})))
dump('external-callers.json',external)
frames=[];indirect=[];floats=[]
for f in fs:
 ins=f['instructions'];m=re.match(r'stwu r1, -0x([0-9a-f]+)\(r1\)',ins[0]['instruction'])
 if m:frames.append(dict(function=f['name'],pc=hex(f['address']),bytes=int(m[1],16)))
 calls=[dict(pc=hex(i['pc']),instruction=i['instruction']) for i in ins if i['instruction'] in ('blrl','bctrl','bctr')]
 if calls:indirect.append(dict(function=f['name'],sites=calls))
 if any(i['instruction'].split()[0] in ('lfs','lfd','stfs','stfd') for i in ins):floats.append(f['name'])
counts=dict(active_split_functions=len(graph),scoped_functions=len(fs),scoped_bytes=sum(f['size'] for f in fs),direct_call_sites=sum(len(f['calls']) for f in fs),distinct_direct_targets=len({c['target'] for f in fs for c in f['calls']}),external_incoming_sites=len(external),external_callers=len({e['caller'] for e in external}),initialized_pointer_sites=len(pointers),registered_entries=sum(r['in_scope'] for r in registry),first_registered_entries=sum(r['function'] in first for r in registry),first_functions=len(first),first_explained=len(firstseen),second_functions=len(second),second_explained=len(secondseen),stack_frames=len(frames),all_stack_frames_8byte_aligned=all(f['bytes']%8==0 for f in frames),float_bodies=len(floats),indirect_functions=len(indirect))
dump('codegen-census.json',dict(summary=counts,frames=frames,float_bodies=floats,indirect=indirect));dump('structure-summary.json',counts)
print(json.dumps(counts,indent=2));print('unexplained',sorted(first-firstseen),sorted(second-secondseen))
