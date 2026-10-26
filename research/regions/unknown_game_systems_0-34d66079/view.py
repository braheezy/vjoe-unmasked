"""Print saved original function bodies by name/address (research only)."""
from pathlib import Path
import json,sys
p=Path(__file__).resolve().parent/'artifacts'
fs=json.loads((p/'inventory.json').read_text())
compact="--compact" in sys.argv
for q in [q for q in sys.argv[1:] if q!="--compact"]:
 f=next(f for f in fs if f['name']==q or hex(f['address']).lower()==q.lower())
 print(f['name'],f['size'])
 if compact: print('\n'.join(f"{i['pc']:08X} {i['instruction']}" for i in f['instructions']))
 else: print('\n'.join(f['lines']))
