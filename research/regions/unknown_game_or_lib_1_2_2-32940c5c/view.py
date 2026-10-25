from pathlib import Path
import json,sys
p=Path(__file__).resolve().parent
fs=json.loads((p/'artifacts/inventory.json').read_text())
for arg in sys.argv[1:]:
 n='fn_'+arg.upper().removeprefix('FN_').removeprefix('0X')
 f=next(f for f in fs if f['name']==n)
 print(f['name'],f['size'])
 for i in f['instructions']: print('%08X %s'%(i['pc'],i['instruction']))
