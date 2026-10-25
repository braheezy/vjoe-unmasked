"""Print selected original instructions; no mutations outside session artifacts."""
import json,sys
from pathlib import Path
p=Path(__file__).resolve().parent/'artifacts'
f=json.loads((p/'inventory.json').read_text())
names=set(sys.argv[1:])
for x in f:
 if x['name'] not in names:continue
 print('\n'+x['name']+' '+str(x['size'])+' bytes')
 for i in x['instructions']:print(f"{i['pc']:08X} {i['instruction']}")
