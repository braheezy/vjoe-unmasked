"""Print original function assembly, resolved through the generated inventory."""
from pathlib import Path
import json,re,sys
P=Path(__file__).resolve().parent; R=P.parents[2]
graph=json.loads((P/'artifacts/call-graph.json').read_text()); byname={f['name']:f for f in graph}
compact = '--compact' in sys.argv
for name in [n for n in sys.argv[1:] if n != '--compact']:
 f=byname.get(name)
 if not f:
  print('MISSING',name); continue
 text=(R/'build/GVJE08/asm'/f'{f["unit"]}.s').read_text()
 m=re.search(r'^\.fn '+re.escape(name)+r',.*?^\.endfn '+re.escape(name)+r'\s*$',text,re.M|re.S)
 body=m.group(0) if m else 'NOT FOUND'
 if compact:
  body=re.sub(r'/\* ([0-9A-F]{8}) [^*]+\*/\s*',r'\1 ',body)
 print(f'\n# {name}: {f["unit"]} {f["size"]} bytes\n'+body)
