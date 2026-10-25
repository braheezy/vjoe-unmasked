"""Combine hand-inspected responsibilities with exact extents and original PCs."""
from pathlib import Path
import json, re

P=Path(__file__).resolve().parent
A=P/'artifacts'
F=json.loads((A/'inventory.json').read_text())
Q=json.loads((P/'proposal.json').read_text())
E=json.loads((A/'event-reachability.json').read_text())
C=json.loads((A/'callers.json').read_text())
T=json.loads((A/'tables.json').read_text())
ROOTS={r['target']:r for r in E['roots']}

# Semantic names are reconstructed. The right-hand observations were checked
# against the saved assembly, including large handlers and boundary neighbors.
LABELS='''
8013C228|long actor/camera/resource sequence|Sparse major-state +90 dispatch, linked D8..E4 actors, actor/object setup, audio/resource cues, fades/camera changes and skip/completion paths. Calls all seven local helpers directly or through EAD8.
8013E13C|scheduled resource and presentation cues|Global schedule word context +524F8 comparisons (45E through 21CD) and event float +A4 cues; resource selection via 8011825C, object calls, camera/presentation cues and fade requests.
8013E638|fixed multi-effect burst|Thirty explicit calls to 800D2FE4 with literal coordinates/selectors and short parameters; no result flags are modified in this helper. Timed by parent event at +9C=FA.
8013EAD8|twelve-position effect burst|Camera/presentation cue followed by twelve calls to local EC9C with explicit integer coordinates and rendering parameters.
8013EC9C|integer-position effect construction|Converts three integer coordinates to a stack float vector, allocates effect 34, writes +120/flags D0 and configures color/scale-like parameters via 800C52FC.
8013ED90|object-set flag toggle|Mode 1 sets flag 4 for lookup IDs 120..12C; other mode clears it. 660-byte exact ordinary C probe.
8013F024|timed three-object flag toggle|Short +A0 selects flag-4 set/clear for IDs 4E/142/244; float +A8 increments by 1 and integer threshold >1 flips the short and resets timer. 264-byte exact C probe.
8013F12C|late effect/display setup|Three 800D2FE4 calls, result D0 bit 8000, context A98 mask 500, display flags and half-width/height floats from context AC/B0.
8013F2AC|persistent environment and actor population|Context 144/A90/A98 flag gates, shared environment floats 1BC8/1BA8, object lookups, repeated actor spawns, counters 1A0/1A2 and persistent trigger tests.
8013F924|difficulty-selected spawn-wave controller|Copies stack-local descriptor sets from 80207584..802079A4, scans a game pool, phases +91 and context difficulty +F1 select groups passed to 8018D1FC.
8013FE30|event initialization and cancellation gate|Shared gate 8018B66C can reset record; otherwise preparation, actor/resource setup and major-state advance.
8013FF2C|parallel scripted sequence router|Major substate +91 invokes four local processors (camera CE, actor CD, resource CC, linked actors +92), skip/cleanup and audio waits.
80140338|scripted camera interpolation processor|Byte +CE and short +9C drive context camera channels, double math helper 801B527C, coordinate transform and 800E91BC interpolation.
8014066C|timed shared-actor action processor|Byte +CD, short +9E countdown, three 800F93A4 action requests and actor +104 float update.
80140758|timed resource and presentation processor|Eleven +CC phases, resource 8018B2E8 requests, short counters, audio polling, camera preset changes and shared actor state changes.
80140CDC|multi-actor appearance and motion processor|Eight +92 phases, fade handle lifecycle, three linked actor spawns D8/DC/E0, alpha/scale/motion fields and 801C86F8 matrix/vector calls.
8014148C|event scene/audio initializer|Calls preparation 8018A344, actor setup 8009F65C and audio helper 8012A478 before major state advance.
801414D4|linked-actor teardown and camera restore|Two +91 phases, 800D7704, lookup and record-linked actor flags, camera interpolation helper 8019D768 and final event reset.
80141728|nested actor/camera choreography|Nine +92 phases with two linked actors, short A0/A2 timers, spawns, action waits, camera channels, sound cues and final major-state transition.
80141DB8|timed event preparation|Two +91 phases; float A4 advances by context +52484 until >60; preparation then sets context A80/A70 bits and resets event state/phase. 172-byte exact C probe.
80141E64|actor arrival and camera/action sequence|Five +91 phases, linked D8 actor spawn, short A0 countdown, camera setup, sound/action calls and actor state-dependent cleanup.
801421B4|event completion and reset|Calls 8018B500(2D,3,1), 8018A744(event,0), then 8019CF9C(event).
80142254|event actor/audio initialization|Sets context A80 bits F8000, audio mode (0,9), scene preparation, actor resources, action 30 and event state 1.
801422E0|parallel camera/actor/effect event router|Four +91 phases, skip helper, calls local CC/92/CD processors and randomized actor helper, then camera/control/audio restoration and record reset.
801424B0|audio/resource wait processor|Byte CC waits for 800D7A54 then audio start/poll and 8012A0E4; controls own phase.
8014253C|camera and secondary-actor phase processor|Four +92 phases, context 1AF8..1B24 camera channels, CC gates, short 9E countdown and 800F4A14 actor state updates.
801427D0|shared-actor action/timing processor|Eight +CD phases; +92 gate, 800F93A4 actions, A0/A4 timing, shared actor 188/7EC changes and major-phase advance.
80142A3C|randomized attached-actor displacement|Major/secondary actor phases, two game-random float calls 8019D704, 7AC..7B4 vectors, sound cue and position/rotation updates.
80142C14|event resource gate and scene setup|Two +91 phases; lookup, audio poll and scene initialization; writes context A80 flags and major/substate.
80142D44|event flags and linked-actor completion|Shared/context flags, linked D8/DC high-bit flags, 8018A744 and record reset.
80142DE0|paired-actor camera sequence|Five +91 phases, D8/DC actors, actor spawns/actions, camera preset, countdown A0 and completion state.
801430EC|four-linked-actor setup|Two +91 phases, context flags/resources, three transformed actors and an additional actor at E4, alpha/scale parameters and link readiness gate.
8014355C|scripted event teardown|Three +91 phases, releases three actor links, marks E4, resets camera/shared actor fields, audio polling and final record reset.
801436CC|long scripted actor/effect/camera phase|Eleven +91 phases, static resource schedule 8023E720, three-link processing, repeated camera presets/countdowns and local effect/motion helpers.
80143F10|linked-actor motion/fade update|Interpolation 800E91BC, vectors 7AC/7B0, matrix/vector call, +91 phase and alpha +277 update followed by release.
801440A0|randomized actor-relative effect emitter|Origin from event E4, effect allocation 800C503C and game-random helpers set velocity, orientation/lifetime-like fields and flags.
8014419C|parallel transition-to-next-stage router|Four +91 phases, shared preparation, CE/empty/CD processors, action 800FE8C0 and context C97/159 completion writes.
801442A0|camera-channel initialization processor|Byte CE changes camera mode then maintains context 1AF8 from a literal.
8014431C|timed actor/fade transition processor|Three +CD phases, short A0 timers, shared actor action 800F93A4/800FE808, camera channels and fade effect before advancing parent.
801444CC|variant-dependent shared-actor setup|Context variant comparisons 1/4, shared actor flags/actions, motion setup and event state 1.
80144598|event restoration/audio wait|Three +91 phases, context variant tests, scene restore, audio poll and actor state updates.
80144680|variant-selected fade and camera positioning|Three +91 phases, effect handle, variant-dependent camera/actor coordinates and short countdown before changing major state.
80144860|two-actor encounter setup|Cancels on context 144 flag, allocates linked D8/DC actors, initializes positions/vectors, prepares resources and changes state.
80144B70|two-actor encounter cleanup|Two +91 phases, actor lookup/control, saved vector restoration, shared flags and audio wait ending in actor-state change.
80144E04|two-actor scripted motion and camera sequence|Twelve +91 phases, skip branch, timed camera presets, quadratic helper 455B0, actor joint/vector math, sound and audio substates.
801455B0|quadratic actor trajectory update|Float parameter B0 and endpoints 7AC/7B4/7C4/7CC form two quadratic channels using fmadds; advances by A8*context time scale and sets actor flags.
8014564C|post-encounter recovery and actor replacement|Seven +91 phases, linked actor liveness gate, shared scene/camera restore, timed motion and actor replacement followed by audio wait/reset.
80145A60|persistent multi-actor environment control|Variant/flag-dependent initialization, many actor spawns/attachments, linked FC..108 pointers, actor/object pool passes and game context triggers.
801468B0|environment actor and bounds setup|Creates actor/bounds via 800F47C8/8000583C, variant-dependent linked actors and major-state advance.
80146A8C|triggered paired-actor camera transition|Substates 0/A/14, context flag triggers, linked DC/E0 actions and sound, timed camera interpolation and scene restoration.
80146E7C|intermediate actor movement and scene restore|Three +91 phases, effect releases, camera preset, linked actor Y motion, sound/timer and next major phase.
80147040|final triggered actor movement and reset|Three +91 phases, context trigger gate, actor movement/camera/audio, context completion bits and record reset.
801472A8|variant-dependent actor/bounds initializer|Creates two actor/control objects, actor/bounds setup and context persistence gate; may reset instead of activating.
801474B4|triggered actor movement and persistence|Three +91 phases, context A90 mask, scene/camera setup, actor movement/audio, completion bits and event reset.
801476E0|single actor and bounds initializer|One-time actor/bounds creation and parameter setup, then event major state increments.
801477C8|alternate triggered actor movement|Three +91 phases, context A90 mask 30000000, camera/audio/movement, persistence and reset.
801479C4|actor/bounds initialization with completion gate|Creates linked actor and bounds; context 144 persistence can mark/reset record.
80147AB4|spawn-gated actor/camera transition|Four +91 phases; one descriptor pair at 8023E894/8023E89C, camera setup, actor movement/audio and next major phase.
80147CC8|final actor/camera transition and completion|Three +91 phases with context trigger mask, actor movement/audio, completion bits and record reset.
80147EF4|multi-actor/bounds setup for proximity sequence|Creates several linked actors and an A4/A8 control object, stores links and resets timers/phase.
801480BC|proximity-driven actor/effect sequence|Four +91 phases, PRNG delay, vector distance/root helper, eight-corner effect emission through 48914, audio/fade and scene setup.
8014858C|intermediate triggered actor transition|Three +91 phases, camera/actor movement and sound, timer, context completion bit and next major phase.
8014872C|final triggered actor transition|Three +91 phases, context trigger, camera/audio/actor movement, E0 control data and final record reset.
80148914|randomized positional effect emission|Effect allocation/configuration, supplied vector and float parameters, two game PRNG low-bit tests choose effect flags. Also called by outside actor controller 80035D78.
80148A00|shared scripted-sequence wrapper|Literal position and parameters passed to reusable 8018F640 sequence controller; no local state table.
80148A48|variant-selected staged actor transition|Three +90 phases; preparation and fade/audio waits, character-variant positioning, actor action and shared flags.
80148CCC|four-actor scene initializer|Creates D8..E4 actor links, initializes motion/scale and advances major state.
80148EC8|multi-actor cinematic phase|Five +91 phases; camera, linked actors, fade/audio waits, timed 8018F10C effects, interpolated motion and next phase.
80149430|variant-selected scene ending and cleanup|Four +91 phases; alternate vectors/resources, linked actor motion, timed effects, camera restore, actor release, context flags and event reset. Also registered in external callback table 80244C90.
801499F8|proximity-controlled effect helper callback|Context flag gate, actor lookup 800F4A14, local vector and 8019284C proximity-effect lifecycle; resets timer on gate failure.
80149AD8|twenty-four spawn descriptor groups|Passes count 18 hex and condition/group arrays 8023F928/8023F868 to shared spawn processor 8018D1FC.
80149B54|single spawn descriptor group|Passes one pair 8023FADC/8023FAD4 to 8018D1FC.
80149BC4|persistent four-actor setup|Creates four actor links, sets phases from context 144 bits and advances major state.
80149DF0|four-linked-actor bitmap flag update|Signed-short loop over four links; kinds 1C/23 consult adjacent MSB-first context AE8 bitmap bits indexed by variant +95; updates flag 4. Probe remains DIFF, not admission evidence.
80149EE8|three-phase progression handoff|Context AB0 trigger, parallel CE/CD/92 processors and completion setting C97=1 and incrementing context 159.
80149FBC|fade countdown progression processor|Byte CE creates a fade request, sets short 9C=78 hex and increments major subphase after signed countdown underflow.
8014A04C|one-time CD flag initialization|Sets byte CD from 0 to 1, otherwise returns. Too small for compiler evidence.
8014A064|one-time secondary-phase initialization|Sets byte 92 from 0 to 1, otherwise returns. Too small for compiler evidence.
8014A0CC|scene preparation and shared actor action|Sets state=1, preparation (1,0), resource (1F,4,6), shared actor action (2,0,1,5). Exact 104-byte C probe.
8014A134|parallel actor/camera/audio scene router|Three +91 phases, skip vector, local CE/CD/92 processors, actor lookup/position restore and scene cleanup.
8014A240|camera/fade transition processor|Two +CE phases, actor lookup, fade, camera channels, countdown and secondary phase advance.
8014A418|shared-actor action and position processor|Three +CD phases; action requests, shared actor Z increments, lookup/position gate and parent-phase advance.
8014A4E4|actor position and sound sequence processor|Five +92 phases; sound cues and actor X movement, synchronizes CD phase and clamps endpoint.
8014A658|actor/spawn-controller initialization|Creates actor via 800F47C8 and a descriptor/controller via 8009F4E8; sets A8 and state 1.
8014A73C|event scene restore and reset|Sets context A90 completion bit, calls 8018A744 then record reset.
8014A784|difficulty-selected encounter and cinematic|Eight +91 phases, actor state comparisons, difficulty-specific spawn descriptors, linked actors, fade/camera/audio waits, randomized effects and actor-pool cleanup.
8014AE5C|actor-state gated scene preparation|Two +91 phases; shared actor state gate, resource setup, sound and next major state via 800FE8C0.
8014AF40|audio-stop and scene cleanup|Checks positional audio, optionally stops handle 1C0, sets context A90 bit 40000, restores scene and resets event.
8014AFA8|actor-state interaction and timed camera sequence|Four +91 phases plus +92 shared-actor action path; skip gate, actor lookup/state waits, timed camera and action changes.
8014B26C|attached paired-actor setup|Creates DC parent and E0/E4 actors, attaches both, initializes flags/actions and maintains via B8EC; trigger starts scene/resources.
8014B54C|paired-actor completion state machine|Three +91 phases; node flags +304, preparation, calls B8EC twice, waits for context A90 mask 30000000, resets record. Exact 196-byte C probe.
8014B610|paired-actor scene and action sequence|Seven +91 phases plus +92 shared action path; camera/movement/sound, paired Y updates, B8EC maintenance and completion-mask reset.
8014B8EC|paired-actor motion/flag maintenance|Context time scale multiplies literal into +7EC; flags 8C/7A8 and actor bytes 830/796/2C0 updated.
8014B990|spawn-controller and linked actor initialization|Two +91 phases, 8009F4E8 descriptor actor, context-selected variant +95 and additional actor/action setup.
8014BACC|scene restore and record reset|Calls 8018A744(event,0) and 8019CF9C(event).
8014BB04|three-wave encounter controller|Stack-local descriptors 802084C8..80208640, four +91 phases, actor-state gate, trigger writes, successive 8018D1FC groups and actor absence/completion waits.
8014BE5C|variant-dependent actor encounter/camera sequence|Sparse +90 phases, object flag changes, actor attachment/resources, timed camera/sound/action sequence and cleanup.
8014C2A8|triggered single-actor cinematic|Nine +90 phases, actor spawn, context gate, shared action/camera/audio/timer sequence and record reset.
8014C634|four-actor trigger and periodic spawning|Two +90 phases, persistent context flags, multiple linked actor/control spawns, per-trigger visibility bits and timed CF18 calls.
8014CAD4|actor-pool proximity/environment trigger|Two +90 phases, environment channels 1BA8/1BBC/1BC8, pool scan with 80189E50, scene/camera sequence and three actors on completion.
8014CE20|local single spawn-group event|Copies condition/group data 80208768/80208794 to stack, cancellation gate then calls 8018D1FC.
8014CF18|configured actor spawning helper|Spawns actor, sets action/flags, target coordinate/motion fields and bytes; float parameters carried across calls. Shared with outside 80150380.
8014D014|persistent trigger activation|Cancellation gate, context AB0 bit test, actor activation, 8018B180 and 800F46B0, then advances state.
8014D098|difficulty-selected multi-wave encounter|Stack descriptors 802087AC..80208968, four +90 phases, context cancellation, wave-counter thresholds 9/3 followed by a difficulty-selected group and actor absence waits.
8014D544|paired actor/camera encounter sequence|Five +90 phases, context trigger/cancellation, linked actors, camera interpolation, sound, difficulty-selected completion spawns and cleanup.
8014DAA8|long variant and trigger-dependent scene sequence|Twelve +90 phases, actor lookups, resources/camera/actions, shared 8018F640 transition, attachment, random actor motion and completion.
8014E15C|periodic effect and actor/camera sequence|Three +90 phases, actor/controller setup, PRNG-driven effects, context trigger, camera and timed 8018F10C presentations followed by restore.
8014E644|alternate local single spawn-group event|Stack copies condition/group data 80208ADC/80208B08, cancellation on context 144 bit then shared spawn processing.
8014E780|twenty-five spawn descriptor groups|Passes count 19 hex and arrays 80240988/802408C0 to 8018D1FC.
8014E7F0|spawn-event descriptor initialization|Shared 8018CA28 with one condition/group pair then state=1.
8014E83C|single initialized spawn-group update|Uses the same 80240B10/80240AE8 pair and count 1 through 8018D1FC.
8014E8D0|persistent actor-spawn initialization|Context 144 low bit 8000 controls actor subphase; fixed spawn parameters, then state advances.
8014E988|persistent event dispatcher and early exit|Context 11C bit 8000 writes shared actor channel/reset, otherwise state +90 selects table 80240B5C. Active handler is outside scope.
8014E9E8|event 54 actor/audio setup|Two +91 phases, linked D8 actor, 21+1 context pointer flag updates, shared actor handle cleanup, action/audio readiness and transition to outside active handler.
8014EBE0|event 54 teardown and destination persistence|Two +91 phases, audio poll, restores shared actor vector 80208B4C, spawns replacement, releases links, sets context 11C bit 8000 and resets record.
'''
labels={}
for line in LABELS.strip().splitlines():
    address,role,obs=line.split('|',2)
    labels['fn_'+address]=(role,obs)

rows=[]
for f in F:
    name=f['name']; membership=E['memberships'][name]
    table=[t for t in T if any(x['function']==name for x in t['xrefs'])]
    if name not in labels:
        if name in ROOTS and table:
            role='state-table event dispatcher'
            obs='Record byte +90 indexes static table '+', '.join(t['address'] for t in table)+'. Context gates, when present, restore/reset the event before dispatch; callback target is global, not a per-instance virtual table.'
        elif f['size']==12:
            assert any(i['instruction']=='stb r0, 0x90(r3)' for i in f['instructions']),name
            role='major-state initializer'
            obs='Three instructions: loads 1, stores event byte +90, returns. Contextual classification only; not compiler evidence.'
        elif f['size']==4:
            assert f['instructions'][0]['instruction']=='blr',name
            role='empty gameplay callback'
            obs='Only blr; linked from the event closure. No independent semantic/compiler identity.'
        else:
            raise ValueError('Missing inspected responsibility: '+name)
    else: role,obs=labels[name]
    segment=next(s for s in Q['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
    rows.append(dict(function=name,start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],
        unit=segment['unit'],category=segment['category'],factory_ready=segment['factory_ready'],
        event_selectors=membership,responsibility_reconstructed=role,observations=obs,
        direct_calls=[dict(pc=hex(c['pc']),target=c['target'],address=hex(c['address'])) for c in f['calls']],
        direct_callers=[dict(function=c['function'],pc=hex(c['pc'])) for c in C if c['target']==name],
        references=[dict(pc=hex(r['pc']),symbol=r['symbol'],address=hex(r['address']),instruction=r['instruction']) for r in f['references']],
        linked_sha256=f['linked_sha256']))
assert len(rows)==151 and set(labels)<={f['name'] for f in F}
(A/'responsibility-map.json').write_text(json.dumps(rows,indent=2)+'\n')
text='# Complete function map\n\nAll 151 extents and original linked bytes were checked against the GVJE08 DOL. Responsibilities are reconstructed descriptions, not recovered original names or canonical renames. Event selectors are measured registry indices. Every row is proposed game C for independent admission review; the tables/empty initializers inherit contextual classification and supply no compiler proof by themselves. Each linked assembly file preserves all original instruction PCs. Exact call/data PCs are in artifacts/responsibility-map.json.\n\n'
for s in Q['segments']:
    text+=f'## {s["unit"]}\n\n| Function / start | End exclusive | Bytes | Event | Reconstructed responsibility | Observations |\n| --- | --- | ---: | --- | --- | --- |\n'
    for f in rows:
        if f['unit']==s['unit']:
            text+=f'| [{f["function"]}](artifacts/functions/{f["function"]}.s) / `{f["start"]}` | `{f["end"]}` | {f["size"]} | {", ".join(f["event_selectors"])} | {f["responsibility_reconstructed"]} | {f["observations"]} |\n'
    text+='\n'
(P/'function-map.md').write_text(text)
print('Mapped',len(rows),'functions and',sum(f['size'] for f in rows),'bytes')
