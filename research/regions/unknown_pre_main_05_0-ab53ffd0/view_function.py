"""Print compact, original-DOL-validated instruction bodies for local review."""
from pathlib import Path
import json, sys
p=Path(__file__).resolve().parent/'artifacts'
a=json.loads((p/'inventory.json').read_text());d={f['name']:f for f in a}
for n in sys.argv[1:]:
 f=d.get(n)
 if f:
  print('\n'+n+' '+str(f['size'])+' bytes')
  for i in f['instructions']:print('%08X %s'%(i['pc'],i['instruction']))
