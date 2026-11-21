"""Decode only original inputs; write this session's generated evidence."""
from pathlib import Path
import struct,json,hashlib,re
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent/'artifacts'
DOL=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
H=struct.unpack('>64I',DOL[:256])
def mem(a,n):
    for i in range(18):
        if H[i+18]<=a and a+n<=H[i+18]+H[i+36]:
            return DOL[H[i]+a-H[i+18]:H[i]+a-H[i+18]+n]
    raise ValueError(hex(a))
def dump(name,value): (OUT/name).write_text(json.dumps(value,indent=2)+'\n')
constants=[]
for a,kind,n in [(0x8020DD8C,'float',4),(0x8020DD90,'double',8),(0x8020DD98,'float',4),(0x8020DD9C,'float',4),(0x8020DDA0,'float',4),(0x8020DDA4,'float',4),(0x8020DDA8,'float',4),(0x8020DDB0,'double',8),(0x8020DDB8,'float',4),(0x8020DDBC,'float',4)]:
    raw=mem(a,n);constants.append(dict(address=hex(a),kind=kind,hex=raw.hex(),value=struct.unpack('>f' if n==4 else '>d',raw)[0]))
dump('typed-constants.json',constants)
tables=[]
for name,a,dispatcher,call in [('update',0x8024AB1C,0x801A910C,0x801A9160),('draw3',0x8024AC54,0x801A92C8,0x801A931C)]:
    tables.append(dict(role=name,table=hex(a),dispatcher=hex(dispatcher),indirect_call=hex(call),entries=[dict(slot=i,address=hex(a+4*i),target=hex(struct.unpack('>I',mem(a+4*i,4))[0])) for i in range(26)]))
dump('callback-tables.json',tables)
related={'fn_801AA0D0','fn_801AA158','fn_801AA610','fn_801A8EF0','fn_801A910C','fn_801A92C8','fn_801A9400','fn_801A9614','fn_8019D768','fn_8019D8A4','func_801B5D1C','func_801B6450','func_801B6538'}
from sys import path
path.insert(0,str(ROOT))
from tools.split_dol import load_split_units
saved=[]
for unit in load_split_units(ROOT/'config/GVJE08/splits.txt'):
    f=ROOT/'build/GVJE08/asm'/(unit+'.s')
    if not f.exists():continue
    text=f.read_text()
    for name in related:
        m=re.search(r'^\.fn '+name+r',.*?^\.endfn '+name+r'$',text,re.M|re.S)
        if not m:continue
        lines=m[0].splitlines();ins=[]
        for l in lines:
            z=re.match(r'/\* ([0-9A-Fa-f]{8}) \S+  ([0-9A-Fa-f ]+) \*/\s*(.*)',l)
            if z:ins.append((int(z[1],16),bytes.fromhex(z[2]),z[3]))
        raw=b''.join(t[1] for t in ins);assert raw==mem(ins[0][0],len(raw))
        (OUT/(name+'.s')).write_text(m[0]+'\n')
        saved.append(dict(function=name,unit=unit,start=hex(ins[0][0]),end=hex(ins[0][0]+len(raw)),bytes=len(raw),sha256=hashlib.sha256(raw).hexdigest()))
assert {s['function'] for s in saved}==related
dump('saved-body-validation.json',dict(dol_sha1=hashlib.sha1(DOL).hexdigest(),all_exact=True,bodies=saved))
function=json.loads((OUT/'inventory.json').read_text())[0]
refs={r['symbol'] for r in function['references']}
dump('scope-summary.json',dict(functions=1,bytes=1208,instructions=302,callee_sites=[dict(pc=hex(c['pc']),target=c['target'],address=hex(c['address'])) for c in function['calls']],referenced_symbols=sorted(refs),strings_directly_referenced=[],indirect_calls_in_function=0,hardware_instructions=[dict(pc=hex(i['pc']),instruction=i['instruction']) for i in function['instructions'] if 'GQR' in i['instruction'] or i['instruction'].startswith('psq_')],limitations=['Direct linked-symbol xrefs and aligned initialized-data pointers only; computed pointers and indirect asset strings are not exhaustively resolved.','Reconstructed names are responsibilities, not original source or exported names.']))
print(json.dumps(dict(original_bodies=len(saved),typed_constants=len(constants),callback_tables=len(tables))))
