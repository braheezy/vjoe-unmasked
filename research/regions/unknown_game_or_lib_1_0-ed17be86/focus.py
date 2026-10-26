"""Save focused original-instruction chains and selected data interpretations."""
from pathlib import Path
import json,re,struct,hashlib
P=Path(__file__).resolve().parent;R=P.parents[2];A=P/'artifacts'
F=json.loads((A/'inventory.json').read_text());N={f['name']:f for f in F};DATA=json.loads((A/'referenced-symbols.json').read_text());BY={s['address']:s for s in DATA}
D=(R/'out/P-GVJE/sys/main.dol').read_bytes();H=struct.unpack('>64I',D[:256]);SECTIONS=[(H[i+18],H[i+36],H[i]) for i in range(18) if H[i+36]]
def mem(a,n):
 for b,s,o in SECTIONS:
  if b<=a and a+n<=b+s:return D[o+a-b:o+a-b+n]
 raise ValueError(hex(a))
def dump(n,x):(A/n).write_text(json.dumps(x,indent=2)+'\n')
S=json.loads((A/'referenced-symbols.json').read_text());tables=[]
for a,kind,width in [(0x80244814,'count/pointer actor groups',8),(0x80244894,'condition records',12),(0x802454a8,'count/pointer actor groups',8),(0x802454e8,'condition records',12),(0x80245ec4,'timed resource records',12),(0x80245edc,'timed resource records',12),(0x80246020,'timed resource records',12),(0x8024667c,'timed resource records',12),(0x802480fc,'zero-count placeholder group',8),(0x80248104,'condition record',12)]:
 s=BY[a];raw=mem(a,s['size']);rows=[]
 for k in range(0,len(raw),width):
  row=raw[k:k+width];rows.append(dict(address=hex(a+k),hex=row.hex(),u32=[hex(w[0]) for w in struct.iter_unpack('>I',row)]))
 tables.append(dict(address=hex(a),size=s['size'],responsibility_reconstructed=kind,width=width,owners=s['owners'],references=s['references'],rows=rows))
dump('selected-tables.json',tables)
REG=[]
for selector in [0x8f,0x90,0x91,0x9e,0xf3,0xf7,0xf8]:
 a=0x802495cc+selector*4;REG.append(dict(selector=hex(selector),slot=hex(a),target=hex(struct.unpack('>I',mem(a,4))[0])))
dump('boundary-registry.json',REG)
STR=[]
for name,addr,pcs in [('fn_800C513C',0x80200890,[0x800c51f8,0x800c5200]),('fn_8012A368',0x80206520,[0x8012a38c,0x8012a394])]:
 STR.append(dict(function=name,address=hex(addr),string=mem(addr,128).split(b'\0',1)[0].decode('ascii'),address_materialization_pcs=[hex(x) for x in pcs],limit='External dependency string; does not recover a scoped source filename or specific stage.'))
dump('transitive-strings.json',STR)
SELECT=[('fn_80161938',0x80161938,0x801619fc),('fn_80169848',0x80169848,0x80169964),('fn_8016F14C',0x8016f14c,0x8016f25c),('fn_80179E30',0x80179e30,0x80179f04),('fn_801799C4',0x80179b90,0x80179ba4),('fn_80166BE4',0x80166d14,0x80166d64),('fn_8017816C',0x801782a4,0x80178320),('fn_8016C734',0x8016c734,0x8016c820),('fn_8016C734',0x8016e8e0,0x8016e910),('fn_8016C734',0x8016f060,0x8016f12c),('fn_801739A8',0x80174820,0x80174860),('fn_80174A58',0x80174c78,0x80174d18),('fn_8017B184',0x8017b184,0x8017b1bc)]
dump('focused-instructions.json',[dict(function=n,start=hex(lo),end=hex(hi),instructions=[i for i in N[n]['instructions'] if lo<=i['pc']<hi]) for n,lo,hi in SELECT])
for n in ['fn_8016C734','fn_8016F25C','fn_801739A8','fn_80174A58','fn_801768A0','fn_80179FB0']:
 f=N[n];trace=[]
 for i in f['instructions']:
  s=i['instruction']
  if s.startswith(('bl ','cmpwi ','cmplwi ','stb ','sth ','stfs ')):
   trace.append(f"{i['pc']:08X}: {s}")
 (A/(n+'.control.txt')).write_text('\n'.join(trace)+'\n')
print('Saved focused instructions, selected tables, transitive strings and boundary slots.')
