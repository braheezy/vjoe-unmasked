"""Reconstructed responsibilities and text-only proposal; no canonical mutations."""
from pathlib import Path
import json,collections
S=Path(__file__).resolve().parent
A=S/'artifacts'
functions=json.loads((A/'inventory.json').read_text())
graph=json.loads((A/'call-graph.json').read_text())
tables=json.loads((A/'referenced-tables.json').read_text())
registry=json.loads((A/'actor-registry.json').read_text())
probes=json.loads((S/'compiler-probes.json').read_text())
segments=[
 dict(unit='game/actor_controllers_91_tail_9f',start='0x8009A538',end='0x8009F0F8',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8009D34C',evidence=[
 '0x8009D34C: exact 180-byte contact/damage/state-routing C probe; corroborating 0x8009D08C (244), 0x8009E59C (228), and 0x8009CDC4 (72), all ProDG 3.9.3 -c -O3.',
 '0x8021C944/0x8021C960 link 0x8009A538..0x8009CE80 to the existing 91/96/B9 front; registry pairs at 0x8021D468, 0x8021D490 and 0x8021D4C0 identify subsequent 94/E5, aliased 99 and 9F callbacks.',
 'Large procedural handlers inspected at 0x8009B300 (1592), 0x8009AE8C (1140), 0x8009DA7C (1772), and 0x8009EAC4 (484). Their motion/contact/attachment states and static arrays support game-C compatibility.'
 ],reason='Recommend 59 actor-controller functions for independent ProDG C admission review. This reconstructed aggregate includes the 91/96/B9 tail plus four smaller families and aliases; it does not claim an original file. The left edge continues an existing controller; 0x8009F0F8 starts shared spawning services. Next recover resource/placement identities and complete contact/attachment types; retain existing front ownership and history.'),
 dict(unit='game/actor_lifecycle_combat_support',start='0x8009F0F8',end='0x800A4344',category='game_c',confidence='high',factory_ready=True,probe_function='fn_800A270C',evidence=[
 '0x800A270C: exact 428-byte contact-derived damage calculation with integer scaling, actor/context modifiers, contact loop, health/counters and target notification; ProDG 3.9.3 -c -O3.',
 '0x8009F844 (96 bytes) and 0x800A1D10 (156 bytes) independently match complete pool lookup and nearest eligible linked-actor search, including float callee/literal relocation.',
 '0x8009F984/0x8009FB28 iterate 0x1270-stride records from context+0x04 and dispatch the global two-word registry 0x8021CFC8. 0x8009F3C4 has 507 direct call sites across 200 functions; 0x800A402C has 90 across 89.',
 'Large shared bodies at 0x800A29A8 (1904), 0x800A3350 (1352), 0x800A0DB0 (1000) and 0x800A1240 (736) implement contact reactions, target-health display, effects and actor selection; callback at 0x800A22D0 is passed explicitly, not loaded from a vtable.'
 ],reason='Recommend all 78 functions as game-C-compatible actor engine services. Exact combat, lookup and float-search probes plus whole-service survey justify admission. The responsibility boundary is shared services versus registered controllers; original source files remain unknown. Next reconcile spawn mixed GPR/FPR ABI, EM/OM/ESP layouts, filter arrays, signed counters and contact template types with callers. No SDK/runtime callee is included by this classification.'),
 dict(unit='game/actor_controllers_a0_a4',start='0x800A4344',end='0x800AA66C',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800A4344',evidence=[
 '0x800A4344: exact 276-byte gated update, height clamp, static dispatch, cleanup and three contact submissions; ProDG 3.9.3 -c -O3.',
 'Independent exact C probes at 0x800A5BC0 (244-byte A1 update), 0x800A7BA0 (100-byte A3 initialization), and 0x800A7E48 (176-byte A4 contact response) span four of five registered families.',
 'Registry 0x8021D4C8..0x8021D4E8 identifies A0..A4; major arrays 0x8021D7C8/0x8021D9B0/0x8021DB3C/0x8021DE20/0x8021DE3C establish membership.',
 'Large staged motion/linked-actor/effect bodies inspected at 0x800A4824 (1268), 0x800A63E4 (896), 0x800A8F74 (1052), 0x800A9904 (668), and 0x800AA2FC (660). Explicit callback 0x800A457C receives local helper 0x800A5A8C from 0x800A445C.'
 ],reason='Recommend 94 procedural actor-controller functions as one coarse reconstructed aggregate. Multiple exact probes and substantial state/geometry clients support the pinned C lane without claiming original files or character names. The next registered A5 update begins at 0x800AA66C. Next recover A0-A4 resources and linked actor/effect lifetimes, A2/A9 cooperation, mixed float helper signatures and complete templates before finer naming or splitting.'),
 dict(unit='game/actor_controller_a5_front',start='0x800AA66C',end='0x800AB2D0',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_800AA73C',evidence=[
 '0x800AA73C: exact 296-byte subtype/contact-sensitive damage and health-threshold saved-state restoration; independent 0x800AA66C matches all 208 update/contact/dispatch bytes with ProDG 3.9.3 -c -O3.',
 'Registry 0x8021D4F0/0x8021D4F4 contains 0x800AA66C/0x800AA73C; major/action arrays 0x8021E0E8/0x8021E164 join all six scoped functions to the existing A5 tail.',
 '0x800AA864 (740) initializes subtype-dependent state, numeric position rows and E9 attachment; 0x800AAB80 (1152) stages target-relative movement; 0x800AB000 (720) periodically calls tail child helper 0x800AC39C at 0x800AB110.',
 '0x8021E168 points to immediate out-of-scope action 0x800AB2D0; this is a continuing action family at the supplied right boundary.'
 ],reason='Recommend all six functions as an A5 controller front. Two substantive exact C probes and full initializer/motion inspection support compatibility. Preserve the existing game/actor_controller_a5_tail source and history; application owns only this authorized front. Next identify resources/placements and reconcile front-tail actor/spawn types. The supplied right edge is internal to A5, not an original-file boundary.')
]
families=[
 ('91/96/B9 tail',0x8009A538,0x8009CE80,'91,96,B9','0x8021C944 / 0x8021C960 / 0x8021C9E0'),
 ('94/E5',0x8009CE80,0x8009D1A0,'94,E5','0x8021CBF4'),
 ('56/99/9A/9B/B6',0x8009D1A0,0x8009D758,'56,99,9A,9B,B6','0x8021CE40'),
 ('8C/9C/9D/AB/AC/B1',0x8009D758,0x8009E9A4,'8C,9C,9D,AB,AC,B1','0x8021CE94 / 0x8021CEB0'),
 ('9F',0x8009E9A4,0x8009F0F8,'9F','0x8021CF9C / 0x8021CFB8'),
 ('Shared actor services',0x8009F0F8,0x800A4344,'','Global registry 0x8021CFC8; explicit callbacks'),
 ('A0',0x800A4344,0x800A5BC0,'A0','0x8021D7C8 / 0x8021D7E8 / 0x8021D80C'),
 ('A1',0x800A5BC0,0x800A6014,'A1','0x8021D9B0 / 0x8021D9D0 / 0x8021D9D8'),
 ('A2',0x800A6014,0x800A7AE8,'A2','0x8021DB3C / 0x8021DB58 / 0x8021DB64'),
 ('A3',0x800A7AE8,0x800A7C80,'A3','0x8021DE20'),
 ('A4',0x800A7C80,0x800AA66C,'A4','0x8021DE3C / 0x8021DE58 / 0x8021DEE4; substage arrays'),
 ('A5 front',0x800AA66C,0x800AB2D0,'A5','0x8021E0E8 / 0x8021E164'),
]
# Observed responsibilities, not recovered original function names.
notes={
'8009A538':'Randomized angular motion, gravity/floor clamp, staged scale/movement and contact geometry.',
'8009A99C':'Staged randomized movement/rotation and timed terminal path into fragmentation helper.',
'8009AE8C':'Five-way randomized model-bound fragmentation/effect generation; context-sensitive terminal effect/audio.',
'8009B300':'Three-substage growth/orbit/exit, angle wrapping, vector/matrix motion, contact geometry and alpha removal.',
'8009B938':'Randomized angular movement and staged scale/position/contact action; reused action-table entries.',
'8009BD64':'Angular/sinusoidal movement action with randomized state, contact and terminal fade.',
'8009C30C':'Three-stage scale growth, target-dependent contact/movement, timer and alpha removal.',
'8009C61C':'Matrix/vector staged movement, target-relative heading and contact descriptor submission.',
'8009CA88':'Four-stage rotation/gravity/impact/delay/fragmentation action.',
'8009CDC4':'Set flag 0x1000 and dispatch a fixed response-action table; exact 72-byte corroborating probe.',
'8009CE80':'94/E5 primary major-state dispatch and conditional actor disposal.',
'8009CEDC':'94/E5 subtype-dependent animation and model-bound ESP 0x203 initialization.',
'8009D08C':'94/E5 context-sensitive visibility, animation, rotation and alpha countdown; exact 244-byte probe.',
'8009D1A0':'Aliased 56/99/9A/9B/B6 update, subtype contact templates, dispatch and cooldown/model work.',
'8009D34C':'Contact/subtype masks gate damage and terminal-state routing; exact 180-byte primary probe.',
'8009D400':'Initialize health/contact fields through shared setup helper.',
'8009D464':'Clear response gate; one-time cooldown/feedback and return to major one.',
'8009D4CC':'Terminal feedback/effects and subtype-sensitive removal sequence.',
'8009D758':'Shared aliased update: gravity/bounce, linked-object cleanup, major dispatch and removal.',
'8009D8BC':'Small secondary contact callback into common damage calculation.',
'8009D8EC':'Initialize motion/state/flags and a contact template.',
'8009DA40':'Context-flag/substage-gated frame-scaled angular rotation.',
'8009DA7C':'Six-substage target approach/attachment, curve motion, bitset-gated completion and detachment.',
'8009E168':'B1-specific linked effect generation and transformed ESP beam/feedback toward B7 actor.',
'8009E3FC':'B1-specific terminal effect; common sound and removal flag.',
'8009E47C':'Quadratic interpolation of stored endpoints/control point; update position, derivatives and parameter.',
'8009E528':'Set context flag 0xA8C & 0x2000 and store actor to global pointer 0x802C7234.',
'8009E544':'Clear context flag 0xA8C & 0x2000 and global pointer 0x802C7234.',
'8009E564':'Set attachment flags, store explicit parent and update linked geometry flags.',
'8009E59C':'Three-stage interpolated horizontal return/countdown and transition; exact 228-byte probe.',
'8009E680':'Follow linked model attachment, sinusoidal bob, copy transforms and cache detach position.',
'8009E8E4':'Validate attachment or restore cached transform/height, clear action, return success status.',
'8009E9A4':'9F update: dispatch, linked actor cleanup/height, contact submission and cooldown/model work.',
'8009EAC4':'9F initialize health 30000, CE child and model-bound effect 0x11C; subtype-specific contact/flags.',
'8009ECE4':'9F action: copy/control attached actor/effect state.',
'8009ED88':'9F staged action/state transition using explicit per-actor fields.',
'8009EEB4':'9F three-stage timed visibility/flag alternation using timer modulo six.',
'8009F020':'9F response/cooldown/audio and return to major one.',
'8009F0F8':'Create actor from spawn descriptor/resource row, apply initialization, set selector bit and clean up on failure.',
'8009F25C':'Clear EM pool; initialize 0x1270-stride indices and free-list links/context heads.',
'8009F350':'Spawn from existing descriptor, run initial callback, and optionally add linked children.',
'8009F3C4':'Build a stack spawn descriptor from mixed GPR/FPR parameters; create, initial-update and attach children.',
'8009F4E8':'Build spawn descriptor and create actor without the immediate-update/child step.',
'8009F5E4':'Invoke selector-indexed primary callback and snapshot active actor major/action/substates.',
'8009F65C':'Mark unattached EM pool actors for removal and release unattached OM records; optional preserve flag.',
'8009F76C':'Count active pool records with a requested kind; signed-short count.',
'8009F7C4':'Report kind death/absence-completion using actor health/state or context bitset.',
'8009F844':'Find first active EM pool actor of requested kind; exact 96-byte lookup probe.',
'8009F8A4':'Find first active EM pool actor matching kind and subtype.',
'8009F910':'Find another active actor with matching packed kind/subtype halfword.',
'8009F984':'Update eligible EM records through both registry callbacks; snapshot states/model flags and context status.',
'8009FB28':'Secondary registry callback/model pass over eligible EM pool records.',
'8009FBC0':'Refresh per-frame actor flag snapshots and clear transient flags.',
'8009FC30':'Set or clear requested actor flags for a kind over the active linked list.',
'8009FC80':'Reset actor filter-list count and context gate bit.',
'8009FCA0':'Evaluate actor/parent kind+variant filter records, mask and special category policy.',
'8009FEC0':'Append actor kind/variant/mask filter entry, maximum 16 entries.',
'8009FF1C':'Reset ESP filter list; clear a flag on active 0x388-stride ESP records.',
'8009FF98':'Evaluate ESP ID/mask filters and set the gated ESP status flag.',
'800A0094':'Append packed ESP ID and mask entry, maximum 16 entries.',
'800A00E0':'Set all four state bytes for matching kind over the active linked list.',
'800A011C':'Mark matching or nonmatching kinds for removal over the active list.',
'800A016C':'Create and place linked children from subtype/descriptor data; configure parent attachment.',
'800A031C':'Spawn a linked actor, configure target vector/step and initial state/flags.',
'800A0400':'Clear context gate and mark the first active EM pool record for removal.',
'800A0430':'Create/configure terminal effects, random offsets, shared state and positioned feedback.',
'800A0740':'Apply difficulty-code 2/3 health multiplier of 1.25; store initial/current health.',
'800A0780':'Set kind-sequence completion bit and test the neighboring four/five-entry group pattern.',
'800A0A24':'Create/validate attached ESPs and replace or clear four stored effect links.',
'800A0C40':'Create attached ESP, store actor/current state and explicit parameters in its local payload.',
'800A0D00':'Create/configure model-bound ESP with vector/scalar parameters.',
'800A0DB0':'Emit denomination-indexed ESP pieces with randomized positions/velocities; source-vector and amount inputs.',
'800A1198':'Emit effect pieces from actor position/halfword field and reset that field.',
'800A11F8':'Forward actor-position and amount/mode inputs to denomination-effect emission.',
'800A1240':'Collect eligible nearby/screen-visible actors, reject excluded list, compute distance and sort pointer list.',
'800A1520':'Collect eligible screen-visible actors, reject excluded list and sort by planar distance.',
'800A1780':'Create model-derived terminal ESP with actor/state payload, then contact-relative followup effects.',
'800A1924':'Create configurable attached ESP with context, actor state and explicit link/parameter payload.',
'800A1B68':'Visit four ESP links, mark IDs 0x13A/0x13B, and clear the stored pointers.',
'800A1BEC':'Count active-list records of a requested kind.',
'800A1C24':'Count eligible active-list records of kind excluding one actor.',
'800A1C74':'Count active-list records of kind satisfying a requested flag mask, excluding one actor.',
'800A1CC4':'Find an eligible active-list actor of kind excluding the supplied actor.',
'800A1D10':'Nearest eligible active-list actor excluding self; float distance threshold 9000000; exact 156-byte probe.',
'800A1DAC':'Find an eligible record of kind in the alternate context list.',
'800A1DF8':'Interpret effect IDs 0x141..0x149, copy a contact template and submit variant feedback once.',
'800A1FE0':'Select positioned/terrain feedback and return a model/world ESP request result.',
'800A2080':'Select positioned feedback, allocate/configure ESP and return its pointer.',
'800A214C':'Apply timed periodic health decrement, clamp health to one, return remaining status/countdown.',
'800A2260':'Decrease response countdown by frame factor; release/reset response effects on expiry.',
'800A22D0':'Gate special hit response, call explicit callback with ESP ID, play sound and configure model effect/state.',
'800A23F8':'Forward to special hit response with final mode argument zero; not compiler-family evidence.',
'800A241C':'Context-gated release of effect ring and response-mode transition.',
'800A2464':'Create/configure response effect, transformed local vectors and response gates/counters.',
'800A26D0':'Release effect ring and reset response gate/countdown fields.',
'800A270C':'Compute contact-derived damage with actor/context modifiers, health/counters and target notification; exact 428-byte primary.',
'800A28B8':'Apply global damage multiplier or debug damage override.',
'800A28EC':'Suspension/visibility and model-relative actor field update.',
'800A29A8':'Shared large contact response policy: choose audio, derive damage multiplier/flags and death/reaction action.',
'800A3118':'Manage player-like target and its linked display/effect objects.',
'800A3350':'Render/update target-health display through primitive objects, colored segmented quads and actor health.',
'800A3898':'Build target-relative query geometry and flag overlapping eligible actors.',
'800A39E0':'Release/validate an actor\'s stored effect links and clear pointers.',
'800A3B84':'Release matching ESP 0x122 entries from 32 actor-local links.',
'800A3BF0':'Sort eligible actors by distance/height and assign per-side target-relative rank/counts.',
'800A3E34':'Initialize health/contact/flags and auxiliary actor fields; shared setup leaf.',
'800A3E60':'Gate contact-template submission by removal, state and cooldown fields.',
'800A3EB0':'Decrease two float cooldowns, clear expired repetition count, return byte-converted timer.',
'800A3F1C':'Set repeat cooldown, increment signed-short repetition count and compare against limit.',
'800A3F44':'Raise cooldown to at least requested unsigned amount; return byte-converted timer.',
'800A3FB8':'Terminal shared player-feedback, spawned amount effects and removal flag.',
'800A402C':'Release actor sound/effects/geometry and return record to allocator.',
'800A407C':'Emit three player-contact-relative ESP records containing original actor state and offsets.',
'800A42C4':'Choose context versus actor animation resource, store handle and forward animation selection.',
'800A4308':'Reset actor motion/position/reference height and visibility/motion flags.',
'800A4344':'A0 gated update/clamp/static dispatch/cleanup and three contact submissions; exact 276-byte primary.',
'800A445C':'A0 subtype initialization, flags/health and explicit local effect callback.',
'800A457C':'A0 response setup using callback argument; model ESP 0x127, sound and counters.',
'800A4640':'A0 action: model-derived child spawning and attached pose/motion update.',
'800A4824':'A0 four-stage transformed approach, turn/acceleration, departure/contact and terminal conditions.',
'800A4D18':'A0 alternative transformed approach/departure action with vector-distance and state gates.',
'800A5158':'A0 shared action helper for per-frame movement/contact fields.',
'800A51BC':'A0 alternative movement/action using target distance, heading, wrap and contact.',
'800A5578':'A0 nearest-actor action with relative movement, audio and state transition.',
'800A58B0':'A0 context-sensitive visibility, alpha fade/scale growth and removal substages.',
'800A59C4':'A0 common response transition to major one.',
'800A5A8C':'A0 local callback creates/configures attached ESP and links it to actor.',
'800A5BC0':'A1 gated update/clamp/static dispatch/cleanup/contact; exact 244-byte corroborating probe.',
'800A5CB4':'A1 initialization and initial state selection.',
'800A5D38':'A1 linked-parent-gated animation/alpha appearance/wait/fade/removal action.',
'800A5E70':'A1 related leaf action with explicit alpha/state and linked fields.',
'800A6014':'A2 update with height/gravity/state/contact/model work and attached effects.',
'800A61AC':'A2 damage response, saved-state recovery, player feedback, contact-mask routing or removal.',
'800A62D8':'A2 initialize health/difficulty, model scalar and initial state.',
'800A63E4':'A2 five-substage linked-parent signal, effect generation, A9 child spawn and displacement update.',
'800A6764':'A2 timer/contact/effect helper used by its linked action.',
'800A686C':'A2 staged condition and return-state action.',
'800A6920':'A2 randomized movement/audio/contact action.',
'800A6B00':'A2 reaction animation, state/contact gate and movement update.',
'800A6CB8':'A2 alternative reaction/movement with countdown, contact and recovery.',
'800A7008':'A2 reaction/turn/gravity, animation, cooldown and state recovery.',
'800A7384':'A2 staged reaction/motion/animation and recovery.',
'800A764C':'A2 model-bound feedback ESP helper.',
'800A7714':'A2 terminal randomized model effects, health/effect amount emission and disposal.',
'800A7AE8':'A3 primary callback: suspension gate, static major dispatch and disposal/contact/model work.',
'800A7BA0':'A3 health/contact/flag initialization and next major; exact 100-byte corroborating probe.',
'800A7C04':'A3 submit shared contact descriptor.',
'800A7C30':'A3 clear response gate, raise cooldown and transition back to major one.',
'800A7C80':'A4 update/gravity/dispatch, linked actor count, disposal/contact/model work.',
'800A7E48':'A4 contact damage and aggregate counter, negative-health terminal state; exact 176-byte probe.',
'800A7EF8':'A4 vector-distance/contact gate returning a status and optionally changing state.',
'800A7FD8':'A4 initialize contact templates, ESP 0x2C8, health and initial action.',
'800A80E4':'A4 top action router combining mode, timers, vector and attached ESP helpers.',
'800A8218':'A4 alternative action router and terminal feedback.',
'800A82E8':'A4 timer update and fixed substage array dispatch, then contact work.',
'800A838C':'A4 mode-selected substage arrays and contact work.',
'800A8484':'A4 transform/mode field predicate/update helper.',
'800A84C4':'A4 target-relative vector/angle construction and model ESP helper.',
'800A8624':'A4 alternate timer/substage dispatcher and contact work.',
'800A86C8':'A4 small substage initializer.',
'800A86EC':'A4 attached effect scale update through local helper.',
'800A8748':'A4 attached effect/flags and substage/timer initialization.',
'800A8798':'A4 target-relative vector chase and angular adjustment.',
'800A88AC':'A4 audio-triggered substage transition.',
'800A8924':'A4 alternate attached effect/flags and substage initialization.',
'800A8974':'A4 target-relative vector chase and normalized movement.',
'800A8AAC':'A4 substantial multi-substage movement/turn/ESP response and transition.',
'800A8E34':'A4 vector length/normalization/scale motion substage.',
'800A8F74':'A4 12-substage target-relative vector motion, variable-speed approach/retreat and linked ESP animation.',
'800A9390':'A4 common vector/movement/transition substage.',
'800A9568':'A4 randomized terminal effect and audio substage.',
'800A96A0':'A4 local attached-effect configuration and vector action.',
'800A979C':'A4 local scale/vector effect action with randomized feedback.',
'800A9904':'A4 five-stage attached effect growth, copied contact template, peer check and removal.',
'800A9BA0':'Count other active A4 actors with local flag 0x9B6 & 2.',
'800A9C30':'A4 timed contact recovery, repetition cap, saved-state restoration and randomized depth jitter.',
'800A9D38':'A4 terminal counter/effect/amount/feedback helper chain.',
'800A9EF4':'A4 teardown linked effects and fields.',
'800A9F7C':'A4 local effect/position selection with target-relative orientation and randomized choice.',
'800AA1F0':'A4 model-bound ESP allocation/configuration and lifetime cleanup.',
'800AA2FC':'A4 clamped per-axis attached-effect scaling and optional sinusoidal animation.',
'800AA590':'A4 local world-position ESP emission helper.',
'800AA66C':'A5 suspended/active dispatch, motion flag, two contact submissions/model update; exact 208-byte probe.',
'800AA73C':'A5 subtype/contact-dependent damage, health threshold and four-byte saved-state restoration; exact 296-byte primary.',
'800AA864':'A5 initialization: subtype state, numeric position rows, health and E9 linked child.',
'800AAB80':'A5 three-stage target-relative placement/flight/scaling and subtype-specific exit.',
'800AB000':'A5 four-stage traversing motion, periodic child requests, distance and alpha/angle transitions.',
}
# Table membership is operational evidence. Registry objects are excluded from
# state-table attribution because they span many unrelated controllers.
slots=collections.defaultdict(list)
for t in tables:
 if t['symbol'] in ('lbl_8021CFC8','lbl_8021CFCC'):continue
 for e in t['function_entries']:
  slots[e['function']].append(f"{t['address']}[{e['index']}]@{e['entry_address']}")
rows=[]
for f in functions:
 seg=next(s for s in segments if int(s['start'],16)<=f['address']<int(s['end'],16))
 family=next(x for x in families if x[1]<=f['address']<x[2])
 n=f['name']; key=f"{f['address']:08X}"
 if key in notes:role=notes[key]
 elif f['size']==4:role='Empty callback; no compiler-family inference.'
 elif any(i['instruction'] in ('blrl','bctrl') for i in f['instructions']):role='Fixed major/action/substage table dispatcher; membership shown below.'
 elif f['size']==16:role='Small removal/flag-setting callback; no compiler-family inference.'
 elif any(c['target']=='fn_800FE8C0' for c in f['calls']):role='Small explicit actor-state transition callback.'
 else:
  writes=[]
  import re
  for i in f['instructions']:
   m=re.search(r'^st\w+ .*?, (-?0x[0-9a-f]+)\((r\d+)\)',i['instruction'])
   if m and m[2]!='r1':writes.append(m[1])
  role='Actor-local field/flag helper; observed write offsets '+', '.join(dict.fromkeys(writes))+'; precise semantic field names remain unresolved.'
 row=dict(function=n,start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],unit=seg['unit'],family=family[0],responsibility=role,state_table_slots=slots[n],direct_calls=list(dict.fromkeys(c['target'] for c in f['calls'])),referenced_addresses=sorted(set(f"0x{r['address']:08X}" for r in f['references'])))
 rows.append(row)
(A/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
with (S/'function-map.md').open('w') as out:
 out.write('# Complete function map\n\n237 rows; every end is exclusive. Responsibilities are reconstructed observations/interpretations, not original function names. Canonical `fn_` identities are retained. Detailed calls, referenced addresses and table slots are in generated `artifacts/annotated-function-map.json`.\n\n| Function | End | Bytes | Family | Reconstructed responsibility / membership |\n|---|---|---:|---|---|\n')
 for r in rows:
  out.write(f"| `{r['function']}` | `{r['end']}` | {r['size']} | {r['family']} | {r['responsibility']}"+((' Slots '+', '.join(r['state_table_slots'])) if r['state_table_slots'] else '')+' |\n')
family_rows=[]
with (S/'families.md').open('w') as out:
 out.write('# Internal responsibility families\n\nThese subdivisions explain table membership inside four coarse proposed units. They do not request additional splits or recover historical filenames. Selectors are hexadecimal registry indices, distinct from kind/subtype fields.\n\n| Family | Start | End exclusive | Functions | Bytes | Registry selectors | Dispatch evidence |\n|---|---|---|---:|---:|---|---|\n')
 for n,l,h,selectors,dispatch in families:
  count=sum(l<=f['address']<h for f in functions)
  row=dict(family=n,start=f'0x{l:08X}',end=f'0x{h:08X}',functions=count,bytes=h-l,selectors=selectors,dispatch=dispatch)
  family_rows.append(row)
  out.write(f'| {n} | `0x{l:08X}` | `0x{h:08X}` | {count} | {h-l} | {selectors} | {dispatch} |\n')
(A/'families.json').write_text(json.dumps(family_rows,indent=2)+'\n')
def owner(a):
 return next((s['unit'] for s in segments if int(s['start'],16)<=a<int(s['end'],16)),None)
cross=[]
for f in graph:
 for c in f['calls']:
  a,b=owner(f['address']),owner(c['address'])
  if a!=b and (a or b):cross.append(dict(caller=f['name'],caller_unit=a or f['unit'],pc=f"0x{c['pc']:08X}",target=c['target'],target_address=f"0x{c['address']:08X}",target_unit=b or next((x['unit'] for x in graph if x['address']==c['address']),'unknown'),tail=c['tail']))
(A/'cross-boundary-calls.json').write_text(json.dumps(cross,indent=2)+'\n')
counts=[]
for f in functions:
 calls=[(x,c) for x in graph for c in x['calls'] if c['address']==f['address']]
 if calls:counts.append(dict(function=f['name'],sites=len(calls),caller_functions=len({x['address'] for x,c in calls}),external_sites=sum(owner(x['address'])!=owner(f['address']) for x,c in calls)))
(A/'incoming-call-counts.json').write_text(json.dumps(sorted(counts,key=lambda x:-x['sites']),indent=2)+'\n')
plan=dict(unit='unknown/pre_main_05_0',summary=f"All 237 functions / 69016 bytes identified as four reconstructed game-C-compatible groups. {probes['exact_probe_count']} exact ProDG 3.9.3 -O3 C probes reproduce {probes['exact_probe_bytes']} bytes; primary probes span contact, shared combat services, gated controller update and A5 response. Report, complete function/family maps, compiler receipts and text-only proposal are preserved in research/regions/unknown_pre_main_05_0-ab53ffd0/. Readiness recommends independent review and harness recompilation; no splits, source or compiler settings were applied.",segments=segments)
(S/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(S/'proposal.splits.txt').write_text('# Proposed text ownership only; retain all current data ownership.\n# See research/regions/unknown_pre_main_05_0-ab53ffd0/report.md.\n\n'+'\n\n'.join(f"{s['unit']}:\n\t.text start:{s['start']} end:{s['end']}" for s in segments)+'\n')
print(json.dumps(dict(functions=len(rows),families=len(family_rows),segments=[dict(unit=s['unit'],functions=sum(r['unit']==s['unit'] for r in rows),bytes=int(s['end'],16)-int(s['start'],16)) for s in segments],cross_calls=len(cross)),indent=2))
