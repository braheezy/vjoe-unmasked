# Complete function map

Responsibilities and names are reconstructed from original instructions and table membership. Every function is accounted for. A table entry does not prove the table is currently reached; the alternate major array remains unresolved. Blank table membership means direct/callback use or an unconfirmed helper, as described.

| Function / start | End exclusive | Bytes | Proposed unit | Responsibility | Static table slots |
|---|---|---:|---|---|---|
| `fn_80040494` | `0x8004093C` | 1192 | `game/actor_common_actions_14_16` | Common action 14: target-facing staged attack, kind 0x14 branch, contact windows and bone-0x13 ESP 0x124 | 0x8021405C[14] @ 0x80214094 |
| `fn_8004093C` | `0x80040C80` | 836 | `game/actor_common_actions_14_16` | Common action 15: six-stage launch/turn/attack sequence, vertical/horizontal motion, sound and floor transition; exact 836-byte probe | 0x8021405C[15] @ 0x80214098 |
| `fn_80040C80` | `0x8004147C` | 2044 | `game/actor_common_actions_14_16` | Common action 16: six-stage linked ESP/actor choreography, trigonometric positions, animation variants and cleanup | 0x8021405C[16] @ 0x8021409C |
| `fn_8004147C` | `0x800416D0` | 596 | `game/actor_controller_09` | Selector 09 primary update: frame-scaled gravity/bounds, major dispatch, attached effect cleanup and contact templates |  |
| `fn_800416D0` | `0x80041B48` | 1144 | `game/actor_controller_09` | Selector 09 contact/response: health/contact class routing, state restoration, effect cleanup and selector fallback |  |
| `fn_80041B48` | `0x80041E0C` | 708 | `game/actor_controller_09` | Selector 09 major 0 initializer: contact/model/health setup and action selection | 0x80216B40[0] @ 0x80216B40 |
| `fn_80041E0C` | `0x80041EE0` | 212 | `game/actor_controller_09` | 09 major 1 dispatcher: countdown/cleanup gate, context/subtype speed factor and 4-entry action table | 0x80216B40[1] @ 0x80216B44 |
| `fn_80041EE0` | `0x800421B0` | 720 | `game/actor_controller_09` | 09 action 0: face target, animate, distance/random decisions and interruption helper | 0x80216B5C[0] @ 0x80216B5C |
| `fn_800421B0` | `0x80042E64` | 3252 | `game/actor_controller_09` | 09 action 1: four-stage target/orbital movement, paired model-attached ESP 0x823D and timed animation transitions | 0x80216B5C[1] @ 0x80216B60 |
| `fn_80042E64` | `0x80043928` | 2756 | `game/actor_controller_09` | 09 action 2: eight-stage orbit/dive/rise sequence, actor spawning, contact/motion windows and interruption | 0x80216B5C[2] @ 0x80216B64 |
| `fn_80043928` | `0x80043FB4` | 1676 | `game/actor_controller_09` | 09 action 3: staged animation/target-relative movement, effect helper and return to major 1 | 0x80216B5C[3] @ 0x80216B68 |
| `fn_80043FB4` | `0x8004401C` | 104 | `game/actor_controller_09` | 09 major 2 response dispatcher: flag normalization, opacity and 9-entry response table; exact 104-byte probe | 0x80216B40[2] @ 0x80216B48 |
| `fn_8004401C` | `0x800442C0` | 676 | `game/actor_controller_09` | 09 response 0: cleanup, animation/gravity, paired attachment removal and fallback selector/state | 0x80216B6C[0] @ 0x80216B6C |
| `fn_800442C0` | `0x800445D8` | 792 | `game/actor_controller_09` | 09 response 1: cleanup/reaction animation, contact handling and attached ESP | 0x80216B6C[1] @ 0x80216B70 |
| `fn_800445D8` | `0x80044880` | 680 | `game/actor_controller_09` | 09 response 2: health/effect helper, contact reaction, animation and return | 0x80216B6C[2] @ 0x80216B74 |
| `fn_80044880` | `0x80044AEC` | 620 | `game/actor_controller_09` | 09 response 7: cleanup, reaction animation/audio/countdown, fallback to common selector | 0x80216B6C[7] @ 0x80216B88 |
| `fn_80044AEC` | `0x80044CDC` | 496 | `game/actor_controller_09` | 09 response 8: randomized animation/motion and recovery transition | 0x80216B6C[8] @ 0x80216B8C |
| `fn_80044CDC` | `0x80044E8C` | 432 | `game/actor_controller_09` | 09 helper: attached-effect allocation/support and looping audio handle |  |
| `fn_80044E8C` | `0x80044F0C` | 128 | `game/actor_controller_09` | 09 cleanup: stop handle +0x7FC, clear flag 0x200/count +0xFB0, fade and clear six effect links; exact 128-byte probe |  |
| `fn_80044F0C` | `0x80045428` | 1308 | `game/actor_controller_09` | 09 major 3 terminal sequence: six-case randomized bone debris/ESP, sound, reward/service calls and removal flags | 0x80216B40[3] @ 0x80216B4C |
| `fn_80045428` | `0x80045450` | 40 | `game/actor_controller_09` | 09 major 4: transition to major/action 1/1; small wrapper, not compiler proof | 0x80216B40[4] @ 0x80216B50 |
| `fn_80045450` | `0x80045460` | 16 | `game/actor_controller_09` | 09 major 5: mark actor removal flag; tiny setter, not compiler proof | 0x80216B40[5] @ 0x80216B54 |
| `fn_80045460` | `0x80045480` | 32 | `game/actor_controller_09` | 09 major 6: animation-tick forwarding callback; not compiler proof | 0x80216B40[6] @ 0x80216B58 |
| `fn_80045480` | `0x80045684` | 516 | `game/actor_controller_09` | 09 attached-effect updater: bone-space data, configured ESP allocations and linked fields |  |
| `fn_80045684` | `0x800457B0` | 300 | `game/actor_controller_09` | 09 interruption helper: subtype/context/floor gate, switch to common selector and paired ESP 0x128 |  |
| `fn_800457B0` | `0x80045A84` | 724 | `game/actor_controller_0b` | Selector 0B primary update: frame/gravity/gates, major dispatch and seven contact templates |  |
| `fn_80045A84` | `0x80045EC4` | 1088 | `game/actor_controller_0b` | Selector 0B contact/response: contact class/health routing, reaction states and target interactions |  |
| `fn_80045EC4` | `0x80046050` | 396 | `game/actor_controller_0b` | 0B major 0 initializer: health/model/animation/contact templates, flags and major 1 transition | 0x80216CC8[0] @ 0x80216CC8 |
| `fn_80046050` | `0x800460B0` | 96 | `game/actor_controller_0b` | 0B major 1 dispatcher: countdown/32-link cleanup gate and 14-entry action table | 0x80216CC8[1] @ 0x80216CCC |
| `fn_800460B0` | `0x800462BC` | 524 | `game/actor_controller_0b` | 0B action 0: idle/target facing, animation and range/random action choice | 0x80216CE4[0] @ 0x80216CE4 |
| `fn_800462BC` | `0x8004686C` | 1456 | `game/actor_controller_0b` | 0B action 2: multi-stage target-facing movement, animation, ESP and action recovery | 0x80216CE4[2] @ 0x80216CEC |
| `fn_8004686C` | `0x80046D34` | 1224 | `game/actor_controller_0b` | 0B action 3: timed contact-window attack, facing, ESP and follow-up selection | 0x80216CE4[3] @ 0x80216CF0 |
| `fn_80046D34` | `0x80047580` | 2124 | `game/actor_controller_0b` | 0B action 4: eleven-stage attack, player state snapshot into linked ESP, contact windows, motion and paired bone effects | 0x80216CE4[4] @ 0x80216CF4 |
| `fn_80047580` | `0x80047AD0` | 1360 | `game/actor_controller_0b` | 0B action 5: staged animation/target motion, effects, vector/distance services and completion | 0x80216CE4[5] @ 0x80216CF8 |
| `fn_80047AD0` | `0x80047B94` | 196 | `game/actor_controller_0b` | 0B action 6: animation 0x1F setup/fallthrough, end gate and timer-dependent action 1/7; exact 196-byte probe | 0x80216CE4[6] @ 0x80216CFC |
| `fn_80047B94` | `0x80047D3C` | 424 | `game/actor_controller_0b` | 0B action 7: animation, sound, target/action helpers and completion | 0x80216CE4[7] @ 0x80216D00 |
| `fn_80047D3C` | `0x80047F78` | 572 | `game/actor_controller_0b` | 0B action 8: staged animation, attached effect and transition | 0x80216CE4[8] @ 0x80216D04 |
| `fn_80047F78` | `0x80048200` | 648 | `game/actor_controller_0b` | 0B action 9: animation/facing interpolation and shared target/random action helper | 0x80216CE4[9] @ 0x80216D08 |
| `fn_80048200` | `0x800483BC` | 444 | `game/actor_controller_0b` | 0B action 10: animation, target gate, attached ESP and action selection | 0x80216CE4[10] @ 0x80216D0C |
| `fn_800483BC` | `0x800488C8` | 1292 | `game/actor_controller_0b` | 0B action 11: staged target-facing motion, animation, ESP and recovery | 0x80216CE4[11] @ 0x80216D10 |
| `fn_800488C8` | `0x80048EF8` | 1584 | `game/actor_controller_0b` | 0B action 12: staged contact-window attack, animation, linked ESP lifecycle and follow-ups | 0x80216CE4[12] @ 0x80216D14 |
| `fn_80048EF8` | `0x8004912C` | 564 | `game/actor_controller_0b` | 0B action 13: target-facing animation/movement and distance-based action selection | 0x80216CE4[13] @ 0x80216D18 |
| `fn_8004912C` | `0x800491D0` | 164 | `game/actor_controller_0b` | 0B major 2 dispatcher: reaction setup and 8-entry response table indexed by action | 0x80216CC8[2] @ 0x80216CD0 |
| `fn_800491D0` | `0x800496E4` | 1300 | `game/actor_controller_0b` | 0B responses 0..3: effect/health cleanup, reaction animation/contact callback and recovery | 0x80216D1C[0] @ 0x80216D1C, 0x80216D1C[1] @ 0x80216D20, 0x80216D1C[2] @ 0x80216D24, 0x80216D1C[3] @ 0x80216D28 |
| `fn_800496E4` | `0x80049D70` | 1676 | `game/actor_controller_0b` | 0B response 4: thirteen-stage launch/reaction, linked ESP, contact callback and state changes | 0x80216D1C[4] @ 0x80216D2C |
| `fn_80049D70` | `0x8004A1D0` | 1120 | `game/actor_controller_0b` | 0B response 5: related staged health/contact/effect reaction and recovery | 0x80216D1C[5] @ 0x80216D30 |
| `fn_8004A1D0` | `0x8004A920` | 1872 | `game/actor_controller_0b` | 0B response 6: thirteen-stage reaction with linked ESP, linked actor manipulation and contact callback | 0x80216D1C[6] @ 0x80216D34 |
| `fn_8004A920` | `0x8004AA7C` | 348 | `game/actor_controller_0b` | 0B response 7: cleanup/reward/audio/animation and completion | 0x80216D1C[7] @ 0x80216D38 |
| `fn_8004AA7C` | `0x8004AF44` | 1224 | `game/actor_controller_0b` | 0B major 3 terminal sequence: six-case debris, sound, effects, reward/service calls and removal flags | 0x80216CC8[3] @ 0x80216CD4 |
| `fn_8004AF44` | `0x8004AF48` | 4 | `game/actor_controller_0b` | 0B major 4 empty callback; not compiler proof | 0x80216CC8[4] @ 0x80216CD8 |
| `fn_8004AF48` | `0x8004AF4C` | 4 | `game/actor_controller_0b` | 0B major 5 empty callback; not compiler proof | 0x80216CC8[5] @ 0x80216CDC |
| `fn_8004AF4C` | `0x8004AF6C` | 32 | `game/actor_controller_0b` | 0B major 6 animation-tick forwarding callback; not compiler proof | 0x80216CC8[6] @ 0x80216CE0 |
| `fn_8004AF6C` | `0x8004B1A4` | 568 | `game/actor_controller_0b` | 0B reaction effect callback: attach/configure bone effects and actor links; passed at reaction call sites |  |
| `fn_8004B1A4` | `0x8004B370` | 460 | `game/actor_controller_0b` | 0B helper: bone-attached effect allocation/support and looping audio handle |  |
| `fn_8004B370` | `0x8004B3F0` | 128 | `game/actor_controller_0b` | 0B cleanup: stop handle +0x7FC, clear flag/count, fade and clear 32 effect links; exact 128-byte probe |  |
| `fn_8004B3F0` | `0x8004B654` | 612 | `game/actor_controller_0b` | 0B target/environment decision helper: vertical/contact samples and transitions with status return |  |
| `fn_8004B654` | `0x8004B770` | 284 | `game/actor_controller_0b` | 0B action 1 nested dispatcher: floor/target gates, +0x92 table and stage-dependent contact flag | 0x80216CE4[1] @ 0x80216CE8 |
| `fn_8004B770` | `0x8004B980` | 528 | `game/actor_controller_0b` | 0B action 1 substage 0: target-facing animation/motion and shared environment decision | 0x80217020[0] @ 0x80217020 |
| `fn_8004B980` | `0x8004BBC4` | 580 | `game/actor_controller_0b` | 0B action 1 substage 1: target-facing animation/motion and shared environment decision | 0x80217020[1] @ 0x80217024 |
| `fn_8004BBC4` | `0x8004BE84` | 704 | `game/actor_controller_0b` | 0B action 1 substage 2: target state/facing/motion and decision helper | 0x80217020[2] @ 0x80217028 |
| `fn_8004BE84` | `0x8004C2F0` | 1132 | `game/actor_controller_0b` | 0B action 1 substage 3: animation, height predicate, facing interpolation and environment decisions | 0x80217020[3] @ 0x8021702C |
| `fn_8004C2F0` | `0x8004C46C` | 380 | `game/actor_controller_0b` | 0B action 1 substage 4: animation/motion and transition | 0x80217020[4] @ 0x80217030 |
| `fn_8004C46C` | `0x8004C62C` | 448 | `game/actor_controller_0b` | 0B action 1 substage 5: facing/animation and environment decisions | 0x80217020[5] @ 0x80217034 |
| `fn_8004C62C` | `0x8004C728` | 252 | `game/actor_controller_0b` | 0B action 1 substage 6: animation and movement/transition | 0x80217020[6] @ 0x80217038 |
| `fn_8004C728` | `0x8004C80C` | 228 | `game/actor_controller_0b` | 0B action 1 substage 7: animation and movement/transition | 0x80217020[7] @ 0x8021703C |
| `fn_8004C80C` | `0x8004C82C` | 32 | `game/actor_controller_0b` | 0B height predicate: compare +0xB1C and floor +0x2D4; 32 bytes alone not compiler proof |  |
| `fn_8004C82C` | `0x8004C8B8` | 140 | `game/actor_controller_0b` | 0B target/random follow-up: set timer +0x7C8 and choose actions 4/3/1 |  |
| `fn_8004C8B8` | `0x8004CA10` | 344 | `game/actor_variant_actions` | Variant major 0 initializer: earlier-controller templates, health 1000, subtype 0xE/0xF branches and shared setup | 0x80217068[0] @ 0x80217068 |
| `fn_8004CA10` | `0x8004CA7C` | 108 | `game/actor_variant_actions` | Variant major 1 dispatcher: 15-entry action table and signed health tiers <250/<666; exact 108-byte probe | 0x80217068[1] @ 0x8021706C |
| `fn_8004CA7C` | `0x8004CC3C` | 448 | `game/actor_variant_actions` | Variant action 0: randomized wait, target facing, animation and action-decision helper | 0x8021708C[0] @ 0x8021708C |
| `fn_8004CC3C` | `0x8004CC44` | 8 | `game/actor_variant_actions` | Variant predicate returning zero; not compiler proof |  |
| `fn_8004CC44` | `0x8004CD88` | 324 | `game/actor_variant_actions` | Variant action decision: target position/state, float RNG and signed tier gate -> actions 14/7/1/0 |  |
| `fn_8004CD88` | `0x8004CDF4` | 108 | `game/actor_variant_actions` | Variant action 1: +0x92 static table and frame-scaled saturating countdown | 0x8021708C[1] @ 0x80217090 |
| `fn_8004CDF4` | `0x8004CFD8` | 484 | `game/actor_variant_actions` | Variant action-1 substages 0/1: randomized vertical launch, animation/facing and recovery | 0x802170C8[0] @ 0x802170C8, 0x802170C8[1] @ 0x802170CC |
| `fn_8004CFD8` | `0x8004D1B0` | 472 | `game/actor_variant_actions` | Variant action-1 substage 2: related randomized launch/facing/recovery | 0x802170C8[2] @ 0x802170D0 |
| `fn_8004D1B0` | `0x8004D4A0` | 752 | `game/actor_variant_actions` | Variant action 14: four-stage randomized leap/trajectory, double animation tick, earlier motion helper and recovery | 0x8021708C[14] @ 0x802170C4 |
| `fn_8004D4A0` | `0x8004D508` | 104 | `game/actor_variant_actions` | Variant major 2 response dispatcher: flag setup and reuse of nine earlier response callbacks | 0x80217068[2] @ 0x80217070 |
| `fn_8004D508` | `0x8004D6AC` | 420 | `game/actor_variant_actions` | Variant major 3 terminal sequence: release linked object, clear prior-controller state, timer/ESP/audio/removal | 0x80217068[3] @ 0x80217074 |
| `fn_8004D6AC` | `0x8004D6B0` | 4 | `game/actor_variant_actions` | Variant major 4 empty callback; not compiler proof | 0x80217068[4] @ 0x80217078 |
| `fn_8004D6B0` | `0x8004D6B4` | 4 | `game/actor_variant_actions` | Variant major 5 empty callback; not compiler proof | 0x80217068[5] @ 0x8021707C |
| `fn_8004D6B4` | `0x8004D6D4` | 32 | `game/actor_variant_actions` | Variant major 6 animation-tick forwarding callback; not compiler proof | 0x80217068[6] @ 0x80217080 |
| `fn_8004D6D4` | `0x8004D6F4` | 32 | `game/actor_variant_actions` | Shared actor-setup forwarding helper to 0x800A42C4; used by variant and external actors; full signature requires caller audit |  |
| `fn_8004D6F4` | `0x8004D714` | 32 | `game/actor_controller_0d_front` | 0D state-transition forwarding helper to 0x800FE8C0; all observed callers are 0D family; not compiler proof |  |
| `fn_8004D714` | `0x8004DB70` | 1116 | `game/actor_controller_0d_front` | Selector 0D primary update: frame/gates, 8-entry major table, contact templates and paired model-bone matrix motion |  |
| `fn_8004DB70` | `0x8004DE90` | 800 | `game/actor_controller_0d_front` | Selector 0D contact/response: damage helper, contact-class routing, restored states, health and reaction selection |  |
| `fn_8004DE90` | `0x8004DFE0` | 336 | `game/actor_controller_0d_front` | 0D attached bone effect allocator/configurator, called by initializer and later-container helper |  |
| `fn_8004DFE0` | `0x8004E170` | 400 | `game/actor_controller_0d_front` | Shared visual effect helper: zero local vectors, allocate/configure attached ESP and parent state snapshot |  |
| `fn_8004E170` | `0x8004E178` | 8 | `game/actor_controller_0d_front` | 0D predicate returning zero; not compiler proof |  |
| `fn_8004E178` | `0x8004E3F4` | 636 | `game/actor_controller_0d_front` | 0D target/heading decision helper: signed mode, geometric thresholds, RNG and action transitions |  |
| `fn_8004E3F4` | `0x8004E58C` | 408 | `game/actor_controller_0d_front` | 0D target/heading decision helper variant with geometry thresholds and action transitions |  |
| `fn_8004E58C` | `0x8004E598` | 12 | `game/actor_controller_0d_front` | 0D empty stack-frame helper; no compiler-family inference |  |
| `fn_8004E598` | `0x8004E9C8` | 1072 | `game/actor_controller_0d_front` | 0D three-case attack/spawn helper: sound, transformed vector and actor/projectile creation/configuration |  |
| `fn_8004E9C8` | `0x8004EB24` | 348 | `game/actor_controller_0d_front` | 0D major 0 initializer: contact templates/health/model/animation and paired attached effects | 0x80217118[0] @ 0x80217118 |
| `fn_8004EB24` | `0x8004EBD4` | 176 | `game/actor_controller_0d_front` | 0D major 1 dispatcher: range/timer gate, 14-entry action table and signed health tiers <1000/<2666; exact 176-byte probe | 0x80217118[1] @ 0x8021711C |
| `fn_8004EBD4` | `0x8004EEA4` | 720 | `game/actor_controller_0d_front` | 0D action 0: timers, animation, setup/gate, heading interpolation and target decision helper | 0x80217138[0] @ 0x80217138 |
| `fn_8004EEA4` | `0x8004F084` | 480 | `game/actor_controller_0d_front` | Shared impact/debris helper: sound, bone/random position transform, ESP allocation and setup |  |
| `fn_8004F084` | `0x8004F2C8` | 580 | `game/actor_controller_0d_front` | 0D action 1: timers, animation/heading/motion and alternate target decision helper | 0x80217138[1] @ 0x8021713C |
| `fn_8004F2C8` | `0x8004F3EC` | 292 | `game/actor_controller_0d_front` | 0D action 2: contact-window attack, spawn helper 0x8004E598 and later-container helper 0x800508F8 | 0x80217138[2] @ 0x80217140 |
| `fn_8004F3EC` | `0x8004F3F0` | 4 | `game/actor_controller_0d_front` | 0D action 3 empty callback; not compiler proof | 0x80217138[3] @ 0x80217144 |
| `fn_8004F3F0` | `0x8004F710` | 800 | `game/actor_controller_0d_front` | 0D action 4: randomized side/animation, contact window, motion setup and linked actor interaction | 0x80217138[4] @ 0x80217148 |
| `fn_8004F710` | `0x8004F998` | 648 | `game/actor_controller_0d_front` | 0D actions 5/6: side-dependent contact window/movement and linked actor interaction; reaches exact scope end | 0x80217138[5] @ 0x8021714C, 0x80217138[6] @ 0x80217150 |
