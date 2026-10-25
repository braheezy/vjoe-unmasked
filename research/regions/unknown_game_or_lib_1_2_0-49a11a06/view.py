from pathlib import Path
import re,sys,json
D=Path(__file__).resolve().parent/'artifacts'
for name in sys.argv[1:]:
 f=D/'functions'/(name+'.s')
 if not f.exists():f=D/'related-functions'/(name+'.s')
 print('\n'+name)
 for line in f.read_text().splitlines():
  m=re.match(r'/\* (\w+) .*?\*/\s*(.*)',line)
  if m:print(m[1][-5:]+': '+m[2])
