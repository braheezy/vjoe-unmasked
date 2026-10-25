"""Curated responsibility annotations; names below are suggestions, never symbol edits."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent;A=P/'artifacts'
ROWS = r"""80180030|event_102_four_b3_actor_sequence|Eight phases +91; creates four type B3 actors at +D8..+E4, progression/trigger bits and spatial gates.
80180668|event_102_actor_camera_phase|Five +92 subphases; selects actor by short +1A0, mode1/2 camera/action and phase advance.
80180900|event_fd_timed_camera|Camera setup, short +A0 waits60/120, progression +13C bit4000 and reset.
80180AA0|event_fe_spawn_conditions|Passes count28, condition/group tables80248EF0/80248E10 and mode0 to D1FC.
80180AD8|event_ff_spawn_conditions|One condition/group at80249048/80249040, mode1; no-op data rather than unknown library code.
80180B10|event_104_noop|Registered callback containing only blr; context classification only.
80180B14|event_105_timed_scene|35 major states, timers +A4/+A8, timed resources424..456 and actor/camera/voice orchestration; enables event106 at end.
80181C7C|event_105_parallel_actor_phases|29 +91 phases while major state<100; initializes linked ensemble, entity masks, voicebank3 and timed actions.
80182E2C|event_105_timeline_overlays|Equality tests on +A8 trigger actor actions, particle links and schedule80249308 independently of +91.
80182FD4|event_105_prepare_shared_actor|Fixed five-float placement/scale and actor flag setup through A6A0.
80183054|event_105_create_type6_actor|Spawns type6, stores +D8, configures placement and flags.
801830F4|event_105_create_variant_actor|Chooses actor type/variant through92AA0/92C20, stores +E0 and applies scene placement.
801831A4|event_105_create_companion_actor|Variant selects E6/E7/E8, stores +E4, optional attached child and visibility bit.
801832C0|event_105_create_seven_e0_actors|Seven typeE0 actors at +E8..+100 with actionsEA/EB/EC, placements and shared animation table80249054.
801836C0|event_105_ensemble_flag4|Sets/clears flag4 on seven saved actor pointers; no null guards in original.
80183794|event_105_create_scaled_particle|Creates resource3EA, sets effect scale/flags and configures it using four float inputs.
80183830|event_105_delayed_db_trio|Three substates, delay120, three typeDB actors at +118/+11C/+120 and transform updates.
80183AA4|event_106_result_route|Ignores supplied event and calls83AD4 on context first record with destination0/4.
80183AD4|result_unlock_presentation_flow|Sixteen +92 stages, result UI/audio/transition, +F1-dependent persistent unlock bits and destination request/reset.
80184040|scene_cleanup_five_pools|Iterates FA8/1270/A88/7C8/388-byte pools through their cleanup APIs and sets context flags.
801841C8|event_107_advance_once|Registered one-step +90 callback, then idle.
801841E0|event_108_spawn_condition|One condition/group80249340/80249338 passed to D1FC mode0.
80184218|event_109_spawn_condition|One condition/group80249354/8024934C passed to D1FC mode1.
80184250|event_10a_actor_camera_scene|17 sparse major states, actor typesDA/85/EC plus selected variant, actions/camera/fades and context+C5C completion.
80185120|event_f3_scene_completion|Fallthrough states0/1/100/101/110, shared scene88E78(mode6), release links and restore controls; exact272-byte primary probe.
80185230|event_10b_slow_transition|Type6 availability, delta+52478=0.2, fade/audio waits, short timer and destination helper91928(6,4).
80185440|clear_high_five_trigger_bits|Clears high five bits of context+A90; used by event10C.
80185454|test_high_five_trigger_bits|Tests same context+A90 high-five mask; two external gameplay users establish shared status API.
80185470|event_10c_type96_waves|Four +90 states; trigger bits select forward/reverse/pair Z lanes for type96, 60-unit countdown and reset.
801857CC|event_10d_menu_dispatch|Global five-entry callback table80249360 indexed by event+90.
80185804|choose_poststage_menu|Clears294-byte UI scratch8030BAE0, sets flags and chooses one of four menu bodies from stage/session fields.
801858D0|poststage_save_next_powerup_menu|Sixteen +91 phases; SAVE/NEXT EPISODE then POWER UP/PLAY!, resource actorsC6, selection input, fades and destination8 requests.
8018657C|powerup_continue_menu|Five phases, POWER UP plus JOE MUST GO ON/YOU MUST GO ON, common menu chrome and input-driven stage transition.
80186AE0|continue_and_difficulty_menu|Ten phases; SAVE/continue UI then SELECT DIFFICULTY, up/down/confirm and context+F1=selection+1 at80187320.
80187638|create_menu_background_strips|Two loops each create three UI effects using resources0/9 and render selector12; tracks six handles in shared actor+FBC/+FCC.
801877B0|create_rotating_difficulty_badge|Mode selects/rotates resources32F..331, initializes XYZ, scale/variant/flags and returns effect; exact264-byte corroborating C probe.
801878B8|save_powerup_continue_menu|Five phases, clears UI scratch and builds SAVE/POWER UP plus JOE/YOU MUST GO ON alternatives; selection and transition cleanup.
8018804C|create_menu_icons_and_shop|ResourcesF/C2 at screen XY coordinates, scale0.7 and upgrade-shop initialization. Original does not explicitly initialize third position float; excluded exploratory probe.
801880E0|event_10e_flag_dispatch|Two-entry global callback table8024939C indexed by +90.
80188118|event_10e_set_flag|Sets context+A80 bit02000000 and +90=1.
80188134|event_10e_noop|Empty second callback; no compiler evidence inferred from stub.
80188138|event_10f_card_dispatch|Two-entry global callback table802493A4 indexed by +90.
80188170|event_10f_prepare_card_ui|Sets global presentation/UI masks and advances +90; shared with menu initialization patterns.
801881A8|event_10f_card_menu_flow|Two +91 phases, card/UI APIs119B30/11A328/11828C and context/session flags; destination8 on completion.
80188264|event_110_advance_once|Registered one-step +90 callback, then idle.
8018827C|event_111_advance_twice|Advances +90 only from0/1, then idle.
801882A4|event_112_actor_camera_input_preview|Input-gated three-phase shared actor/node/camera manipulation, interpolation and attached type1 actor; debug-purpose hypothesis only.
801885D0|event_113_advance_once|Registered one-step +90 callback, then idle.
801885E8|event_114_actor_ensemble_setup|Single initialization state spawns typesE1..E6/6 and attachments49/4A/B7/BB/FD/FE; stores links and flags.
80188B5C|event_11d_dispatch_exit_scene|Cancellation +A70 bit8000 else three-entry phase table80249598.
80188BAC|event_11d_begin_exit|Stage03000000/persistence gate, fade handle and common scene preparation before +90=1.
80188C30|event_11d_finish_exit|Restores scene with mode1 and resets event.
80188C68|event_11d_move_and_fade|Two +91 phases, shared actor action2, short countdown80, Z motion and fade replacement at70.
80188D68|advance_shared_scene_phase|Shared callback in external tables802438D0/8024558C; calls state helper with phase2/subphase0; start of common services.
80188D90|wait_shared_actor_grounded|Two +92 substates; action5/82, velocity/timer +7EC and phase increment through FE8C0; multiple external scene callers.
80188E78|descriptor_actor_dialogue_scene|Nine +92 substates, seven64-byte camera descriptors802493AC, voice map8024956C, actor links, attachment alpha and completion.
801894D8|restore_shared_actor_control_flags|Variant/query92A6C and shared actor type4 gates; updates actor+17C and context+A8C.
80189580|shared_actor_variant_scene|Five +92 phases plus grounded +93 preparation; variant placements, spawn type6, progression+C5C bit, fade/restore and event reset.
8018996C|select_actor_presentation_pair|Current-mode helperD8224 chooses56-byte row at802230B8; requested index selects two bytes to actor+2B4/+2AC and sets+2BF.
801899D0|reset_presentation_pair_b|Calls8996C(indexB) on shared actor and clears+2BF.
80189A10|timed_presentation_cycle|Countdown with delta52484, short cycle over table802495B4 and randomized reload; applies presentation pair.
80189AD4|reset_presentation_pair_e|Calls8996C(indexE) on shared actor and clears+2BF.
80189B14|random_presentation_countdown|Global countdown524AC, PRNG-derived reloads and presentation indicesF/E.
80189BDC|event_000_advance_stage|Default registry entry: audio/voice polling and stops, sets pending+C97 and increments destination byte+159.
80189C28|initialize_event_pool_from_descriptors|Clears0x4100-byte pool (32 records), sets record+CF=-1 and walks input16-byte records through19CEA4.
80189D1C|update_stage_event_system|Frame entry from800D8D60/800D9044; spatial bits, resource scheduler, actor triggers, activation flags, dispatcher and final update.
80189D78|dispatch_active_event_records|0x208-byte pool loop, masks3/23, selector+200 and callback registry802495CC; exact216-byte primary C probe.
80189E50|test_named_trigger_volume|Context+1DDC table stride60; active entry forwards point and shape data toDE5C4.
80189EAC|update_shared_actor_trigger_bits|Copies old AB0/AB4 bits, iterates60-byte region descriptors, tests actor position and writes MSB-first trigger bits.
80189FC4|update_actor_trigger_bits|Queries up to128 actor pointers, filters categories1/3, copies per-actor bit history and tests60-byte volumes.
8018A114|test_region_descriptor|Fetches kind7 descriptor list, selects60-byte region by index and forwards point toDE5C4; returns low byte.
8018A190|activate_triggered_event_records|Pool loop; signed marker+CF indexes context+AB0 MSB-first bits and sets event flags3.
8018A220|request_stage_transition|Flags, fade handle and synchronous frame-pump wait, then pending/destination bytes and optional position floats.
8018A344|prepare_scripted_scene|Broad scene/control/input/audio/actor preparation with mode arguments, effect cleanup and global flag masks.
8018A634|prepare_actor_for_scene|Optional action-state reset, flags+8C/+7A8 and bytes+830/+2BF.
8018A6A0|place_and_scale_scene_actor|Calls A634 then writes position, orientation and three scale fields from five float parameters.
8018A744|restore_after_scripted_scene|Restores actor/input/camera and timing, releases captions, clears masks and selects camera reset behavior from modebits.
8018A990|restore_camera_mode|Mode2 bypasses; other modes reset camera-related flags/routines and call050EC with selected mode.
8018AA64|restore_actor_after_scene|Scene/category guard, bulk actor flag/velocity/state restoration and optional action reset.
8018AB50|restore_and_place_actor|CallsAA64 preserving integer arg, synchronizes many position/orientation copies and queries rail/ground helper06A60.
8018AC50|skip_scene_with_transforms|Chooses input word954/958, skip bit10 and active state; optional vectors copied to shared actor, starts fade and marks skip.
8018ADAC|skip_major_scene_state|Skip input plus major state threshold<100; stops scene systems and moves +90 to100, clears subordinate states.
8018AE80|skip_nested_scene_state|Nested phase thresholds +91/+92 and input; writes phase100, clears subordinate states; observed return1 even without skip.
8018AF60|wait_voice_and_release_fade|Optional voice wait, release+198 handle and optional new fade; returns1 while waiting else0.
8018AFE0|is_actor_event_controlled|Actor category/flags predicate on+97/+7A8/+790/+8C.
8018B024|process_actor_retirement_bits|Two actor pools1270/A88, context+AF0 bits indexed by+2D0, marks retire flags and cleans secondary actors.
8018B180|set_actor_retirement_mask|Signed-byte32-bit loop maps inputLSB bits to context+AF0 MSB bits; supports set/clear and FF sentinel.
8018B200|update_global_scene_flags|Global+A70/+A80 mode relationships, input/timing reset and shared actor flags; called from frame loop.
8018B2E8|show_timed_caption_resource|Language/session gates, old400..48F resource cleanup, UI allocator and duration+228; caption meaning supported by timed scheduler callers.
8018B3E4|show_offset_timed_caption_resource|Adds two integer XY offsets, releases old caption, allocates resource and stores duration/flags.
8018B500|enable_event_selector|Scans0x208-byte events by selector+200; sets/clears flags3. r4 ignored by body; does not allocate events.
8018B57C|update_actor_threshold_mode|Actor type4 exemption, context short+E0 thresholds500/0 toggle actor bytes+10E4/+10E9 and game flags.
8018B66C|test_progression_unlock|Selectors0/6/7/8 test context+D4 highword bits1/2/8/4.
8018B6EC|apply_actor_entry_variant|40-byte variant descriptor80249A44, actor position offsets and variant6 random lane; synchronizes groundY.
8018B7DC|apply_actor_relative_position|Condition bit1 adds shared actor coordinates to spawned actor and synchronizes groundY.
8018B828|apply_spawn_condition_actor_adjustments|Condition halfwords+6/+8 choose entry variant and relative-position flags.
8018B868|dispatch_actor_entry_motion|Actor event-control flag, state6 setup and static descriptor-selected motion table80249C74.
8018B92C|finish_actor_entry_motion|Restores actor flags/action, clears vector/counters and selects orientation from shared-actor Z.
8018BAA4|select_actor_entry_action|Type and entry-variant switches select actions through E348C/4D6D4 and marker+9E.
8018BD1C|update_arcing_actor_entry|Three +92 phases, variant40-byte speed/offset descriptors, gravity/actions and motion completion.
8018C108|update_region_turn_actor_entry|Four +92 phases, region predicate89E50, turn helperE9358, motion/actions and completion.
8018C62C|update_lateral_actor_entry|Four phases, descriptor speeds, type-specific actions, clamps and finishB92C.
8018CA28|spawn_condition_group_once|Count/pointer group, signed-short0x2C-row loop, mode0 actor/mode1 secondary spawn and consumed bit+D4.
8018CB38|spawn_condition_group_on_trigger|Linked active-type cap, trigger bit, count/pointer descriptor loop and optional actor action modifier.
8018CD04|spawn_condition_group_repeated|Spatial trigger flags, timers, active-count limits, short counters, random/sequential0x2C descriptor selection and consumed bits.
8018D1FC|process_event_spawn_conditions|12-byte conditions +8-byte groups, prerequisites/global/difficulty flags and local3-entry function table8020CDD8.
8018D420|count_active_linked_actor_type|Walks context+C78 list through+784, tests type+94 and active790 bit100; returns-1 if list absent.
8018D474|interpolate_clamped_integer_ratio|Clamps numerator to denominator and interpolates two floats; zero denominator bypasses. Generic math helper in game-call context.
8018D4E4|spawn_actor_cleanup_drops|Owner790 flags select actor90/75 at supplied vector with owner IDs, speed and state6.
8018D608|spawn_type75_with_owner|Optional owner IDs, supplied XYZ and type75 variant1; initializes motion scalar.
8018D690|spawn_actor_with_path_fields|Generic actor spawn, copies vectors+7AC/+7B8 and float/short path parameters.
8018D764|mark_nearby_region_actors|Finds source actor with178 bit4000, checks target distance/region and marks174 bit100.
8018D884|test_actor_scene_suppression|Flags178/context+A70 or actor state6 predicate.
8018D8C0|region_gate_actor_status_start|Named region or global plane threshold gates D940 with mode2.
8018D940|start_actor_status_effects|Global/category guard, cooldown998 threshold, hit descriptor modes1/2 and attached effectsDAB8.
8018D9FC|start_actor_status_effects_alt|Same control shape as D940 with distinct threshold/reset literals; same downstream APIs.
8018DAB8|attach_persistent_actor_effects|Category/type eligibility, status178 bit100, three node-attached resources, sound handles and timer reset.
8018DCA4|region_gate_actor_status_stop|Named region/global plane gate for DD1C cleanup.
8018DD1C|stop_persistent_actor_effects|Clears status flag, sound and attached effects, resets cooldown/lifetime floats.
8018DD8C|update_actor_status_pool|Queries actor list into128-pointer buffer, category1/3 filter then DE0C.
8018DE0C|update_persistent_actor_effects|Cooldown/timer float updates, sound refresh, timeout descriptor/cleanup and periodic particles from scene timestep.
8018E070|emit_status_particle_variant|Two resource IDs126/129, allocation/configuration, velocity4 and PRNG flip bit; exact188-byte corroborating probe.
8018E12C|emit_status_particle_secondary|Allocates/configures another periodic actor effect with random orientation bit.
8018E1F4|emit_actor_interaction_descriptor|Three56-byte literal descriptors, actor typeC5 lookup, node position copy and category1/3 interaction APIs; stores owner+34.
8018E4FC|mark_actors_in_region|128-pointer query/category filter, A114 volume test and174 bit200/400 from mode.
8018E5C4|update_actor_surface_contact_pool|128-pointer query/category filter and shared E65C processing with caller parameters.
8018E65C|update_actor_surface_contact_effects|Checks previous/current global-or-region plane heights, emits crossing/radial particles/audio and timed continuing effects.
8018EC18|reset_actor_surface_contact_frame|Copies previous contact height+2F4 to+2F0, resets current height and selected particle timer.
8018EC5C|update_shared_actor_plane_effects|Global scene guard then calls ECA4 on shared actor, retaining caller integer slots.
8018ECA4|update_plane_particles_and_sound|Actor Y/global plane and state01060000 gates, sound handle+B70 and particle timers984/988; invokes EDEC.
8018EDEC|emit_camera_oriented_particle|Random yaw, matrix/vector calls, dot thresholds select resource variant; configures particle vectors and flip flags.
8018F08C|emit_scaled_particle|Guarded particle allocation/configuration using resource, position, alpha and float scale.
8018F10C|emit_radial_particle_burst|Two-ring count loop, randomized angle/speed, matrix/vector transforms and camera-facing flags.
8018F408|emit_fixed_particle|Guarded resource allocation/configuration, scale/flags and optional highword flag.
8018F4B8|emit_random_particle_and_sound|PRNG selects one of3 resources and one of5 sound rows, particle vectors/flags and float payload.
8018F640|route_shared_actor_sequence|Progression mask gate, +91 states0/1/2 route F740/90690/908C8 outside scope; completion advances/reset+92. Original keeps caller r7 for third phase.
"""
annotations={int(a,16):(n,d) for a,n,d in (line.split('|',2) for line in ROWS.strip().splitlines())}
fs=json.loads((A/'inventory.json').read_text());registry=json.loads((A/'event-registry.json').read_text());callers=json.loads((A/'external-callers.json').read_text())
assert set(annotations)=={f['address'] for f in fs}
rows=[]
for f in fs:
 n,d=annotations[f['address']];unit='game/stage_scene_menu_events' if f['address']<0x80188D68 else 'game/stage_event_services'
 selectors=[r['selector'] for r in registry if r['function']==f['name']]
 rows.append(dict(function=f['name'],start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],unit=unit,category='game_c',confidence='medium',suggested_name=n,observations=d,event_selectors=selectors,calls=[dict(pc=hex(c['pc']),target=c['target']) for c in f['calls']],references=f['references'],external_callers=[c for c in callers if c['target']==f['name']]))
(A/'responsibility-map.json').write_text(json.dumps(rows,indent=2)+'\n')
lines=['# Complete function map','', 'All names after the canonical function names are reconstructed responsibility suggestions. Numeric event selectors are recovered table identities. This map changes no symbols. Each row inherits its proposed unit/game C disposition; complete layouts, assets and original source filenames remain unresolved. Detailed PCs/calls/data references are in artifacts/responsibility-map.json and original instruction bodies in artifacts/functions/.','']
for unit in dict.fromkeys(r['unit'] for r in rows):
 lines+=['## '+unit,'','| Canonical function / suggested name | Start | End exclusive | Bytes | Observations |','| --- | --- | --- | ---: | --- |']
 for r in rows:
  if r['unit']!=unit:continue
  lines.append('| ['+r['function']+'](artifacts/functions/'+r['function']+'.s) / `'+r['suggested_name']+'` | `'+r['start']+'` | `'+r['end']+'` | '+str(r['size'])+' | '+r['observations']+' |')
 lines.append('')
(P/'function-map.md').write_text('\n'.join(lines)+'\n')
print('Mapped',len(rows),'functions with complete, contiguous ownership.')
