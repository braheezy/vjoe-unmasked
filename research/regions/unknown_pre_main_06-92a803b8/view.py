import json,sys
from pathlib import Path
p=Path(__file__).resolve().parent/'artifacts'
f=json.loads((p/'inventory.json').read_text())
s=(p/'related.s').read_text() if (p/'related.s').exists() else ''
import re
for name in sys.argv[1:]:
 x=next((x for x in f if x['name']==name),None)
 lines=x['lines'] if x else re.search(r'^\.fn '+name+r',.*?^\.endfn '+name,s,re.M|re.S)[0].splitlines()
 print('\n'+name)
 for line in lines:
  m=re.match(r'/\* ([A-Fa-f0-9]+).*?\*/\s*(.*)',line)
  if m:print(m[1],m[2])
  elif line.startswith('.L_'):print(line)
