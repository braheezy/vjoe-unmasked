"""Generate original data/xref receipts; never edit canonical inputs."""
from pathlib import Path
import json, re, struct, hashlib
import sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
OUT=HERE/'artifacts'
START,END=0x80003480,0x80012E44
TABLES=[('primitive_callbacks',0x8020DC38,4,4),('card_state_callbacks',0x8020E4A0,14,4),('card_dialog_records',0x8020E4D8,32,16),('loader_transfer_backends',0x8020E700,2,4),('loader_stages',0x8020E708,3,4),('disc_error_sprites',0x8020E714,8,1),('loading_effect_sequence',0x80213F00,43,5),('font_message_records',0x80213FD8,13,8),('common_major_states',0x80214040,7,4),('common_actions',0x8021405C,49,4),('common_reactions',0x802140FC,9,4),('actor_callback_registry_front',0x8021CFC8,16,8)]
NEIGHBORS=['fn_80012E44','fn_8009F5E4','fn_8009F984','fn_8009FB28','fn_800FE8C0','fn_800FE8D8','game_main_loop','fn_800E1758','title_data_load','fn_801A45EC','fn_801A7E04','fn_800F8B00','fn_800EA148','fn_801C0A38','fn_801C0704','fn_801C91F8','fn_801C94EC','fn_801C9870','fn_801D3414','fn_801D3570','fn_801E436C','fn_801E4B24','fn_801EDE70','fn_800E36CC','fn_800E348C','fn_801208B0','func_801B89C8','func_801BEEA0','func_801BEECC','func_801BEEFC']
def main():
 dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256])
 sections=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
 def mem(a,n):
  for base,size,off in sections:
   if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
  raise ValueError(hex(a))
 graph=json.loads((OUT/'call-graph.json').read_text());inv=json.loads((OUT/'inventory.json').read_text());byaddress={f['address']:f for f in graph};byname={f['name']:f for f in graph}
 owners=[]; unit=None
 for line in (ROOT/'config/GVJE08/splits.txt').read_text().splitlines():
  if re.match(r'^\S[^#]*:\s*$',line):unit=line.strip()[:-1]
  m=re.match(r'\s+(\.\S+)\s+start:0x([\da-fA-F]+)\s+end:0x([\da-fA-F]+)',line)
  if m:owners.append(dict(unit=unit,section=m[1],start=int(m[2],16),end=int(m[3],16)))
 sys.path.insert(0,str(ROOT))
 from tools.relink import read_elf_relocations
 mainrelocs=read_elf_relocations(ROOT/'build/GVJE08/obj/main_data.o','.rela.data')
 table_relocations=[]
 for r in mainrelocs:
  a=0x8020E4A0+r['offset']
  if any(x<=a<x+n*s for _,x,n,s in TABLES) or r['symbol_name'] in ('fn_8000C4E0','fn_8000C8E4'):
   table_relocations.append(dict(address=f'0x{a:08X}',owner='main_data',section='.data',**r))
 (OUT/'table-relocations.json').write_text(json.dumps(table_relocations,indent=2)+'\n')
 tables=[]
 for name,a,count,stride in TABLES:
  raw=mem(a,count*stride)
  records=[]
  for i in range(count):
   b=raw[i*stride:(i+1)*stride]
   r=dict(index=i,address=f'0x{a+i*stride:08X}',hex=b.hex())
   if stride%4==0:
    vals=list(struct.unpack('>'+str(stride//4)+'I',b));r['words']=[f'0x{v:08X}' for v in vals]
    r['functions']=[byaddress[v]['name'] if v in byaddress else None for v in vals]
   records.append(r)
  users=[dict(function=f['name'],unit=f['unit'],**r) for f in graph for r in f['references'] if a<=r['address']<a+count*stride]
  owner=next(o for o in owners if o['start']<=a and a+count*stride<=o['end'])
  tables.append(dict(name=name,start=f'0x{a:08X}',end=f'0x{a+count*stride:08X}',count=count,stride=stride,existing_owner=owner['unit'],existing_section=owner['section'],records=records,referencing_instructions=users,limits='Array extents inferred from symbols, stride and consumers; record field semantics are reconstructed. Pointer values require consumer confirmation. No data ownership change is proposed.'))
  if name=='primitive_callbacks':
   obj=ROOT/'build/GVJE08/obj'/(owner['unit']+'.o')
   pr=read_elf_relocations(obj,'.rela.rodata')
   (OUT/'primitive-table-relocations.json').write_text(json.dumps([dict(address=f'0x{owner["start"]+r["offset"]:08X}',owner=owner['unit'],**r) for r in pr if a<=owner['start']+r['offset']<a+count*stride],indent=2)+'\n')
 (OUT/'tables.json').write_text(json.dumps(tables,indent=2)+'\n')
 stringrefs=[]
 for d in json.loads((OUT/'referenced-data.json').read_text()):
  s=d.get('string','')
  if len(s)<5 or not any(c.islower() for c in s) and s!='VIEWTIFULJOEUSA':continue
  a=int(d['address'],16)
  stringrefs.append(dict(address=d['address'],string=s,xrefs=[dict(function=f['name'],**r) for f in inv for r in f['references'] if r['address']==a]))
 (OUT/'strings-xrefs.json').write_text(json.dumps(stringrefs,indent=2)+'\n')
 font=next(t for t in tables if t['name']=='font_message_records')
 indirect_strings=[]
 for record in font['records']:
  a=int(record['words'][1],16)
  raw=mem(a,160).split(b'\0',1)[0]
  assert all(32<=c<127 for c in raw)
  indirect_strings.append(dict(address=f'0x{a:08X}',text=raw.decode('ascii'),
    descriptor=record['address'],pointer_field=f'0x{int(record["address"],16)+4:08X}',
    consumer='fn_8000C078',table_address_setup=['0x8000C09C','0x8000C0A8'],
    text_pointer_load='0x8000C0BC',glyph_helper_call='0x8000C0F8',
    advanced_pointer_use='0x8000C0FC',kind='indirect table xref, not a direct symbol-bearing instruction xref'))
 (OUT/'font-strings-xrefs.json').write_text(json.dumps(indirect_strings,indent=2)+'\n')
 scopednames={f['name'] for f in inv}
 for name in NEIGHBORS:
  if name not in byname: continue
  f=byname[name];s=(ROOT/'build/GVJE08/asm'/(f['unit']+'.s')).read_text()
  m=re.search(r'^\.fn '+re.escape(name)+r',.*?^\.endfn '+re.escape(name)+r'\s*$',s,re.M|re.S)
  assert m,name
  (OUT/(name+'.s')).write_text(f"# Original {f['unit']} 0x{f['address']:08X}, {f['size']} bytes\n"+m[0]+'\n')
 (OUT/'language-audit.json').write_text(json.dumps(dict(functions=len(inv),indirect_calls=[dict(function=f['name'],pc=f'0x{i["pc"]:08X}',instruction=i['instruction']) for f in inv for i in f['instructions'] if i['instruction'] in ('blrl','bctrl')],paired_single_instructions=[dict(function=f['name'],pc=f'0x{i["pc"]:08X}',instruction=i['instruction']) for f in inv for i in f['instructions'] if i['instruction'].startswith('psq_')],limits='Static-table versus vtable provenance is a manual conclusion from the listed original consumers. Absence of a C++ marker does not prove historical C.'),indent=2)+'\n')
 print(json.dumps(dict(tables=len(tables),strings=len(stringrefs),neighbors=len(NEIGHBORS),indirect_calls=sum(i['instruction'] in ('blrl','bctrl') for f in inv for i in f['instructions']))))
if __name__=='__main__':main()
