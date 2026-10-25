"""Recover only the initial direct comparison tree, not a decompiler."""
from pathlib import Path
import json,re,collections
P=Path(__file__).resolve().parent
fs=json.loads((P/'artifacts/inventory.json').read_text())
names=['fn_80180B14','fn_80181C7C','fn_80184250','fn_801858D0','fn_8018657C','fn_80186AE0','fn_801878B8','fn_80188E78']
out=[]
for f in fs:
 if f['name'] not in names:continue
 ins={i['pc']:i['instruction'] for i in f['instructions']};seq=f['instructions']
 first=next((i for i in seq if i['pc']==0x8018429C),None) if f['name']=='fn_80184250' else next((i for i in seq if re.match(r'cmpwi r\d+,',i['instruction'])),None)
 if first is None:continue
 firstbranch=next(i['pc'] for i in seq if i['pc']>first['pc'] and re.match(r'b(?:eq|gt|lt|ne|le|ge) ',i['instruction']))
 reg=first['instruction'].split()[1].rstrip(','); destinations=collections.defaultdict(list)
 for value in range(256):
  pc=first['pc'];cmp=0
  for _ in range(100):
   s=ins[pc];m=re.fullmatch(r'cmpwi '+reg+r', (-?0x[0-9a-f]+)',s)
   if m:cmp=value-int(m[1],16);pc+=4;continue
   m=re.fullmatch(r'(beq|bne|bgt|blt|bge|ble|b) \.L_([0-9A-F]+)',s)
   if m:
    op,target=m[1],int(m[2],16)
    take={'beq':cmp==0,'bne':cmp!=0,'bgt':cmp>0,'blt':cmp<0,'bge':cmp>=0,'ble':cmp<=0,'b':True}[op]
    pc=target if take else pc+4;continue
   if pc<firstbranch:pc+=4;continue
   break
  destinations[pc].append(value)
 result=dict(function=f['name'],comparison_register=reg,first_compare=hex(first['pc']),blocks=[dict(pc=hex(pc),values=v,default_candidate=len(v)>128) for pc,v in sorted(destinations.items())])
 out.append(result)
(P/'artifacts/dispatch-survey.json').write_text(json.dumps(out,indent=2)+'\n')
lines=['# Initial state dispatch survey','', 'Only the first direct comparison tree is interpreted. Register values are unsigned byte candidates 0..255. This is a reproducible instruction-flow survey, not recovered C or proof of every nested phase. A large repeated destination is reported as the default candidate.','']
for r in out:
 lines += ['## '+r['function'], '', 'First comparison `'+r['first_compare']+'`, register `'+r['comparison_register']+'`.', '', '| Entry PC | Byte selectors |', '| --- | --- |']
 for b in r['blocks']:
  if b['default_candidate']:v='default / '+str(len(b['values']))+' values'
  else:v=', '.join(str(x) for x in b['values'])
  lines.append('| `'+b['pc']+'` | '+v+' |')
 lines.append('')
(P/'state-survey.md').write_text('\n'.join(lines)+'\n')
for r in out:print(r['function'],[(b['pc'],b['values'] if len(b['values'])<30 else str(len(b['values']))+' default') for b in r['blocks']])
