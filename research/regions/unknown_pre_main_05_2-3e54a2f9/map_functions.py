"""Map every original function to observed callback slots and reconstructed roles."""
from pathlib import Path
import json,collections,re
ROOT=Path(__file__).resolve().parents[3]
OUT=Path(__file__).resolve().parent
ART=OUT/'artifacts'
functions=json.loads((ART/'inventory.json').read_text())
graph=json.loads((ART/'call-graph.json').read_text())
tables=json.loads((ART/'referenced-tables.json').read_text())
registry=json.loads((ART/'actor-registry.json').read_text())
plan=json.loads((OUT/'proposal.json').read_text())

# The families are observed table/registry domains, not original source files.
FAMILIES=[
 (0x800B1524,0x800B5BF0,'A9 tail','Major/action state handlers, 32-link ESP ring, child setup and list queries'),
 (0x800B5BF0,0x800B5EC8,'AD','Attachment-to-world transition and context-gated event/effect actor'),
 (0x800B5EC8,0x800B7144,'AE','Model/contact, health, reaction, child BC spawning and fragmented cleanup'),
 (0x800B7144,0x800B774C,'AF','Contact geometry, surface-linked movement and sound'),
 (0x800B774C,0x800B818C,'B0','Target-seeking actor, directional contact responses and attached ESPs'),
 (0x800B818C,0x800B8318,'B8','Model/flag setup, saved position and shared actor cleanup'),
 (0x800B8318,0x800B85DC,'BA','Health/contact-volume actor with target-state gate and death effect'),
 (0x800B85DC,0x800B8BBC,'BC','Contact/health actor, linked geometry and staged burst/removal'),
 (0x800B8BBC,0x800B8EF4,'BD','Expanding scales and two copied contact-volume submissions'),
 (0x800B8EF4,0x800BAE20,'BE','Target-relative turning/motion, oscillation, child attacks and death effects'),
 (0x800BAE20,0x800BB554,'C1','Periodic ramp, directed geometry query, particle and audio intensity'),
 (0x800BB554,0x800BBC98,'C4','Timed multi-ESP sequence with five moving contact volumes'),
 (0x800BBC98,0x800BBE04,'C5','Shared model initialization and cleanup; empty update state'),
 (0x800BBE04,0x800BC05C,'C6','Subtype-selected animation state actor'),
 (0x800BC05C,0x800BCFB8,'C7','Timed/mode-gated bursts, contact volumes and effect cleanup'),
 (0x800BCFB8,0x800BD5AC,'C8-CD','Shared selector variants with timed movement/contact/effect setup'),
 (0x800BD5AC,0x800BD89C,'CE/EA','Attached visual actor, parent-state test, alpha ramp/fade'),
 (0x800BD89C,0x800BEC4C,'CF/D0/D8','Composite child-group creation, contact/damage bitsets and teardown'),
 (0x800BEC4C,0x800BF258,'D9','Linked moving volume array, periodic ESP creation and reciprocal unlink'),
 (0x800BF258,0x800C0264,'DB front','Target-seeking and staged line-motion actor; major states continue outside scope'),
]

# Concise per-body observations supplement precise mechanically derived table roles.
NOTES={
 '800B1524':'A9 action 10: substages 0..9, subtype selection, linked +0x1068 synchronization, matrix/effect/terrain calls and repeated effect allocation.',
 '800B2618':'A9 action 11: initializes animation 4 and +0x7E7/+0x7E8, applies frame-scaled +0x7EC ramp, then transitions (1,1); exact 276-byte C probe.',
 '800B272C':'A9 actions 12/33/35: animation 4, floor/reference comparison, action-dependent next state (1,0)/(1,25)/(1,31).',
 '800B2854':'A9 reused movement/visibility sequence: target-relative heading, substages, randomized counter, 32-link effect release, alpha changes and next-action selection.',
 '800B2EBC':'A9 action 14: randomized alternate animation/volume, explicit callback argument to ring trigger, effect burst and completion-dependent transition.',
 '800B32FC':'Ring trigger helper: context/counter gates; invokes callback passed in r4 with actor and 0x34F, records +0x1041/+0x1050, allocates ESP 0x34E.',
 '800B33B8':'Visits 32 effect links at +0x8B4; reuses/releases or creates ESP 0x34F, angle sectors and matrix-derived radial velocity; sound and counters reset.',
 '800B3608':'Releases up to 32 effect links and clears +0x1041/+0x1050/+0x830; source-shape probe differs (108 versus 104 bytes).',
 '800B3670':'A9 action 16: animation, release ring, sector/template changes, fade out/in, transition to action 33.',
 '800B38EC':'A9 action 17: fade/animation sequence, child request through 0x800B10A8, +0x9B4 counter and transition.',
 '800B3C2C':'A9 actions 18/38: timed animation/turning recovery with random and target-relative heading.',
 '800B3DB8':'A9 actions 19/20: 11-substage animation/fade/camera sequence, patterned A9 child requests, volume submission and kind-A2 list cleanup.',
 '800B44E4':'A9 major 2: flag preparation, ring helper, cleanup service and static eight-entry special-action dispatch; saved nonexact probe.',
 '800B45A0':'A9 special action 0: animation/audio setup and completion-dependent state change.',
 '800B46A4':'A9 special action 1: repeated-hit counter, staged animation/vertical movement and death-versus-recovery routing.',
 '800B4980':'A9 special action 2: related response with counter limit seven and action-zero recovery.',
 '800B4C58':'A9 special actions 3/7: staged reaction, sounds, heading smoothing and action 31/25 routing.',
 '800B5030':'A9 special actions 4/6: vertical reaction, terrain/effect query, camera/event call and staged return.',
 '800B53D0':'A9 special action 5: related staged reaction with different audio/animation selection.',
 '800B575C':'Major 6: writes +0x9D2=1 and calls animation tick; short wrapper excluded as primary compiler evidence.',
 '800B5784':'Major 3: release linked actors +0x1074/+0x1078, float fade/countdown, visibility and removal flags.',
 '800B58B0':'Traverses context +0xC78 linked list via +0x784; marks active kind 0xA2 actors for removal; exact 68-byte C probe.',
 '800B58F4':'Called by A9 initializer 0x800ADA58: zeroes eight-byte flags, creates model/resource 0x49/0x4A attachments and records attachment slots.',
 '800B5A04':'A9 child spawn helper: request kinds 0xA0/0xA1, selector 0..9, angle table and reciprocal +0x106C links.',
 '800B5B84':'A9 update predicate: major/action-word tests, then scans active kind 0xA0 subtypes 4..7.',
 '800B5BF0':'AD update: suspension/per-actor/freeze gates, static major dispatch, flag-sensitive removal; exact 176-byte C probe.',
 '800B5CA4':'AD flag initialization and +0x2E8 scalar, transition (1,0).',
 '800B5D00':'AD attachment matrix transforms position to world space, detaches +0x250, transitions to major 3.',
 '800B5D68':'AD event path: context mode selects ESP 0x141/0x126, target-state helper, audio/camera calls and staged removal.',
 '800B5EC8':'AE update: frame snapshot, height clamp, freeze/static dispatch, four contact templates, cleanup and contact service.',
 '800B6010':'AE contact/health callback: damage scaling 100 and zero-health transition (3,0); exact 88-byte probe.',
 '800B6068':'AE init: flags/model/contact templates, randomized health, difficulty adjustment, child selector 0xBC and attachment setup.',
 '800B6250':'AE action dispatcher with linked-actor completion tests and state transition.',
 '800B62E8':'AE action 0: initialize animation and transition after animation completion.',
 '800B63A4':'AE action 1: alternate animation and completion transition.',
 '800B6460':'AE action 3: staged animation and frame-scaled movement.',
 '800B6588':'AE reaction: shared combat response, variant/direction-specific animation, random audio and recovery/death routing.',
 '800B693C':'AE major-3 action 0: randomized multi-fragment/model/ESP 0xE2..0xE5 sequence, death sound and detach/removal.',
 '800B6ECC':'AE major-3 action 1: staged animation/scalar updates and completion routing.',
 '800B7144':'AF update: static major dispatch, actor transform/contact upkeep and removal.',
 '800B7214':'AF response: contact flags, camera helper and actor sound.',
 '800B72E4':'AF initializes flags/model scalar and contact descriptors.',
 '800B7490':'AF action: contact templates, mode-dependent audio, angular motion, scans up to 128 surface-linked actors and carries their height/depth.',
 '800B774C':'B0 update: frame/gate/height/freeze handling, static table dispatch, contact and removal.',
 '800B7880':'B0 contact flags 0x880/0x40/0x10 route to action 7/6/5/4; exact 136-byte C probe.',
 '800B7908':'B0 model/contact initialization plus attached model/effect allocation.',
 '800B7A80':'B0 target-seeking action: timeout/height/distance termination, heading smoothing and transformed velocity integration.',
 '800B7CB0':'B0 major-2 response: action-dependent angle choice, color/target reset, release prior ESP and allocate 0x29F.',
 '800B7FA8':'B0 major 3: audio/effect/contact sequence.',
 '800B8080':'B0 major 5: contact/geometry helper and ESP creation.',
 '800B818C':'B8 update: frame-factor global, pause/static dispatch, shared model/contact service.',
 '800B8244':'B8 init: shared model setup, flags and saved position at +0x7AC.',
 '800B82C8':'B8 cleanup: clears +0x830, shared cleanup and state reset.',
 '800B8318':'BA update: gated static major dispatch, actor removal and contact service.',
 '800B83CC':'BA response: negative-health death transition or damage helper on contact.',
 '800B841C':'BA init: flags, health 400, major 1 and active flag.',
 '800B844C':'BA action: copies 56-byte contact descriptor and submits three offset volumes when target state word is 0x010Dxxxx.',
 '800B8534':'BA death: sound, transformed position query, ESP 0x126 and removal flag.',
 '800B85DC':'BC update: suspension, height/freeze/static major dispatch and three contact templates.',
 '800B8724':'BC response: damage scaling 100 and zero-health death transition.',
 '800B877C':'BC init: contact descriptor and state transition.',
 '800B87F0':'BC action: staged ESP, audio and transition handling.',
 '800B8918':'BC major 2: fixed transition (1,0); short wrapper, not primary compiler evidence.',
 '800B8940':'BC cleanup: staged detach, random scalar/motion, ESP 0x126, camera/audio and removal.',
 '800B8BBC':'BD compact three-state dispatcher.',
 '800B8BF4':'BD init: visibility flag, alpha 100, unit scales and timer, state (1,0).',
 '800B8C54':'BD expansion: frame-scaled XYZ scale, copies contact template twice and varies descriptor offset, then enters major 2.',
 '800B8E1C':'BD cleanup: scalar/countdown and actor release.',
 '800B8EF4':'BE update: target flag controls visibility, floor/reference clamp, freeze/static dispatch and eight contact descriptors; exact 428-byte C probe.',
 '800B90A0':'BE response: health/damage and transition selection.',
 '800B9118':'BE init: two contact templates, shared model state and transition.',
 '800B91B8':'BE action dispatch after eight additional contact template submissions.',
 '800B927C':'BE action 0: random/periodic angle scalar initialization and transition.',
 '800B93CC':'BE action 1: flag/scalar store leaf, excluded as compiler evidence.',
 '800B93E4':'BE action 2: six substages of target-relative turning, sinusoidal vertical movement, difficulty-conditioned child actors and matrix-based spawning.',
 '800B9DBC':'BE action 3: related target-relative staged movement and child spawning.',
 '800BA65C':'BE action 4: substage increment/fallthrough to (1,0).',
 '800BA6A8':'BE helper: transforms/scales vectors, creates request 0x54 actor and configures trajectory angle.',
 '800BA834':'BE major 2: transition wrapper.',
 '800BA894':'BE death sequence: nine attached effects, randomized emission, turning/descent, audio and removal.',
 '800BAE20':'C1 update: frame-factor snapshot, pause/static dispatch, shared lifetime/contact service; exact 180-byte C probe.',
 '800BAED4':'C1 init: shared model setup and state/flags.',
 '800BAF44':'C1 periodic ramp: subtype-dependent directed volume or target geometry query, repeated ESPs and amplitude-scaled audio.',
 '800BB504':'C1 cleanup through shared service and state reset.',
 '800BB554':'C4 update: own frame-factor global and fixed major table, lifetime/contact services.',
 '800BB608':'C4 shared model initialization.',
 '800BB654':'C4 five-stage timed ESP 0x245/0x246/0x247 sequence, tracked links, audio control and five copied moving contact descriptors.',
 '800BBB8C':'C4 shared cleanup/state reset.',
 '800BBBD4':'C4 death: visits five tracked ESPs, enables fade/termination, clears links and marks actor removal.',
 '800BBC98':'C5 update: frame factor, gated major dispatch, lifetime/contact services.',
 '800BBD4C':'C5 shared model init, actor flags and major increment.',
 '800BBDA8':'C5 shared cleanup/state reset.',
 '800BBDF0':'C5 removal-flag leaf; not compiler evidence.',
 '800BBE04':'C6 update: frame snapshot and two-state major dispatch.',
 '800BBE50':'C6 init: flag masks, health=1 and subtype-dependent action (1,0)/(1,2); exact 112-byte C probe.',
 '800BBEC0':'C6 action 0: animation initialization/tick, flag-driven transition to action 2.',
 '800BBF48':'C6 action 1: alternate animation/tick and state-field updates.',
 '800BBFC8':'C6 action 2: animation/tick wrapper with state condition.',
 '800BC05C':'C7 update: frame/gate/freeze, contact templates, state dispatch and cleanup.',
 '800BC1E0':'C7 contact/health response.',
 '800BC238':'C7 init: contact/model setup and state transition.',
 '800BC304':'C7 action 0: cycles flags, timers trigger two/four/three calls to local burst helper; copies/scales three contact descriptors; timed death.',
 '800BC790':'C7 action 1: scalar/timer and transition handling.',
 '800BC82C':'C7 major-2 wrapper calls 0x800BC84C; 32 bytes, excluded as primary proof.',
 '800BC84C':'C7 response helper: smoothed motion and state transition.',
 '800BCA34':'C7 death: attached-effect release, effect/camera/audio, contact and response services.',
 '800BCC44':'C7 major-4 transition wrapper.',
 '800BCC6C':'C7 major-5 transition wrapper.',
 '800BCC98':'C7 burst helper: randomized direction/matrix position and ESP allocation.',
 '800BCFB8':'Shared C8-CD update: kind-dependent contact templates, height/gate/freeze, fixed major dispatch and cleanup.',
 '800BD158':'C8-CD init: contact/model setup and transition.',
 '800BD1F8':'C8-CD action: timed movement, descriptor copying, terrain/vector smoothing and transition.',
 '800BD4C0':'C8-CD death: model/effect/audio/position helpers and actor removal.',
 '800BD5AC':'CE and EA shared update: static major dispatch and removal.',
 '800BD604':'CE/EA init: flags, alpha, fixed depth and subtype-specific orientation.',
 '800BD6F8':'CE/EA action 0: parent action/substage test; alpha increases with frame factor up to 110.',
 '800BD7F0':'CE/EA action 1: alpha decreases with frame factor, then transitions to removal.',
 '800BD880':'CE/EA removal-flag leaf; excluded as compiler evidence.',
 '800BD89C':'CF/D0/D8 shared update: static major dispatch; signed-short loops dispose two child groups and geometry allocations; exact 248-byte C probe.',
 '800BD998':'Composite init: copies numeric layout arrays; kind CF/D0/D8 selects 5/8 children and 1/2/3 F9 links; randomized cycling delay.',
 '800BDDC8':'Composite child-spawn helper: iterates layout vectors, configures child links and indices.',
 '800BDF2C':'Composite update: visits contact children, tracks destruction bitset, cycles three flags and advances group motion/event state.',
 '800BE208':'Composite three-bit cycling helper: frame-scaled countdown selects one of three +0x17C flags.',
 '800BE2D0':'Composite child contact helper: damage, DB-kind response, flashes/effects, parent-relative position, destruction bitset and contact update.',
 '800BE638':'Composite live-child visual/effect helper with randomized float values.',
 '800BE84C':'Composite destroyed-child burst helper and randomized ESP offsets.',
 '800BE950':'Composite teardown: kind-dependent ESP 0x36E/0x376/0x398, four effects, child positions, timeout/removal.',
 '800BEC4C':'D9 static update and removal/model-effect teardown; exact 96-byte C probe.',
 '800BECAC':'D9 init: model/scalars and contact templates.',
 '800BEDA0':'D9 action: subtype-directed motion, periodic local ESP helper, ten swept contact-volume submissions and boundary transition.',
 '800BF128':'D9 helper: allocates attached ESP, configures scale/lifetime and random flags.',
 '800BF234':'D9 cleanup: clears reciprocal +0x1064 link through +0x1060, sets state and removal flag.',
 '800BF258':'DB update: pause/freeze/static major dispatch and six contact descriptors; exact 292-byte C probe.',
 '800BF380':'DB init: two contact templates, model state and transition.',
 '800BF4A0':'DB action 0: camera/audio/template initialization and transition.',
 '800BF5DC':'DB action 1: timer/scalar and contact descriptor.',
 '800BF720':'DB action 2: follows kind 6/FF target, normalized 3D homing, damage/response calls, color ramp and cyclic flags.',
 '800BFDCC':'DB action 3: frame-scaled scalar/motion transition.',
 '800BFF0C':'DB action 4: indexed delay, target-relative line setup, velocity/contact submission, timeout and cyclic flags; ends at supplied scope edge.',
}

def owner(a):return next(s['unit'] for s in plan['segments'] if int(s['start'],16)<=a<int(s['end'],16))
rows=[]
for f in functions:
    a=f['address'];family=next(x for x in FAMILIES if x[0]<=a<x[1])
    slots=[]
    for t in tables:
        for e in t['function_entries']:
            if int(e['target'],16)==a:slots.append(f"{t['address']}[{e['index']}] @ {e['entry_address']}")
    regs=[]
    for r in registry:
        if int(r['update'],16)==a:regs.append(f"{r['selector']} primary @{r['address']}")
        if int(r['contact'],16)==a:regs.append(f"{r['selector']} secondary @{int(r['address'],16)+4:#x}")
    role=NOTES.get(f'{a:08X}')
    if not role and f['size']==4:role='Empty callback (blr); no compiler-family inference.'
    if not role and f['size']==12:role='Three-instruction state setter: '+'; '.join(i['instruction'] for i in f['instructions'])+'. Excluded as compiler proof.'
    if not role:role='Static state dispatcher: '+', '.join(slots)+'.'
    incoming=[dict(function=x['name'],unit=x['unit'],pc=f"0x{c['pc']:08X}") for x in graph for c in x['calls'] if c['target']==f['name']]
    rows.append(dict(name=f['name'],start=f'0x{a:08X}',end=f"0x{f['end']:08X}",bytes=f['size'],unit=owner(a),family=family[2],responsibility=role,registry=regs,table_slots=slots,calls=[dict(pc=f"0x{c['pc']:08X}",target=c['target']) for c in f['calls']],incoming=incoming))
(ART/'annotated-function-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'All responsibilities are reconstructed; no canonical function names are changed. Each row is start inclusive/end exclusive. Registry and table slots are direct original-DOL observations. Names such as A9/AD/CE/EA refer to hexadecimal selectors, not characters or original source files.','', '| Function / start | End | Bytes | Proposed unit | Family | Observed/reconstructed role | Static registration/table slots |', '|---|---|---:|---|---|---|---|']
for r in rows:
    slots='; '.join(r['registry']+r['table_slots']) or 'Direct helper; see saved callers/callees'
    lines.append(f"| `{r['name']}` / `{r['start']}` | `{r['end']}` | {r['bytes']} | `{r['unit']}` | {r['family']} | {r['responsibility']} | {slots} |")
(OUT/'function-map.md').write_text('\n'.join(lines)+'\n')
families=[]
for lo,hi,n,description in FAMILIES:
    members=[r for r in rows if lo<=int(r['start'],16)<hi]
    families.append(dict(family=n,start=f'0x{lo:08X}',end=f'0x{hi:08X}',functions=len(members),bytes=hi-lo,responsibility=description,registrations=[r for r in registry if any(lo<=int(r[k],16)<hi for k in ('update','contact'))]))
(ART/'families.json').write_text(json.dumps(families,indent=2)+'\n')
cross=[]
for x in graph:
    for c in x['calls']:
        if 0x800B1524<=c['address']<0x800C0264 or 0x800B1524<=x['address']<0x800C0264:
            a=owner(x['address']) if 0x800B1524<=x['address']<0x800C0264 else x['unit']
            b=owner(c['address']) if 0x800B1524<=c['address']<0x800C0264 else next((y['unit'] for y in graph if y['address']==c['address']),'outside')
            if a!=b:cross.append(dict(caller=x['name'],caller_unit=a,pc=f"0x{c['pc']:08X}",callee=c['target'],callee_unit=b))
(ART/'cross-boundary-calls.json').write_text(json.dumps(cross,indent=2)+'\n')
assert len(rows)==191 and sum(r['bytes'] for r in rows)==60736
print(json.dumps(dict(functions=len(rows),families=len(families),cross_boundary_calls=len(cross),unannotated=[r['name'] for r in rows if r['responsibility'].startswith('Static state dispatcher')]),indent=2))
