"""Supplement family/dispatch evidence; read original artifacts, write here only."""
from pathlib import Path
import collections,json
P=Path(__file__).resolve().parent;A=P/'artifacts'
fs=json.loads((A/'inventory.json').read_text());allfs=json.loads((A/'all-functions.json').read_text());byname={f['name']:f for f in allfs}
q=json.loads((P/'proposal.json').read_text());e=json.loads((A/'event-reachability.json').read_text());t=json.loads((A/'tables.json').read_text());calls=json.loads((A/'callers.json').read_text())
rows=[]
for s in q['segments']:
 lo,hi=int(s['start'],16),int(s['end'],16);group=[f for f in fs if lo<=f['address']<hi]
 patterns=collections.Counter(tuple(i['instruction'].split()[0] for i in f['instructions'][:2]) for f in group)
 incoming=[dict(caller=c['function'],caller_unit=c['unit'],pc=hex(c['pc']),target=c['target']) for c in calls if lo<=c['address']<hi and not lo<=byname[c['function']]['address']<hi]
 outgoing=collections.Counter(c['target'] for f in group for c in f['calls'] if not lo<=c['address']<hi)
 rows.append(dict(unit=s['unit'],functions=len(group),bytes=hi-lo,stwu_mflr_entries=patterns[('stwu','mflr')],entry_patterns=[dict(opcodes=list(k),count=v) for k,v in patterns.most_common()],incoming_direct_sites=len(incoming),incoming_distinct_callers=len({i['caller'] for i in incoming}),incoming_calls=incoming,outgoing_direct_targets=outgoing.most_common()))
(A/'segment-evidence.json').write_text(json.dumps(rows,indent=2)+'\n')
indirect=[]
for f in fs:
 for i in f['instructions']:
  if i['instruction'] not in ('blrl','bctrl','bctr'):continue
  candidates=[v for v in t if any(x['function']==f['name'] for x in v['xrefs'])]
  assert len(candidates)==1,f['name']
  table=candidates[0]
  indirect.append(dict(function=f['name'],pc=hex(i['pc']),table=table['address'],targets=[v['target'] for v in table['entries']],source='fixed global table reference',dispatch_index=next((v['instruction'] for v in reversed(f['instructions'][:f['instructions'].index(i)]) if v['instruction'].startswith('lbz ') or v['instruction'].startswith('lbzx ')),None)))
assert len(indirect)==27
(A/'dispatch-evidence.json').write_text(json.dumps(indirect,indent=2)+'\n')
bylocal={f['name']:f for f in fs};roots=[]
for r in e['roots']:
 members=[bylocal[n] for n in r['closure'] if bylocal[n]['address']>=0x8012A98C]
 roots.append(dict(selector=r['selector'],slot=r['address'],entry=r['target'],functions=len(members),bytes=sum(f['size'] for f in members),members=[f['name'] for f in members]))
assert sum(r['functions'] for r in roots)==148 and sum(r['bytes'] for r in roots)==71836
assert all(len(e['memberships'][f['name']])==1 for f in fs if f['address']>=0x8012A98C)
(A/'event-families.json').write_text(json.dumps(roots,indent=2)+'\n')
print(json.dumps(dict(segments=[{k:v for k,v in s.items() if k in ('unit','functions','bytes','incoming_direct_sites','incoming_distinct_callers','stwu_mflr_entries')} for s in rows],fixed_table_dispatches=len(indirect),event_members_once=148)))
