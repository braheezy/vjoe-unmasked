"""Map every scoped function to evidenced callback ownership and operations.
Family extents are research groupings, not claims of original source files.
"""
from pathlib import Path
import json,collections,re
P=Path(__file__).resolve().parent;A=P/'artifacts'
fs=json.loads((A/'inventory.json').read_text());tables=json.loads((A/'logical-tables.json').read_text());regs=json.loads((A/'actor-registry.json').read_text());incoming=json.loads((A/'callers.json').read_text());plan=json.loads((P/'proposal.json').read_text())
families=[(0x80070094,0x800701FC,'26'),(0x800701FC,0x80070D30,'27'),(0x80070D30,0x80071218,'29'),(0x80071218,0x80071C04,'2A'),(0x80071C04,0x80071F08,'2C'),(0x80071F08,0x80073298,'2D/2F/BB/D6'),(0x80073298,0x800738B8,'2E'),(0x800738B8,0x80073DBC,'30/31'),(0x80073DBC,0x80074ACC,'32/43/98'),(0x80074ACC,0x80075034,'33/34'),(0x80075034,0x8007514C,'dormant array 0x80219FE0'),(0x8007514C,0x8007548C,'37/92'),(0x8007548C,0x800770D0,'38/39'),(0x800770D0,0x80077C68,'3A'),(0x80077C68,0x80078D74,'3B'),(0x80078D74,0x80079250,'3E'),(0x80079250,0x80079D0C,'3F/5C'),(0x80079D0C,0x8007ADC8,'42'),(0x8007ADC8,0x8007B4CC,'45'),(0x8007B4CC,0x8007B78C,'46'),(0x8007B78C,0x8007BA18,'47'),(0x8007BA18,0x8007BF54,'48/49'),(0x8007BF54,0x8007C8A4,'4A'),(0x8007C8A4,0x8007C9D8,'4B'),(0x8007C9D8,0x800800A8,'common actions 27..30 / effects')]
notes={
 'fn_800701EC':'Clear actor flags +0x8C to zero.',
 'fn_80070D30':'29 update: suspension/major-array dispatch, frozen path and common model/contact maintenance.',
 'fn_80071C04':'2C update: major dispatch, early-state template, frozen path and lifecycle maintenance.',
 'fn_8007306C':'Set high lifecycle bit 0x80000000 in actor +0x7A8.',
 'fn_800741FC':'Clear +0x830 and set +0x7A8 to one.',
 'fn_80074CE0':'Clear +0x830 and set +0x7A8 to one.',
 'fn_80074E34':'Enter major 3 if subtype bit 0x80 is clear.',
 'fn_80075098':'Dormant initializer helper: clear +0x830 and set +0x7A8 to one.',
 'fn_80077098':'Set high lifecycle bit 0x80000000 in actor +0x7A8.',
 'fn_80077C54':'Set high lifecycle bit 0x80000000 in actor +0x7A8.',
 'fn_80078D60':'Set high lifecycle bit 0x80000000 in actor +0x7A8.',
 'fn_80079468':'Clear actor marker byte +0x830.',
 'fn_80079C40':'Enter major/action zero and reset health-like +0xFAC to 10000.',
'fn_80070094':'26 update: context suspension, major-array dispatch, frozen path, negative lifecycle flag removal. Exact C.',
'fn_80070130':'26 initialize flags/contact template and advance major state.',
'fn_80070184':'Copy a grandparent-linked position through +0x1060 and add fixed height.',
'fn_800701FC':'27 update plus gravity/ground clamp, linked child cleanup and contact/model service.',
'fn_8007036C':'Copy local spawn records; create linked actor and child chain, install +0x1060/+0x1064... links and initialize pose.',
'fn_80070698':'27 multi-action/substage movement, angular changes, linked actor transforms and occupancy-dependent height.',
'fn_80070BA8':'Cache position then apply a randomized vector offset.',
'fn_80070C50':'List and target occupancy tests with signed-byte count; lower/raise actor height at frame-scaled rate. Exact 224-byte C.',
'fn_80070DC0':'29 initialize flags and a linked transform record through actor setup helpers.',
'fn_80070E1C':'29 trigger bits drive oscillatory angle substages, damping, counters and shared context flag reset.',
'fn_80071218':'2A update: major dispatch, linked child cleanup, conditional contact service and removal.',
'fn_80071304':'2A initializer creates parent/model and linked actors, sets flags and cached fields.',
'fn_8007152C':'2A coordinated motion: templates, linked actors/list peers, subtype/context gates, fade bytes, sound and angular reset.',
'fn_80071CC8':'2C initializer sets contact template, health-like halfword, flags and major state.',
'fn_80071D1C':'Run shared fall helper only when action byte +0x91 equals one.',
'fn_80071D48':'Substage fall helper and completion-dependent state/health reset.',
'fn_80071DC0':'2C terminal effect, sound, template and lifecycle state transition.',
'fn_80071E88':'Ground+80 clamp with accelerated downward movement and boolean completion. Research C candidate remains unmatched.',
'fn_80071F08':'2D/2F/BB/D6 update with context gate, frozen path, contact-template maintenance and removal.',
'fn_8007200C':'Contact flags route shared family to major states.',
'fn_80072094':'Initialize template, dimensions, fade, animation, child actor and state.',
'fn_800722A0':'2772-byte animated movement/contact handler: transformed offsets, slow-context effects, timed state limits and subtype/kind-specific contact patterns.',
'fn_80072D74':'Fade/death progression, effect release and terminal state selection.',
'fn_80073080':'Create randomized terminal effects around actor position, play sound, update context marker.',
'fn_80073298':'2E update: gravity/ground flags, major table, frozen path and contact templates.',
'fn_800733FC':'Initialize two contact templates, flags, timers, health and major state. Exact 148-byte C.',
'fn_80073494':'2E subtype/substage proximity and motion; context marker, sound and state changes.',
'fn_800736F0':'Spawn randomized breakup effects, sound and hide/terminal flags.',
'fn_800738B8':'30/31 major-dispatch update and ordinary contact/model maintenance.',
'fn_80073948':'30/31 flags, health and short-timer initialization.',
'fn_80073978':'30/31 subtype/substage switch: linked actor updates, opposite motion helpers and contact template.',
'fn_80073AE4':'Kind-dependent terminal-state and lifecycle flags.',
'fn_80073B94':'Staged movement in one direction with sound, wait count and terminal state.',
'fn_80073CA8':'Opposite-direction counterpart of 0x80073B94.',
'fn_80073DBC':'32/43/98 update: stage-context subtype gates, linked actor markers, health, model and contact service.',
'fn_80074114':'Reset flags and actor short counters for the 32/43/98 family.',
'fn_80074144':'Initializer invokes local flag helper and configures state/counters.',
'fn_80074210':'Enter major 2 on contact flag or tracked target relation except subtype 3.',
'fn_80074284':'Eight-substage target-relative movement and linked actor lifecycle; event/context completion.',
'fn_80074538':'Target-relative coordinate/motion helper for one direction.',
'fn_8007467C':'Opposite-direction coordinate/motion helper.',
'fn_800747C4':'Timed/link-controlled actor spawning and sound for one direction.',
'fn_80074948':'Opposite-direction actor spawning and sound counterpart.',
'fn_80074ACC':'33/34 update and tracked target action conditions, three contact templates and child cleanup.',
'fn_80074C10':'Initialize contact/health flags, optionally spawn linked actor for kinds 33/34 and advance major state.',
'fn_80074CF4':'Action/substage handling using math, attached effects and next-state transition.',
'fn_80074E68':'Copy three spawn records, emit effect 0x126, choose spawned actor by kind, alter stage-linked actors and enter terminal state.',
'fn_80075034':'Dormant major-like initializer with local flag helper, health, timer and state byte.',
'fn_800750AC':'Dormant action: kind +0x94 == 0x35 and signed contact +0x6EA > 0 select major state 3; consumer unresolved.',
'fn_80075118':'Dormant terminal callback: clear +0x8C flags and enter major/action zero; consumer unresolved.',
'fn_8007514C':'37/92 update, kind-dependent custom contact record service and model maintenance.',
'fn_80075218':'37/92 contact response operates on custom collision data and state.',
'fn_80075324':'Initialize custom contact/state fields without a call.',
'fn_8007534C':'Stage-code 0x04010000 gate: target/ground relation toggles context bit and sound.',
'fn_80075418':'Reset marker, clear custom collision and transition to initial state.',
'fn_8007548C':'38/39 gravity/context-gated major update, target-relative logic and contact templates.',
'fn_80075644':'38/39 collision response with shared hit service and state choices.',
'fn_80075760':'Initialize templates, model scaling, angles and family state.',
'fn_8007595C':'Dispatch two-entry action array by actor +0x91.',
'fn_80075994':'Staged orientation/trig adjustment and next state.',
'fn_80075B10':'Timer/orientation/context movement and next-state selection.',
'fn_80075C6C':'For kind 39 dispatch seven-entry action array; other kinds call shared 0x80075CB8.',
'fn_80075CB8':'Turn smoothing, angle wrap, multi-bounce terrain checks and contact query.',
'fn_80075F80':'Related bounce/turning action with sounds, target-relative position and contact queries.',
'fn_8007631C':'Terrain/model movement with sounds and contact query; same procedural actor layout.',
'fn_8007675C':'Turn smoothing and model/terrain movement variant.',
'fn_80076A7C':'Death/breakup: object interaction, randomized fragment effects, target relation and removal.',
'fn_800770D0':'3A update: frame copy, ground clamp, global pause gate, templates and lifecycle service.',
'fn_800771D0':'3A response: health/state conditions, scale interpolation, model transform and proximity.',
'fn_80077468':'3A initialize flags, contact template, model scalar, health, angle and state. Exact 144-byte C.',
'fn_800774F8':'Model transformation and orientation/trig helper.',
'fn_800775E4':'Set actor flag and dispatch an action table whose seven entries repeat one transition.',
'fn_80077654':'1496-byte terminal handler: copy initializer, five randomized fragment types, effect/target services and cleanup.',
'fn_80077C68':'3B update: gravity/ground state, major table, template and lifecycle management.',
'fn_80077E0C':'3B response routes collision flags to states.',
'fn_80077E7C':'3B initialize flags, templates, scalar, health and state.',
'fn_80077F1C':'Frame-scaled trig/orientation and state motion.',
'fn_8007805C':'Direct wrapper to 0x8007807C, preserving original argument interface.',
'fn_8007807C':'Substage terrain/model checks and contact query.',
'fn_80078220':'2840-byte terminal action emits several randomized fragment loops, two contact queries and marks removal.',
'fn_80078D74':'3E update: frame gravity, terrain clamp, major table and contact service.',
'fn_80078EF0':'3E initialize templates, pose cache, counters, flags and major state.',
'fn_80078F90':'Trig-based motion with cached position and angle/counter changes.',
'fn_80079134':'Vector distance/transform, sound and terminal effect creation.',
'fn_80079250':'3F/5C update: subtype gravity/contact, major dispatch, sound handle cleanup and removal.',
'fn_80079474':'3F/5C initialize contact templates, flags/health and major state.',
'fn_80079520':'Three-entry subtype dispatch to 0x80079558 or 0x800797E8.',
'fn_80079558':'Substage sound/handle gates and actor spawning.',
'fn_800797E8':'Timed sound/contact templates and local effect-offset helper.',
'fn_80079AE0':'Compute effect emission positions and invoke three helper variants.',
'fn_80079BB4':'Effect creation/configuration for supplied offset/variant.',
'fn_80079C7C':'Terminal effect/sound and actor release.',
'fn_80079D0C':'42 update with gravity/context gates, template, major dispatch and lifecycle service.',
'fn_80079E48':'Accumulate frame time and call hit service when signed contact halfword is nonzero.',
'fn_80079E90':'42 initialize contact/model/animation and state.',
'fn_80079F3C':'Single-entry action array dispatch.',
'fn_80079F74':'1596-byte context-dependent contact/template helper for variants 2..5; stack copies and dimension changes.',
'fn_8007A5B0':'Emit/configure effects for variant/attachment positions with randomized values.',
'fn_8007A898':'1096-byte animation/timer behavior; context-sensitive smoothing and four-way contact/effect calls.',
'fn_8007AD08':'Terminal effect/object event, sound and lifecycle service.',
'fn_8007ADA8':'Animation-update wrapper retained as table callback.',
'fn_8007ADC8':'45 update: subtype-indexed context bits, alternate attached effects and trig-based byte colors, collision service.',
'fn_8007B114':'45 initialize custom collision and two model-attached effects.',
'fn_8007B278':'Compute a frame/phase value from game-context counters.',
'fn_8007B368':'Release custom collision, set subtype context bit, sound, timer and terminal state.',
'fn_8007B4CC':'46 update caches frame factor at 0x8033811C and applies custom collision service.',
'fn_8007B598':'Initialize custom collision and advance state.',
'fn_8007B5E8':'46 context-driven removal and motion/fade substages; collision release and camera-like event call.',
'fn_8007B78C':'47 update caches frame factor at 0x80338120 and applies custom collision service.',
'fn_8007B858':'Initialize custom collision, flags and major state.',
'fn_8007B8B4':'47 motion/fade substages with sound, custom collision release and removal.',
'fn_8007BA18':'48/49 update and kind-dependent contact templates.',
'fn_8007BB24':'Contact and absolute target delta <=150.0 gate; decrement signed halfword by 101 and choose state. Exact 152-byte C.',
'fn_8007BBBC':'Initialize scalar/health/flags and advance major state.',
'fn_8007BC10':'Kind-48 context-triggered shake/rotation substages, randomized coordinate offsets and event bits.',
'fn_8007BEF0':'Set lifecycle/event flags then transition.',
'fn_8007BF54':'4A gravity/terrain update with template/state and contact services.',
'fn_8007C084':'4A contact response calls hit service or state selection.',
'fn_8007C0DC':'Initialize fields/flags and major state.',
'fn_8007C104':'Terrain-triggered bounce progression using model matrix and decaying vertical motion.',
'fn_8007C23C':'1636-byte target-direction breakup/fragment loops, optional child spawn and terminal cleanup.',
'fn_8007C8A4':'4B major dispatch, cached frame factor 0x80338124 and custom collision service.',
'fn_8007C958':'4B custom collision initialization and advance major state.',
'fn_8007C9D8':'Create two 0x22C model/joint effects and configure flags, signed halfword and float parameters. Exact 184-byte C.',
'fn_8007CA90':'Related two-effect configuration plus actor marker/control flag reset; used by following actions and right neighbor.',
'fn_8007CB6C':'Common action-27 substage 0: animation and target-relative approach/state transition.',
'fn_8007CD2C':'Common action-27 substage 1: animation/motion transition variant.',
'fn_8007CF28':'Common action-27 substage 2: animation, contact/motion and shared action decisions.',
'fn_8007D264':'Common action-27 substage 3: animation, target-relative movement and shared action decisions.',
'fn_8007D540':'Common action-27 substage 4: animation/turn/motion sequence.',
'fn_8007D6D8':'Common action-27 substage 5: animation and target/motion decision helper.',
'fn_8007D898':'Common action-27 substage 6: fall-through animation setup, timer/distance gate, frame-scaled movement. Exact 252-byte C.',
'fn_8007D994':'Common action-27 substage 7: animation and timed movement/state progression.',
'fn_8007DC48':'Common action-27 substage 8: animated motion, sound/effects and state decision.',
'fn_8007DFB4':'Common action 27: target-height/context gates, absolute distance and mode for nine-entry +0x92 substage dispatch.',
'fn_8007E134':'Common action-28 support variant: +0x93 animation stages, kind-specific pose/effects and combo-state completion.',
'fn_8007E588':'Common action-28 support variant with animation, transformed projectiles/effects and completion.',
'fn_8007E8DC':'Common action-28 support variant with related animation/effects sequence.',
'fn_8007EC30':'Common action-28 support variant with related animation/effects and combo-state completion.',
'fn_8007EFF8':'Common action 28: +0x92 staged animation, effect link cleanup and branch to four +0x93 variant handlers.',
'fn_8007F4C8':'Common action 29: large staged animation/motion, context/variant gates, paired effect links and frame-specific spawned effects.',
'fn_8007FE48':'Common action 30: six-substage animation sequence, countdown repeats, kind-dependent control flags and state transition.'}
membership=collections.defaultdict(list)
for t in tables:
 for e in t['function_entries']:membership[e['function']].append(f'{t["role"]}[{e["index"]}] @ {e["entry_address"]}')
for r in regs:
 for key in ('update','response'):
  addr=int(r[key],16)
  f=next((f for f in fs if f['address']==addr),None)
  if f:membership[f['name']].append(f'registry {r["selector"]} {key} @ {r["address"]}')
rows=[]
for f in fs:
 family=next(role for lo,hi,role in families if lo<=f['address']<hi)
 segment=next(s['unit'] for s in plan['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
 desc=notes.get(f['name'])
 if not desc:
  if f['size']==4:desc='Empty blr callback; not compiler evidence.'
  elif f['size']<=40 and any(c['target']=='fn_800FE8C0' for c in f['calls']):desc='Fixed state transition callback.'
  elif not f['calls']:desc='Local flag/field callback; exact stores retained in operation survey.'
  else:desc='Procedural family callback/helper; operation survey retains every comparison, direct call and non-stack store.'
 calls=list(dict.fromkeys(c['target'] for c in f['calls']))
 rows.append(dict(function=f['name'],start=f'0x{f["address"]:08X}',end=f'0x{f["end"]:08X}',bytes=f['size'],proposed_unit=segment,family=family,membership=membership[f['name']],observation=desc,callees=calls,direct_callers=[dict(function=c['function'],pc=f'0x{c["pc"]:08X}') for c in incoming if c['target']==f['name']]))
assert len(rows)==220 and all(r['membership'] or r['direct_callers'] for r in rows),[r['function'] for r in rows if not r['membership'] and not r['direct_callers']]
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'All ranges are start-inclusive/end-exclusive. Registry labels are hex selectors; common action indices are decimal. These are observed callback roles and reconstructed responsibilities, not recovered source filenames. The generated operation survey preserves stores, comparisons, constants and call PCs for every function.','', '| Function | End | Bytes | Family | Positive membership / caller | Observed responsibility |','|---|---|---:|---|---|---|']
for r in rows:
 evidence='; '.join(r['membership']) or 'direct helper: '+', '.join(f'{c["function"]} @ {c["pc"]}' for c in r['direct_callers'])
 lines.append(f'| `{r["function"]}` | `{r["end"]}` | {r["bytes"]} | {r["family"]} | {evidence} | {r["observation"]} |')
(P/'function-map.md').write_text('\n'.join(lines)+'\n')
family_rows=[]
for lo,hi,role in families:
 members=[f for f in fs if lo<=f['address']<hi];reg=[r for r in regs if lo<=int(r['update'],16)<hi];updaters=list(dict.fromkeys(r['update'] for r in reg));maj=[t['address'] for t in tables if t['role']==role+' major' or (role.startswith('dormant') and t['address']=='0x80219FE0')]
 family_rows.append(dict(family=role,start=f'0x{lo:08X}',end=f'0x{hi:08X}',functions=len(members),bytes=hi-lo,registry_selectors=[r['selector'] for r in reg],updates=updaters,registry_pairs=[r['address'] for r in reg],major_tables=maj))
(A/'controller-families.json').write_text(json.dumps(family_rows,indent=2)+'\n')
lines=['# Internal family map','', 'Evidence groupings only; the application plan intentionally uses two coarse text units. All selector labels are hexadecimal, common action indices decimal.','', '| Family | Text range | Functions | Bytes | Registry pairs | Major table |','|---|---|---:|---:|---|---|']
for f in family_rows:lines.append(f'| {f["family"]} | `{f["start"]}..{f["end"]}` | {f["functions"]} | {f["bytes"]} | '+', '.join(f['registry_pairs'])+' | '+', '.join(f['major_tables'])+' |')
(P/'families.md').write_text('\n'.join(lines)+'\n')
print('Mapped',len(rows),'functions;',sum(f['size']==4 for f in fs),'empty callbacks; internal families',len(family_rows))
