"""Write this session's text-only factory admission proposal, never apply it."""
from pathlib import Path
import json
P=Path(__file__).resolve().parent
plan=dict(unit='unknown/game_or_lib_0_0_1',summary='Prepared report.md, proposal.json and proposal.splits.txt in research/regions/unknown_game_or_lib_0_0_1-72e94f2f/. Two proposed game C units cover all 172 functions and 74,764 bytes. Five exact pinned ProDG probes total 848 bytes. Independent recompilation/review and harness application remain pending; data ownership and canonical inputs are unchanged.',segments=[
 dict(unit='game/stage_audio_controls_tail',start='0x80129E1C',end='0x8012A98C',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8012A898',evidence=[
 '0x8012A0E4 references bgm/stage0?.sbb at 0x80206510 (PCs 0x8012A124/12C/130); 0x8012A368 references voice/st0?_xa.sbb at 0x80206520 (PCs 0x8012A38C/394/398), substitutes stage/character digits and drives context+0x52434/+0x52444 stream handles.',
 'fn_8012A898 exactly matches 244 linked bytes with ProDG 3.9.3 -c -O3: flag-selected XZ/XYZ distance, range scaling, floating calls and piecewise attenuation. fn_8012A688 independently matches 136 bytes of guarded actor sound-request C.',
 '632-byte 0x80129E1C computes actor/listener positional sound and shared request overrides; 272-byte 0x8012A368 controls game-specific voice streaming. Across the 24 functions, all 21 LR-saving entries use stwu/mflr and there is no indirect dispatch.',
 'At 0x8012A98C the sound attenuation helper has ended and registry event 0x1 begins (slot 0x802495D0). The neighboring prepared audio-control front ends at the inherited left edge 0x80129E1C.'
 ],reason='24 game audio-control functions with complementary exact numeric/control probes and broad procedural/game-context evidence support pinned ProDG C admission. Reconstructed tail name acknowledges continuation of the neighboring front; historical filename and exact original compiler release are not recovered.'),
 dict(unit='game/stage_scene_events_001_026',start='0x8012A98C',end='0x8013C228',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8012DB98',evidence=[
 'Event registry 0x802495CC has 38 scoped roots, selectors 0x01..0x26 at 0x802495D0..0x80249664. Calls, fixed tables and an explicit function-address reference account for all 148 event-bank functions; engine 0x80189D78 dispatches 0x208-byte SCE records using selector +0x200.',
 'fn_8012DB98 exactly matches 236 linked bytes with ProDG 3.9.3 -c -O3, covering three action phases, signed-short countdown and resource-phase gates. Independent late probes fn_8013A550 (104 bytes, linked-actor scan) and fn_8013B644 (128 bytes, flags/float/cleanup) also match exactly.',
 'Large handlers 0x8012AF20 (4224 bytes), 0x8012F444 (3876), 0x80131090 (2588), 0x80136510 (1160) and 0x801399C8 (2316) coordinate actor/camera/resource/audio/effect phases. All 27 indirect sites use fixed global tables, including spawn methods 0x8023D5AC and actor subphases 0x8023E540/E54C; no instance virtual dispatch was observed.',
 'Event 0x21 uses actor callbacks 0x8013B9D0..0x8013C06C across interleaved events 0x22..0x25, supporting one coarse bank. Final 0x8013C06C is independently registered event 0x26 at 0x80249664; next 0x8013C228 is event 0x27 outside scope.'
 ],reason='148 procedural gameplay scene/event functions with complete registration/helper mapping, broad large-handler inspection and complementary exact C probes support pinned-lane admission. Selector IDs are observed; descriptive unit/function names are reconstructed. Scene identities, original file boundaries and complete layouts remain unresolved; no finer source-file or C++ claim is made.')])
(P/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(P/'proposal.splits.txt').write_text('# Proposed text ownership only; see report.md. Existing data ownership remains unchanged.\n'+''.join(s['unit']+':\n\t.text       start:'+s['start']+' end:'+s['end']+'\n\n' for s in plan['segments']))
print('Prepared',len(plan['segments']),'text segments; no splits applied')
if __name__=='__main__': pass
