#!/usr/bin/env python3
"""Regenerate local region inventories using read-only current split asm and DOL.
Writes only this report's artifacts/. Does not build, split, or modify symbols.
Canonical function sizes come from symbols.txt, NOT generated gap labels.
"""
from pathlib import Path
import re,json,struct,hashlib
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent/'artifacts'
START,END=0x801b02ac,0x801bd9e0
SYM=re.compile(r'^(\S+) = (\S+):0x([0-9a-fA-F]+);(.*)$')
INS=re.compile(r'^/\* ([0-9A-F]{8}) [0-9A-F]+  ((?:[0-9A-F]{2} ){3}[0-9A-F]{2}) \*/\s*(.*)$')
HEADER=re.compile(r'# \.text:0x[0-9A-F]+ \| (0x[0-9A-F]+) \| size: (0x[0-9A-F]+)')

def run():
 OUT.mkdir(exist_ok=True)
 syms={}
 for l in (ROOT/'config/GVJE08/symbols.txt').read_text().splitlines():
  m=SYM.match(l)
  if m:syms[m[1]]={'address':int(m[3],16),'section':m[2],'meta':m[4]}
 dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
 secs=[]
 for i in range(18):
  o=struct.unpack_from('>I',dol,i*4)[0]; a=struct.unpack_from('>I',dol,0x48+i*4)[0]; n=struct.unpack_from('>I',dol,0x90+i*4)[0]
  if n:secs.append((a,a+n,o,i<7))
 def read(a,n):
  for lo,hi,o,t in secs:
   if lo<=a and a+n<=hi:return dol[o+a-lo:o+a-lo+n]
  return b''
 neighbors=[]
 for unit,name in [('game/scripted_entity_layout','fn_801AF594'),('redhot/main_or_core','game_main_loop'),('dolphin/os_exi','debug_printf'),('dolphin/os_exi','func_801BD9E0'),('dolphin/gx','fn_801F55B0'),('dolphin/gx','fn_801F5600'),('dolphin/gx','fn_801F5620'),('dolphin/gx','fn_801F59AC'),('dolphin/gx','fn_801F6758')]:
  source=(ROOT/'build/GVJE08/asm'/(unit+'.s')).read_text()
  m=re.search(r'^\.fn '+name+r',[^\n]*\n.*?^\.endfn '+name+r'\s*$',source,re.M|re.S)
  assert m, (unit,name)
  code=[]
  for line in m[0].splitlines():
   if match:=INS.match(line):code.append((int(match[1],16),bytes.fromhex(match[2])))
  assert code and [a for a,b in code]==list(range(code[0][0],code[-1][0]+4,4))
  raw=b''.join(b for a,b in code)
  assert raw==read(code[0][0],len(raw)), ('neighbor DOL difference',name)
  (OUT/(name+'.s')).write_text(m[0]+'\n')
  neighbors.append({'unit':unit,'name':name,'start':hex(code[0][0]),'bytes':len(raw),'sha256':hashlib.sha256(raw).hexdigest(),'all_bytes_equal_dol':True})
 (OUT/'neighbors.json').write_text(json.dumps(neighbors,indent=2)+'\n')
 text=(ROOT/'build/GVJE08/asm/runtime/msl.s').read_text()
 (OUT/'original.s').write_text(text)
 ins=[]
 for l in text.splitlines():
  if x:=INS.match(l):ins.append((int(x[1],16),bytes.fromhex(x[2]),x[3]))
 assert [x[0] for x in ins]==list(range(START,END,4)), 'Missing or duplicate raw asm addresses'
 assert b''.join(x[1] for x in ins)==read(START,END-START),'Original asm differs from DOL'
 def ref_list(inst):
  refs=[]
  for pc,b,s in inst:
   # Tokenization also catches recovered names such as debug_printf/OS names.
   for target in re.findall(r'[A-Za-z_]\w*',s):
    if target in syms:
     t=syms[target]
     refs.append({'pc':hex(pc),'symbol':target,'address':hex(t['address']),'section':t['section'],'instruction':s})
  return refs
 blocks=[]
 for name,s in syms.items():
  a=s['address'];m=re.search(r'\bsize:0x([0-9A-Fa-f]+)',s['meta'])
  if s['section']!='.text' or not START<=a<END or 'type:function' not in s['meta'] or not m:continue
  n=int(m[1],16);inst=[i for i in ins if a<=i[0]<a+n];code=read(a,n)
  body='\n'.join(f'/* {pc:08X} {b.hex(" ").upper()} */\t{t}' for pc,b,t in inst)
  (OUT/(name+'.s')).write_text(f'# Canonical {name}: [{a:#010x},{a+n:#010x}), {n} bytes\n'+body+'\n')
  calls=[{'pc':hex(pc),'instruction':s} for pc,b,s in inst if re.match(r'b[l]?\s+\S',s) and not re.match(r'b[l]?\s+\.L',s)]
  blocks.append({'name':name,'address':a,'end':a+n,'size':n,'sha256':hashlib.sha256(code).hexdigest(),'calls':calls,'refs':ref_list(inst)})
 blocks.sort(key=lambda f:(f['address'],f['size']))
 uncovered=[];cursor=START
 for f in blocks:
  if not f['size']:continue
  if f['address']>cursor:uncovered.append((cursor,f['address']))
  cursor=max(cursor,f['end'])
 if cursor<END:uncovered.append((cursor,END))
 extra=[]
 for a,e in uncovered:
  inst=[i for i in ins if a<=i[0]<e]
  (OUT/f'uncatalogued_{a:08X}.s').write_text('\n'.join(f'/* {pc:08X} {b.hex(" ").upper()} */\t{s}' for pc,b,s in inst)+'\n')
  extra.append({'start':hex(a),'end':hex(e),'bytes':e-a,'all_zero':not any(read(a,e-a)),'refs':ref_list(inst)})
 active=[]
 for l in (ROOT/'config/GVJE08/splits.txt').read_text().splitlines():
  if re.match(r'^\S[^#]*:\s*$',l):active.append(l[:-1])
 incoming=[];branches=[];targets={f['name'] for f in blocks}
 for unit in active:
  path=ROOT/'build/GVJE08/asm'/(unit+'.s')
  if not path.is_file():continue
  owner=None
  for l in path.read_text().splitlines():
   if l.startswith(('.fn ','.sym ')):owner=l.split()[1].rstrip(',')
   if m:=INS.match(l):
    pc=int(m[1],16);word=int.from_bytes(bytes.fromhex(m[2]),'big');op=word>>26
    if op in (16,18):
     bits=26 if op==18 else 16;raw=word&((1<<bits)-4);disp=raw-(1<<bits) if raw&(1<<(bits-1)) else raw
     target=(disp if word&2 else pc+disp)&0xffffffff
     if START<=pc<END or START<=target<END:branches.append({'unit':unit,'function':owner,'pc':hex(pc),'target':hex(target),'link':bool(word&1),'conditional':op==16,'word':hex(word)})
    for t in re.findall(r'[A-Za-z_]\w*',m[3]):
     if t in targets:incoming.append({'unit':unit,'function':owner,'pc':hex(int(m[1],16)),'target':t,'instruction':m[3]})
 pointers=[]
 addresses={f['address']:f['name'] for f in blocks}
 # Also record pointers into uncatalogued code islands and interiors.
 for lo,hi,o,istext in secs:
  if istext:continue
  for a in range((lo+3)&~3,hi-3,4):
   val=int.from_bytes(read(a,4),'big')
   if START<=val<END:
    pointers.append({'address':hex(a),'target':addresses.get(val,''),'value':hex(val)})
 data={}
 for f in blocks:
  for r in f['refs']:
   a=int(r['address'],16)
   if r['section'] in ('.text','.init','ABS'):continue
   raw=read(a,96);n=raw.find(b'\0');s=raw[:n if n>=0 else len(raw)]
   entry={'address':hex(a),'section':r['section'],'hex32':raw[:32].hex(),'users':[]}
   if len(raw)>=8:entry.update(float32=repr(struct.unpack('>f',raw[:4])[0]),float64=repr(struct.unpack('>d',raw[:8])[0]))
   if len(s)>=3 and all(32<=x<127 or x in (9,10,13) for x in s):entry['possible_ascii']=s.decode('ascii')
   data.setdefault(r['symbol'],entry)['users'].append({'function':f['name'],'pc':r['pc']})
 for name,obj in [('functions',blocks),('incoming',incoming),('pointers',pointers),('data',data),('uncatalogued',extra),('branches',branches)]:
  (OUT/(name+'.json')).write_text(json.dumps(obj,indent=2)+'\n')
 receipt={'dol_sha1':hashlib.sha1(dol).hexdigest(),'scope':[hex(START),hex(END)],'bytes':END-START,'canonical_nonzero_functions':sum(f['size']>0 for f in blocks),'size_unspecified_function_labels':[{'name':n,'address':hex(t['address'])} for n,t in syms.items() if t['section']=='.text' and START<=t['address']<END and 'type:function' in t['meta'] and not re.search(r'\bsize:0x',t['meta'])],'canonical_function_bytes':sum(f['size'] for f in blocks),'outside_function_extents':extra,'verified_asm_bytes':len(ins)*4,'direct_symbol_refs':sum(len(f['refs']) for f in blocks),'incoming_instruction_refs':len(incoming),'data_pointer_refs':len(pointers),'active_split_units_only':True,'all_asm_bytes_equal_dol':True}
 (OUT/'coverage.json').write_text(json.dumps(receipt,indent=2)+'\n')
 print(json.dumps({k:v for k,v in receipt.items() if k!='outside_function_extents'},indent=2))
if __name__=='__main__':run()
