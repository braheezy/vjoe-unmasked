"""Preserve reconstructed names separately from canonical anonymous symbols."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
A=P/'artifacts'
# Labels describe measured responsibilities; none are recovered filenames/symbols.
MAP={
'fn_8014EDB4':('event054_active_choreography','29 +91 substates 0..28, skip to 28; D8/DC links, shared actor, camera/light/context channels, signed +A2 cue timers, resource schedule and effect helper. Calls helper at 8014F720.','8014EE60 8014EE74 8014F000 8014F010 8014F720 8014FEDC'),
'fn_8014FF04':('event054_spawn_and_paired_effects','Spawns kind BD with linked actor coordinates and byte parameters; four node-linked 128 effects, two pairs at nodes D/10, flags D0 bit4 on second of each pair. Exact 460-byte C probe.','8014FF14 8014FF50 8014FF64 8014FFB8 80150018 8015006C'),
'fn_801500D0':('event057_wait_release_and_reset','Sparse +90 states 0/1/100/101, input/skip preparation, common sequence, context C5C bit80000000, wait, two actor releases, restore/reset. Exact 236-byte primary probe.','801500E8 80150128 80150148 8015017C 801501A4'),
'fn_801501BC':('event055_dispatch','Byte +90 indexes three global callbacks at 80240C4C; procedural state table.','801501C8 801501CC 801501D8 801501E0'),
'fn_801501F4':('event055_actor_and_difficulty_setup','Spawns kind56 actor into +D8; context11C bit8000 controls completed path; signed context F1 >1 introduces two kind86 actors and adjusts one velocity.','80150248 80150250 80150268 80150294 801502E0 80150334'),
'fn_80150360':('event055_reset_callback','32-byte forwarding callback to common event reset. Contextual membership only; not used as compiler evidence.','8015036C'),
'fn_80150380':('event055_effects_and_actor_trigger_update','Copies two local arrays; emits seven effects from 84-byte vector array, monitors linked actor, periodic spawning via outside helper 8014CF18, scans EM pool stride1270 and sets trigger effect/flags.','801503B8 801504FC 8015052C 80150604 8015062C 801506BC 80150750'),
'fn_8015078C':('event058_dispatch','Byte +90 indexes setup, active sequence and empty terminal callback at 80240C58.','80150798 8015079C 801507B0'),
'fn_801507C4':('event058_audio_actor_and_camera_setup','Two +91 phases wait for audio, configure actor types, shared actor pose, camera vectors, spawn kind8, and apply context160 character-code masks for 0/6/7/8.','80150810 80150820 80150918 8015098C 801509D0 801509E4'),
'fn_80150A6C':('event058_empty_terminal','4-byte blr static terminal callback; no compiler inference from this stub.','80150A6C'),
'fn_80150A70':('event058_multi_phase_motion_and_transition','Nine +91 phases 0..8 combine double math, camera/actor choreography, countdowns, seven rounds of five actor spawns, randomization helper, OM pool transform update and progression handoff.','80150A94 80150B58 80150F64 80150FA0 801510AC 80151178 801511A4'),
'fn_801511D0':('event058_update_om_motion','OM pool +8/count3C, strideA88; active kinds AA..AE, two per-actor phases initialize random vector/angular rates then integrate/clamp through vector helpers. Input rate in f1.','80151200 80151208 80151250 8015127C 8015132C 8015135C'),
'fn_801513AC':('event058_randomize_spawn_motion','Three PRNG calls; randomize +188/+18C by scale300, subtract angular term at +198 and set +78/+7C/+80 to1.5. Exact 160-byte C probe.','801513C4 801513D4 801513DC 801513EC 8015141C 8015142C'),
'fn_8015144C':('event056_gate_and_launch_event058','Two +90 phases, actor readiness check, common helper, context C97 completion, A8C mask04000000, fade request and event58 launch.','8015147C 801514B4 801514BC 801514DC 80151510 80151520'),
'fn_80151538':('event059_empty_callback','Direct registry event59 callback is a 4-byte blr; no independent compiler evidence.','80151538'),
'fn_8015153C':('event05a_dispatch','Two callbacks at 80240C64 selected by +90.','80151548 8015154C 80151560'),
'fn_80151574':('event05a_initialize_rate','Sets state +90 to1 and float +A4 to1.0; 24-byte initializer is contextual evidence only.','80151574 80151580 80151584'),
'fn_8015158C':('event05a_scr_matrix_and_camera_channels','SCR pool +C/count40, stride7C8; kind +7B8 D..17/3B..3D selects seven calls to normalized translation helper with scaled rate; context gates then quadratic camera/channel interpolation.','801515B8 801515C4 80151600 80151610 801516C0 80151700 80151750'),
'fn_801517DC':('event05a_advance_translation_matrix','Object +178 bit10, float +A4 += input rate * context52484, single wrap at1.0; constructs translation matrix +27C with (timer,0,1). Exact 112-byte C probe.','801517F0 80151808 80151814 80151820 80151838'),
'fn_8015184C':('event05b_completion_gate_dispatch','Context120 sign-bit completion resets record; otherwise +90 selects three callbacks at80240C6C.','8015185C 80151868 80151874 80151888'),
'fn_8015189C':('event05b_shared_actor_setup','Waits on shared actor state; sets position and facing, context52432, action5B, flags7A8 and contextA74, then advances main state.','801518B8 801518CC 80151904 80151924 8015193C 8015195C'),
'fn_80151974':('event05b_teardown_and_persist','Two +91 phases with fallthrough; position=(0,900,6000), clears A98 bit80, restores state, requests action17, stops/polls audio, sets context120 sign bit and resets. Exact252-byte C probe.','801519C8 801519E4 801519F4 80151A18 80151A2C 80151A54 80151A58'),
'fn_80151A70':('event05b_camera_travel_and_scr_motion','Six +91 phases, skip handling, shared actor movement toward targets, audio waits, camera clamping, SCR stride7C8 loop using paired translation helper; decreasing rate ends via state2.','80151AA8 80151AD0 80151C44 80151DF8 80151E50 80151F24 80151F58'),
'fn_80151F84':('event05b_advance_translation_matrix','Same normalized timer/flags/translation algorithm as801517DC with different original literal labels. Seven calls from80151A70.','80151FB0 80151FBC 80151FCC 80151FE0'),
'fn_80151FF4':('event05c_dispatch','Three callbacks at80240C78 selected by +90; setup, active and teardown.','80152000 80152004 80152018'),
'fn_8015202C':('event05c_wait_and_actor_setup','Waits until outside actor counter80154844 returns0, accumulates context-scaled timer, spawns kindBE, sets linked/shared actor fields and audio/actor setup, then main state1.','80152070 8015208C 801520F8 80152100 8015215C 80152200'),
'fn_80152220':('event05c_teardown_and_launch_event05e','Looks up kind61, positions actors, restores flags, launches event5E, and handles conditional audio wait/reset based on +92.','80152244 8015226C 8015232C 80152334 80152364 80152380'),
'fn_801523A4':('event05c_audio_and_transformed_motion','Eight +91 phases and parallel +92 audio state; input skip, camera/audio cue, acceleration/clamp, context effect flag, local matrix/vector transformation, timed state handoff.','80152400 80152424 801524DC 80152688 80152708 80152718 8015278C'),
'fn_80152800':('event05e_clamp_and_dispatch_front','For main state<=1 invokes outside clamp80153DAC, then indexes four callbacks at80240C84. Two callbacks are outside at80152B30/80153A54.','80152814 80152820 80152828 80152840'),
'fn_80152858':('event05e_actor_setup','Looks up BE, waits for readiness, configures BE/8 actors and shared state/action, clears contextA78 flag and sets actor transform/flags, then +90=1.','80152878 80152884 801528A8 801528D0 80152908 80152924 80152964'),
'fn_8015297C':('event05e_teardown_handoff','Looks up kinds8/BE/61, releases link, restores actor/camera/context flags, sets context120 bit40000000, copies shared actor position to61, stops audio and moves event main state3.','8015299C 801529A8 801529CC 80152A24 80152AA4 80152AD4 80152B18'),
}

def main():
    fs=json.loads((A/'inventory.json').read_text());c=json.loads((A/'complete-event-closure.json').read_text())
    assert set(MAP)=={f['name'] for f in fs}
    rows=[]
    for f in fs:
        label,observation,pcs=MAP[f['name']]
        pcset={i['pc'] for i in f['instructions']}
        assert all(int(pc,16) in pcset for pc in pcs.split()),f['name']
        rows.append(dict(function=f['name'],start=hex(f['address']),end=hex(f['end']),size=f['size'],events=c['memberships'][f['name']],reconstructed_name=label,observation=observation,evidence_pcs=['0x'+pc for pc in pcs.split()],category='game_c',confidence='medium',disposition='Proposed pinned ProDG C lane; canonical symbol unchanged.'))
    (A/'responsibility-map.json').write_text(json.dumps(rows,indent=2)+'\n')
    md=['# Complete function map','', 'All labels below are reconstructed responsibilities. Extents, callback membership and evidence PCs are observations; exact scene/resource identities and original declarations are unresolved. Category for all rows: game C compatible, proposed admission. Empty/reset/initializer callbacks gain context from their registered family and supply no standalone compiler proof.','', '| Function / start | End exclusive | Bytes | Event | Reconstructed name / observation | Evidence PCs |','| --- | --- | ---: | --- | --- | --- |']
    for r in rows:
        md.append(f"| [{r['function']}](artifacts/functions/{r['function']}.s) / `{r['start']}` | `{r['end']}` | {r['size']} | {', '.join(r['events'])} | **{r['reconstructed_name']}**: {r['observation']} | {', '.join('`'+p+'`' for p in r['evidence_pcs'])} |")
    (P/'function-map.md').write_text('\n'.join(md)+'\n')
    print('Mapped',len(rows),'functions,',sum(r['size'] for r in rows),'bytes')
if __name__=='__main__':main()
