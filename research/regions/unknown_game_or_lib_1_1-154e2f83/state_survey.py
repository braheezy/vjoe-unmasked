# Adapted from ../unknown_game_or_lib_1_1-a83df1d0/state_survey.py; regenerated against current original inputs.
"""Interpret the original F8 compare/branch switch and summarize every dispatched state."""
from pathlib import Path
import json,re,collections
HERE=Path(__file__).resolve().parent
f=next(f for f in json.loads((HERE/'artifacts/inventory.json').read_text()) if f['name']=='fn_8017B1BC')
ins={i['pc']:i['instruction'] for i in f['instructions']}
cases=collections.defaultdict(list)
for state in range(256):
 pc=0x8017B208; compare=None
 for _ in range(100):
  if not 0x8017B208<=pc<0x8017B40C:break
  text=ins[pc]; parts=text.replace(',','').split();op=parts[0]
  if op=='cmpwi':compare=state-int(parts[2],0);pc+=4
  elif op=='b':pc=int(parts[1].split('_')[-1],16)
  elif op in ('beq','bne','bgt','bge','blt','ble'):
   condition=dict(beq=compare==0,bne=compare!=0,bgt=compare>0,bge=compare>=0,blt=compare<0,ble=compare<=0)[op]
   pc=int(parts[1].split('_')[-1],16) if condition else pc+4
  else:raise ValueError((hex(pc),text))
 else:raise ValueError('dispatch did not terminate')
 if pc!=0x8017D8D4:cases[pc].append(state)
entries=sorted(cases); rows=[]
for j,a in enumerate(entries):
 end=entries[j+1] if j+1<len(entries) else 0x8017D8D4
 body=[i for i in f['instructions'] if a<=i['pc']<end]
 row=dict(states=cases[a],start=hex(a),end=hex(end),calls=[dict(pc=hex(c['pc']),target=c['target']) for c in f['calls'] if a<=c['pc']<end],tests=[dict(pc=hex(i['pc']),instruction=i['instruction']) for i in body if i['instruction'].startswith(('cmp','fcmp'))],stores=[dict(pc=hex(i['pc']),instruction=i['instruction']) for i in body if i['instruction'].startswith(('stw','sth','stb','stfs')) and '(r1)' not in i['instruction']])
 rows.append(row)
(HERE/'artifacts/f8-state-survey.json').write_text(json.dumps(rows,indent=2)+'\n')
md=['# Event F8 switch survey','','The original compare/branch tree was interpreted for each possible +0x90 byte value. Blocks below end at the next dispatched entry; shared branch targets can lie in another block. This is a code survey, not a recovered C switch or a complete runtime state graph.','','| Decimal states | Entry | Next entry / block end | Direct callees in block | Tests |','|---|---|---|---|---|']
for row in rows:md.append('| '+','.join(str(s) for s in row['states'])+' | `'+row['start']+'` | `'+row['end']+'` | '+', '.join(dict.fromkeys(c['target'] for c in row['calls']))+' | '+'; '.join(t['instruction'] for t in row['tests'])+' |')
(HERE/'f8-state-survey.md').write_text('\n'.join(md)+'\n')
print(json.dumps(dict(dispatched_states=sum(len(r['states']) for r in rows),distinct_entries=len(rows),states=[s for r in rows for s in r['states']])))
