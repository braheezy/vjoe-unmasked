"""Attach reconstructed responsibilities to every validated original function."""
from pathlib import Path
import json,re
P=Path(__file__).resolve().parent
F=json.loads((P/'artifacts/inventory.json').read_text())
Q=json.loads((P/'proposal.json').read_text())
PTR=json.loads((P/'artifacts/function-pointer-xrefs.json').read_text())
CALLERS=json.loads((P/'artifacts/callers.json').read_text())
LABELS='''
80152B30|event 0x5e multi-phase actor/camera choreography|Major byte +91, 18 phases 0..17; linked actor/node transforms, resource waits, effect +158, float timers, skip/completion changes.
80153A54|event 0x5e exit and destination handoff|Six +91 phases; audio/camera/fade controls; context +C97=1, +158 from +C8C and +159 from +C8D+1.
80153DAC|event 0x5e actor Z clamp with margin|Two type 0x62 lookups, context +A70 gate, shared actor +18C comparisons and +/-150.0f. Exact 152-byte C probe.
80153E44|event 0x5d state-table dispatcher|Record +90 selects global table 80241CEC.
80153E7C|event 0x5d linked actor initialization|Waits on context +120/+A74; creates type 0x61 and two type 0x62 actors; stores +D8/+DC/+E0; initializes event state/counters.
80154008|event 0x5d mode-selected wave controller|Uses mode byte context +F1, typed actor count/filter, wave/count tables 80241C54..80241CD0, linked actors, counters +9C/+9E/+1A0 and cleanup.
801542B8|wave actor spawn variants|Selector comparisons 9/10/15/16/AE/BE; calls fn_8009F3C4 or fn_8009F4E8; copies/configures vector and velocity fields.
80154758|mark distant/special actors for removal|Scans context +4/+38 at stride 1270; special type/flags, absolute Y/Z differences, then sets +7A8 high bit.
80154844|count active actors excluding five kinds|Signed-short loop/count over stride 1270; active +8C bit, excludes C5/55/BC/2D/54. Exact 132-byte C probe; also used by outside fn_8015202C.
801548C8|hard actor Z clamp|Two type 0x62 lookup bounds and two shared +18C comparisons; unlike 53DAC, no margin or context gate.
80154938|event 0x5f state-table dispatcher|Record +90 selects global table 80241CF4.
80154970|event 0x5f object visibility and actor setup|Context +120/+144 selects object IDs/flags; creates linked actors at +D8/+DC/+E0; sets completion or advances state.
80154B84|event 0x5f completion and teardown|Persistent/context flag checks, actor/object activation, sound handle stop, record reset.
80154CAC|reposition type 0x42 actors and set persistence|Stride A88 pool from context +8/+3C; active type 42 gets +188 from +7B0 plus literal; sets context +C5C bit 04000000.
80154D28|event 0x5f skip/preparation router|Actor lookup, resource wait, stage preparation, camera setup, shared skip helper, then fn_80154E90.
80154E90|event 0x5f timed actor/fade sequence|Ten +93 subphases, linked +D8/+DC/+E0, short counters, persistent +120 bit 4000, effect/fade lifecycle and camera changes.
8015536C|event 0x60 state-table dispatcher|Record +90 selects table 80241D00.
801553A4|event 0x60 initializer|Writes +90=1; 12 bytes, contextual evidence only.
801553B0|event 0x60 camera/environment control|Context pause and +AB0 flags; writes camera-like channels +1AF4..+1B30; scans pool, matrix calls, entity-motion helper and nested interaction.
801556C4|event 0x60 nested interaction sequence|Three +92 phases; short selector tables, context flags, actor reset/control, camera presets and type 62 state wait.
80155970|adjust selected actor motion/attachment|Builds bounded actor pointer list with fn_800EA708; comparisons and transform adjustment via fn_800E9AD8; float actor fields updated.
80155B7C|event 0x61 state/cancellation and audio controller|Copies two callbacks from rodata 802093D0; cancelled path processes state, scans four linked pointers and sets +95=4 before reset; otherwise routes audio and state.
80155C9C|event 0x61 multi-actor environment setup|Mode-dependent four-short selector row; four type 3E spawns and additional type 41/42 actors; links D8..E4 and 108..120.
8015600C|conditional three-float actor field setter|Null guard; writes float arguments to +A4/+A8/+AC. 24 bytes, not compiler proof.
80156024|event 0x61 four parallel processors|Signed-short loop invokes four global callbacks at 80241D08 with the same event; not a per-instance vtable.
8015607C|event 0x61 first paired actor/trigger processor|Linked pairs, context +144/+A90 flags, event-local +D4 bits, actor spawns and control calls; audio/state helper fn_80156708.
80156388|event 0x61 second paired trigger processor|Additional linked pair/flag tests, mode-specific actor spawning, type 42 flag updates and control calls.
801565F4|event 0x61 third paired trigger processor|Context flag tests, linked type 42 +91/+7A8 updates, indexed control flags.
80156704|empty parallel event processor|Only blr; registered in table 80241D08, no compiler admission evidence.
80156708|paired actor state and positional audio propagation|Sets linked actor states via fn_800FE8C0 and emits positional requests with fn_80129E1C under context flag gates.
80156808|event 0x62 parallel processor and actor cleanup|Context +120 bit gates five-callback loop over 80241D18; always runs actor-pool helper fn_80156B14.
80156878|event 0x62 type 42 variant F spatial control|Lookup (42,F), compare shared Z against bounds, update +91 and test context +A90 indexed bit to call control service.
8015691C|event 0x62 type 42 variant 10 spatial control|Same family as 56878; separate variant and bound literals.
801569C0|event 0x62 type 42 variant 11 spatial control|Same family as 56878; separate variant and bound literals.
80156A64|event 0x62 type 42 variant 12 spatial control|Same family, additional constant/state spelling; shared Z and indexed context trigger bits.
80156B10|empty parallel event processor|Only blr; registered in table 80241D18.
80156B14|event 0x62 actor pool control pass|Stride 1270 pool scan, active type 8D/flag/state tests and fn_800FE8C0.
80156BC0|event 0x63 shared scripted sequence and oscillation|Delegates to fn_8018F640; type 89 actor +188 math motion, event +1A0/+C4, vector/node update.
80156D44|event 0x64 conditional reset/state dispatch|Context +120 bit 2000 resets record; otherwise +90 indexes 80241D2C.
80156D94|event 0x64 actor/camera/resource setup|Shared actor position/angle constants, camera/effect request, resource wait/start and context +A90 bit 40.
80156E5C|event 0x64 persistence and cleanup|Sets context +120 bit 2000, clears +A78/+A90 bits, control reset and record reset.
80156EBC|event 0x64 timed stage-flow phase|Four +91 phases; short +9C counter, context +AB0 gate, copies saved progression word and calls fn_80003568.
80157058|event 0x65 state-table dispatcher|Record +90 selects table 80241D38.
80157090|event 0x65 initializer|Writes +90=1; 12 bytes, not compiler proof.
8015709C|event 0x65 final positional control/reset|Calls fn_8018A220 with coordinate literals then resets record.
80157100|event 0x65 nested script router|Context +120/+AB0 start gates, +91 phases, shared skip/preparation and fn_801571F8; progression flags on skip.
801571F8|event 0x65 timed actor/fade phase|Nested +92 stages, shared actor action, camera setup, resource/effect controls and event completion.
80157400|event 0x68 multi-actor encounter router|Three +90 states; creates several linked actors with variant persistence bits; phases fn_80157664 and fn_801578C0; cleanup/position gate.
80157664|event 0x68 linked actor/node update|Local vectors, memset, actor lookup and node transform calls, linked actor state changes.
801578C0|event 0x68 spawn-group/scripted transition|Large +92 state switch; local descriptor/group arrays, fn_8018D1FC, mode/pool gates, resource waits, scene/camera setup, flag and completion handoff.
801580BC|event 0x66 staged three-actor interaction|Nested +90/+92 phases, three linked actors, repeated spawn/control/audio pairs, timer and cleanup.
80158554|event 0x67 timed multi-actor/effect choreography|Nine +91 phases, context +144 gates, many actor resets, transformed effect spawn, counters and final context flags/reset.
80158A90|empty event 0x69 callback|Only blr; directly registered in event registry, contextual game C only.
80158A94|event 0x6a state-table dispatcher|Record +90 selects table 80243470.
80158ACC|event 0x6a initializer|Writes +90=1; not compiler proof.
80158AD8|event 0x6a mode-selected spawn descriptors|Two +91 phases; context +120 bit 4000 chooses reset/next phase or 24 condition/group pairs at 80242B6C/80242AAC versus 80243350/80243290. Exact 168-byte C probe.
80158B80|reset spawn-group event scratch|Clears byte 19C, word D4, short counters, float A4..B0 and 16 signed-short entries at 1A0.
80158BE0|event 0x6b state-table dispatcher|Record +90 selects 802437A4.
80158C18|event 0x6b initializer|Writes +90=1; not compiler proof.
80158C24|event 0x6b single spawn-group callback|One condition/group pair at 80243798/80243790; fn_8018D1FC option 1.
80158C5C|event 0x6c state-table dispatcher|Record +90 selects 802437AC.
80158C94|event 0x6c linked actor setup|Spawns type 38 and related actor, shared scene setup/camera/action and helper fn_80194208.
80158E48|event 0x6c teardown|Shared actor flag cleanup, fn_8018A744 and record reset.
80158EA4|event 0x6c paired action/timing phase|+91/+92 phases, linked D8/DC actors, short counters and fn_80194208/audio requests.
80159040|event 0x6d state-table dispatcher|Record +90 selects 802437B8.
80159078|event 0x6d actor/attachment setup|Spawns linked actors, fn_800EA618 attachment, initializes state/markers.
8015924C|event 0x6d spatial/camera response|Context flags, proximity helper fn_80189E50, two short marker/control branches and actor coordinate/velocity changes.
80159458|event 0x6e cancellation/state dispatch|Context +124 gate resets; +90 indexes 802438AC; linked actor short +D8 bit update.
801594DC|event 0x6e actor/resource introduction|Spawns actors from data, lookup/control and resource start; scene preparation and event counters.
8015966C|event 0x6e resource completion/cleanup|Resource poll/start/stop, actor state and context control helpers, final record reset.
801597B8|event 0x6e nested sequence router|Skip test with local vector and shared actor literal; +91 selects table 802438B8, writes shared coordinate before dispatch.
8015988C|first scripted camera preset|Six float camera arguments to fn_80004FF8 then camera record +18 scalar; used by fn_8015A0D4.
801598F8|second scripted camera preset|Parallel literal camera preset; used by fn_8015A6E8.
80159964|third scripted camera preset|Parallel literal camera preset; used by fn_8015A0D4.
801599D0|fourth scripted camera preset|Parallel literal camera preset; shared by fn_8015A3F8/A6E8/A8AC.
80159A3C|event 0x6e long actor/camera/resource phase|Large sparse +92 switch, linked D8 actor, timed-resource table 8024381C via fn_801920D0, actor actions, counter gates and next major phase.
8015A0D4|event 0x6e second actor/camera phase|+92 stages, short counters, actor action/interaction helpers and first/third camera presets, advances major phase.
8015A3F8|event 0x6e third actor/camera phase|+92 stages, actor transforms, short +9C counters and fourth camera preset.
8015A6E8|event 0x6e fourth actor/resource phase|Actor/action calls, resource emission, second/fourth camera presets, counter-based phase advancement.
8015A8AC|event 0x6e final actor/camera/resource phase|Larger +92 timed sequence, fourth camera preset and actor/resource helpers; advances +91 and actor state.
8015ACC0|event 0x71 scripted completion router|Common skip/reset, preparation, resource/control waits, linked actor release and event reset.
8015ADAC|event 0x6f reusable transition wrapper|Actor pool count gate and fn_80190A04; initializes event +91/+92 and advances +90.
8015AE2C|event 0x70 conditional actor presence|Only at +90=0 and game gate clear; queries type C7 and spawns type DA if absent.
8015AEB8|event 0x72 persistent environment initialization|Reads +124/+144 flags, spawns and attaches numerous actors, maps saved bits into current triggers, updates persisted choices and calls spawn/control engine.
8015B5E4|event 0x76 timed shared-context presentation|Short counter, record reset gate, scene/camera controls, fn_8019D768 and restore helper.
8015B794|event 0x7c two-condition controller|Selects fn_8015B7CC and fn_8015BA88 under context flags.
8015B7CC|event 0x7c actor/effect preparation|Spawns/looks up actors, creates an effect via fn_800C503C, initializes actor/effect fields and event phase.
8015BA88|event 0x7c triggered actor update|Actor spawn/lookup and context conditions drive event/actor state.
8015BBF8|event 0x7b actor scan and timed state change|Uses fn_8015BD7C with phases, short timer +9C and fn_800FE8D8; record reset gate.
8015BD7C|find active type 0x5d actor in requested phase|Stride 1270 scan, +8C low bits=3, +94=5D, +90=1 and +91 equals input; returns pointer or null.
8015BDF8|event 0x7a timed actor flag/camera control|Short timer, scene setup/action, fn_80192CE4 flag mode helper and cleanup/reset loops.
8015BFFC|event 0x75 resource/actor introduction sequence|Sparse +90 phases including 100..102; persistence bit, resource start/poll, actor/node animation, camera/fade channels, teardown and reset.
8015C558|event 0x78 gated positional control|Game +A70 gate and +AB0 signed flag test, coordinate literals to fn_8018A220.
8015C5B8|event 0x79 gated positional control|Similar game gate, different coordinates/mode.
8015C60C|event 0x7f periodic context output|Two states; float timer +A4 wraps by 2pi, double math helper and divisor, writes context +1B20.
8015C6A4|event 0x90 gated periodic context output|Pause/trigger gates and divisor 5.0/20.0 choice around double helper; timer 0.01f and 2pi. Exact 256-byte C probe.
8015C7A4|event 0x9e initialized periodic output|Calls fn_80005378 once; float timer, double math and context +1B20 as in related controllers.
8015C854|empty event 0x77 callback|Only blr; directly registered in event registry.
8015C858|event 0x7d state-table dispatcher|Record +90 selects 802438D4.
8015C890|event 0x7d actor and spatial-control setup|Spawns D3/94, creates position bounds via fn_8000583C, stores actor link and control pointer, persistent/context gate may reset.
8015C9E0|event 0x7d active actor/camera phase|Nested +91 stages, shared scene/camera/action and positional audio, then restore/reset.
8015CBD0|event 0x7e timed actor interaction|Spawns/controls actor, vector/node updates, short counters, stage/positional audio calls and actor response.
8015D050|event 0x73 mode-selected six spawn groups|Context +124 bit 40 chooses conditions/groups 80243FE0/80243FB0 or 80243D2C/80243CFC; count 6.
8015D0B8|event 0x74 single spawn-group callback|Conditions/groups 80244030/80244028; count 1.
8015D0F0|event 0x80 persistent shared effect/display setup|Two states; +128 flags, handle release/allocation at context +1DD4/+1E30, matrix/vector routine for +1DFC, then persistence bit update.
8015D1C0|event 0x86 actor and shared effect/display sequence|Actor/action/camera/audio, short timing and +1DD4/+1E30 handle reset/allocation, matrix/vector calls and cleanup.
8015D554|event 0x84 gated positional control|Game flag gate; coordinate literals passed to fn_8018A220.
8015D5A8|event 0x85 gated positional control|Parallel positional control callback with separate coordinates.
8015D5FC|event 0x81 conditional single spawn group|Queries type 51; if absent and context +128 bit set, passes one descriptor/group pair to fn_8018D1FC.
8015D664|event 0x82 single spawn-group callback|One pair at 802440DC/802440D4.
8015D69C|event 0x83 timed actor sequence|State/counter, scene/camera setup, actor lookup/control, and restore/reset.
8015D92C|event 0x87 cancellation/state dispatch|Context +128 bit 10000000 resets; otherwise +90 selects 802440E8.
8015D97C|event 0x87 initializer with scene/audio setup|Shared scene preparation and audio request; initializes state.
8015D9C4|event 0x87 final actor/control cleanup|Actor state/flags, camera/presentation restore, linked actor lookup and event reset.
8015DB74|event 0x87 active multi-phase actor control|Nested +91 phases, actor spawn/lookup, camera and transform calls, linked counters/state.
8015DE80|event 0x88 periodic paired position effects|Persistence gate, object flag setup, game frame/time-scale modulo, two positions passed to fn_8015E410.
8015E03C|event 0x8c actor-activity-driven effects|Scans up to 128 actor pointers; activity tests, fn_8015E5D8, paired emitters, frame period, audio handle and object visibility/opacity flags.
8015E410|randomized position effect emission|Game PRNG fn_8019D630, effect allocation/configuration fn_800C513C/52FC, random motion/flags; also called by outside fn_80172C68.
8015E5D8|periodic actor-relative randomized effects|Frame/time-scale gate, actor/node origin, several game PRNG calls and effect allocation/configuration; shared with outside fn_80172C68.
8015E89C|empty event 0x8b callback|Only blr; directly registered in event registry.
8015E8A0|event 0x89 single spawn-group callback|One condition/group pair at 802440FC/802440F4.
8015E8D8|event 0x8a single spawn-group callback|One condition/group pair at 8024413C/80244134.
8015E910|event 0x8d long actor/camera/resource choreography|5,348 bytes; sparse +90 switch, linked actor D8, timers/short counters, many action and camera phases, scheduled resource tables 80244148/60, skip and final reset.
8015FDF4|event 0x8e sparse completion/teardown|States 0,1,100,101,110; common preparation/waits, two linked releases, actor positional restore and event reset. Exact 272-byte C probe.
8015FF04|event 0x8f multi-actor scripted sequence|4,644 bytes; links D8..EC, sparse +90 phases, reusable stage transition, timed fades/camera/actor actions, math motion, scheduled resources at 80244184 and cleanup.
'''
labels={}
for l in LABELS.strip().splitlines():
 a,role,obs=l.split('|',2);labels['fn_'+a]=(role,obs)
assert set(labels)=={f['name'] for f in F},({f['name'] for f in F}-set(labels),set(labels)-{f['name'] for f in F})
M=[]
for f in F:
 seg=next(s for s in Q['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
 reg=[{'slot':hex((int(x['address'],16)-0x802495cc)//4),'address':x['address']} for x in PTR if x['function']==f['name'] and 0x802495cc<=int(x['address'],16)<0x80249a44]
 M.append(dict(function=f['name'],start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],unit=seg['unit'],category=seg['category'],factory_ready=seg['factory_ready'],responsibility_reconstructed=labels[f['name']][0],observations=labels[f['name']][1],event_registry=reg,direct_calls=[dict(pc=f'0x{c["pc"]:08X}',target=c['target'],address=f'0x{c["address"]:08X}') for c in f['calls']],direct_callers=[dict(function=c['function'],pc=f'0x{c["pc"]:08X}') for c in CALLERS if c['target']==f['name']],data_references=[dict(pc=f'0x{r["pc"]:08X}',symbol=r['symbol'],address=f'0x{r["address"]:08X}',instruction=r['instruction']) for r in f['references']],linked_sha256=f['linked_sha256']))
(P/'artifacts/responsibility-map.json').write_text(json.dumps(M,indent=2)+'\n')
text='# Complete function map\n\nAll 125 extents and linked instructions were validated against the GVJE08 original DOL. Names below are reconstructed responsibilities, not proposed canonical renames or recovered source filenames. Numeric event selectors are measured registry slots. All rows are proposed `game_c`, factory ready subject to independent review. Empty/short setter functions receive contextual classification; they are never compiler probes. Scenes, actor character names, resources and original source language/file identity remain unresolved. Full instruction evidence is linked per row; machine-readable call/data addresses are in artifacts/responsibility-map.json.\n\n'
for s in Q['segments']:
 text+=f'## {s["unit"]}\n\n| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observations |\n| --- | --- | ---: | --- | --- |\n'
 for f in M:
  if f['unit']==s['unit']:text+=f'| [{f["function"]}](artifacts/functions/{f["function"]}.s) / `{f["start"]}` | `{f["end"]}` | {f["size"]} | {f["responsibility_reconstructed"]} | {f["observations"]} |\n'
 text+='\n'
(P/'function-map.md').write_text(text)
print('Mapped',len(M),'functions',sum(f['size'] for f in M),'bytes')
