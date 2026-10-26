"""Generate the complete map from measured extents and reviewed role annotations.
Role labels are reconstructed responsibilities, never canonical renames.
"""
from pathlib import Path
import json,re
P=Path(__file__).resolve().parent;A=P/'artifacts'
F=json.loads((A/'inventory.json').read_text());E=json.loads((A/'event-registry.json').read_text());T=json.loads((A/'static-callback-tables.json').read_text());REACH=json.loads((A/'event-reachability.json').read_text());C=json.loads((A/'callers.json').read_text())
REG={e['function']:e['selector'] for e in E};TABLES={u:t for t in T for u in t['users']}
LABELS='''
80161128|persistent actor/environment setup and trigger propagation|State +90; spawn/attach multiple actors; saved +124 bits initialize +A90; active phase updates persistence and linked actor flags.
80161938|maintain type B7 actor and clamp its coordinate|Lookup B7, conditional spawn with eight integer/four float arguments, set +A14 mask 20000000 and +9F0=-300; otherwise reduce +184 by 4 and clamp at zero. Exact 196-byte C.
80161A34|event 97 multi-actor initialization|Many type/variant spawns and linked pointers, saved +124 mask 40, actor flags and event state advancement/reset.
801620A8|event 97 introduction camera/audio phase|Type lookup, three +91 phases, camera preset, positional request and 120-count wait, restore and advance +90.
80162208|event 97 linked-state and resource gate|Indexed linked actor state, two audio/resource checks and state transitions via fn_800FE8C0.
80162378|event 97 multi-actor timed interaction|Five +91 phases; actor actions, camera, node transform, linked D8..F0, random short selectors, shared trigger-reset helper.
801627F8|event 97 alternate interaction phase|Four +91 phases; linked actors, positional requests, camera and trigger-reset helper, event state advancement.
80162A94|event 97 completion choreography|Sparse +91 phases, fade/effect handles, actor/node changes, random motion, counters, persistence +124 mask40, restore/reset.
80163018|event 97 preparation/wait phase|Two +91 phases, entity control, actor flag gate and fn_800FE8C0 transition.
801630F0|gated positional stage-control request|Pause/flag gates then fixed coordinates through fn_8018A220.
80163150|paired actor-motion and audio controller|Two +91 states; linked actors spawned and moved, collision/node queries, movement limits, timer and positional audio.
801636C0|event 97 linked-actor and trigger reset|Clear context +A90 bits and scan 14 linked actors with signed-short index, clearing +A14 bit 40000000. Shared across three event97 phases.
80163728|persistence-gated state dispatcher|Global table 802441AC selected by +90; persistence/flag path resets record.
80163784|event 92 gated actor setup|Context and existing-link gates; multiple spawns, shared flag byte +57C, actor state and event advancement.
80163988|event 92 restore and reset|Presentation restore, context flag cleanup and 0x208-byte event reset.
801639D0|event 92 active presentation phases|Three +91 states, actor flags/actions, camera, timed positional audio and next-state call.
80163C50|difficulty-selected actor placements and environment control|Context +F1 selects repeated placements through 80164230; audio gates, camera-like outputs and progression call.
80164160|reusable stage-transition event wrapper|Initialize phase bytes then call fn_80190A04 with fixed stage/variant arguments.
80164230|spawn and configure actor placement|Eight integer/four float spawn, conditional flag/position configuration on returned actor.
80164320|event 9A resource preparation|Start/poll resource, stage control, actor lookup/control, preparation and state increment.
801643A4|event 9A reset phase|Calls fn_8019CF9C; 32-byte forwarding wrapper, not compiler evidence.
801643C4|event 9A actor/effect and presentation phases|Nested phase selection, fade polling, two actors, transformed effects through 801649FC, actor motion, context timing and activation of existing events.
801649FC|transformed randomized effect emitter|Node/vector math and transform, effect allocation, PRNG and per-effect motion fields.
80164BAC|initialize context camera-like channel|24-byte constant store; contextual classification only.
80164BC4|resource and actor introduction sequence|Sparse +90 states including 100..102; resource start/poll, fade, linked actor choreography, short timers and camera tracking, restoration/reset.
801652F0|positional stage-control request|Fixed coordinates/mode to fn_8018A220; wrapper alone is not compiler identification.
80165364|event A4 actor initialization|Several actor spawns, links and flags; auxiliary four-actor/audio helper; clear +91 and advance +90.
801654F0|event A4 initial staged interaction|Five phases, actor/resource and camera controls, short timer, lookup result saved and difficulty-dependent major state.
8016579C|event A4 second staged interaction|Four phases, actor creation/actions, camera and timed waits, restore, lookup result and next major state.
80165A04|event A4 resource-synchronized interaction|Sparse +91 phases; actor spawn/action, audio/resource polling, sound handle and positional changes, restore/advance.
80165CE4|event A4 multi-actor effect choreography|Nine +91 phases; links D8..F0, resource wait, randomized effect burst, camera/actions, node/vector and short counters.
8016640C|event A4 camera/linked-position interpolation|Two +91 states and signed-short counter; camera presets, linked position outputs, advance/reset substate.
801665E4|event A4 completion phase|Five +91 states; actor/resource/camera actions, node transform, fade polling, positional handoff and event reset.
80166A88|event A4 four-actor/audio initializer|Four actor spawn calls followed by audio request; also called by initialization and active phase.
80166BE4|seven parallel actor/environment processors|Copies seven static callbacks from rodata 8020A958; state-dependent linked typeD8 actor setup at +E8; calls each uncompleted processor with event plus index using +198 completion mask.
80166D78|difficulty-selected stack-built spawn conditions|Constructs local descriptor/group/condition records with memset; four +91 phases, difficulty +F1 and actor-presence gates, spawn-condition processor.
80167320|parallel actor-introduction processor|Indexed short state, resource polling, actor-type choices, spawns/actions, camera, counters and completion cleanup.
801678A4|parallel alternate actor introduction|Indexed short state and skip helper; ten phases, linked actors, resource/camera actions, motion and teardown.
80167FB0|parallel multi-wave spawn processor|Builds local spawn/group/condition arrays; +92 phases, difficulty +F1, +144 prerequisites, actor absence and consumed +D4 bits.
80168710|parallel resource/camera completion processor|Difficulty and actor gates; short state/counters, resource polling, matrix/vector math, linked actor transitions and restore.
80168C50|parallel linked D8 actor teardown|Index selects short state +1A0; +144 gate, actor type D8 coordinate decreases, release and MSB-first +198 completion bit.
80168D40|parallel actor-absence progression gate|Context +C58 mask20000000 and absence of type97 set +AC0 bit1000.
80168D8C|persistent multi-actor environment population|Two main states; context +144 gates and remembered +A90 bits create many actor variants at fixed placements; difficulty selects extra spawns.
80169848|trigger-gated actor-list processing|Two main states, context +AB0 mask20000, bounded 256-pointer list and signed-short loop; types +97 1/3 receive six conditional control calls. Exact 284-byte C.
8016999C|event A8 actor and bounds setup|Persistence gate, actor spawn, fn_8000583C positional-control handle, state advance or event reset.
80169A9C|event A8 active camera/audio phase|Four +91 phases, camera/actor control, resource start/poll and positional audio; advance/reset subphase.
80169CB4|event A8 linked actor/effect transition|Five phases; spawn/lookups, handles, actor coordinates, fade lifecycle and common fn_8018F640 sequence before major-state advance.
8016A1C4|shared scene-sequence wrapper|Preparation/pause gates and fn_8018F640, with phase reset/advance.
8016A244|event A9 actor setup|Spawn linked actor, optional initialization, clear +91 and advance +90.
8016A2EC|event A9 proximity/actor-state trigger|Linked type7E/state3 and fn_80189E50 spatial gate, sound requests, fn_800FE8C0 transition.
8016A420|event A9 actor/node and final transition|Actor lookup, linked node/vector motion, staged audio/camera actions and resource/fade preparation.
8016A740|periodic actor/effect environment response|Main state setup, effect allocation, short periodic counter, two actor-pool scans for types5F/4B, context output and audio gate.
8016AB00|event B3 final destination phase|Four +92 states, stage/audio/resource setup, timed command, fade poll and destination +C97/+158/+159 stores.
8016AD10|event B3 actor-relative audio helper|Actor lookup, context/actor flags, audio resource checks and short handle lifecycle.
8016AE64|event B3 actor/audio response phase|Two +92 states, two entity queries and 8016AD10, context halfword +1E34 response, advance parent phase.
8016B090|event B3 actor/effect presentation phase|Five +92 phases; actor actions, camera and positional audio, active-type63 scans, effects, short handle cleanup and parent-state call.
8016B53C|positional stage-control request|Fixed mode/coordinates through fn_8018A220.
8016B5B0|paired actor staged presentation|Sparse +91 phases; two spawns, actor animation/actions and positional updates, resource wait, restore/reset.
8016BA8C|event AC preparation phase|Two +91 states, resource start/poll, scene/camera setup and next event state.
8016BBE8|event AC cleanup and reset|Fade-handle stop, restore, optional audio poll/cleanup and reset.
8016BCD0|event AC skip/subphase router|fn_8018AC50 gate; direct transition or table 80245588 by +91.
8016BD40|event AC timed resource/fade phase|Nested +92/+93 phases, actor action, resource commands at counters, two-stage fade/effect lifecycle and parent phase advance.
8016C08C|four parallel spawn-control processors|Position/flag preparation, initial condition/group pair then four callbacks at 80245E74, signed-short loop; empty callbacks included.
8016C19C|event AD difficulty/absence-driven wave processor|Three +91 phases; condition/group callback, actor-presence and difficulty tests, additional spawns and consumed-mask progression.
8016C3A4|event AD single spawn-group processor|One condition/group pair through fn_8018D1FC, option1.
8016C3E4|scene-pool translation/environment controller|Stride7C8 pool, IDs10/5B, timer and matrix translation; context/pad-like flags affect shared channel.
8016C560|actor-list environment flag propagation|256-pointer collection, signed-short loop over +97 1/3, several common actor control APIs; initializes context +52424.
8016C688|positional stage-control request|Fixed coordinates/mode through fn_8018A220.
8016C734|long actor presentation and timed resource choreography|10776 bytes; sparse +90 switch, per-frame oscillation, linked actors, camera/audio/resources, effects, helper801710E8, flag/skip/cleanup and activation of eventB9.
8016F14C|sparse presentation cleanup callback|States0/1/100/101/110, preparation/wait, two linked releases and shared-actor positional restore/reset. Exact 272-byte C.
8016F25C|long scene progression and presentation sequence|7820 bytes; sparse switch, shared transition/interpolation helpers, resource schedules, effect helper801711C8, variant-dependent ending and completion handoff.
801710E8|rotated vector game-effect request|Two axis rotation matrices, matrix concatenation, vector transform/add and integer-to-float effect request; returns zero.
801711C8|randomized transformed effect burst|Effect allocation/configuration, PRNG and fade/effect handles; uses 801710E8 repeatedly.
801714EC|scene-pool scrolling translation|Stride7C8 pool IDs126..12D; coordinate decrement/wrap and translation matrices at +27C.
801715E8|actor/resource introduction and timed schedule|Sparse main states, skip/reset, camera/resource and animation requests, schedule tables8024606C/78, actor cleanup and restore.
80171C44|actor/fade scene introduction variant|States0/1/100/101; actor spawns, audio/fade waits, shared-actor coordinate restore/reset.
80171F18|stage-transition counterpart|States0..3/100/101; actor count/lookup, audio/fade, interpolation fn_80191B0C, delay, reset and positional handoff.
801721E4|actor/fade scene introduction variant|Same procedural family as 80171C44, different actor/coordinates/resources; sparse states, linked actor and restore/reset.
80172488|stage-transition counterpart|Same API/control family as 80171F18, distinct actor/resource/position arguments.
80172734|actor/fade scene introduction variant|Sparse states and distinct actor/resource/coordinate literals, shared preparation, wait and restore/reset APIs.
801729D8|stage-transition counterpart|Actor count/lookup, audio/fade, interpolation and positional handoff; same procedural family.
80172C68|actor-list and positional effect environment control|External emitters8015E410/E5D8, bounded actor list, +97 type gates, condition bits and common actor-environment controls.
80172F60|actor/fade scene introduction variant|Sparse states and local actor/coordinate/resource arguments; shared scene/camera preparation and restore/reset.
80173228|stage-transition counterpart|Three actor-count gates before shared stage/audio/fade/position sequence and reset.
801734F0|rotated and oscillating scene attachment control|State/timer, matrix rotation/vector transform, type7C lookup, double math and node update; context flag outputs.
80173850|actor-list environment control pass|Pause gate, initialize shared context +52424, 256-pointer list and signed-short loop, common control APIs for +97 types1/3.
801739A8|long actor/character presentation sequence|3996 bytes; character-indexed spawn helpers, sparse main states, audio/resource schedules, actor/camera actions and eventDF activation, restored coordinates/reset.
80174944|alternate sparse presentation cleanup|States0/1/100/101/110, two linked actor releases, presentation flag and three fixed coordinate restores/reset; parallels8016F14C.
80174A58|long scene progression and character presentation|7440 bytes; character-selected actor, sparse phases, linked E0/E4, reused transition/interpolation helpers, timed resource schedules, color/alpha/motion changes and completion.
801767F4|one-shot typeA6 actor initialization|Eight integer/four float spawn, configure +A14/+9F4, advance +90 and zero timer.
801768A0|three-actor resource and motion choreography|3456 bytes; sparse main state/skip, linked D8/DC/E0, resource wait, matrix-based actor motion/effects, shared-state restoration and reset.
80177620|event E6 multi-actor initialization|Spawns/attaches linked actors, persistence gates, entity lookup and state advancement/reset.
80177A84|event E6 introductory camera/audio phases|Nested phase, actor/camera setup, audio waits, release/restore and next parent state.
80177D90|event E6 timed trigger and actor-response router|Two subphases, +A90 bit combinations select major states3/4/5, difficulty/position-quantized type61 spawns, timers and completion gate.
8017816C|event E6 repeated-slot actor blink response|Same callback in three state-table slots; major state3/4/5 selects F0/F4/F8 link, timer modulo10 toggles actor flag, trigger mask routes next major state.
801783D0|event E6 post-response actor/camera phase|Actor coordinate/audio/resource and short/float timer paths, restore and parent-state progression.
801786F4|event E6 final cleanup and continuation|Shared scene/camera and entity lookup gates, audio and actor control, restore/reset.
80178A0C|event E6 eight-slot state dispatcher|State+90 indexes802466D4; three slots alias8017816C. Original filename unproved.
80178A44|event E7 linked actor/attachment setup|Several spawns, linked pointers and node attachment, persistence gate and state progression/reset.
80178DF8|event E7 introduction camera/audio phase|Scene/camera setup, actor controls, audio and short counters, restore/parent-state call.
80179054|event E7 coordinated actor motion and completion|Five +91 phases, global trigger bit, opposing linked-coordinate motion, sound, pointer flags, restore/reset.
801792DC|event E7 state dispatch and six linked rotations|Three-slot table802466F4, then null-guarded pointer rotation updates at links118/11C/120/124/128/12C, wrapped float angle.
80179520|event E8 three linked actor setup|Types82/83/84 and attachment, persistence gate, trigger wait, context+C5C and parent state.
80179698|event E8 coordinated actor motion and completion|Five +91 phases, context flags, timed rotations and opposing linked-coordinate motion, pointer-flag clear and restore/reset.
801798E0|event E8 two-slot state dispatcher|State+90 indexes static table80246700.
80179918|positional stage-control request|Fixed mode/coordinates through fn_8018A220.
801799C4|scene-relative actor/effect scrolling controller|856 bytes; actor and OM pools scanned, actor/effect ID arrays, relative shared Z displacement, helpers80179D1C/E30, scene translation matrices and entity flag updates.
80179D1C|filtered active-actor relative coordinate adjustment|Signed-short ID loop, activity/type gates, vector distance through801B5900, direction/mode checks and actor+18C subtraction.
80179E30|bitmap-selected effect coordinate adjustment|LSB-first bitmap at context+4C2E0, stride388 effects, nested signed-short ID loop, predicate800C3358 and float+48 subtraction. Exact212-byte C; caller-supplied unused r5 retained.
80179F04|positional stage-control request|Fixed mode/coordinates through fn_8018A220.
80179FB0|multi-actor character-dependent presentation|3748 bytes; linksD8..F0, character-indexed actors/node resources, animation and audio, timers, effects, fade/skip and final restore/reset.
8017AE54|actor-gated reusable stage transition|Count type7, mark typeCF, save context+160 into+15D, fn_80190A04, restore/reset and stage-control request.
8017AF3C|random-lane typeCF actor replenishment|Two +91 states; PRNG unsigned modulo3, pause/trigger and absence gates, spawn/flags, two vector endpoints and special variant2 override.
8017B0F8|one-shot linked entity flag update|At state0 lookup entity30, clear flag4, then advance state. 84 bytes, contextual compiler support only.
'''
labels={}
for row in LABELS.strip().splitlines():
 a,role,obs=row.split('|',2);labels['fn_'+a]=(role,obs)
M=[]
for f in F:
 name=f['name'];ins=f['instructions'];calls={c['target'] for c in f['calls']};root=REACH['paths'][name]['root'];selectors=[REG[name]] if name in REG else []
 if name in labels:role,obs=labels[name]
 elif f['size']==4:role,obs='empty registered/parallel event callback','Only blr; classified by callback registration/closure, never compiler evidence.'
 elif calls=={'fn_8018D1FC'}:
  role='static spawn-condition/group wrapper';obs='Relocated condition/group pointers, immediate count/options, and fn_8018D1FC; this is event content rather than the common processor implementation.'
 elif name in TABLES:role,obs='static event state-table dispatcher','Global table '+TABLES[name]['address']+' selected by record state/phase; ordinary indirect callback, not an observed instance vtable.'
 elif f['size']<=24 and not calls:role,obs='context output initializer','Short literal/global stores; contextual event classification only, not a compiler probe.'
 else:raise ValueError('Missing reviewed responsibility '+name)
 states=[dict(pc=hex(i['pc']),instruction=i['instruction']) for i in ins if re.search(r'\b(?:lbz|stb) .*0x9[0-3]\(',i['instruction'])]
 samplecalls=[dict(pc=hex(c['pc']),target=c['target']) for c in f['calls']]
 table_refs=[dict(table=t['address'],size=t['size'],entries=t['entries']) for t in T if name in t['users']]
 m=dict(function=name,start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",bytes=f['size'],unit='game/stage_scene_events_91_f7',category='game_c',factory_ready=True,confidence='medium',reconstructed_role=role,observations=obs,event_selectors=selectors,reachable_from_selector=REG[root],closure_path=REACH['paths'][name],state_accesses=states,calls=samplecalls,callers=[dict(function=c['function'],pc=hex(c['pc'])) for c in C if c['target']==name],static_tables=table_refs,data_references=f['references'],original_linked_sha256=f['linked_sha256'])
 M.append(m)
(A/'responsibility-map.json').write_text(json.dumps(M,indent=2)+'\n')
s='# Complete function map\n\nAll 165 extents cover 106,644 bytes exactly and match the original DOL. Each row is proposed game C compatible, factory ready subject to independent review. Responsibilities below are reconstructed labels, not recovered original names or canonical symbol changes. Tiny/empty callbacks inherit contextual classification and supply no compiler proof. Every row links original instructions; artifacts/responsibility-map.json carries call, state, table and data PCs plus registry-reachability proof. All original names, stage identities, full ABIs and resource meanings still require ordinary function research.\n\n| Start / symbol | End exclusive | Bytes | Registry selector or reachable family | Reconstructed responsibility and observations |\n| --- | --- | ---: | --- | --- |\n'
for f in M:
 label=','.join(f['event_selectors']) or 'via '+f['reachable_from_selector']
 s+=f"| [{f['function']}](artifacts/functions/{f['function']}.s) / `{f['start']}` | `{f['end']}` | {f['bytes']} | {label} | **{f['reconstructed_role']}**. {f['observations']} |\n"
(P/'function-map.md').write_text(s)
print('Mapped',len(M),'functions',sum(f['bytes'] for f in M),'bytes; manual annotations',len(labels))
