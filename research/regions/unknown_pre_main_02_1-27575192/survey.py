"""Decode original DOL tables and save compact, reproducible assembly surveys."""
from pathlib import Path
import json,struct,re,collections
R=Path(__file__).resolve().parents[3]; O=Path(__file__).resolve().parent; A=O/'artifacts'
dol=(R/'out/P-GVJE/sys/main.dol').read_bytes(); h=struct.unpack('>64I',dol[:256]); sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in sections:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 return None
symbols={}
for l in (R/'config/GVJE08/symbols.txt').read_text().splitlines():
 m=re.match(r'(\S+) = (\S+):0x([\dA-Fa-f]+);.*?(?:size:0x([\dA-Fa-f]+))?(?: scope:|$)',l)
 if m:
  name,sec,addr,n=m.groups(); z=re.search('size:0x([0-9A-Fa-f]+)',l); symbols[name]={'name':name,'section':sec,'address':int(addr,16),'size':int(z[1],16) if z else 0}
fs=json.loads((A/'inventory.json').read_text()); graph=json.loads((A/'call-graph.json').read_text()); byaddr={f['address']:f for f in graph}
def save(n,o):(A/n).write_text(json.dumps(o,indent=2)+'\n')
reg=[]
for i in range(256):
 a=0x8021CFC8+i*8; p,q=struct.unpack('>II',mem(a,8)); reg.append({'selector':f'{i:02X}','address':f'0x{a:08X}','update':f'0x{p:08X}','response':f'0x{q:08X}'})
save('actor-registry.json',reg)
tables=[]
refs={r['symbol'] for f in fs for r in f['references']}
for name in refs:
 s=symbols[name]; a,n=s['address'],s['size']; b=mem(a,n) if n else None
 if not b or s['section'] not in ('.data','.rodata','.sdata'):continue
 entries=[]
 for i in range(0,n-3,4):
  p=struct.unpack_from('>I',b,i)[0]
  if p in byaddr:entries.append({'index':i//4,'entry_address':f'0x{a+i:08X}','target':f'0x{p:08X}','function':byaddr[p]['name']})
 if entries:tables.append({'symbol':name,'address':f'0x{a:08X}','size':n,'function_entries':entries,'references':[dict(function=f['name'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction']) for f in graph for r in f['references'] if r['symbol']==name]})
save('referenced-tables.json',sorted(tables,key=lambda t:t['address']))
lines=[]
for f in fs:
 lines+=['\n### '+f['name']+' ('+str(f['size'])+' bytes)', 'calls: '+', '.join(dict.fromkeys(c['target'] for c in f['calls']))]
 if f['size']<=212:lines += f['lines']
 else:
  lines += [f'0x{i["pc"]:08X} {i["instruction"]}' for i in f['instructions'] if ('@' in i['instruction'] and ('8021' in i['instruction'] or '8033' in i['instruction'])) or ('0x9a(' in i['instruction']) or ('0x90(' in i['instruction']) or ('0x91(' in i['instruction']) or (i['instruction']=='blrl')]
(A/'compact-survey.txt').write_text('\n'.join(lines)+'\n')
ind=[]
for f in fs:
 for idx,i in enumerate(f['instructions']):
  if i['instruction'] in ('blrl','bctrl'):
   ind.append({'function':f['name'],'pc':f'0x{i["pc"]:08X}','instructions':f['instructions'][max(0,idx-14):idx+3]})
save('indirect-calls.json',ind)
print('REGISTRY',json.dumps([r for r in reg if 0x8004F998<=int(r['update'],16)<0x80060094 or 0x8004F998<=int(r['response'],16)<0x80060094],indent=2))
print('TABLES')
for t in tables:print(t['address'],t['symbol'],t['size'],[(e['index'],e['target']) for e in t['function_entries']])
