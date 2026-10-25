# Adapted from ../unknown_game_or_lib_1_1-a83df1d0/map_functions.py; regenerated against current original inputs.
"""Preserve reconstructed responsibilities independently from generated disassembly."""
from pathlib import Path
import json
HERE=Path(__file__).resolve().parent
rows=[
('fn_8017B1BC','event_f8_actor_voice_camera_scene','0xF8','10,032-byte byte-state switch; initializes seven actor links +E0..F8, invokes voice bank 8012A368 and timed descriptors via 801920D0, sequences actor actions and flags, handles skip/end states 100/110. See report state survey.'),
('fn_8017D8EC','scene_f8_set_entity_mask_0x4','helper of F8','Four entity IDs 3/4/5/31 through 8011C894; +8C mask 0x4 set iff r4==1, otherwise cleared. Four callers in F8; exact 228-byte C probe.'),
('fn_8017D9D0','event_f9_actor_waves','0xF9','Five-state +90 switch; cancellation context+144 bit40000000; CF replenishment, then D0 and D8 actor spawning, A90 trigger flags, calls DF54 and DF94.'),
('fn_8017DF54','scene_f9_configure_actor_vectors','helper of F9','Store f1 at actor+9D8 and copy two 12-byte vectors to +7AC/+7C4; called six times by D9D0. Vector meanings remain unresolved.'),
('fn_8017DF94','scene_f9_periodic_nearest_z_spawn','helper of F9','Timer +B0 accumulates context+52484; after 180 chooses closest Z from [10700,11700,12700] to shared actor+18C using a signed-short loop; spawns type DB then resets timer.'),
('fn_8017E0C8','event_fa_actor_camera_sequence','0xFA','Nested +90/+91 switches; creates A2 actor, camera presets, timed Y-motion and audio calls; context flags gate/skip; final A744 cleanup and CF9C event reset.'),
('fn_8017E564','event_101_actor_bob_and_scripted_sequence','0x101','Find types 89/0C; +1A0 controls wait/common sequence 8018F640; +1A4 degree phase advances and wraps at 360; sin-like double helper result added to actor Y; displacement passed to node update 800E9730.'),
('fn_8017E720','event_100_stage_transition','0x100','Three-state +90 switch; transition handle +198, completion check, context+C97 pending and +158/+159 bytes 6/2; phase +91 increments. Exact 216-byte C probe.'),
('fn_8017E7F8','event_103_actor_camera_sequence','0x103','Four-phase +91 switch: A2 actor, 13C bit8000 cancellation/completion, camera setup, shared actor Z motion and timed threshold; final A744 and CF9C.'),
('fn_8017E9D4','event_fb_actor_motion_and_waves','0xFB','Major +90 and phases +91; links D8/DC; actor86/DC spawns, camera vectors, A88 pool attachment, two FE64 calls, four-wave F0F8 updater, FE10 bounds, enables existing 101 records via B500 and trigger-bit teardown.'),
('fn_8017F0F8','scene_fb_actor_wave_progression','helper of FB','Halfword state+1A0 phases0..8, counter+1A2, completion+204; actor type C2/B/C/F waves, modulo-three lanes around linked actor Z, active counts/absence checks, spawn adjustment B6EC.'),
('fn_8017F504','event_fc_actor_motion_and_waves','0xFC','Related three-major/eight-phase controller; actor20 linked D8 and A2 linked DC; DC spawns at Z thresholds, shared FE64/FE10, separate FBA4 wave updater, trigger-bit teardown.'),
('fn_8017FBA4','scene_fc_actor_wave_progression','helper of FC','Type D wave spawn around linked actor Z; +1A2 modulo-three lanes; third spawn branches on signed context+F1, optional second spawn; +204 completion after three successful iterations.'),
('fn_8017FE10','scene_fb_fc_set_linked_z_limits','shared helper FB/FC','Context+8 A88-stride pool indexed by +C70 and +C6C; if entry and +780 pointer are nonzero, set pointee+4 to f1/f2; exact underlying semantics still unknown.'),
('fn_8017FE64','scene_fb_fc_camera_action_transition','shared helper FB/FC','Three-subphase +92 switch, camera constants, timer+ A4, delta+52484 with AA4 triple-step flag, mode chooses action1/3 then audio and phase reset helper. Exact 460-byte primary C probe.')]
functions=json.loads((HERE/'artifacts/inventory.json').read_text()); byname={f['name']:f for f in functions}
assert [r[0] for r in rows]==[f['name'] for f in functions]
items=[]; md=['# Complete function map','', 'All responsibility names below are reconstructed suggestions, not symbol renames or recovered filenames. Every row is proposed for the game C lane under one coarse segment. Per-function exact codegen is asserted only for the measured probes; no unclassified remainder was found.','', '| Original / proposed descriptive label | Start | End exclusive | Bytes | Event / role | Observation |','|---|---|---|---:|---|---|']
for n,label,role,observation in rows:
 f=byname[n]; items.append(dict(function=n,start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],reconstructed_name=label,role=role,category='game_c',factory_ready=True,unit='game/stage_scene_events_f8_103',observation=observation))
 md.append(f"| [{n}](artifacts/functions/{n}.s) / `{label}` | `0x{f['address']:08X}` | `0x{f['end']:08X}` | {f['size']} | {role} | {observation} |")
(HERE/'function-map.md').write_text('\n'.join(md)+'\n')
(HERE/'artifacts/responsibility-map.json').write_text(json.dumps(items,indent=2)+'\n')
print(f'Mapped {len(rows)} functions / {sum(f["size"] for f in functions)} bytes')
