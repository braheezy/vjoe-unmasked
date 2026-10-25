"""Emit the researched text-only plan. Does not apply it or edit canonical inputs."""
from pathlib import Path
import json
S=Path(__file__).resolve().parent
segments=[
 dict(unit='game/actor_controller_76_tail',start='0x8008CB18',end='0x8008DEA0',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8008DC48',evidence=[
 '0x8021D378 registers preceding update 0x8008C3EC; major table 0x8021BD4C, action arrays 0x8021BD68/0x8021BD70 link all 13 scoped tail functions to selector 0x76.',
 '0x8008CB18 (1120 bytes) and 0x8008D074/0x8008D478/0x8008D6FC implement staged actor motion, velocity, wrapped-angle arithmetic and state transitions; 0x8008DD18 is terminal effect/fragment cleanup.',
 '0x8008DC48: exact 208-byte ordinary-C staged acceleration/deceleration probe, pinned ProDG 3.9.3 -c -O3; probes/fn_8008DC48/result.json.',
 '0x8008DE9C is the final empty major callback; 0x8008DEA0 starts distinct selector-0x77 registry/table family at 0x8021D380/0x8021BE6C.'
 ],reason='Recommend all 13 functions for independent game-C admission review: static actor callbacks, shared procedural field layout and substantive motion bodies corroborate the exact probe. Tail ownership joins an existing 0x76 front semantically but never overwrites it. Recover assets/full actor types during matching; original source filename and character identity remain unknown.'),
 dict(unit='game/stage_actor_controllers_77_7d',start='0x8008DEA0',end='0x80090938',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8008E1DC',evidence=[
 '0x8021D380/0x8021D388/0x8021D390/0x8021D398/0x8021D3A0/0x8021D3B0 register selectors 0x77/78/79/7A/7B/7D; their six static major tables explain this 45-function aggregate.',
 '0x8008DFA0 (560), 0x8008E2EC/0x8008E608 (456 each), 0x8008EB8C (616) and 0x8008EE4C (4528) implement linked actor motion, timed actions, model/effect creation and cleanup; no object-vtable dispatch.',
 '0x8008E1DC: exact 180-byte C update/gating/dispatch/physics-contact probe; 0x800900E8 independently matches 152 bytes of matrix-offset/effect logic with the pinned compiler. Compact receipts are under probes/.',
 '0x800904C4 (1136) ends the 7D fragment/child cleanup path; empty major callback 0x80090934 ends here. 0x80090938 starts selector 0x7E and separate nested tables 0x8021C100/0x8021C11C/0x8021C12C.'
 ],reason='Recommend all 45 functions for independent game-C admission review. Two exact probes plus substantive handlers and six statically explained procedural actor families support the pinned C lane. This reconstructed aggregate does not assert all intervening selector numbers or original source files. Recover placement/resource identities and mixed spawn ABI before finer names; data remains with existing owners.'),
 dict(unit='game/actor_controller_7e',start='0x80090938',end='0x80093534',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8009348C',evidence=[
 '0x8021D3B8/0x8021D3BC register 0x80090938/0x80090AE8; major table 0x8021C100 and action tables 0x8021C11C/0x8021C12C account for the 19 functions, including final helper 0x8009348C.',
 '0x80090938 (432) performs frame/freeze gating, gravity/height limits, static dispatch, effect cleanup and scaled contact-template submission; 0x80090AE8 (940) reacts to contact/health and adjusts scale/effect lifetime.',
 '0x8009115C (1076), 0x80091D80 (1120), related 0x800921E0..0x80092DA0 and terminal 0x80093170 (784) share explicit actor states, linked transforms, gravity/bounce and effect interfaces.',
 '0x8009348C: exact 168-byte C model-bound effect allocation, subtype-dependent floats/flags/link probe under ProDG 3.9.3 -c -O3; probes/fn_8009348C/result.json. The separate 196-byte gravity probe remains unmatched and is excluded.',
 '0x80093534 begins selector 0x7F update, distinct major/action arrays 0x8021C2D0/0x8021C2EC and templates 0x8021C260/0x8021C298.'
 ],reason='Recommend the complete 19-function controller for independent game-C admission review. The exact effect helper is corroborated by inspection of its real callers, multi-stage motion/contact handlers and all three fixed state arrays. Resolve complete actor/template/animation types and the unmatched gravity source shape during normal matching; no compiler change or C++ adapter is indicated by current evidence.'),
 dict(unit='game/stage_actor_controllers_7f_8f',start='0x80093534',end='0x80099F94',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_80093534',evidence=[
 '0x8021D3C0..0x8021D440 and aliases at 0x8021D4F8/0x8021D580/0x8021D6B8..0x8021D708 register 13 scoped update families, with selector 0x90 sharing response 0x800999D0. Static state arrays explain all indirect calls.',
 '0x800950B4 (2120) maintains transformed sweep geometry and 32-vector history; 0x8009681C (1008) handles three-child outcomes; 0x800979A4 (2864) performs target/context-dependent motion, bounds, audio/effects and geometry updates.',
 '0x80093534 matches 200 bytes of update/dispatch/contact; 0x80096594 matches 136 bytes of positioned sound/child sequencing; 0x8009752C matches 172 bytes of typed three-child indexed equality loops; 0x800998E0 matches 240 bytes of late update/disposal/contact. All ordinary C, pinned ProDG -O3.',
 '0x800975D8 spawns selector 0x7E through 0x8009F3C4 and links its parent, explaining a cross-group relationship; 0x8018F740/0x80190690/0x801908C8 are external scripted users of the selector-0x89 helpers.',
 '0x80099AE8/0x80099C78/0x80099D34 implement the 8F linked-geometry lower/hold/raise cycle; 0x80099F90 is its final empty callback. 0x80099F94 starts a new registry/controller family.'
 ],reason='Recommend all 126 functions for independent game-C admission review. Four exact probes distributed across distinct procedural families, substantial geometry/motion/outcome handlers and positive static dispatch explanations support the C lane. Keep this coarse aggregate until resource/placement identities justify finer names; the three-child mechanism may be a reel/puzzle system but that asset identity is unproved. Retain shared 0x90 response and original data ownership.'),
 dict(unit='game/actor_controller_91_96_b9_front',start='0x80099F94',end='0x8009A538',category='game_c',confidence='medium',factory_ready=True,probe_function='fn_8009A450',evidence=[
 '0x8021D450/0x8021D478/0x8021D590 register the same update/response 0x80099F94/0x8009A108 for selectors 0x91/0x96/0xB9.',
 '0x80099F94 (372) manages visibility/effect link, frame/freeze/state dispatch and cleanup; 0x8009A108 (312) handles contact/health and saved-state restoration; 0x8009A2F0 (352) selects subtype/context-specific health/effect/state.',
 '0x8009A450: exact 176-byte C variant effect allocation and conditional scalar/flag setup, including condition-register preservation, with pinned ProDG 3.9.3 -c -O3; probes/fn_8009A450/result.json.',
 '0x8021C944 includes scoped initializer/action dispatcher plus later terminal callbacks; dispatcher 0x8009A500 invokes 0x8021C960, whose first action is exactly the out-of-scope neighbor 0x8009A538.'
 ],reason='Recommend all six scoped front functions for independent game-C admission review. Shared registry identity, procedural initialization/contact bodies and the nontrivial exact variant-effect probe support compatibility. The right edge is internal to this continuing controller; inspect 0x8009A538..0x8009CE7C before extending ownership or naming its assets. No historical filename is recovered.')]
plan=dict(unit='unknown/pre_main_04_1',summary='209 functions / 55,840 bytes form five reconstructed procedural actor-controller groups, each with a nontrivial exact ProDG 3.9.3 -O3 C probe. Nine distinct exact probes cover 1,632 bytes. Recommend all five for independent admission review; text-only proposal, no canonical changes or full build.',segments=segments)
(S/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(S/'proposal.splits.txt').write_text('\n\n'.join(s['unit']+':\n    .text       start:'+s['start']+' end:'+s['end'] for s in segments)+'\n')
print(json.dumps(dict(segments=len(segments),bytes=sum(int(s['end'],16)-int(s['start'],16) for s in segments))))
