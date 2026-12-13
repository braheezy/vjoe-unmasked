"""Refresh direct callers and the ripple callback pointer from original inputs."""
from pathlib import Path
import json
import re
import struct
import sys
ROOT=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(ROOT))
from tools.split_dol import load_split_units
names={'fn_801A5588','fn_801A5590','fn_801AA158','fn_801AF590','fn_801AF594'}
refs=[]
for unit in load_split_units(ROOT/'config/GVJE08/splits.txt'):
    p=ROOT/'build/GVJE08/asm'/(unit+'.s')
    if not p.exists(): continue
    current=None
    for line in p.read_text().splitlines():
        m=re.match(r'\.fn (\S+),',line)
        if m: current=m[1]
        call = re.match(r'/\* ([0-9A-F]{8}) [^*]+\*/\s*(bl? (\w+))$', line)
        if call and call[3] in names:
            refs.append(dict(unit=unit, caller=current, address='0x'+call[1], instruction=call[2]))
output=Path(__file__).resolve().parent
(output/'xrefs.json').write_text(json.dumps(refs,indent=2)+'\n')
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
offsets=struct.unpack_from('>18I',dol,0)
addresses=struct.unpack_from('>18I',dol,0x48)
sizes=struct.unpack_from('>18I',dol,0x90)
result={}
for address in (0x8024AB30,0x8024AC68):
    offset=next(o+address-a for o,a,n in zip(offsets,addresses,sizes) if a<=address and address+4<=a+n)
    result[hex(address)]=hex(struct.unpack_from('>I',dol,offset)[0])
(output/'callbacks.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(dict(direct_calls=len(refs),callbacks=result)))
