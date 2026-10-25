"""Preserve large-handler control/call/field evidence and external boundaries."""
from pathlib import Path
import re,json,struct,collections,hashlib
O=Path(__file__).resolve().parent;R=O.parents[2];A=O/'artifacts'
fs=json.loads((A/'inventory.json').read_text());g=json.loads((A/'call-graph.json').read_text());by={f['name']:f for f in g};byaddr={f['address']:f['name'] for f in g}
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',D[:256])
def mem(a,n):
 for i in range(18):
  if h[i+18]<=a and a+n<=h[i+18]+h[i+36]:return D[h[i]+a-h[i+18]:h[i]+a-h[i+18]+n]
 raise ValueError(hex(a))
T=json.loads((A/'referenced-tables.json').read_text())
for a,n,label in [(0x80214040,7,'common actor major table'),(0x8021405c,49,'common action table, adjoining original data labels'),(0x80217068,9,'alternate major callback array embedded in lbl_80217040')]:
 e=[]
 for i in range(n):
  p=struct.unpack('>I',mem(a+i*4,4))[0];e.append(dict(index=i,entry_address=f'0x{a+i*4:08X}',target=f'0x{p:08X}',function=byaddr.get(p)))
 T.append(dict(symbol=label,address=f'0x{a:08X}',size=n*4,function_entries=e,references=[dict(function=f['name'],pc=f'0x{r["pc"]:08X}',instruction=r['instruction']) for f in g for r in f['references'] if r['address']==a]))
(A/'all-tables.json').write_text(json.dumps(sorted(T,key=lambda t:t['address']),indent=2)+'\n')
# Scan literal strings across every initialized DOL section and intersect actual references.
strings=[]
for i in range(7,18):
 b=D[h[i]:h[i]+h[i+36]]
 for m in re.finditer(rb'[\x20-\x7e\t\r\n]{6,}\x00',b):
  a=h[i+18]+m.start();s=m.group()[:-1]
  users=[dict(function=f['name'],pc=hex(r['pc']),referenced_address=hex(r['address'])) for f in fs for r in f['references'] if a<=r['address']<a+len(s)]
  if users:strings.append(dict(address=hex(a),string=s.decode('ascii'),users=users))
(A/'string-candidates.json').write_text(json.dumps(strings,indent=2)+'\n')
# Name-worthy words require human validation; float bit patterns can also be printable.
selected=['fn_80040494','fn_80040C80','fn_800421B0','fn_80042E64','fn_80044F0C','fn_80046D34','fn_800496E4','fn_8004A1D0','fn_8004B3F0','fn_8004B654','fn_8004CA7C','fn_8004D1B0','fn_8004D508','fn_8004D714','fn_8004DB70','fn_8004E598','fn_8004F3F0','fn_8004F710']
lines=[]
for name in selected:
 f=next(x for x in fs if x['name']==name);ins=f['instructions'];keep=set()
 for j,i in enumerate(ins):
  s=i['instruction']
  if s.startswith(('bl ','blrl','cmpwi','cmplwi','cmpw','fcmpu')) or ('0x92(' in s or '0x93(' in s) or ('stb ' in s and any(x in s for x in ['0x90(','0x91(','0x94(','0x95(','0x9a('])):
   keep.update(range(max(0,j-3),min(len(ins),j+2)))
 lines+=['\n### '+name+' '+str(f['size'])+' bytes']
 lines += [f'0x{ins[j]["pc"]:08X}: {ins[j]["instruction"]}' for j in sorted(keep)]
(A/'large-handler-survey.txt').write_text('\n'.join(lines)+'\n')
# Save original assembly for neighbors, registry consumers and inspected shared ABI helpers.
names=['fn_8003FF48','fn_8004F998','fn_800502A8','fn_800508F8','fn_800518BC','fn_80051930','fn_8000C4E0','fn_8000D55C','fn_8009F5E4','fn_8009F984','fn_8009FB28','fn_800FE8C0','fn_800FE8D8','fn_800FE808','fn_800E95A8','fn_8019D630','fn_8019D6A4','fn_801208B0','fn_800A42C4','fn_8003330C','fn_80033C84','fn_80036EC0']
cache={};all_lines=[]
for name in names:
 f=by.get(name)
 if not f:continue
 unit=f['unit']
 if unit not in cache:cache[unit]=(R/'build/GVJE08/asm'/(unit+'.s')).read_text()
 m=re.search(r'^\.fn '+name+r',.*?^\.endfn '+name+r'$',cache[unit],re.M|re.S)
 if m:
  (A/(name+'.s')).write_text(m.group()+'\n');all_lines.append(m.group())
(A/'related.s').write_text('\n\n'.join(all_lines)+'\n')
print(json.dumps(dict(tables=len(T),large_handlers=len(selected),string_candidates=[dict(address=s['address'],string=s['string']) for s in strings])))
