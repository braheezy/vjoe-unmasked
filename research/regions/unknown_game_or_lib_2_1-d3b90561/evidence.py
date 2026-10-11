from pathlib import Path
import json,re,struct,hashlib
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent/'artifacts'
START,END=0x801AA000,0x801B02AC
def dump(name,obj): (OUT/name).write_text(json.dumps(obj,indent=2)+'\n')
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256]);secs=[(i,h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for _,base,size,off in secs:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
allmeta=json.loads((OUT/'all-function-metadata.json').read_text());byaddr={f['address']:f for f in allmeta};inventory=json.loads((OUT/'inventory.json').read_text())
related=[]
for m in re.finditer(r'(\.fn (\w+),.*?\.endfn \2)',(OUT/'related.s').read_text(),re.S):
 body,name=m.groups();ins=[]
 for l in body.splitlines():
  x=re.match(r'/\* ([0-9A-Fa-f]{8}) \S+  ([0-9A-Fa-f ]+) \*/\s*(.*)',l)
  if x:ins.append(dict(pc=int(x[1],16),bytes=bytes.fromhex(x[2]).hex(),instruction=x[3]))
 if not ins:continue
 raw=b''.join(bytes.fromhex(i['bytes']) for i in ins);a=ins[0]['pc'];assert raw==mem(a,len(raw))
 related.append(dict(name=name,address=hex(a),bytes=len(raw),sha256=hashlib.sha256(raw).hexdigest()))
 (OUT/(name+'.txt')).write_text(body+'\n')
dump('related-byte-validation.json',dict(functions=len(related),all_match_original=True,dol_sha1=hashlib.sha1(dol).hexdigest(),functions_checked=related))
cb=[];roles={f['name']:[] for f in inventory}
for passname,base in [('update',0x8024AB1C),('draw1',0x8024AB84),('draw2',0x8024ABEC),('draw3',0x8024AC54)]:
 entries=[]
 for i,a in enumerate(struct.unpack('>26I',mem(base,104))):
  f=byaddr[a];ent=dict(slot=i,entry_address=f'0x{base+4*i:08X}',target=f'0x{a:08X}',function=f['name'],unit=f['unit']);entries.append(ent)
  if f['name'] in roles:roles[f['name']].append(dict(pass_name=passname,**ent))
 cb.append(dict(pass_name=passname,base=f'0x{base:08X}',entries=entries))
dump('effect-callback-tables.json',cb);dump('callback-roles.json',roles)
layout_tables=[]
for a in [0x8020DFD8,0x8020DFF4,0x8020E010,0x8020E02C,0x8020E04C,0x8020E06C,0x8020E08C,0x8020E0AC,0x8020E0CC]:
 resource=a<0x8020E02C;n=7 if resource else 8;raw=mem(a,4*n)
 layout_tables.append(dict(address=f'0x{a:08X}',interpretation='resource selector' if resource else 'three-component actor parameter selector; tint/color hypothesis',hex=raw.hex(),s32=list(struct.unpack(f'>{n}i',raw)),f32=list(struct.unpack(f'>{n}f',raw)),copied_words=n,limits='Seven resource entries; negative entries skipped.' if resource else 'Eight float words are copied; an extra 255 entry does not establish another valid resource selector.'))
dump('entity-layout-tables.json',layout_tables)
dump('overlay-resources.json',dict(base='0x8020DF0C',entries=[hex(x) for x in struct.unpack('>10I',mem(0x8020DF0C,40))],reference='0x801ADAC8; selected at 0x801ADC60 then passed to fn_800C5228 at 0x801ADC64'))
sine=list(struct.unpack('>256f',mem(0x8024A5DC,1024)));dump('periodic-lookup.json',dict(base='0x8024A5DC',entries=sine,refs=[hex(r['pc']) for f in inventory for r in f['references'] if r['address']==0x8024A5DC]))
strings=[]
for m in re.finditer(rb'[ -~]{4,}\x00',mem(0x8020DD8C,0x8020E4A0-0x8020DD8C)):
 strings.append(dict(address=hex(0x8020DD8C+m.start()),text=m.group()[:-1].decode()))
rodata_refs=[dict(function=f['name'],unit=f['unit'],**r) for f in allmeta for r in f['references'] if 0x8020DD8C<=r['address']<0x8020E4A0]
dump('existing-rodata-xrefs.json',rodata_refs)
traces=[]
for s in strings:
 a=int(s['address'],16);pointers=[]
 for i,base,size,off in secs:
  if i<7:continue
  for j in range(0,size-3,4):
   if struct.unpack('>I',dol[off+j:off+j+4])[0]==a:pointers.append(hex(base+j))
 traces.append(dict(**s,near_start_code_refs=[r for r in rodata_refs if a-4<=r['address']<=a],exact_initialized_pointers=pointers))
dump('string-census.json',dict(scope_rodata=['0x8020DD8C','0x8020E4A0'],printable_runs=strings,direct_referenced_strings=[x for x in json.loads((OUT/'referenced-data.json').read_text()) if 'string' in x],traces=traces,transitive_allocator_debug_string=dict(address='0x80200890',text=mem(0x80200890,80).split(b'\0')[0].decode(),code_reference='0x800C52CC/0x800C52D4',call='0x800C52E0 -> debug_printf',limits='Allocation failure diagnostic belongs to the called entity allocator, not source identity of this scope.'),limit='Printable runs and relocation references do not exhaust indirect asset strings or computed addresses. No filenames recovered.'))
callers=json.loads((OUT/'callers.json').read_text());windows=[]
for c in callers:
 if START<=byaddr[next(f['address'] for f in allmeta if f['name']==c['function'])]['address']<END:continue
 body=(OUT/(c['function']+'.txt')).read_text();lines=body.splitlines();idx=next(i for i,l in enumerate(lines) if l.startswith('/* '+f"{c['pc']:08X}"));windows.append(dict(function=c['function'],pc=hex(c['pc']),target=c['target'],instructions=lines[max(0,idx-14):idx+6]))
dump('external-caller-windows.json',windows)
print(json.dumps(dict(related_verified=len(related),callback_slots=104,scoped_pointer_slots=sum(map(len,roles.values())),resource_tables=9,rodata_printable_runs=len(strings),sine_quarter_samples=[sine[i] for i in (0,64,128,192)])))
