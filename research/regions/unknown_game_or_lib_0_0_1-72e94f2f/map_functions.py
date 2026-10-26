"""Reconstructed names from instruction/registry inspection; no canonical names changed."""
from pathlib import Path
import json, re
P=Path(__file__).resolve().parent
A=P/'artifacts'
F=json.loads((A/'inventory.json').read_text())
Q=json.loads((P/'proposal.json').read_text())
E=json.loads((A/'event-reachability.json').read_text())
C=json.loads((A/'callers.json').read_text())
T=json.loads((A/'tables.json').read_text())
LABELS='''
80129E1C|request_actor_positional_sound|Game/context and actor flag gates; transformed or direct actor position, listener distance, attenuation/pan and shared sound overrides, then sound request 8012032C. 632 bytes; 812 observed direct call sites including one local wrapper.
8012A094|set_sound_request_gain|Calls sound control 801205AC(handle,8,gain) and returns whether result is zero.
8012A0C4|query_sound_group_entry|Two-argument forwarding call to 801207B0; its interrupt-protected registry lookup establishes integer result. No independent compiler evidence.
8012A0E4|start_stage_bgm_stream|Context +574 bit10000000 and existing-handle gate; copies bgm/stage0?.sbb, substitutes stage at string +A, creates stream, mode3 start, saves handle and old/new IDs at +52434/+52440/+5243C.
8012A1C0|stop_bgm_stream|Indexes context +52434 handles and requests stream mode8.
8012A200|reap_bgm_stream|Polls 801242F0; clears finished handle and returns completion boolean.
8012A260|stop_bgm_stream_and_wait|Requests mode8, yields via 800E3330(1) while poll is active, then clears handle.
8012A2E8|control_bgm_stream_fade|Passes indexed handle and mode4 plus two input parameters to stream control; returns zero.
8012A32C|query_bgm_stream_condition|Indexed handle passed to 801242A0, result inverted as boolean; exact public condition meaning unresolved.
8012A368|start_stage_character_voice_stream|Copies voice/st0?_xa.sbb; substitutes context +C8C and character code +160, creates channel1, configures mask800/type2, starts mode1, yields until flag2 or -1, then mode2. Handle +52444.
8012A478|stop_voice_stream|Requests mode8 on context +52444.
8012A4B0|reap_voice_stream|Polls stream then clears +52444 and returns completion boolean.
8012A4FC|start_bgm_if_id_changed|Compares requested ID to cached halfword +5243C, conditionally starts stream and returns change flag.
8012A548|stop_bgm_if_id_changed|ID comparison against +5243C gates stop request.
8012A584|query_bgm_if_id_changed|Matching cached ID returns1; otherwise polls/reaps BGM, preserving signed-short result conversion.
8012A5D0|set_voice_delay_ticks|Converts input float times literal60 to integer, subtracts20 except stage word05050000, stores context +52504.
8012A620|clear_voice_delay_and_stop|Zeros context +52504 then requests voice stop.
8012A650|is_voice_delay_zero|Returns integer zero-test of context +52504. Context only; too small for admission proof.
8012A668|tick_voice_delay|Decrements positive context +52504. Generic shape alone does not classify compiler.
8012A688|ensure_actor_sound_request|Five-argument guard: active handle poll, optional group/entry test using signed actor +795, positional request and saved handle. Exact136-byte C probe; original callers set r3..r7.
8012A710|ensure_nonpositional_sound_request|Parallel guarded request with bank/entry arguments; retains an unused r6 parameter before r7 flags, calls earlier 80129D10 and saves handle.
8012A78C|release_sound_request_handle|If nonzero, calls 801208B0 then clears caller-owned handle.
8012A7CC|update_positional_sound_gain|Polls handle, clears if inactive; local attenuation result times integer gain, signed-short conversion, gain control; optional game flag forces zero.
8012A898|calculate_actor_sound_attenuation|500/1500 near/far ranges, doubling/x4 flags, XZ or XYZ squared distance and float-root helper, clamped piecewise linear gain. Exact244-byte C probe.
8012A9C4|event001_spawn_two_linked_actors|Two 8009F3C4 calls with type88 and different float coordinates; stores D8/DC links and advances state90.
8012AA84|event001_apply_persistent_stage_state|Difficulty +F1 and context flags govern EM pool1270-stride scan, health-like FAC/FAE stores, object IDs9E/1C0 flags, randomized context channels and spatial subtype flags.
8012ACF0|event002_initialize_actor_scene|Scene preparation, shared actor 800FE1AC, actor ID1F setup, then event major state1.
8012AD74|event002_complete_scene|Three +91 phases, persistent context114 bit40000, camera presets, actor action6, coordinate/speed update, restore/reset and persistent completion store.
8012AF20|event002_long_actor_camera_sequence|4224-byte +92 switch through sparse phases up to1B, nested +93 audio phases; actor links D8..E8, resource schedule8023C074, camera/fade/effect calls, timed actions and completion flags. BFA0 runs in parallel.
8012BFA0|event002_three_actor_spawn_and_motion|ByteCD phases create three linked actors D8/DC/E0 with alpha flags; timer1A0 and camera channels; updates all three through C1F8.
8012C1F8|event002_linked_actor_motion_and_alpha|Interpolates actor channel70, byte91 visibility phases, parent CC-dependent transforms, A4/A8 channels and 801C86F8 vector operation.
8012C454|event003_scene_and_destination_sequence|Byte91 phases, context144 gating, parallel C604/C584, completion bits and next-stage C97/158/159 writes.
8012C584|event003_fixed_camera_setup|Calls 800050EC and 80004FF8 with literal camera parameters, writes context camera channel.
8012C604|event003_shared_actor_actions|Five CD phases, actions and signed timers, actor coordinate/7EC fields, fade handles and parent phase advance.
8012C8E4|event004_actor_trigger_sequence|Six +91 phases, linked actor trigger gates, actor/action preparation, camera helper, restore, local spawn sequence and event reset.
8012CAB8|event004_camera_actor_setup|Shared actor/camera positions and perspective vectors, effect cue and linked-actor flags.
8012CCBC|event004_four_actor_spawn_sequence|Local position tables, up to four actor spawns, D010 parameter selector, script resource/pool checks, descriptor actor spawn and sound cue.
8012D010|event004_set_actor_spawn_variant|Copies actor188 to2D4, sets byte105E=7; four-way integer switch writes shorts A0/A2 to9/10 and0/1 combinations. Actor layout, not event record.
8012D0D4|event005_context_trigger_and_restore|Four +91 phases, context bits, repeated actor-preparation calls, D254 camera/actions and persistent flags/reset.
8012D254|event005_camera_and_actor_movement|Actor lookup, fixed camera controls, coordinate adjustments and 80003480 camera state refresh.
8012D420|event006_initialize_or_redirect|Context100 and character160 gate via 8018B66C; alternative initializer 80189580 or common prepare/state advance.
8012D4B4|event006_parallel_scene_router|Six +91 phases and independent audio93 phases; dispatches camera D8AC, linked actors DE08, actions DB98 and resources DC84. Restores/replaces actors, audio waits and resets event.
8012D8AC|event006_camera_phase_processor|CE phases, literal camera presets, timer9C, double trig call, resourceCC gates, actor lookups and camera interpolation.
8012DB98|event006_timed_actor_action_processor|CD phases0..2, actions74/77/0, signed-short9E countdown, CC>1 gate and actor104=1. Exact236-byte C probe.
8012DC84|event006_resource_cue_processor|CC phases0..4, actor readiness, calls8018B2E8, shortA0 countdowns and actor transform setup.
8012DE08|event006_linked_actor_and_fade_processor|Eight +92 phases, fade lifecycle, three actor creations and transformed offsets, alpha gating and repeated actor interpolation.
8012E578|event007_initialize_actor_scene|Clears contextE0, shared actor800FE1AC, advances event state90.
8012E5C4|event007_parallel_scene_router|Ten +91 phases; timed schedule8023C144; parallel ED4C/F444/30604/30368; actor-pool cleanup, restoration and audio completion/reset.
8012ED4C|event007_camera_and_auxiliary_actor_processor|CE phases, fade lifecycle and repeated actor creations, bone/node-relative camera vectors, timed camera presets and completion gate.
8012F444|event007_shared_actor_choreography|3876-byte CD phases0..C; character160-derived variants via80192A6C, actor scans/actions, timed fades and camera changes, effect/bone transforms and completion.
80130368|event007_resource_and_camera_cues|CC phases0..3, CD progress gates, shortA0 countdown, actor lookup/camera values and model/node setup.
80130604|event007_linked_actor_motion_processor|Four +92 phases, delayed spawns and release, three actors, flags and repeated local vector/motion updates.
80130C64|event007_spawn_attached_effect|Creates effect with shared actor-relative values, assigns literal scale/channel and flags.
80130D18|event008_scene_router|Scene and actor/audio preparation, +90 phase routing into31090, sound cancellation and restoration/reset.
80131090|event008_actor_camera_choreography|2588-byte +91 ten-phase motion/camera sequence; linked D8 actor, object flags, local burst31AAC, timed vectors and nonlinear motion calls.
80131AAC|event008_random_effect_burst|1276-byte loop creates60 effects, configurable axes/velocities/rotations with repeated PRNG calls and literal parameters; used twice by controller31090.
80131FA8|event009_timed_actor_and_camera_sequence|Major90 states0..2, stack-local zeroed descriptors, actor action/camera setup, delayed spawn and completion/reset.
801322F8|event00a_context_selected_actor_sequence|Major90 four phases, context trigger masks, repeated actor setup, camera/action/countdown branches, flags and reset.
80132760|event00b_alternate_actor_sequence|Similar four-phase flow with different persistent trigger gates, coordinate/action channels and context completion flag.
80132C18|event00d_common_scripted_sequence_wrapper|Fixed integer/float parameters to reusable8018F640; ABI includes integer r3..r7 and f1..f3. Wrapper alone is not compiler proof.
80132C60|event00e_proximity_presentation_gate|ContextAB0 and actor89 flags determine persistent completion/reset or offset vector into8019284C; otherwise resets timerA4.
80132D28|event00f_proximity_presentation_gate|ContextAB0 bit10000, actor8A subtype3 lookup and offset vector into8019284C; otherwise resets timerA4.
80132DFC|event010_spawn_descriptor_initialize|Global callback table8023D5AC chosen by descriptor+0A; group array8023D368 and condition records8023D450; then state90=1. Fixed global table, no instance virtual dispatch.
80132E60|event010_spawn_groups_and_difficulty_flags|8018D1FC count1D (29) with condition/group arrays; difficultyF1 and context144 bit40000000 choose eventD4 masks.
80132F2C|event011_single_spawn_group|8018D1FC count1, arrays8023D618/620 and option1.
80132FA8|event012_persistent_environment_and_actor_setup|Copies local descriptor, checks context triggers, conditional actor creation, resource/control changes and camera channels, state93 one-time refresh.
801332D0|event013_multi_actor_camera_sequence|1652-byte +91 phases, actor lookup/create/actions, camera presets, timers; local randomized breakup33ACC and shared actor processor33944.
80133944|event013_shared_actor_phase_processor|Byte92 three phases, action4/5/0, 18C/7EC increments and position changes; updates shared actor state6.
80133ACC|event013_randomized_breakup_effects|Creates replacement actor and three effect bursts, each with5 iterations and randomized motion/scale parameters; source scene identity unknown.
80133FF4|event014_initialize_random_counters|Nested short loops write two24-byte buffers8030BAB0/C8 with (PRNG &28)+28 and measured index2*outer+6*inner; original array dimensions not asserted.
80134088|event014_actor_proximity_effects|Scans EM actor pool, filters kinds75/80/10E..110/65, computes distances, emits effects or releases existing actor handles.
801342F4|event015_parallel_scene_router|Three +91 phases, common preparation, calls343AC/34770/347CC, restoration flags and reset.
801343AC|event015_camera_phase_processor|Six CE phases, actor lookups, fixed camera presets/positions, timers and context camera channels.
80134770|event015_shared_actor_action_once|CD phase0 issues action0 with flags1/mode5 then increments CD.
801347CC|event015_linked_actor_spawn_processor|Five +92 phases, linked actor and repeated spawns, fade/cameraCE progress, shortA0 and visibility/state flags.
80134AE8|event016_scene_initialize|Fade request, common prepare, shared actor action and state90=1.
80134B74|event016_scene_complete_preserving_selector|Three +91 phases, shared actor/context flags, scene restore, inline clear208 while preserving200, state90=2 and flags8C=3.
80134C38|event016_timed_shared_actor_actions|Two CE phases: action2, actor18C movement, signed-short9C countdown and coordinate threshold advance parent91.
80134D34|event016_destination_sequence|Three +91 phases, common prepare and34E14, restore and next-stage C97/158/159 fields.
80134E14|event016_camera_and_actor_phase|Two CE phases, shared actor action, fade/camera presets and actor position update, advances parent91.
80134F5C|event017_parallel_sequence_router|Three +91 phases, context flag setup, calls35028/3517C/35194 and restoration.
80135028|event017_camera_and_actor_start|CE states, short9C countdown, actor action/spawn-state, fixed camera vectors and second phase activation.
8013517C|event017_initialize_actor_phase|If byteCD is zero, advances it to1; leaf callback with no independent compiler evidence.
80135194|event017_timed_random_actor_position|Byte92 countdown, presentation cue at90, actor color/flags and PRNG position jitter, then advances parent91.
801353CC|event018_parallel_sequence_router|Four +91 phases, prepare/audio,354F4/358C0/3597C processors, actor replacement and completion.
801354F4|event018_camera_phase_processor|972-byte CE phases, camera vectors and timers, actor lookup/channel updates, projection/control restore; called twice by parent across stages.
801358C0|event018_shared_actor_action_processor|CD states, shared actor action and timed movement, linked actor lookup, advances multiple parent phases.
8013597C|event018_linked_actor_processor|Three +92 phases, descriptor actor creation and linked actor spawn/lookup, motion/position fields and cleanup progress.
80135B94|event019_linked_actor_condition_sequence|1352-byte D8/DC/E0 actors, persistent flags and child shortA2 conditions; nested91 phases, camera setup/interpolation, 60/120 counters and restore.
801360DC|event01a_four_actor_condition_sequence|Major90 states0/1/A, creates four actors D8..E4 and auxiliaryE8; child state and flags gate3638C, action and restore.
8013638C|event01a_camera_actor_prepare|Common prepare, actor/control setup, fixed camera and short9E reset; used twice by parent.
801364A8|event01b_initialize_or_redirect|Context100 bit40000000 and character160 gate8018B66C; alternative initializer80189580(1,1) or state90=1.
80136510|event01b_parallel_scene_router|1160-byte +91 phases; camera36998, actors36F28, actions36CD0, resources36DBC; initializers37668/377D4; restore/spawn/audio waits and reset.
80136998|event01b_camera_phase_processor|CE states closely parallel event006 camera with different resource gates/positions; float interpolation and double trig dependency.
80136CD0|event01b_timed_actor_action_processor|Same236-byte procedural pattern as event006 DB98 at a different literal address: actions74/77/0 and short underflow gates.
80136DBC|event01b_resource_cue_processor|CC phases, timed resource calls and actor/model setup; last phase sets context144 completion mask40000000.
80136F28|event01b_linked_actor_and_fade_processor|1856-byte +92 phases, fades, three linked actors, model transforms, visibility and interpolation; uses parent CC gates.
80137668|event01b_initial_actor_setup|Two +92 phases, linked actor creation/lookup and shared-state reset; initializes multiple event timers and camera mode.
801377D4|event01b_initial_camera_setup|Two CE phases, countdown, actor lookup and fixed camera channels.
80137918|event01c_actor_camera_fade_sequence|1844-byte +91 phases0..8, linked actorD8, timed alpha/motion, camera/effects, audio waits, persistent completion flags and reset.
80138090|event01d_periodic_spawn_router|ContextA70 pause gate then invokes380D4/38264.
801380D4|event01d_first_periodic_spawn|Context flag and shortA2 gate, counter1A0, PRNG selection and actor spawn; sets actor105E.
80138264|event01d_second_periodic_spawn|Parallel periodic spawn using different context bit and counter1A2, PRNG selection and actor105E.
801383F4|event01e_proximity_effect_gate|ContextAB0/actor8F and contextA90 completion condition; resets event or feeds actor vector to8019284C.
801384E0|event01f_spawn_groups_and_difficulty_flags|8018D1FC count19 (25), arrays8023E314/E3DC; difficultyF1 and contextC58 bit40000000 choose eventD4 bits.
801385B0|event020_single_spawn_group|8018D1FC count1, arrays8023E510/518, option1.
80138644|event021_parallel_scene_router|896-byte +91 router, stage/audio/resource setup, five concurrent camera/action/resource/timing/actor processors, actor cleanup and restore/reset.
801389C4|event021_camera_timeline|2260-byte CE phases0..9, shared timers and resourceCC/actor93 gates; camera vectors and preset changes with actor cues and interpolation.
80139298|event021_shared_actor_action_timeline|424-byte CD processor sets actor actions/coordinates from progress and short thresholds.
80139440|event021_resource_and_action_timeline|1416-byte CC phases0..F, shortA0 cue positions,8018B2E8 resources, repeated actor actions and parent phase completion.
801399C8|event021_secondary_actor_timeline|2316-byte93 phases, two descriptor actor constructions/effects, motion/camera/timers; callsA2D4/AB2C/A550 and passes AC74 address to empty ACAC.
8013A2D4|event021_create_auxiliary_actor_pair|Stack-local descriptors, actor lookup/create/copy and randomized motion; two iterations and saved actor links/channels.
8013A550|event021_switch_linked_actor_callbacks|Walks contextC78 actor list using next784; kind10 gets state90=6, nonnegative7A8 flags invokes B9D0. Exact104-byte C probe. Preserves unused input argument.
8013A5B8|event021_timed_actor_cue_schedule|1396-byte sparse short-based timeline (1xx..Axx), actor lookups, motion changes/action calls and special integer thresholds; no runtime-library identity.
8013AB2C|event021_randomized_effect_near_actor|Chooses actor via PRNG, random offsets/velocity and effect allocation; float channels and scale set.
8013AC74|unused_byte_sequence_copy_helper|Copies11 bytes from rodata80207158 to local stack and returns. Address passed at80139E2C/34 to no-opACAC; actual callback execution not established.
8013ACAC|empty_callback_registration_stub|Only blr. Called with actor/function pointer/timing arguments by399C8; no side effects in observed body, no compiler proof.
8013ACB0|event022_actor_wait_and_stage_flow|Waits for actor2 then invokes reusable stage transition80190A04 with parameters1,0,2,0.
8013AD30|event023_stage_flow_service|State0 sets context52424 literal; state1 invokes8018E5C4 and8018EC5C with fixed parameters.
8013ADA4|event025_scene_router|Initial actor setup/audio, state90 routes intoAFE0, then character/action-dependent restore, sound wait and reset. Selector25 appears before selector24 text: no per-event file assumption.
8013AFE0|event025_actor_motion_and_camera_sequence|1428-byte +91 states and stack descriptor; input/skip handling, shared actor trajectory, linked actor releases, PRNG effects, camera and completion.
8013B5C4|event024_scene_initialize|Prepare, shared actor action2, flags7A8/8C and position18C, state90=1.
8013B644|event024_scene_complete|Actor BA y=-2200; shared actor flags8C/7A8 and context118; restore/reset. Exact128-byte C probe; reached through table8023E534+8.
8013B6C4|event024_actor_camera_effect_sequence|Five +91 phases; sound/skip handling, camera presets, linked actor transform/effect and timer-driven completion.
8013B9D0|event021_actor_phase_dispatch|Actor byte91 selects fixed global table8023E540; called by A550 during event021, rather than directly from event registry.
8013BA08|event021_actor_motion_initialize|Actor lookup, randomized motion vectors7B8..7C0 and7AC..7B4, setup via800E348C, phase91 advance.
8013BAE0|event021_actor_subphase_dispatch|Actor92 selects global8023E54C; nonzero phase then common motion update800E36CC.
8013BB4C|event021_actor_collision_or_trigger_probe|Zeroes scratch208 event, combines actor7AC offsets and transforms, calls event spatial80189E50; updates actor91/92. Distinct actor/event layouts.
8013BC10|event021_actor_random_motion_phase|Two93 states, random channel setup and sine/motion-like updates to actor and linked partner250.
8013BD7C|event021_actor_random_displacement_phase|Two93 phases, stack208 context, randomized7AC channels, timers9C, partner250 coordinates and completion phase91.
8013C030|event021_release_actor_partner|Releases actor+250 via8019C7CC, sets actor7A8 high bit.
8013C06C|event026_timed_presentation_and_fade|444-byte state90 sequence, creates presentation effect4BC, accumulates timer with input1F00 or timeout, waits for fade, cleans handles, sets shared completion flag and resets record.
'''
labels={}
for line in LABELS.strip().splitlines():
 address,role,observation=line.split('|',2);labels['fn_'+address]=(role,observation)
rows=[]
for f in F:
 name=f['name'];tables=[t for t in T if any(x['function']==name for x in t['xrefs'])]
 if name in labels:role,obs=labels[name]
 elif f['size']==12:
  assert any(i['instruction']=='stb r0, 0x90(r3)' for i in f['instructions']),name
  role='initialize_event_major_state';obs='Loads1, stores byte90 and returns; registry family supplies responsibility. No independent language/compiler evidence.'
 elif f['size']==4:
  assert f['instructions'][0]['instruction']=='blr'
  role='empty_event_callback';obs='Only blr; contextual callback membership, no independent compiler evidence.'
 elif tables:
  role='dispatch_event_state_'+('_'.join(E['memberships'][name]) or name[3:])
  obs='Byte90 selects fixed global callback table '+', '.join(t['address'] for t in tables)+'. Optional context gates reset the record. Targets and indirect PCs are preserved in artifacts; not an instance virtual-table lookup.'
 else:raise ValueError('Missing inspected role '+name)
 segment=next(s for s in Q['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
 rows.append(dict(function=name,start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],unit=segment['unit'],category=segment['category'],factory_ready=segment['factory_ready'],event_selectors=E['memberships'][name],responsibility_reconstructed=role,observations=obs,direct_calls=f['calls'],direct_callers=[c for c in C if c['target']==name],references=f['references'],linked_sha256=f['linked_sha256']))
assert len(rows)==172 and set(labels)<={f['name'] for f in F}
(A/'responsibility-map.json').write_text(json.dumps(rows,indent=2)+'\n')
text='# Full function map\n\nAll 172 extents and linked bytes checked against original GVJE08 DOL. Every descriptive alias is reconstructed, not a recovered symbol or canonical rename. Event memberships include direct calls, fixed-table references and function-address association; an address association does not prove a call executes. The audio bank has independent external consumers.\n\n'
for s in Q['segments']:
 text+=f'## {s["unit"]}\n\n| Original function / assembly | End exclusive | Bytes | Event selectors | Reconstructed name | Observed responsibility |\n| --- | --- | ---: | --- | --- | --- |\n'
 for f in rows:
  if f['unit']==s['unit']:text+=f'| [{f["function"]}](functions/{f["function"]}.s) | `{f["end"]}` | {f["size"]} | {", ".join(f["event_selectors"])} | `{f["responsibility_reconstructed"]}` | {f["observations"]} |\n'
 text+='\n'
(A/'function-map.md').write_text(text)
print('Mapped',len(rows),'functions;',len(labels),'individually reconstructed names plus checked dispatchers/initializers/no-op entries')
