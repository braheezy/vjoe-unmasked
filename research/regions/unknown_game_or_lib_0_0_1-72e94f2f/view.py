from pathlib import Path
import json,sys,re,struct
P=Path(__file__).resolve().parent
F=json.loads((P/'artifacts/inventory.json').read_text())
if sys.argv[1]=='fn':
 for name in sys.argv[2:]:
  f=next((f for f in F if f['name']==name),None)
  if f: lines=f['lines']
  else:
   fp=P/'artifacts/functions'/(name+'.s'); s=fp.read_text() if fp.exists() else (P/'artifacts/related.s').read_text(); m=re.search(r'^\.fn '+re.escape(name)+r',.*?^\.endfn '+re.escape(name)+r'$',s,re.M|re.S)
   if not m: print(name,'MISSING'); continue
   lines=m.group().splitlines()
  print('\n'+name)
  for l in lines:
   m=re.match(r'/\* ([0-9A-F]{8}).*?\*/\s*(.*)',l)
   if m: print(m[1]+': '+m[2])
   elif l.startswith('.L_'): print(l)
else:
 root=P.parents[2]; dol=(root/'out/P-GVJE/sys/main.dol').read_bytes(); h=struct.unpack('>64I',dol[:256]); sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
 a=int(sys.argv[1],0); n=int(sys.argv[2],0) if len(sys.argv)>2 else 128
 for base,size,off in sections:
  if base<=a and a+n<=base+size:
   b=dol[off+a-base:off+a-base+n]
   for k in range(0,len(b)-3,4):
    raw=b[k:k+4]; w=struct.unpack('>I',raw)[0]; f=struct.unpack('>f',raw)[0]
    print(f'{a+k:08X}: {raw.hex()} {w:10d} f32={f:g}')
   break
