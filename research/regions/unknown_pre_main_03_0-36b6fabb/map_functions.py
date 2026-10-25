"""Write a complete, explicitly reconstructed function map from binary evidence."""
from pathlib import Path
import json,collections
P=Path(__file__).resolve().parent;A=P/'artifacts'
fs=json.loads((A/'inventory.json').read_text()); tables=json.loads((A/'logical-tables.json').read_text())
registry=json.loads((A/'actor-registry.json').read_text()); callers=json.loads((A/'callers.json').read_text()); pointers=json.loads((A/'function-pointer-xrefs.json').read_text())
families=[(0x80060094,0x800600F4,'15 support tail'),(0x800600F4,0x800619F0,'16'),(0x800619F0,0x80065A98,'17 / D1'),(0x80065A98,0x80069AC8,'18 / 97'),(0x80069AC8,0x80069E1C,'1A'),(0x80069E1C,0x8006A7EC,'1B'),(0x8006A7EC,0x8006B690,'1C'),(0x8006B690,0x8006C1C4,'1D'),(0x8006C1C4,0x8006C754,'1E'),(0x8006C754,0x8006DAE8,'21 / 22 / 23; kind-indexed release support'),(0x8006DAE8,0x8006FD88,'24'),(0x8006FD88,0x80070094,'25 / 28 / 2B')]
notes={
'fn_80060094':'Ensure model-attached effect 0x105 at +0x834; set effect +0x98=2.5. Sole observed caller is preceding selector-15 action 8 at 0x8005FD8C.',
'fn_800600F4':'Copy frame value; suspension/height clamps; major dispatch; removal/contact-template service.',
'fn_80060250':'Subtype-dependent signed contact tests and major/action 3/0, 2/5 or 2/4 transitions; exact 156-byte C probe.',
'fn_800602EC':'Initializer selects subtype-dependent state/motion, contact template, health and orientation from saved vectors.',
'fn_80060510':'Dispatch action +0x91 through fixed four-entry table.',
'fn_80060AF8':'Dispatch substage +0x92 through fixed two-entry table.',
'fn_80060C7C':'Three +0x93 stages: animation, target/terrain calculations, angular flight, contact and effect 0x12E.',
'fn_80061020':'Dispatch response action +0x91 through ten-entry fixed table with shared entries.',
'fn_80061614':'Same 0x105 attachment/2.5 scalar operation as left-tail helper; local reaction callers.',
'fn_80061674':'Read model transform and configure/submit a local contact template.',
'fn_80061768':'Terminal actor/effect/event cleanup and removal flags.',
'fn_8006186C':'Derive normalized displacement orientation and wrapped actor angles; five local callers.',
'fn_800619F0':'Cache frame factor; gravity/bounds; major dispatch; linked-child cleanup or 15-template contact service.',
'fn_80061B7C':'Contact/health response; shares helper 0x80061C60 with later 18/97 controller.',
'fn_80061C60':'Shared contact feedback/context helper, called by 17 and 18/97 responses; ownership retained with earlier family.',
'fn_80061D7C':'Initialize contact/flags and seven linked actors from two seven-word parameter rows selected by kind.',
'fn_800627D4':'Six-substage linked-child state sequence, fade changes, effect emission and timed relocation.',
'fn_80062D14':'Staged actor action with linked effects, target-relative movement, templates and transitions.',
'fn_8006321C':'Related staged action using linked effects, motion, contact and state services.',
'fn_8006379C':'Staged action with transformed child spawning, sound and state changes.',
'fn_80063AB4':'Target-relative scalar/motion check followed by state transition.',
'fn_80063B2C':'Configure positioned effects using supplied float offsets and vector transform.',
'fn_80063C74':'Transform actor offset and spawn/configure another actor; terminal/action support.',
'fn_80063ED4':'Parent-relative child angle interpolation/wrapping; callback receives parent in r3 and child in r4.',
'fn_80064BAC':'Frame-scaled child rotation with angle bounds and parent-flag feedback; positive two-actor ABI evidence.',
'fn_80064F54':'Dispatch parent plus four linked child action arrays, clamp three frame-scaled timers; exact 324-byte C probe.',
'fn_80065098':'Reset response/feedback, update target state and branch on flag 0x08000000; exact 140-byte C probe.',
'fn_80065124':'Two-action terminal sequence: child states, positioned effects, child dispatch and periodic randomized effects.',
'fn_800657A4':'Dispatch major-6 action array.',
'fn_800658AC':'Stop/reset signed handle +0x9B4 unless sentinel -1.',
'fn_800658EC':'Scan same-kind actors at 0x1270 stride; target-distance competition and frame-scaled context feedback.',
'fn_80065A98':'18/97 update: cache frame factor, variant movement, linked transforms, major dispatch and template/cleanup paths.',
'fn_80065E50':'Contact/health response; kind-97 paths call shared earlier helper at three PCs.',
'fn_80065FFC':'Initialize linked actors, templates and kind-dependent state/animation.',
'fn_80066E50':'Linked motion/action stages with spawn, sound and state changes.',
'fn_800672E4':'Target/rotation action using shared helper, event/audio gates and effect emitter.',
'fn_800675E4':'Related linked motion action with angular interpolation and effect emitter.',
'fn_80067D0C':'Interpolate/reset parent angular state using frame factor.',
'fn_80067DD0':'Interpolate another angular/position scalar with bounds.',
'fn_80067EB8':'Transition and interpolate motion; uses shared orientation helper.',
'fn_80067FB8':'Reset local actor fields (32 bytes); excluded as primary compiler evidence.',
'fn_80067FD8':'Reset motion and request a selected actor state.',
'fn_80068020':'Four-phase timed emitter; nested randomized model effects 0x244/0x29C and conditional child spawn.',
'fn_80068610':'Apply interpolated angle/motion delta and wrap/clamp actor state.',
'fn_800686BC':'Height/gravity/hover behavior, kind-97 mode bits, frame factor and trigonometric position adjustment.',
'fn_800689F4':'Propagate parent transform/contact/motion among four linked actors.',
'fn_80068D0C':'Conditional sound/resource updates for linked-actor motion.',
'fn_80068E90':'Small local reset helper; no standalone compiler claim.',
'fn_80068EDC':'Trigonometric local transform/scalar update.',
'fn_80068FE4':'Context-gated scalar/motion update.',
'fn_80069034':'Target-distance gate and actor/context event query.',
'fn_8006915C':'Action dispatch, epsilon-based timer clamp, movement delta and attachment propagation; exact 192-byte C probe.',
'fn_8006921C':'Response/reset path with feedback and target-state changes.',
'fn_800692CC':'Two-action terminal sequence, context flags and multiple effect 0x126 allocations.',
'fn_800696E8':'Dispatch major-6 action array.',
'fn_800699C0':'Angular/motion update, wrapped angles and position-limited state transition; final 18/97 callback.',
'fn_80069AC8':'1A update: frame cache/suspension, fixed major dispatch, target-distance template gate and cleanup.',
'fn_80069BE0':'1A initializer: actor parameters, model flags and animation setup, advance major state.',
'fn_80069C60':'Five-substage animation/context-event handshake, target relation and sound, return to major 1.',
'fn_80069E1C':'1B update: gravity/bounce, countdown-gated templates, motion feedback, sound-handle cleanup.',
'fn_8006A0BC':'1B contact response and frame-scaled local motion feedback.',
'fn_8006A1A0':'1B initializer: local contact templates and actor parameters.',
'fn_8006A240':'1B action: staged frame-scaled movement and state transition.',
'fn_8006A41C':'1B response: player-like state/health gates and direction-dependent motion/state changes.',
'fn_8006A4D8':'1B terminal: effect helper and common removal service.',
'fn_8006A5D8':'Randomized positioned effect creation for 1B terminal sequence.',
'fn_8006A7EC':'1C update: suspension/height/motion, major dispatch, templates and cleanup.',
'fn_8006A980':'1C contact response selects reaction/terminal state.',
'fn_8006AA38':'1C initializer: flags, template, scalar and state transition.',
'fn_8006AAE8':'1C primary action dispatcher.',
'fn_8006AB20':'Small frame-scaled action scalar update.',
'fn_8006AB60':'Two-substage landing/contact/sound action with subtype-dependent next state.',
'fn_8006AC44':'Context-gated timer/position callback and state transition.',
'fn_8006ACC8':'1C response action dispatcher.',
'fn_8006AD00':'Common 1C response transition with all four state bytes.',
'fn_8006AD38':'Staged target-relative motion and feedback action.',
'fn_8006AF50':'Related staged target-relative movement/feedback action.',
'fn_8006B1D8':'Related position/timer/feedback action.',
'fn_8006B374':'1C terminal: random positioned effects and sound.',
'fn_8006B690':'1D update: scalar motion/gravity, major dispatch, removal/contact service.',
'fn_8006B878':'Contact reaction shared by selectors 1D/2E; context/contact flags condition velocity=8; exact 108-byte C probe.',
'fn_8006B8E4':'1D initializer: flags and two local contact/geometry templates.',
'fn_8006B994':'Staged event-gated translation/rotation, contact feedback and sound.',
'fn_8006BC38':'Related staged motion/contact action with shared target feedback.',
'fn_8006BEE0':'1D terminal: positioned effects, randomness and sound.',
'fn_8006C0B4':'Model-relative transformed positioned-effect helper.',
'fn_8006C1C4':'1E update: suspension/context gating, fixed six-entry major dispatch and contact/removal path.',
'fn_8006C284':'1E initializer: flags, local template, scalar setup and state transition.',
'fn_8006C2EC':'Three-substage target-region motion with trigonometric drift, transformed movement, three templates and feedback.',
'fn_8006C6E0':'Small direct state-byte reset callback (36 bytes); no primary compiler claim.',
'fn_8006C754':'Shared 21/22/23 update; kind/subtype-derived 0x70-stride contact-template addresses and fixed major dispatch.',
'fn_8006C8D8':'Initialize family template and linked child actor.',
'fn_8006CA28':'Timed trigonometric translation/rotation action and state transition.',
'fn_8006CCA4':'Copy five-entry static array locally; detach/transform link and invoke kind-0x1F release callback.',
'fn_8006CDBC':'Kind-indexed release callback 0; transform/model effect creation plus shared random effect helper.',
'fn_8006D00C':'Kind-indexed release callback 1; related positioned/model effect sequence.',
'fn_8006D254':'Kind-indexed release callback 2; related positioned/model effect sequence.',
'fn_8006D4AC':'Kind-indexed release callback 3; related positioned/model effect sequence.',
'fn_8006D6CC':'Kind-indexed release callback 4; related positioned/model effect sequence.',
'fn_8006D890':'Shared randomized positioned-effect helper for the five release callbacks.',
'fn_8006DAE8':'24 update: linked motion/attachment feedback, major dispatch, multi-link/audio/context cleanup.',
'fn_8006DE00':'24 initializer: copied spawn records, parent attachment, four linked parts, extra attachment and contact setup.',
'fn_8006E1C0':'24 main action: staged speed/contact/audio/events, vector movement and attached-object propagation.',
'fn_8006E61C':'24 terminal positioned effects and sound.',
'fn_8006E95C':'Staged linked motion/event helper with terrain probes and parent state transitions.',
'fn_8006EDB0':'24 input/context-controlled movement and sound, nested effect/link replacement, transformed offsets and state flags.',
'fn_8006F3B0':'Repeated model-attached effects in nested two-by-two loops, id-checked link replacement and cycling counters.',
'fn_8006F674':'Rotate a copied vector, add it to linked actor position and return Vec by value; exact 228-byte C probe with hidden result pointer.',
'fn_8006F758':'Oscillating angular motion with increasing phase rate and eventual position/reset.',
'fn_8006F880':'Randomized model effect and link/animation cleanup helper.',
'fn_8006FA2C':'Model/terrain probes and context gates for event/motion completion; calls 0x8006FCEC.',
'fn_8006FCEC':'Context flag/scalar cleanup and shared scene/control calls for selected completion mode.',
'fn_8006FD88':'Shared 25/28/2B update: context suspension, major dispatch, removal/contact service; exact 164-byte C probe.',
'fn_8006FE30':'25/28/2B initializer: flag and contact-template setup.',
'fn_8006FE90':'Parent-relative angular motion; kind-25 bone-relative position with frame-scaled gravity and height clamps.'}
rows=[];memberships=collections.defaultdict(list)
for t in tables:
 for e in t['function_entries']:
  memberships[e['function']].append(f'{t["role"]}[{e["index"]}] @ {e["entry_address"]}')
for f in fs:
 family=next(label for lo,hi,label in families if lo<=f['address']<hi)
 regroles=[f'{r["selector"]} '+('update' if int(r['update'],16)==f['address'] else 'response')+' @ '+r['address'] for r in registry if f['address'] in (int(r['update'],16),int(r['response'],16))]
 uses=regroles+memberships[f['name']]
 if f['size']==4:description='Empty callback: only blr; no independent compiler evidence.'
 else:
  description=notes.get(f['name'])
  if description is None:
   callees={c['target'] for c in f['calls']}
   if callees=={'fn_800FE8C0'} and f['size']<=56:
    args={}
    for ins in f['instructions']:
     import re
     m=re.match(r'li r([45]), (-?0x[0-9a-f]+)',ins['instruction'])
     if m:args[int(m[1])]=int(m[2],16)
    description='Small state transition callback (major '+str(args.get(4,'?'))+', action '+str(args.get(5,'?'))+'); no primary compiler claim.'
   else:
    services=[]
    for names,label in [({'fn_800E348C','fn_800E36CC'},'animation'),({'fn_800FE8C0','fn_800FE8D8'},'state transitions'),({'fn_800DD9A0','fn_800DDA94'},'contact templates'),({'fn_801C8CA8','fn_801C8C60','fn_801C8C84','fn_801C8D08'},'vector helpers'),({'fn_800C503C','fn_800C513C','fn_800C52FC'},'effects'),({'fn_800E93E8','fn_800E9408','fn_800E9358','fn_800E91BC','fn_800E9124'},'scalar/angle/target helpers'),({'fn_80129D10','fn_80129E1C','fn_8012A688','fn_80126AC0','fn_8012A7CC'},'audio/resource services'),({'fn_800FE808'},'movement'),({'fn_8019CE70','fn_800EA618'},'linked actor/resource services')]:
     if callees & names:services.append(label)
    role=memberships[f['name']][0].split(' @ ')[0] if memberships[f['name']] else family+' support'
    description=role+' callback with '+(', '.join(services) if services else 'direct actor-field arithmetic')+'. Semantic name beyond its observed state-table role remains unresolved.'
 in_calls=[f'{c["function"]}@0x{c["pc"]:08X}' for c in callers if c['target']==f['name']]
 out_calls=list(dict.fromkeys(c['target'] for c in f['calls']))
 assert uses or in_calls,(f['name'],'no witnessed entry')
 rows.append(dict(function=f['name'],start=f'0x{f["address"]:08X}',end=f'0x{f["end"]:08X}',bytes=f['size'],family=family,responsibility=description,memberships=uses,direct_callers=in_calls,callees=out_calls))
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'All 186 extents were checked against the original DOL. Responsibilities and family names are reconstructed; callback/table entries and PCs are observations. Empty callbacks are never compiler proof. Logical table slots are indexed in decimal. Full incoming calls, table PCs and outgoing calls are in `artifacts/annotated-function-map.json`, generated by this script.','', '| Function / start | End exclusive | Bytes | Registry family | Reconstructed responsibility / entry evidence |','|---|---|---:|---|---|']
for x in rows:
 ev='; '.join(x['memberships']) or 'direct: '+', '.join(x['direct_callers'])
 lines.append(f'| `{x["function"]}` / `{x["start"]}` | `{x["end"]}` | {x["bytes"]} | {x["family"]} | {x["responsibility"]} Entry: {ev}. |')
(P/'function-map.md').write_text('\n'.join(lines)+'\n')
fl=['# Observed registry families','', 'Selectors identify registry entries, not character/asset names or original files. The first row is only the scoped support tail. Kind +0x94, subtype +0x95 and registry selector +0x9A are distinct.','', '| Scoped family | Start | End | Functions | Bytes | Registry pair(s) |','|---|---|---|---:|---:|---|']
for lo,hi,label in families:
 ff=[f for f in fs if lo<=f['address']<hi];regs=[r['selector']+' @ '+r['address'] for r in registry if lo<=int(r['update'],16)<hi]
 fl.append(f'| {label} | `0x{lo:08X}` | `0x{hi:08X}` | {len(ff)} | {hi-lo} | '+('; '.join(regs) or '15 pair is preceding 0x8021D070')+' |')
(P/'families.md').write_text('\n'.join(fl)+'\n')
print(json.dumps(dict(functions=len(rows),families=len(families),functions_with_manual_or_empty_roles=sum(x['function'] in notes or x['bytes']==4 for x in rows))))
