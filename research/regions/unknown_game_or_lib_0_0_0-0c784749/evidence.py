"""Supplement original-input observations; writes only this session directory."""
from pathlib import Path
import json, struct, collections, hashlib
SESSION=Path(__file__).resolve().parent
ROOT=SESSION.parents[2]
ART=SESSION/'artifacts'
fs=json.loads((ART/'inventory.json').read_text())
allfs=json.loads((ART/'all-function-metadata.json').read_text())
binary=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes()
header=struct.unpack('>64I',binary[:256])
sections=[(i,header[i+18],header[i+36],header[i]) for i in range(18) if header[i+36]]
def mem(address,size):
 for _,base,length,offset in sections:
  if base<=address and address+size<=base+length:
   return binary[offset+address-base:offset+address-base+size]
 raise ValueError(hex(address))
def string(address):
 if not address:return None
 try: raw=mem(address,128).split(b'\0',1)[0]
 except ValueError:return None
 if not all(32<=v<127 or v in (9,10,13) for v in raw):return None
 return raw.decode('ascii')
def users(address):
 return [dict(function=f['name'],unit=f['unit'],pcs=[hex(r['pc']) for r in f['references'] if r['address']==address]) for f in allfs if any(r['address']==address for r in f['references'])]
def dump(name,value):
 (ART/name).write_text(json.dumps(value,indent=2,allow_nan=False)+'\n')
def pointers(address,count,description):
 values=struct.unpack('>'+str(count)+'I',mem(address,count*4))
 return dict(address=hex(address),description=description,raw=mem(address,count*4).hex(),entries=[dict(slot=hex(address+4*i),target=hex(v),function=next((f['name'] for f in allfs if f['address']==v),None),string=string(v)) for i,v in enumerate(values)],direct_symbolic_users=users(address))
tables=[pointers(0x8023B854,7,'Four-slot stream state handlers'),pointers(0x8023BCE0,5,'Typed field editor callbacks; consumer not recovered'),pointers(0x8023BF98,5,'AUX parameter editor callbacks'),pointers(0x8023BFC4,5,'Sound debugger page callbacks; consumer not recovered'),pointers(0x8023C048,6,'AUX parameter render callbacks: OFF=NULL then five effects'),pointers(0x8023BFE8,7,'Streaming state labels'),pointers(0x80337860,2,'AUX bus labels'),pointers(0x8023C030,6,'Effect names indexed in debugger')]
# The scalar table ends precisely where subsequent descriptor data begins.
attenuation=list(struct.unpack('>128i',mem(0x8023B870,512)))
constants=[dict(address=hex(a),width=n,hex=mem(a,n).hex(),value=struct.unpack(fmt,mem(a,n))[0]) for a,n,fmt in [(0x802054C0,4,'>f'),(0x802054C4,4,'>f'),(0x802054C8,8,'>d')]]
dump('tables.json',dict(pointer_tables=tables,attenuation=dict(address='0x8023B870',entries=attenuation),stream_voice_constants=constants,stream_state_colors=dict(address='0x80337848',bytes=list(mem(0x80337848,7)),load_pc='0x80128368'),parameter_descriptor_ranges=[dict(start=hex(a),end=hex(b),record_bytes=24,raw=mem(a,b-a).hex(),users=users(a)) for a,b in [(0x8023BCF4,0x8023BD84),(0x8023BD84,0x8023BDFC),(0x8023BDFC,0x8023BE44),(0x8023BE44,0x8023BF1C),(0x8023BF1C,0x8023BF94)]]))
paths=[]
for address in [0x80205440]:
 paths.append(dict(address=hex(address),string=string(address),users=users(address)))
dump('source-path-xrefs.json',paths)
segments=[(0x8012426C,0x80126BCC,'audio/stream_and_sound_support'),(0x80126BCC,0x801298D8,'audio/sound_debugger_body'),(0x801298D8,0x80129E1C,'game/stage_audio_controls_front')]
segname=lambda a:next((name for start,end,name in segments if start<=a<end),'outside')
stats=[]
for start,end,name in segments:
 group=[f for f in fs if start<=f['address']<end]
 patterns=collections.Counter(tuple(i['instruction'].split()[0] for i in f['instructions'][:3]) for f in group)
 incoming=[dict(caller=f['name'],caller_unit=f['unit'],pc=hex(c['pc']),target=c['target'],tail=c['tail']) for f in allfs for c in f['calls'] if start<=c['address']<end and not start<=f['address']<end]
 outgoing=collections.Counter(segname(c['address']) for f in group for c in f['calls'])
 stats.append(dict(unit=name,start=hex(start),end=hex(end),functions=len(group),bytes=end-start,nonleaf_stwu_mflr=sum(v for k,v in patterns.items() if k[:2]==('stwu','mflr')),entry_patterns=[dict(first_opcodes=list(k),functions=v) for k,v in patterns.most_common()],outgoing_direct_call_sites=dict(outgoing),incoming_direct_calls=incoming))
dump('segment-evidence.json',stats)
dump('global-users.json',[dict(address=hex(a),users=users(a)) for a in [0x8030B220,0x802D95C0,0x802EACE4,0x802DB7B4,0x802DA3B4,0x802D9664]])
dump('sdk-reference.json',dict(url='https://raw.githubusercontent.com/doldecomp/dolsdk2001/master/include/dolphin/ax.h',checked_utc_date='2026-10-11',provenance='Public doldecomp reconstruction of Dolphin SDK AX declarations; primary implementation/header reference, not the original game source.',observations=['AXVPB.pb begins at +0x138 and AXPB.state is +0x0E, hence AX voice state +0x146.', 'Header declares AXAcquireVoice, AXFreeVoice and AXSetVoiceState with arguments consistent with inspected local callees.'],local_checks=['fn_801D5E34 writes r4 halfword at r3+0x146 and sets voice synchronization flags.', 'fn_801D3884 is a priority-list allocator called with priority31 and NULL callback/context by fn_80125648.', 'fn_801D3804 releases that voice object.'],limits='API identities inferred from layout, behavior and header; exact SDK release/compiler and original application filenames are not established.'))
print(json.dumps(dict(segments=[{k:v for k,v in s.items() if k in ('unit','functions','bytes','nonleaf_stwu_mflr')} for s in stats],constants=constants,attenuation_end=attenuation[-1])))

chains=[]
for section_index,base,length,offset in sections:
 if section_index<7:continue
 for delta in range(0,length-3,4):
  target=struct.unpack_from('>I',binary,offset+delta)[0]
  if any(a<=target<b for a,b in [(0x8023BCE0,0x8023BCF4),(0x8023BF98,0x8023BFAC),(0x8023BFC4,0x8023BFD8)]):
   chains.append(dict(address=hex(base+delta),target=hex(target)))
dump('debug-table-pointer-chains.json',dict(description='Aligned initialized data pointers into editor/page callback table spans, including interior entries; BSS/runtime references excluded.',hits=chains))
print(json.dumps(dict(debug_table_initialized_pointer_hits=len(chains))))
