"""Build evidence-indexed functional labels; these are not canonical symbol renames."""
from pathlib import Path
import json,struct,collections,hashlib,math
ROOT=Path(__file__).resolve().parents[3];SESSION=Path(__file__).resolve().parent;A=SESSION/'artifacts'
f=json.loads((A/'inventory.json').read_text());g=json.loads((A/'call-graph.json').read_text());byaddr={x['address']:x for x in g}
reg=json.loads((A/'actor-registry.json').read_text());tables=json.loads((A/'referenced-tables.json').read_text());plan=json.loads((SESSION/'proposal.json').read_text())
# Family starts are explicit registry entries; contiguous state/helper runs are
# reconstructed ownership, not original-file evidence.
families=[('common action 35/support',0x800800A8,0x8008131C,None),('4D/4E/4F',0x8008131C,0x80081630,0x8021AE54),('51',0x80081630,0x80081840,0x8021AF50),('54',0x80081840,0x80083BE0,0x8021AF6C),('55',0x80083BE0,0x80084B6C,0x8021B080),('58',0x80084B6C,0x80085064,0x8021B168),('5B',0x80085064,0x80085620,0x8021B264),('5D/5F',0x80085620,0x80086334,0x8021B6A8),('5E',0x80086334,0x80086E2C,0x8021B6C4),('60',0x80086E2C,0x800879C0,0x8021B75C),('61',0x800879C0,0x80088610,0x8021B9A8),('62',0x80088610,0x800896C4,0x8021B9D0),('63',0x800896C4,0x80089A0C,0x8021BB4C),('6C/6D',0x80089A0C,0x80089C38,0x8021BB74),('6E',0x80089C38,0x8008A58C,0x8021BB90),('74',0x8008A58C,0x8008ADC4,0x8021BC98),('75/90/9E',0x8008ADC4,0x8008C3EC,0x8021BD30),('76 (front)',0x8008C3EC,0x8008CB18,0x8021BD4C)]
major={x[3] for x in families if x[3]};roles=collections.defaultdict(list)
roles[0x800800A8].append('common action[35] @ 0x802140E8')
for r in reg:
 for kind,key in [('registry update','update'),('registry secondary/response','contact')]:
  a=int(r[key],16)
  if r['in_scope'] and 0x800800A8<=a<0x8008CB18:roles[a].append(kind+' selector '+r['selector'])
for t in tables:
 for e in t['function_entries']:
  a=int(e['target'],16)
  if not 0x800800A8<=a<0x8008CB18:continue
  kind='major' if int(t['address'],16) in major else 'action'
  roles[a].append(f"{kind}[{e['index']}] @ {e['entry_address'].upper().replace('0X','0x')}")
notes={
'fn_800800A8':'Common action 35: animation, target-relative movement and substage 0..12 effects.',
'fn_80080BF4':'Transform an offset, spawn an actor, install parent link and motion fields.',
'fn_80080DB4':'Conditional attached effect 0x128: position, flags and float configuration; exact C.',
'fn_80080E3C':'Kind-dependent actor/effect spawns, sound and links; shared by earlier actions.',
'fn_800811B0':'Target/terrain-relative motion thresholds choose the next state; earlier callers.',
'fn_80081FAC':'Substaged animation, rotation and movement sequence.',
'fn_8008269C':'Substaged rotation/movement with sound/effect calls.',
'fn_80082DB4':'Timed animation/motion continuation and state changes.',
'fn_80084890':'Conditional attached effect helper for controller 55.',
'fn_80085854':'Multi-substage effects, audio/light handles and context-record tests.',
'fn_8008626C':'Cleanup of controller-specific handles.',
'fn_80086730':'Effect spawning and event-trigger continuation.',
'fn_80087188':'Timed model/audio phases with stored audio/effect handles.',
'fn_8008845C':'Articulated model matrix/vector transform helper.',
'fn_800887C0':'Movement/rotation action with timer and substage transitions.',
'fn_80088BB4':'Movement/rotation action with interpolation and effects.',
'fn_8008908C':'Movement/rotation action continuation.',
'fn_80089408':'Timed movement action continuation.',
'fn_80089780':'Wrapped phase and trigonometric displacement.',
'fn_800898B4':'Wrapped phase and trigonometric displacement.',
'fn_80089A90':'Wrapped rotation and linked-state fade behavior.',
'fn_80089CA0':'Template, subtype, sound, effect and state initialization; exact C.',
'fn_80089DEC':'Linked actor state check and scalar fading; exact C.',
'fn_80089E98':'Substage 0..8 motion and spawned actor/effect sequence.',
'fn_8008A2D0':'Interpolation/fade continuation.',
'fn_8008A758':'Spawned actor links, proximity checks and context bit-grid state.',
'fn_8008AAA8':'Timed linked-model flags and map-bit updates.',
'fn_8008ABD0':'Timed linked-model flags and map-bit updates.',
'fn_8008ACEC':'Action dispatch followed by vector delta to linked transform; exact C.',
'fn_8008AD74':'Reset marker and major/action state after controller service call.',
'fn_8008ADC4':'75/90/9E update: time gating, gravity clamp and major dispatch.',
'fn_8008AF00':'Subtype-sensitive template/flags/health/float initialization; exact C.',
'fn_8008AF80':'Copy seven-entry static action array to stack and dispatch; kind-90 angle clamp.',
'fn_8008B094':'Discover tracked actor; set links/flags and initial position.',
'fn_8008B368':'Follow tracked actor position; transform offset and test timer.',
'fn_8008B444':'Coordinate linked-motion/contact helpers and action transitions.',
'fn_8008B6A8':'Validate/reset tracked actor, pose and kind-dependent state.',
'fn_8008B7C8':'Target-relative position/model transforms, angle clamp and terrain correction.',
'fn_8008BAA4':'Follow prospective actor/model, interpolate scale and transition.',
'fn_8008BC4C':'Ground/contact wait with vertical motion and substage change.',
'fn_8008BDBC':'Install linked actor, copied identifier and state.',
'fn_8008BE04':'Model matrix -> vector transform -> conditional effect 0x22C; exact C.',
'fn_8008BE94':'Rotate vector offset and add to input position; also used outside region.',
'fn_8008BF4C':'Matrix/length-based target-follow test and prospective link assignment.',
'fn_8008C05C':'Context-gated interpolation with substages.',
'fn_8008C204':'Contact/proximity queries coordinate prospective and tracked actor links.',
'fn_8008C3EC':'76 update: time/major dispatch and common template/physics service.',
'fn_8008C4E4':'76 response: health/contact/recoil flags, scale/angle and state changes.',
'fn_8008C7F8':'76 initializer: template/model scalar/health/vector/scale/state; exact C.',
'fn_8008C8BC':'Flag-gated action dispatch; exact C.',
'fn_8008C908':'Timed/trigonometric motion, gravity and terrain alignment; continues outside scope.'}
rows=[]
for x in f:
 fam=next(z for z in families if z[1]<=x['address']<z[2]);segment=next(z['unit'] for z in plan['segments'] if int(z['start'],16)<=x['address']<int(z['end'],16))
 rs=roles[x['address']]
 desc=notes.get(x['name'],'')
 if x['size']==4:desc='Empty callback/state slot (blr only).'
 elif x['size']==16:desc='State callback clears a flag bit; inspect retained instructions for exact field.'
 elif not desc:desc='Procedural actor callback/state body; table membership above is observed, asset identity unresolved.'
 rows.append(dict(function=x['name'],start=f"0x{x['address']:08X}",end=f"0x{x['end']:08X}",size=x['size'],proposed_unit=segment,family=fam[0],table_roles=rs,description=desc,direct_call_sites=x['calls'],indirect_sites=[hex(i['pc']) for i in x['instructions'] if i['instruction'] in ('blrl','bctrl')]))
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'Every original function is included once, in address order. Labels describe observed registry/table roles and reconstructed responsibilities; they are not recovered function names or applied symbol edits. State indices are decimal; registry selectors are hexadecimal. Major/action tables are initialized global arrays, except the local-copy action array at 0x801FDBE8.','', '| Function | End exclusive | Bytes | Family | Observed table/callback roles | Functional observation |','|---|---|---:|---|---|---|']
for r in rows:lines.append(f"| `{r['function']}` | `{r['end']}` | {r['size']} | {r['family']} | {'; '.join(r['table_roles']) or 'Direct-call helper/common action'} | {r['description']} |")
(SESSION/'function-map.md').write_text('\n'.join(lines)+'\n')
famrows=[]
for name,a,b,table in families:
 members=[x for x in f if a<=x['address']<b];select=[r for r in reg if a<=int(r['update'],16)<b]
 famrows.append(dict(family=name,start=f'0x{a:08X}',end=f'0x{b:08X}',functions=len(members),bytes=b-a,major_table=f'0x{table:08X}' if table else None,registry_entries=select))
(A/'controller-families.json').write_text(json.dumps(famrows,indent=2)+'\n')
# Direct calls spanning the proposed groups or scope. Indirect memberships are
# preserved separately; absence of direct edges does not establish file identity.
namegroup={r['function']:r['proposed_unit'] for r in rows};edges=[]
for x in g:
 for c in x['calls']:
  if x['name'] not in namegroup and c['target'] not in namegroup:continue
  source=namegroup.get(x['name'],x['unit']);target=namegroup.get(c['target'],byaddr.get(c['address'],{}).get('unit'))
  if source!=target:edges.append(dict(function=x['name'],pc=f"0x{c['pc']:08X}",target=c['target'],source_unit=source,target_unit=target,tail=c['tail']))
(A/'cross-boundary-calls.json').write_text(json.dumps(edges,indent=2)+'\n')
# Decode common-action entries and selected constant/table bytes directly.
dol=(ROOT/'out/P-GVJE/sys/main.dol').read_bytes();h=struct.unpack('>64I',dol[:256]);secs=[(h[i+18],h[i+36],h[i]) for i in range(18) if h[i+36]]
def mem(a,n):
 for base,size,off in secs:
  if base<=a and a+n<=base+size:return dol[off+a-base:off+a-base+n]
 raise ValueError(hex(a))
words=struct.unpack('>40I',mem(0x8021405C,160))
(A/'common-action-table.json').write_text(json.dumps([dict(index=i,entry_address=f'0x{0x8021405C+i*4:08X}',target=f'0x{w:08X}',function=byaddr.get(w,{}).get('name')) for i,w in enumerate(words)],indent=2)+'\n')
constants=[]
for a,n,purpose in [(0x801FD6A0,120,'controller 5D/5F initialized numeric rows'),(0x801FD718,8,'controller 5D/5F referenced numeric pair'),(0x801FDBE8,28,'75/90/9E local-copy action array'),(0x8021BBAC,124,'only first three words established as action table; remainder not a function array')]:
 b=mem(a,n);constants.append(dict(address=f'0x{a:08X}',size=n,purpose=purpose,hex=b.hex(),u32=[f'0x{x:08X}' for x in struct.unpack('>'+str(n//4)+'I',b)],f32=[v if math.isfinite(v) else str(v) for v in struct.unpack('>'+str(n//4)+'f',b)]))
(A/'selected-data.json').write_text(json.dumps(constants,indent=2)+'\n')
print(json.dumps(dict(functions=len(rows),families=len(famrows),stage_families=len(famrows[1:16]),stage_selectors=sum(len(r['registry_entries']) for r in famrows[1:16]),empty_functions=sum(x['size']==4 for x in f),flag_functions=sum(x['size']==16 for x in f),cross_boundary_direct_sites=len(edges),common_action34=hex(words[34]),common_action35=hex(words[35]))))
