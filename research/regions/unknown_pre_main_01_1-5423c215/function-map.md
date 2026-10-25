# Complete function map: unknown/pre_main_01_1

Observed addresses/extent/table or caller membership are separate from reconstructed responsibility names. Every function has a registry/static-table/direct-call/code-reference witness; none is assigned solely from adjacency. Shared empty callback 0x80032CF4 has explicit multi-controller table membership and intentionally conservative physical ownership. Original filenames and complete source-level types are not recovered.

## game/actor_controller_05_tail

| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observed membership / helper witness |
|---|---|---:|---|---|
| `fn_800300D4` | `0x800302F8` | 548 | 05 action 8: height gate, animation/facing interpolation, contact and actor-pattern creation. | 0x80215864[8] (05 actions) |
| `fn_800302F8` | `0x8003049C` | 420 | 05 action 9: staged animation/contact handler and state transition. | 0x80215864[9] (05 actions) |
| `fn_8003049C` | `0x800305E8` | 332 | 05 action 10: staged sound/animation, movement reset and transition. | 0x80215864[10] (05 actions) |
| `fn_800305E8` | `0x80030830` | 584 | 05 action 11: staged animation/heading, random actor pattern and gauge update. | 0x80215864[11] (05 actions) |
| `fn_80030830` | `0x80030AA0` | 624 | 05 action 12: animation/effect setup, target-facing movement and state transition. | 0x80215864[12] (05 actions) |
| `fn_80030AA0` | `0x80030F5C` | 1212 | 05 actions 13/15/16: five-stage repeated patterns, two facing phases, gauge consumption and return. | 0x80215864[13] (05 actions); 0x80215864[15] (05 actions); 0x80215864[16] (05 actions) |
| `fn_80030F5C` | `0x80030FC8` | 108 | 05 cleanup: iterate 32 links at +0x8B4, validate ESP 0x11C, remove valid handles and clear links. Exact C. | direct helper: fn_80032060 @ 0x800320C8 |
| `fn_80030FC8` | `0x80031000` | 56 | 05 response dispatcher through 9 entries at 0x802158D0, indexed by +0x91. | 0x80215844[2] (05 major) |
| `fn_80031000` | `0x800311A8` | 424 | 05 common response body, also reused by secondary-response array. | 0x802158D0[0] (05 reactions); 0x802158D0[1] (05 reactions); 0x802158D0[2] (05 reactions); 0x802158F4[0] (05 secondary reactions); 0x802158F4[1] (05 secondary reactions); 0x802158F4[2] (05 secondary reactions); 0x802158F4[3] (05 secondary reactions); 0x802158F4[4] (05 secondary reactions); 0x802158F4[5] (05 secondary reactions); 0x802158F4[6] (05 secondary reactions); 0x802158F4[7] (05 secondary reactions) |
| `fn_800311A8` | `0x80031534` | 908 | 05 response body: contact, sound, target-relative movement, gauge/flags and transition. | 0x802158D0[3] (05 reactions); 0x802158D0[4] (05 reactions); 0x802158D0[5] (05 reactions); 0x802158D0[6] (05 reactions) |
| `fn_80031534` | `0x80031700` | 460 | 05 response slot 8: contact, animation, facing/movement and transition. | 0x802158D0[8] (05 reactions) |
| `fn_80031700` | `0x8003180C` | 268 | 05 terminal/removal sequence: reset flags/motion, frame-scaled countdown and removal flag. | 0x80215844[3] (05 major) |
| `fn_8003180C` | `0x80031844` | 56 | 05 secondary-response dispatcher through 8 entries at 0x802158F4. | 0x80215844[4] (05 major) |
| `fn_80031844` | `0x80031848` | 4 | 05 major-5 empty callback; no compiler identification value. | 0x80215844[5] (05 major) |
| `fn_80031848` | `0x80031868` | 32 | 05 major-6 animation-tick wrapper; no independent compiler identification value. | 0x80215844[6] (05 major) |
| `fn_80031868` | `0x800318D8` | 112 | 05 gauge: subtract amount at +0x9D4, clamp to zero, conditionally emit links and arm below 333.33334. Exact C. | external direct caller: fn_8002E06C @ 0x8002E0E8 |
| `fn_800318D8` | `0x80031A20` | 328 | 05 paired model-linked ESP 0x28D setup at +0xFE0/+0xFE4; invoke effect-link initializer. | external direct caller: fn_8002E330 @ 0x8002E44C |
| `fn_80031A20` | `0x80032020` | 1536 | 05 decision helper: flags +0x9B6 choose level 0..3, subdecision +0x9C2, range/RNG and action transitions; logs level:%d. | external direct caller: fn_8002E5B8 @ 0x8002E678 |
| `fn_80032020` | `0x80032040` | 32 | 05 forwarding helper into decision routine 0x80031A20. | external direct caller: fn_8002E5B8 @ 0x8002E84C |
| `fn_80032040` | `0x80032060` | 32 | 05 second forwarding helper into decision routine 0x80031A20. | external direct caller: fn_8002E8A8 @ 0x8002EA60 |
| `fn_80032060` | `0x80032268` | 520 | 05 attachment initializer: clear/rebuild linked ESP 0x11C by bone list, status/timer +0x1041/+0x1050. | external static code reference: fn_8002ECC8 @ 0x8002EDC4 |
| `fn_80032268` | `0x800324C0` | 600 | 05 32-link ESP 0x11C emission/transform loop and gauge-flag changes. | external direct caller: fn_8002E06C @ 0x8002E0D8 |
| `fn_800324C0` | `0x80032CB8` | 2040 | 05 six-pattern actor creation: model-space transforms, per-pattern offsets/velocities, links and sound. | external direct caller: fn_8002F080 @ 0x8002F4D0 |
| `fn_80032CB8` | `0x80032CF4` | 60 | 05 motion reset: clear +0x7A8 bit, zero +0x7DC and call common movement reset. | external direct caller: fn_8002E5B8 @ 0x8002E63C |
| `fn_80032CF4` | `0x80032CF8` | 4 | Shared empty callback in 05/04/0D and other tables; conservatively retained with preceding controller tail. | 0x80215844[7] (05 major) |

## game/wrapped_actor_geometry

| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observed membership / helper witness |
|---|---|---:|---|---|
| `fn_80032CF8` | `0x80032D24` | 44 | Wrapped actor-to-player third-coordinate difference via 0x80033188; actor position +0x60 and player +0x60. | external direct caller: fn_8002F080 @ 0x8002F0A8 |
| `fn_80032D24` | `0x80032DE0` | 188 | Distance to player after vector subtraction and integer-remainder/wrap correction of the third coordinate. | external direct caller: fn_8002B338 @ 0x8002B6FC |
| `fn_80032DE0` | `0x80032E28` | 72 | Copy actor position and forward to wrapped player-distance calculation. | external direct caller: fn_80028EC4 @ 0x80028EE8 |
| `fn_80032E28` | `0x80032E68` | 64 | Select heading 0 or pi from sign of wrapped actor-to-player third-coordinate difference. | external direct caller: fn_800291A4 @ 0x80029270 |
| `fn_80032E68` | `0x80032EF8` | 144 | Copy actor/player positions, wrap each third component, call two-vector heading service. | external direct caller: fn_8003C398 @ 0x8003C614 |
| `fn_80032EF8` | `0x80032F30` | 56 | Scalar period wrap into [-half,+half], using context +0xC9C. Exact C, both loop arms. | external direct caller: fn_800A4824 @ 0x800A489C |
| `fn_80032F30` | `0x80032FC0` | 144 | Facing-side predicate combining wrapped target delta sign and heading bounds +/-pi/2. Exact C. | external direct caller: fn_8002BA18 @ 0x8002BA7C |
| `fn_80032FC0` | `0x8003307C` | 188 | Three-component subtraction with integer-remainder and centered-wrap correction of third component. | external direct caller: fn_80029394 @ 0x800295DC |
| `fn_8003307C` | `0x80033188` | 268 | Signed inclination-style calculation from wrapped Y/Z difference, normalized vector, dot product and scalar angle service. | external direct caller: fn_800A9F7C @ 0x800A9FD0 |
| `fn_80033188` | `0x8003320C` | 132 | Two-position third-coordinate difference: integer conversions, remainder by context period, then centered wrap. | external direct caller: fn_80056DE8 @ 0x80056EA8 |
| `fn_8003320C` | `0x800332C4` | 184 | Two-position distance using vector subtraction, integer-remainder/wrap correction and vector magnitude service. | external direct caller: fn_800B0E1C @ 0x800B0E68 |
| `fn_800332C4` | `0x8003330C` | 72 | Vector scale/add helper: multiply direction by incoming f1, then add origin into output; floating argument is inherited from caller. | external direct caller: fn_800AE3B4 @ 0x800AE6F4 |

## game/actor_controller_06_0c_da

| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observed membership / helper witness |
|---|---|---:|---|---|
| `fn_8003330C` | `0x800337A0` | 1172 | Registry 06/0C/DA update: frame-scaled gravity/bounds, major dispatch, kind/subtype conditions and contact templates. | actor registry update: 0xDA @ 0x8021D698 |
| `fn_800337A0` | `0x80033C84` | 1252 | Registry 06/0C/DA response: health/contact gates, callback-driven effects, saved state and reaction decisions. | actor registry contact: 0xDA @ 0x8021D698 |
| `fn_80033C84` | `0x80033FA4` | 800 | 06/0C/DA initializer: contact/model/health, DA-to-06 kind rewrite, subtype-specific setup and state selection. | 0x80216898[0] (06/0C/DA major) |
| `fn_80033FA4` | `0x80034004` | 96 | 06/0C/DA action dispatcher: common predicate, empty hook and 20-entry static action table. Exact C. | 0x80216898[1] (06/0C/DA major) |
| `fn_80034004` | `0x800343E4` | 992 | Action 0: staged waiting/facing, RNG/timer decisions, event status query and transitions. | 0x802168C0[0] (06/0C/DA actions) |
| `fn_800343E4` | `0x80034458` | 116 | Action 1: five-entry substage dispatch plus frame/timescale-scaled countdown. | 0x802168C0[1] (06/0C/DA actions) |
| `fn_80034458` | `0x800346F0` | 664 | Action-1 substage 0: animation, heading/motion and next-substage behavior. | 0x80216910[0] (06/0C/DA action-1 substages) |
| `fn_800346F0` | `0x80034718` | 40 | Action-1 substage 1: state-transition wrapper. | 0x80216910[1] (06/0C/DA action-1 substages) |
| `fn_80034718` | `0x8003474C` | 52 | Action-1 substage 2: invoke staged helpers 0x8003474C/0x80034990. | 0x80216910[2] (06/0C/DA action-1 substages) |
| `fn_8003474C` | `0x80034990` | 580 | Action-1 helper: setup, actor/effect creation and transition into continued movement. | direct helper: fn_80034718 @ 0x80034730 |
| `fn_80034990` | `0x80034EE4` | 1364 | Action-1 helper: RNG, heading/animation and staged movement decisions. | direct helper: fn_80034718 @ 0x80034738 |
| `fn_80034EE4` | `0x80034F78` | 148 | Response dispatcher: actor/model flag masks, kind-0C branch and nine-entry static reaction array. | 0x80216898[2] (06/0C/DA major) |
| `fn_80034F78` | `0x80035564` | 1516 | Major-3 terminal sequence: staged debris/effects, RNG/sound, cleanup and removal-related state. | 0x80216898[3] (06/0C/DA major) |
| `fn_80035564` | `0x80035598` | 52 | Major-4/5 callback: linked-status cleanup and animation tick. | 0x80216898[4] (06/0C/DA major); 0x80216898[5] (06/0C/DA major) |
| `fn_80035598` | `0x800355D8` | 64 | Major-6 callback: linked-status cleanup, animation tick and event test. | 0x80216898[6] (06/0C/DA major) |
| `fn_800355D8` | `0x80035744` | 364 | Major-7 staged movement/animation and link cleanup; reused by later variant major array. | 0x80216898[7] (06/0C/DA major); 0x80217068[7] (later variant major view; consumer unresolved) |
| `fn_80035744` | `0x80035864` | 288 | Major-8 staged movement/animation and link cleanup; reused by later variant major array. | 0x80216898[8] (06/0C/DA major); 0x80217068[8] (later variant major view; consumer unresolved) |
| `fn_80035864` | `0x8003589C` | 56 | Major-9 dispatcher through three-entry table 0x80216948. | 0x80216898[9] (06/0C/DA major) |
| `fn_8003589C` | `0x80035B40` | 676 | Major-9 action 0: cleanup, actor animation, motion and spawned-effect handling. | 0x80216948[0] (06/0C/DA major-9 actions) |
| `fn_80035B40` | `0x80035D78` | 568 | Major-9 action 1: cleanup, animation/heading and staged motion. | 0x80216948[1] (06/0C/DA major-9 actions) |
| `fn_80035D78` | `0x800360E0` | 872 | Major-9 action 2: cleanup, animation/heading, motion and external actor interaction. | 0x80216948[2] (06/0C/DA major-9 actions) |
| `fn_800360E0` | `0x8003629C` | 444 | Action 15: animation/actor creation and next state. | 0x802168C0[15] (06/0C/DA actions) |
| `fn_8003629C` | `0x800363C0` | 292 | Shared 06/07 linked-status trigger: flag/threshold gates, caller-supplied effect callback, timers and ESP 0x127. | external direct caller: fn_8003E024 @ 0x8003E0D8 |
| `fn_800363C0` | `0x800369B4` | 1524 | Action 14: staged animation/heading/motion, helper 0x800369B4 and state changes. | 0x802168C0[14] (06/0C/DA actions) |
| `fn_800369B4` | `0x80036B1C` | 360 | Shared motion/actor-emission helper, countdown at +0x9D4 and animation tick; reused by later variant. | external direct caller: fn_8004D1B0 @ 0x8004D434 |
| `fn_80036B1C` | `0x80036B58` | 60 | Clear linked status after removing recognized handles: +0x1041/+0x1050/+0x830 resets. | external direct caller: fn_8003F9F8 @ 0x8003FA88 |
| `fn_80036B58` | `0x80036BBC` | 100 | Iterate 32 links at +0x8B4, remove ESP ids 0x11E/0x11F and clear nonnull slots. Exact C. | direct helper: fn_80036B1C @ 0x80036B30 |
| `fn_80036BBC` | `0x80036EB8` | 764 | Terminal support: actor animation, movement, effect and sound helper called by 0x80034F78. | direct helper: fn_80034F78 @ 0x80035498 |
| `fn_80036EB8` | `0x80036EBC` | 4 | Empty action-dispatch hook; no compiler identification value. | direct helper: fn_80033FA4 @ 0x80033FCC |
| `fn_80036EBC` | `0x80036EC0` | 4 | Empty response hook; no compiler identification value. | direct helper: fn_80037E74 @ 0x80037ED4 |
| `fn_80036EC0` | `0x80037948` | 2696 | Action 2: 2,696-byte staged movement/animation/contact sequence with kind-06/0C and substage variants. | 0x802168C0[2] (06/0C/DA actions); 0x8021708C[2] (later variant actions) |
| `fn_80037948` | `0x80037C24` | 732 | Action-1 substage 3: animation/contact, movement and transition. | 0x80216910[3] (06/0C/DA action-1 substages); 0x802170C8[3] (later variant substages) |
| `fn_80037C24` | `0x80037E74` | 592 | Action-1 substage 4: animation/contact, movement and transition. | 0x80216910[4] (06/0C/DA action-1 substages); 0x802170C8[4] (later variant substages) |
| `fn_80037E74` | `0x800383A8` | 1332 | Response slots 0/7: staged common reaction, empty hook, animation/movement and transition. | 0x80216924[0] (06/0C/DA reactions); 0x80216924[7] (06/0C/DA reactions); 0x802170DC[0] (later variant reactions); 0x802170DC[4] (later variant reactions); 0x802170DC[5] (later variant reactions); 0x802170DC[6] (later variant reactions); 0x802170DC[7] (later variant reactions) |
| `fn_800383A8` | `0x80038790` | 1000 | Response slot 1: staged randomized reaction, animation, movement and sound. | 0x80216924[1] (06/0C/DA reactions); 0x802170DC[1] (later variant reactions) |
| `fn_80038790` | `0x80038A74` | 740 | Response slot 2: randomized state/animation, countdown and movement. | 0x80216924[2] (06/0C/DA reactions); 0x802170DC[2] (later variant reactions) |
| `fn_80038A74` | `0x80038EC4` | 1104 | Response slots 3..6: staged heading/animation/movement recovery. | 0x80216924[3] (06/0C/DA reactions); 0x80216924[4] (06/0C/DA reactions); 0x80216924[5] (06/0C/DA reactions); 0x80216924[6] (06/0C/DA reactions); 0x802170DC[3] (later variant reactions) |
| `fn_80038EC4` | `0x8003904C` | 392 | Action 3: animation/motion flags, link cleanup and next state. | 0x802168C0[3] (06/0C/DA actions); 0x8021708C[3] (later variant actions) |
| `fn_8003904C` | `0x80039050` | 4 | Action 4 empty callback; no compiler identification value. | 0x802168C0[4] (06/0C/DA actions); 0x8021708C[4] (later variant actions) |
| `fn_80039050` | `0x80039164` | 276 | Action 5: phase wrap, scalar trigonometry, frame-scaled vertical motion and three substages. Exact C. | 0x802168C0[5] (06/0C/DA actions); 0x8021708C[5] (later variant actions) |
| `fn_80039164` | `0x8003931C` | 440 | Action-5 substage 0: actor animation, sound and state transition. | 0x80216960[0] (06/0C/DA action-5 substages) |
| `fn_8003931C` | `0x800395D4` | 696 | Action-5 substage 1: helper-driven contact/effects, heading/animation and event-status transition. | 0x80216960[1] (06/0C/DA action-5 substages) |
| `fn_800395D4` | `0x8003984C` | 632 | Action-5 substage 2: heading/animation, contact/effect helper, motion and audio-handle handling. | 0x80216960[2] (06/0C/DA action-5 substages) |
| `fn_8003984C` | `0x80039A30` | 484 | Action-5 contact/visual helper: phase value, descriptors and periodic ESP 0x248 emission. | direct helper: fn_8003931C @ 0x80039350 |
| `fn_80039A30` | `0x8003A370` | 2368 | Action 6: 2,368-byte staged attack/contact/effect sequence, kind-06/0C/A9 branches; reused by later A9 table. | 0x802168C0[6] (06/0C/DA actions); 0x8021708C[6] (later variant actions); 0x8021E3D8[21] (later controller A9 actions) |
| `fn_8003A370` | `0x8003AB88` | 2072 | Action 7: 2,072-byte staged animation, heading/movement, actor/player interaction and effects. | 0x802168C0[7] (06/0C/DA actions); 0x8021708C[7] (later variant actions) |
| `fn_8003AB88` | `0x8003AF60` | 984 | Action 8: staged animation/sound, attached effect, movement and contact/state changes. | 0x802168C0[8] (06/0C/DA actions); 0x8021708C[8] (later variant actions) |
| `fn_8003AF60` | `0x8003B2D8` | 888 | Action 9: randomized animation/heading/contact and movement transitions. | 0x802168C0[9] (06/0C/DA actions); 0x8021708C[9] (later variant actions) |
| `fn_8003B2D8` | `0x8003B420` | 328 | Caller-supplied effect callback: replace ten bone-linked ESPs using signed short list and per-bone scale. | external static code reference: fn_8003E024 @ 0x8003E0C0 |
| `fn_8003B420` | `0x8003B5FC` | 476 | Randomized positional particle/ESP helper, effect configuration and velocities. | direct helper: fn_80039A30 @ 0x8003A2E0 |
| `fn_8003B5FC` | `0x8003B8C0` | 708 | Shared frame-gated randomized positional ESP emitter; parameters select count/range/id and effect attributes. | external direct caller: fn_8003D8B8 @ 0x8003D980 |
| `fn_8003B8C0` | `0x8003B9A4` | 228 | Action 12: animation, contact setup, effect transform, sound and state change. | 0x802168C0[12] (06/0C/DA actions); 0x8021708C[12] (later variant actions) |
| `fn_8003B9A4` | `0x8003BCFC` | 856 | Action 13: staged heading/animation/motion and state transitions. | 0x802168C0[13] (06/0C/DA actions); 0x8021708C[13] (later variant actions) |
| `fn_8003BCFC` | `0x8003BF24` | 552 | Shared linked-effect transform/filter loop, recognized effect-id range, model/bone matrices and coordinates. | external direct caller: fn_8003E024 @ 0x8003E47C |
| `fn_8003BF24` | `0x8003C398` | 1140 | Action 10: staged attached-effect/contact/movement sequence; reused by 04, later variant and A9 code. | 0x802168C0[10] (06/0C/DA actions); 0x8021708C[10] (later variant actions) |
| `fn_8003C398` | `0x8003C870` | 1240 | Action 11: staged attached-effect/contact/movement and wrapped geometry; reused by 04 and later variant. | 0x802168C0[11] (06/0C/DA actions); 0x8021708C[11] (later variant actions) |
| `fn_8003C870` | `0x8003C968` | 248 | ESP 0x248 emitter using supplied vectors/flag, effect configuration and RNG flags. | direct helper: fn_8003C968 @ 0x8003CABC |
| `fn_8003C968` | `0x8003CAD8` | 368 | Action 16: zero local vector, interpolate vectors over frame and call ESP emitter. | 0x802168C0[16] (06/0C/DA actions) |
| `fn_8003CAD8` | `0x8003CBEC` | 276 | Common action-0 helper selecting/restoring actor state and transitions. | direct helper: fn_80034004 @ 0x80034374 |
| `fn_8003CBEC` | `0x8003CD40` | 340 | Action 17: staged animation/sound/contact and state changes. | 0x802168C0[17] (06/0C/DA actions) |
| `fn_8003CD40` | `0x8003CEB8` | 376 | Response slot 8: later shared animation wrapper, link cleanup, animation and transition. | 0x80216924[8] (06/0C/DA reactions); 0x802170DC[8] (later variant reactions) |
| `fn_8003CEB8` | `0x8003D1DC` | 804 | Action 18: staged randomized animation, actor creation, heading/motion and transition. | 0x802168C0[18] (06/0C/DA actions) |
| `fn_8003D1DC` | `0x8003D224` | 72 | Subtype/model flag-mask helper called by controller initializer. | direct helper: fn_80033C84 @ 0x80033D70 |
| `fn_8003D224` | `0x8003D3CC` | 424 | Action 19: animation variants, subtype/counter decisions and state transitions; final 06-family action. | 0x802168C0[19] (06/0C/DA actions) |

## game/actor_controller_07_e9

| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observed membership / helper witness |
|---|---|---:|---|---|
| `fn_8003D3CC` | `0x8003D574` | 424 | Registry 07/E9 update: frame-scaled gravity/bounds, seven major callbacks and two contact templates. | actor registry update: 0xE9 @ 0x8021D710 |
| `fn_8003D574` | `0x8003D664` | 240 | Registry 07/E9 response: contact gate, randomized sounds, context-dependent response duration and zero-health state. Exact C. | actor registry contact: 0xE9 @ 0x8021D710 |
| `fn_8003D664` | `0x8003D8B8` | 596 | 07/E9 initializer: descriptors, actor animation, paired attached ESPs, model flags and initial state. | 0x802169BC[0] (07/E9 major) |
| `fn_8003D8B8` | `0x8003D9A8` | 240 | 07/E9 six-action dispatcher; linked-status overlay emits ESPs/contact descriptor after current action. | 0x802169BC[1] (07/E9 major) |
| `fn_8003D9A8` | `0x8003DD30` | 904 | 07/E9 action 0: vector/heading math, animation, scalar trigonometry and action choice. | 0x802169D8[0] (07/E9 actions) |
| `fn_8003DD30` | `0x8003E024` | 756 | 07/E9 action 1: RNG, target direction, animation, motion and scalar trigonometry. | 0x802169D8[1] (07/E9 actions) |
| `fn_8003E024` | `0x8003E5E4` | 1472 | 07/E9 action 2: linked-status callback, five projectile creation sites, attached effects and position math. | 0x802169D8[2] (07/E9 actions) |
| `fn_8003E5E4` | `0x8003ECA0` | 1724 | 07/E9 action 3: staged attached actors/effects, transforms, heading/animation and transitions. | 0x802169D8[3] (07/E9 actions) |
| `fn_8003ECA0` | `0x8003F4E0` | 2112 | 07/E9 action 4: 2,112-byte six-stage targeting/trajectory/actor-emission attack with scalar trigonometry. | 0x802169D8[4] (07/E9 actions) |
| `fn_8003F4E0` | `0x8003F7A0` | 704 | 07/E9 action 5: heading/animation, actor/effect spawning and next state. | 0x802169D8[5] (07/E9 actions) |
| `fn_8003F7A0` | `0x8003F9F8` | 600 | 07/E9 major-2 response: frame/contact/animation, linked effects and periodic particles. | 0x802169BC[2] (07/E9 major) |
| `fn_8003F9F8` | `0x8003FC34` | 572 | 07/E9 major-3 terminal sequence: cleanup, effects, sound and actor removal. | 0x802169BC[3] (07/E9 major) |
| `fn_8003FC34` | `0x8003FC54` | 32 | 07/E9 major-4 animation-tick wrapper. | 0x802169BC[4] (07/E9 major) |
| `fn_8003FC54` | `0x8003FC74` | 32 | 07/E9 major-5 animation-tick wrapper. | 0x802169BC[5] (07/E9 major) |
| `fn_8003FC74` | `0x8003FCAC` | 56 | 07/E9 major-6 animation tick and event test; last controller callback. | 0x802169BC[6] (07/E9 major) |

## game/actor_common_actions_12_13

| Function / start | End exclusive | Bytes | Reconstructed responsibility | Observed membership / helper witness |
|---|---|---:|---|---|
| `fn_8003FCAC` | `0x8003FF48` | 668 | Common action 12: six-stage approach/turn/animation, squared target distance, kind-14 flags and state transition. Exact C. | 0x8021405C[12] (global common actor actions (17-word prefix)) |
| `fn_8003FF48` | `0x80040494` | 1356 | Common action 13: staged animation/contact/effects, kind-14 branch, external callback and player-state interaction. | 0x8021405C[13] (global common actor actions (17-word prefix)) |

