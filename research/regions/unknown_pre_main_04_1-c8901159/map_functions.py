"""Generate complete scoped ownership/table/function map from original evidence."""
from pathlib import Path
import json,collections
S=Path(__file__).resolve().parent; A=S/'artifacts'
f=json.loads((A/'inventory.json').read_text());g=json.loads((A/'call-graph.json').read_text())
tables=json.loads((A/'referenced-tables.json').read_text());registry=json.loads((A/'actor-registry.json').read_text())
# Families are reconstructed callback/registry memberships, not historical files.
families=[
 ('76 tail',0x8008CB18,0x8008DEA0,0x8021BD4C,'Staged motion, ground/action dispatch, trigonometric movement and terminal response.'),
 ('77',0x8008DEA0,0x8008E1DC,0x8021BE6C,'Context-triggered linked-actor terminal sequence and effects.'),
 ('78',0x8008E1DC,0x8008E504,0x8021BE88,'Timed movement/effects and cycling bit selection.'),
 ('79',0x8008E504,0x8008E820,0x8021BEA4,'Scripted translation, randomized rotation and angular clamp.'),
 ('7A',0x8008E820,0x8008E924,0x8021BF30,'Contact timer gates two template registrations.'),
 ('7B',0x8008E924,0x80090180,0x8021C058,'Linked actor initialization, cyclic rotation, breakup effects and model offsets.'),
 ('7D',0x80090180,0x80090938,0x8021C0E4,'Subtype-dependent linked actor spawn, contact/health and fragment cleanup.'),
 ('7E',0x80090938,0x80093534,0x8021C100,'Animation, gravity/bounce, linked motion, responses and attached effect.'),
 ('7F',0x80093534,0x80093E44,0x8021C2D0,'Contact/health, aiming/interpolation, spawning and terminal effects.'),
 ('80',0x80093E44,0x800944DC,0x8021C3D4,'Gravity/bounce, contact displacement and staged return motion.'),
 ('82',0x800944DC,0x80094A4C,0x8021C454,'Model-bound timed interpolation and effect position updates.'),
 ('84/DE/DF/E2/E3/E6/E7/E8',0x80094A4C,0x80094D90,0x8021C470,'Shared animation controller with linked child/model setup.'),
 ('85',0x80094D90,0x80094F44,0x8021C48C,'Compact animation controller and state transitions.'),
 ('86',0x80094F44,0x8009594C,0x8021C4E0,'Cyclic swept geometry, two allocations, 32-vector history, audio/effects.'),
 ('88',0x8009594C,0x800960C8,0x8021C4FC,'Subtype flags/contact state and randomized terminal visual sequence.'),
 ('89',0x800960C8,0x800976D0,0x8021C6A8,'Three linked child sequences, common-result test, outcomes and spawned actors.'),
 ('8A/A6/B7',0x800976D0,0x800986C4,0x8021C7B8,'Target/context-dependent vertical/sideways motion, audio, bounds and effects.'),
 ('8B',0x800986C4,0x80098A4C,0x8021C7D4,'Linked alpha fade, timed visibility/flag changes and removal.'),
 ('8D',0x80098A4C,0x800995CC,0x8021C7F8,'Gravity, contact/health response, staged bounce/scale and death effects.'),
 ('8E',0x800995CC,0x800998E0,0x8021C8C4,'Model/vector initialization and target-relative transform/contact.'),
 ('8F + shared 90 response',0x800998E0,0x80099F94,0x8021C918,'Linked geometry lowering, timed hold and raising; shared contact flag response.'),
 ('91/96/B9 front',0x80099F94,0x8009A538,0x8021C944,'Contact/health, subtype initialization, attached effects and out-of-range actions.')]
roles={
'8008CB18':'Substage 0..3 randomized motion/velocity, transform, scaling and state transition.',
'8008CF78':'Gravity/ground clamp, flags and seven-entry action dispatch.',
'8008D074':'Three-substage lateral acceleration plus wrapped-angle oscillatory motion.',
'8008D2B8':'Jump/ground state and flag-dependent oscillatory position update.',
'8008D478':'Variant of staged lateral acceleration and oscillatory motion.',
'8008D6FC':'Variant of staged lateral acceleration and oscillatory motion.',
'8008D980':'Shared-target-relative direction, launch, motion and landing transition.',
'8008DA90':'Staged motion/angle adjustment and transition.',
'8008DC48':'Two-substage acceleration with flag-dependent deceleration; exact C.',
'8008DD18':'Terminal effect or allocated-fragment sequence with deferred cleanup.',
'8008DEA0':'Major-state dispatch and signed removal test.',
'8008DEFC':'Actor/context flag initialization and state transition.',
'8008DF48':'Fixed position assignment and context-triggered terminal state.',
'8008DFA0':'Detach linked transform, then fragment/effect/sound cleanup sequence.',
'8008E1DC':'Suspension/actor gates, major dispatch, removal and physics/contact service; exact C.',
'8008E294':'Common actor setup, bit mask and increment major state.',
'8008E2EC':'Action-switch movement/effects, frame modulo five and rotating bitmap selection.',
'8008E4B4':'Response/reset, clear active byte and transition.',
'8008E504':'Suspension/actor gates, major dispatch and physics/contact service.',
'8008E5BC':'Common actor setup and increment major state.',
'8008E608':'Action-switch translation, signed random-byte rotation and angle clamp.',
'8008E7D0':'Response/reset, clear active byte and transition.',
'8008E820':'Major dispatch; contact sets timer 60; timer expiry registers two templates.',
'8008E8E0':'Mask actor flags, set major state and clear activity byte.',
'8008E924':'Suspend/major dispatch; dispose linked resource on removal, contact service otherwise.',
'8008E9DC':'Contact-gated health service.',
'8008EA0C':'Spawn linked actor 0xB8, initialize vectors/link/health and subtype-derived timer.',
'8008EB8C':'Five-action timed cyclic angular motion and template registration.',
'8008EDF4':'Select response state and check signed health for terminal transition.',
'8008EE4C':'4528-byte model/linked-position breakup: randomized fragments/effects 0x28E..0x294 and removal.',
'80090000':'Model matrix lookup, context-indexed signed offset and flag/position changes.',
'800900E8':'Transform model offset, allocate effect 0x12A and configure flags/float field.',
'80090180':'Suspension/major dispatcher with removal service.',
'80090218':'Contact damage and signed health terminal transition.',
'80090270':'Spawn subtype-selected child 0x9C/0x9D; configure motion, flags and parent link.',
'80090458':'Register two contact templates on linked actor.',
'8009049C':'Select major 1/action 0 on linked actor.',
'800904C4':'Model-relative randomized effects 0x2E9..0x2EC, then parent/child flag cleanup.',
'80090938':'Frame copy, suspension and floor bounds; state dispatch; attached-effect cleanup; scaled contact template.',
'80090AE8':'Contact/health response, timed scale pulse, effect lifetime and response-state selection.',
'80090E94':'Subtype-dependent flags, animation/templates, scale and initial state.',
'80091098':'Gravity/terminal-speed and ground clamp, clear flag, animation tick; unmatched probe retained.',
'8009115C':'Four-substage launch, scale growth, rebound series and ground/state transition.',
'80091590':'Timed animation and linked transform setup with state completion.',
'80091810':'Timed animation/linked transform variant and state completion.',
'80091C40':'Gravity/ground clamp, secondary action dispatch and scale recovery.',
'80091D80':'Linked detach/pose, effect creation and staged ground bounces.',
'800921E0':'Linked detach/pose and bounce sequence variant.',
'800925B0':'Linked detach/pose and bounce sequence variant.',
'800929A8':'Linked detach/pose and bounce sequence variant.',
'80092DA0':'Linked detach/pose and bounce sequence variant.',
'80093170':'Detach linked actor, dispose effect, select terminal effect/fragment path and cleanup.',
'8009348C':'Allocate model-bound effect 0x104; subtype-dependent scalar, flags and stored link; exact C.',
'80093534':'Suspension/major dispatch, contact template submission and physics/contact; exact C.',
'800935FC':'Contact/health response with sound and state selection.',
'80093690':'Common setup, flag masks and template initialization.',
'80093714':'Target-related direction/interpolation and state transition.',
'800938E0':'Substage delay/randomization, rotation update and local spawning helper.',
'80093A64':'Effect/audio and transformed child spawn with movement/state configuration.',
'80093CE8':'Reset/response service and transition.',
'80093D44':'Action-gated terminal effects/sound and common cleanup.',
'80093E44':'Context flag/gravity/bounce/floor update, major dispatch and contact template.',
'80094050':'Contact displacement/motion and state transitions.',
'80094158':'Actor/template/health initialization.',
'800941DC':'Action-specific update and staged motion helper.',
'80094254':'Response/health state, movement flags and transitions.',
'800943C4':'Three-substage movement decay and return to major 1.',
'800944DC':'Suspension/state update, interpolation helper, effect cleanup and template service.',
'800945C0':'Initialize template/effect link and timing/angle fields.',
'800946B8':'Response/transition and effect-position helper.',
'80094784':'Timed linked effect position/flags and matrix interpolation.',
'80094978':'Matrix-transformed effect allocation/configuration helper.',
'80094A4C':'Shared-selector animation/state dispatcher, two update services and contact.',
'80094B24':'Initialize animation and three linked child/model pointers.',
'80094D90':'Animation/state dispatcher and contact/update services.',
'80094E48':'Initialize animation/resource fields and increment major state.',
'80094F44':'Suspension/dispatch, two linked geometry frees on removal, physics/contact otherwise.',
'80095010':'Initialize contact template/timing and allocate two geometry objects.',
'800950B4':'2120-byte cyclic transformed sweep: 32-point history, geometry submissions, audio and linked effects.',
'800958FC':'Reset response and transition.',
'8009594C':'Frame/freeze/major dispatcher, contact template and actor update.',
'80095A4C':'Contact-gated response state transition.',
'80095A80':'Subtype-dependent initialization of flags, scale/color and health.',
'80095BE4':'Context/contact-conditioned activity/angle/flag changes.',
'80095CC4':'State transition and linked flag update.',
'80095CFC':'Randomized terminal effect sequence and actor removal.',
'800960C8':'Major dispatch, three child disposals, sound cleanup and contact service.',
'800961D4':'Initialize three linked actors, flags, effect link and controller state.',
'80096408':'Action dispatch and timed/flag/effect updates.',
'80096530':'Reset response and common child-sequence initiation.',
'80096594':'Signed sound selector conversion, positioned sound setup/gate and child completion helper; exact C.',
'8009661C':'Sequence substages, child result state, timers and outcome-handler calls.',
'8009681C':'Outcome dispatch, table-selected event descriptors, rewards/effects and actor-7E spawning.',
'80096C0C':'Substage timer/state transition helper.',
'80096CD8':'Outcome/timeout/audio state sequence.',
'80096E88':'Initialize/advance three child sequences and controller flags; externally called.',
'80096F4C':'Wait for all three child actions 5, compare result, stop audio and select next state.',
'80097028':'Check common result, clear three selected child entries and emit feedback.',
'800970B0':'Transform each of three child positions and emit effect 0x128; externally called.',
'80097204':'Randomized transformed effect and angular/flag setup.',
'8009752C':'Three child indexed signed-byte result loads and equality test; typed-table compiler probe.',
'800975D8':'Spawn actor selector 0x7E with supplied position/velocities and parent/state links.',
'800976D0':'Major dispatch, linked resource/audio cleanup, template and contact.',
'800977B8':'Contact/health response and state selection.',
'8009783C':'Template/child setup, movement bounds, scale and major state.',
'800979A4':'2864-byte target/context-dependent motion: three sound modes, bound clamps, impacts/effects and geometry movement.',
'800984D4':'Response/reset and state transition.',
'8009851C':'Terminal effects, positional cleanup and common removal.',
'800986C4':'Major dispatch and signed removal test.',
'80098720':'Initialize linked alpha/flags and select major/action state.',
'800987A0':'Common timed visibility/bitmap/flag manipulation with substage byte.',
'80098880':'Linked alpha decay, activity/removal flags and state transition.',
'80098984':'Companion linked alpha/activity update.',
'80098A4C':'Frame/freeze/gravity/ground update, major dispatch and contact template.',
'80098BD8':'Contact/health response, attached model effect and hit reaction.',
'80098E14':'Flags/template/model scalar/health/scale initialization.',
'80098EF8':'1032-byte staged launch, scale recovery and repeated bounces.',
'80099300':'Clear motion flags and select state.',
'80099354':'Terminal fragment/effect selection and cleanup.',
'80099590':'Select major 1/action 0.',
'800995CC':'Suspension/major dispatcher, removal and physics/contact service.',
'80099684':'Common actor initialization and zeroed motion vector fields.',
'80099700':'Target-relative transformed contact template.',
'80099874':'Response/reset and transition.',
'800998E0':'Suspension/major dispatcher, linked disposal, state/subtype-gated template and contact; exact C.',
'800999D0':'Shared 8F/90 contact response derives actor flag from contact record flags.',
'80099A28':'Spawn child 0xC0, initialize flags and save starting position.',
'80099AE8':'Three-substage lower, rotate/wait and transition; move linked geometry.',
'80099C78':'Timed visibility hold and state selection on linked geometry.',
'80099D34':'Three-substage raise, rotate/wait and transition; move linked geometry.',
'80099F04':'Response reset, contact flags, sound and alternate action transition.',
'80099F94':'Frame/visibility-effect maintenance, freeze/major dispatch and selector-specific cleanup.',
'8009A108':'Contact/health response, saved-state restoration, effects/sound and removal.',
'8009A240':'Allocate attached effect 0x105; link, randomized invocation and scalar/flag setup.',
'8009A2F0':'Subtype/context-dependent health, templates, model scalar, effect and initial action.',
'8009A450':'Variant selects attached effect 0x11C/0x11F with conditional scalar fields; exact C.',
'8009A500':'Dispatch action table whose ten entries all lie beyond the supplied right edge.'}
roles.update({
'80091060':'Dispatch four-entry action table 0x8021C11C.',
'80093CB0':'Dispatch two-entry action table 0x8021C2EC.',
'80098768':'Dispatch two-entry action table 0x8021C7F0.',
'80098EBC':'Dispatch two-entry action table 0x8021C814.',
'80099ECC':'Dispatch four-entry action table 0x8021C934.',
'80094CFC':'Forward actor to animation tick 0x800E36CC; full ABI unresolved.',
'80094D70':'Forward actor to animation tick 0x800E36CC; full ABI unresolved.',
'80094EB0':'Forward actor to animation tick 0x800E36CC; full ABI unresolved.',
'80094F24':'Forward actor to animation tick 0x800E36CC; full ABI unresolved.',
'80094D1C':'Clear activity byte +0x830 and select major 1/action 0.',
'80094ED0':'Clear activity byte +0x830 and select major 1/action 0.',
'80094D4C':'Forward actor to local activity reset 0x80094D1C.',
'80094F00':'Forward actor to local activity reset 0x80094ED0.',
'80096068':'Select major 1/action 0.',
'800960A0':'Select major 1/action 0.',
'800998BC':'Forward actor to local response/reset 0x80099874.'})
roles={f'fn_{k}':v for k,v in roles.items()}
membership=collections.defaultdict(list)
for t in tables:
 for e in t['function_entries']:
  membership[e['function']].append(f"{t['address']}[{e['index']}] @ {e['entry_address']}")
for r in registry:
 for key in ['update','contact']:
  n=r.get(key+'_function')
  if n:membership[n].append(f"registry {r['selector']} {key} @ {r['address']}")
# Reference-only family map keeps original extents independent from proposed names.
family_rows=[]
for label,a,b,t,desc in families:
 fs=[x for x in f if a<=x['address']<b]
 assert fs and fs[0]['address']==a and fs[-1]['end']==b
 family_rows.append(dict(label=label,start=f'0x{a:08X}',end=f'0x{b:08X}',functions=len(fs),bytes=b-a,major_table=f'0x{t:08X}',observed_responsibility=desc))
(A/'families.json').write_text(json.dumps(family_rows,indent=2)+'\n')
plan=json.loads((S/'proposal.json').read_text());rows=[]
for x in f:
 family=next(r for r in family_rows if int(r['start'],16)<=x['address']<int(r['end'],16))
 seg=next(r for r in plan['segments'] if int(r['start'],16)<=x['address']<int(r['end'],16))
 ins=[i['instruction'] for i in x['instructions']]
 role=roles.get(x['name'])
 if ins==['blr']:role='Empty callback (blr); ABI and original callback name unrecovered.'
 if role is None and x['size']<=16:role='Short field/flag callback: '+ '; '.join(ins)
 if role is None:role='Callback/helper in evidenced family; detailed semantics unresolved.'
 rows.append(dict(function=x['name'],start=f"0x{x['address']:08X}",end=f"0x{x['end']:08X}",size=x['size'],unit=seg['unit'],family=family['label'],membership=membership[x['name']],role=role,callees=list(dict.fromkeys(c['target'] for c in x['calls']))))
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
with (S/'function-map.md').open('w') as o:
 o.write('# Complete function map\n\nAll 209 original extents; end addresses are exclusive. Roles are reconstructed observations, never recovered function names. Table slots are literal pointer values verified against the DOL; registry contact denotes the second callback operationally. Every function keeps its current canonical symbol.\n\n| Function/start | End | Bytes | Family | Observed role | Static membership | Direct callees |\n|---|---|---:|---|---|---|---|\n')
 for r in rows:
  o.write(f"| `{r['function']}` | `{r['end']}` | {r['size']} | {r['family']} | {r['role']} | {'; '.join(r['membership']) or 'Direct-call helper; no static pointer entry found'} | {', '.join(r['callees']) or '—'} |\n")
with (S/'families.md').open('w') as o:
 o.write('# Observed controller families\n\nThese subdivisions explain all functions but are not proposed original source files. Hexadecimal selector labels follow static registry/state membership; missing selectors are handled elsewhere.\n\n| Family | Start | End | Functions | Bytes | Major table | Responsibility |\n|---|---|---|---:|---:|---|---|\n')
 for r in family_rows:o.write(f"| {r['label']} | `{r['start']}` | `{r['end']}` | {r['functions']} | {r['bytes']} | `{r['major_table']}` | {r['observed_responsibility']} |\n")
# Preserve actual call PCs for inter-unit and external relationships.
def owner(a):
 return next((s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16)),None)
edges=[]
for x in g:
 for c in x['calls']:
  a,b=owner(x['address']),owner(c['address'])
  if (a or b) and a!=b:edges.append(dict(caller=x['name'],caller_unit=a or x['unit'],pc=f"0x{c['pc']:08X}",target=c['target'],target_unit=b or 'external',target_address=f"0x{c['address']:08X}"))
(A/'cross-boundary-calls.json').write_text(json.dumps(edges,indent=2)+'\n')
print(json.dumps(dict(functions=len(rows),families=len(family_rows),unresolved_full_roles=[r['function'] for r in rows if r['role'].startswith('Callback/helper')],segments=[dict(unit=s['unit'],functions=sum(r['unit']==s['unit'] for r in rows),bytes=int(s['end'],16)-int(s['start'],16)) for s in plan['segments']])))
