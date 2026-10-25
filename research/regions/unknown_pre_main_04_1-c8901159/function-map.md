# Complete function map

All 209 original extents; end addresses are exclusive. Roles are reconstructed observations, never recovered function names. Table slots are literal pointer values verified against the DOL; registry contact denotes the second callback operationally. Every function keeps its current canonical symbol.

| Function/start | End | Bytes | Family | Observed role | Static membership | Direct callees |
|---|---|---:|---|---|---|---|
| `fn_8008CB18` | `0x8008CF78` | 1120 | 76 tail | Substage 0..3 randomized motion/velocity, transform, scaling and state transition. | 0x8021bd68[1] @ 0x8021bd6c | fn_8019D704, fn_800FE808, fn_8019D6A4, fn_800F89C4, fn_801C8A50, fn_800DD9A0, fn_800FE8C0 |
| `fn_8008CF78` | `0x8008D074` | 252 | 76 tail | Gravity/ground clamp, flags and seven-entry action dispatch. | 0x8021bd4c[2] @ 0x8021bd54 | — |
| `fn_8008D074` | `0x8008D2B8` | 580 | 76 tail | Three-substage lateral acceleration plus wrapped-angle oscillatory motion. | 0x8021bd70[0] @ 0x8021bd70 | fn_800FE8C0, func_801B5D1C |
| `fn_8008D2B8` | `0x8008D478` | 448 | 76 tail | Jump/ground state and flag-dependent oscillatory position update. | 0x8021bd70[1] @ 0x8021bd74 | fn_800FE8C0, func_801B5D1C |
| `fn_8008D478` | `0x8008D6FC` | 644 | 76 tail | Variant of staged lateral acceleration and oscillatory motion. | 0x8021bd70[2] @ 0x8021bd78 | fn_800FE8C0, func_801B5D1C |
| `fn_8008D6FC` | `0x8008D980` | 644 | 76 tail | Variant of staged lateral acceleration and oscillatory motion. | 0x8021bd70[3] @ 0x8021bd7c | fn_800FE8C0, func_801B5D1C |
| `fn_8008D980` | `0x8008DA90` | 272 | 76 tail | Shared-target-relative direction, launch, motion and landing transition. | 0x8021bd70[4] @ 0x8021bd80 | fn_800FE808, fn_80005378, fn_800FE8C0 |
| `fn_8008DA90` | `0x8008DC48` | 440 | 76 tail | Staged motion/angle adjustment and transition. | 0x8021bd70[5] @ 0x8021bd84 | fn_800FE808, fn_800E9F74, fn_800FE8C0 |
| `fn_8008DC48` | `0x8008DD18` | 208 | 76 tail | Two-substage acceleration with flag-dependent deceleration; exact C. | 0x8021bd70[6] @ 0x8021bd88 | fn_800FE8C0 |
| `fn_8008DD18` | `0x8008DE94` | 380 | 76 tail | Terminal effect or allocated-fragment sequence with deferred cleanup. | 0x8021bd4c[3] @ 0x8021bd58 | fn_800A1FE0, fn_80129D10, fn_800C513C, fn_800DD9A0, fn_800A1DF8 |
| `fn_8008DE94` | `0x8008DE98` | 4 | 76 tail | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021bd4c[4] @ 0x8021bd5c | — |
| `fn_8008DE98` | `0x8008DE9C` | 4 | 76 tail | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021bd4c[5] @ 0x8021bd60 | — |
| `fn_8008DE9C` | `0x8008DEA0` | 4 | 76 tail | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021bd4c[6] @ 0x8021bd64 | — |
| `fn_8008DEA0` | `0x8008DEF8` | 88 | 77 | Major-state dispatch and signed removal test. | registry 0x77 update @ 0x8021d380 | fn_800A402C |
| `fn_8008DEF8` | `0x8008DEFC` | 4 | 77 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x77 contact @ 0x8021d380 | — |
| `fn_8008DEFC` | `0x8008DF48` | 76 | 77 | Actor/context flag initialization and state transition. | 0x8021be6c[0] @ 0x8021be6c | fn_800FE8C0 |
| `fn_8008DF48` | `0x8008DF9C` | 84 | 77 | Fixed position assignment and context-triggered terminal state. | 0x8021be6c[1] @ 0x8021be70 | fn_800FE8C0 |
| `fn_8008DF9C` | `0x8008DFA0` | 4 | 77 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021be6c[2] @ 0x8021be74 | — |
| `fn_8008DFA0` | `0x8008E1D0` | 560 | 77 | Detach linked transform, then fragment/effect/sound cleanup sequence. | 0x8021be6c[3] @ 0x8021be78 | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_800A1FE0, fn_80129D10, fn_800C513C, fn_8019BF80, fn_800A1198, fn_800A1DF8 |
| `fn_8008E1D0` | `0x8008E1D4` | 4 | 77 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021be6c[4] @ 0x8021be7c | — |
| `fn_8008E1D4` | `0x8008E1D8` | 4 | 77 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021be6c[5] @ 0x8021be80 | — |
| `fn_8008E1D8` | `0x8008E1DC` | 4 | 77 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021be6c[6] @ 0x8021be84 | — |
| `fn_8008E1DC` | `0x8008E290` | 180 | 78 | Suspension/actor gates, major dispatch, removal and physics/contact service; exact C. | registry 0x78 update @ 0x8021d388 | fn_800A28EC, fn_800A402C, fn_800A3EB0, fn_800DD4C4 |
| `fn_8008E290` | `0x8008E294` | 4 | 78 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x78 contact @ 0x8021d388 | — |
| `fn_8008E294` | `0x8008E2EC` | 88 | 78 | Common actor setup, bit mask and increment major state. | 0x8021be88[0] @ 0x8021be88 | fn_800A3E34 |
| `fn_8008E2EC` | `0x8008E4B4` | 456 | 78 | Action-switch movement/effects, frame modulo five and rotating bitmap selection. | 0x8021be88[1] @ 0x8021be8c | fn_800C513C, fn_800C52FC, fn_80005378 |
| `fn_8008E4B4` | `0x8008E4FC` | 72 | 78 | Response/reset, clear active byte and transition. | 0x8021be88[2] @ 0x8021be90 | fn_800A3F44, fn_800FE8C0 |
| `fn_8008E4FC` | `0x8008E500` | 4 | 78 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021be88[3] @ 0x8021be94 | — |
| `fn_8008E500` | `0x8008E504` | 4 | 78 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021be88[4] @ 0x8021be98; 0x8021be88[5] @ 0x8021be9c; 0x8021be88[6] @ 0x8021bea0 | — |
| `fn_8008E504` | `0x8008E5B8` | 180 | 79 | Suspension/actor gates, major dispatch and physics/contact service. | registry 0x79 update @ 0x8021d390 | fn_800A28EC, fn_800A402C, fn_800A3EB0, fn_800DD4C4 |
| `fn_8008E5B8` | `0x8008E5BC` | 4 | 79 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x79 contact @ 0x8021d390 | — |
| `fn_8008E5BC` | `0x8008E608` | 76 | 79 | Common actor setup and increment major state. | 0x8021bea4[0] @ 0x8021bea4 | fn_800A3E34 |
| `fn_8008E608` | `0x8008E7D0` | 456 | 79 | Action-switch translation, signed random-byte rotation and angle clamp. | 0x8021bea4[1] @ 0x8021bea8 | fn_8019D630 |
| `fn_8008E7D0` | `0x8008E818` | 72 | 79 | Response/reset, clear active byte and transition. | 0x8021bea4[2] @ 0x8021beac | fn_800A3F44, fn_800FE8C0 |
| `fn_8008E818` | `0x8008E81C` | 4 | 79 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021bea4[3] @ 0x8021beb0 | — |
| `fn_8008E81C` | `0x8008E820` | 4 | 79 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021bea4[4] @ 0x8021beb4; 0x8021bea4[5] @ 0x8021beb8; 0x8021bea4[6] @ 0x8021bebc | — |
| `fn_8008E820` | `0x8008E8DC` | 188 | 7A | Major dispatch; contact sets timer 60; timer expiry registers two templates. | registry 0x7a update @ 0x8021d398 | fn_800DD9A0, fn_8019C5C0, fn_800DD4C4 |
| `fn_8008E8DC` | `0x8008E8E0` | 4 | 7A | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x7a contact @ 0x8021d398 | — |
| `fn_8008E8E0` | `0x8008E908` | 40 | 7A | Mask actor flags, set major state and clear activity byte. | 0x8021bf30[0] @ 0x8021bf30 | — |
| `fn_8008E908` | `0x8008E90C` | 4 | 7A | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021bf30[1] @ 0x8021bf34 | — |
| `fn_8008E90C` | `0x8008E918` | 12 | 7A | Short field/flag callback: li r0, 0x1; stb r0, 0x90(r3); blr | 0x8021bf30[2] @ 0x8021bf38 | — |
| `fn_8008E918` | `0x8008E924` | 12 | 7A | Short field/flag callback: li r0, 0x1; stb r0, 0x90(r3); blr | 0x8021bf30[3] @ 0x8021bf3c | — |
| `fn_8008E924` | `0x8008E9DC` | 184 | 7B | Suspend/major dispatch; dispose linked resource on removal, contact service otherwise. | registry 0x7b update @ 0x8021d3a0 | fn_80090000, fn_8019C7CC, fn_800A402C, fn_800DD4C4, fn_800A0A24 |
| `fn_8008E9DC` | `0x8008EA0C` | 48 | 7B | Contact-gated health service. | registry 0x7b contact @ 0x8021d3a0 | fn_800A270C |
| `fn_8008EA0C` | `0x8008EB8C` | 384 | 7B | Spawn linked actor 0xB8, initialize vectors/link/health and subtype-derived timer. | 0x8021c058[0] @ 0x8021c058 | fn_800F47C8, fn_800EA618 |
| `fn_8008EB8C` | `0x8008EDF4` | 616 | 7B | Five-action timed cyclic angular motion and template registration. | 0x8021c058[1] @ 0x8021c05c | fn_80129E1C, fn_800900E8, fn_800DD9A0 |
| `fn_8008EDF4` | `0x8008EE4C` | 88 | 7B | Select response state and check signed health for terminal transition. | 0x8021c058[2] @ 0x8021c060 | fn_800FE8C0 |
| `fn_8008EE4C` | `0x8008FFFC` | 4528 | 7B | 4528-byte model/linked-position breakup: randomized fragments/effects 0x28E..0x294 and removal. | 0x8021c058[3] @ 0x8021c064 | fn_800FA450, fn_80129E1C, fn_8019D610, fn_801C8A50, fn_800C513C, fn_8019D630, fn_8019D6A4, fn_800F947C |
| `fn_8008FFFC` | `0x80090000` | 4 | 7B | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c058[4] @ 0x8021c068; 0x8021c058[5] @ 0x8021c06c; 0x8021c058[6] @ 0x8021c070 | — |
| `fn_80090000` | `0x800900E8` | 232 | 7B | Model matrix lookup, context-indexed signed offset and flag/position changes. | Direct-call helper; no static pointer entry found | fn_8019D610 |
| `fn_800900E8` | `0x80090180` | 152 | 7B | Transform model offset, allocate effect 0x12A and configure flags/float field. | Direct-call helper; no static pointer entry found | fn_8019D610, fn_801C8A50, fn_800C513C |
| `fn_80090180` | `0x80090218` | 152 | 7D | Suspension/major dispatcher with removal service. | registry 0x7d update @ 0x8021d3b0 | fn_800A28EC, fn_8019C5C0 |
| `fn_80090218` | `0x80090270` | 88 | 7D | Contact damage and signed health terminal transition. | registry 0x7d contact @ 0x8021d3b0 | fn_800A270C, fn_800FE8C0 |
| `fn_80090270` | `0x80090458` | 488 | 7D | Spawn subtype-selected child 0x9C/0x9D; configure motion, flags and parent link. | 0x8021c0e4[0] @ 0x8021c0e4 | fn_8009F3C4 |
| `fn_80090458` | `0x8009049C` | 68 | 7D | Register two contact templates on linked actor. | 0x8021c0e4[1] @ 0x8021c0e8 | fn_800DD9A0 |
| `fn_8009049C` | `0x800904C4` | 40 | 7D | Select major 1/action 0 on linked actor. | 0x8021c0e4[2] @ 0x8021c0ec | fn_800FE8C0 |
| `fn_800904C4` | `0x80090934` | 1136 | 7D | Model-relative randomized effects 0x2E9..0x2EC, then parent/child flag cleanup. | 0x8021c0e4[3] @ 0x8021c0f0 | fn_8019D610, fn_801C8A50, fn_800C513C, fn_8019D630, fn_8019D6A4, fn_8019D704, fn_80129D10 |
| `fn_80090934` | `0x80090938` | 4 | 7D | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c0e4[4] @ 0x8021c0f4; 0x8021c0e4[5] @ 0x8021c0f8; 0x8021c0e4[6] @ 0x8021c0fc | — |
| `fn_80090938` | `0x80090AE8` | 432 | 7E | Frame copy, suspension and floor bounds; state dispatch; attached-effect cleanup; scaled contact template. | registry 0x7e update @ 0x8021d3b8 | fn_800A28EC, fn_800C3358, fn_8019CAC0, fn_800A402C, fn_800DD9A0, fn_800DD4C4 |
| `fn_80090AE8` | `0x80090E94` | 940 | 7E | Contact/health response, timed scale pulse, effect lifetime and response-state selection. | registry 0x7e contact @ 0x8021d3b8 | fn_800FE8C0, fn_800A0C40, func_801B5C1C, fn_8019CAC0 |
| `fn_80090E94` | `0x80091060` | 460 | 7E | Subtype-dependent flags, animation/templates, scale and initial state. | 0x8021c100[0] @ 0x8021c100 | fn_800E348C, fn_800DD9A0, fn_800FE8C0, fn_8009348C |
| `fn_80091060` | `0x80091098` | 56 | 7E | Dispatch four-entry action table 0x8021C11C. | 0x8021c100[1] @ 0x8021c104 | — |
| `fn_80091098` | `0x8009115C` | 196 | 7E | Gravity/terminal-speed and ground clamp, clear flag, animation tick; unmatched probe retained. | 0x8021c11c[0] @ 0x8021c11c | fn_800E36CC |
| `fn_8009115C` | `0x80091590` | 1076 | 7E | Four-substage launch, scale growth, rebound series and ground/state transition. | 0x8021c11c[1] @ 0x8021c120 | fn_801A8D30, fn_800FE808, fn_800E9668, fn_800FE8C0 |
| `fn_80091590` | `0x80091810` | 640 | 7E | Timed animation and linked transform setup with state completion. | 0x8021c11c[2] @ 0x8021c124 | fn_800E348C, fn_800E36CC, fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_800FE8C0, fn_800E9668 |
| `fn_80091810` | `0x80091C40` | 1072 | 7E | Timed animation/linked transform variant and state completion. | 0x8021c11c[3] @ 0x8021c128 | fn_800E348C, fn_800E36CC, fn_800E9668, fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_80129D10, fn_800FE8C0 |
| `fn_80091C40` | `0x80091D80` | 320 | 7E | Gravity/ground clamp, secondary action dispatch and scale recovery. | 0x8021c100[2] @ 0x8021c108 | — |
| `fn_80091D80` | `0x800921E0` | 1120 | 7E | Linked detach/pose, effect creation and staged ground bounces. | 0x8021c12c[0] @ 0x8021c12c; 0x8021c12c[2] @ 0x8021c134; 0x8021c12c[3] @ 0x8021c138 | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_8009348C, fn_800FE808, fn_800FE8C0 |
| `fn_800921E0` | `0x800925B0` | 976 | 7E | Linked detach/pose and bounce sequence variant. | 0x8021c12c[1] @ 0x8021c130 | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_8009348C, fn_800FE8C0 |
| `fn_800925B0` | `0x800929A8` | 1016 | 7E | Linked detach/pose and bounce sequence variant. | 0x8021c12c[4] @ 0x8021c13c | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_8009348C, fn_800FE808, fn_800FE8C0 |
| `fn_800929A8` | `0x80092DA0` | 1016 | 7E | Linked detach/pose and bounce sequence variant. | 0x8021c12c[5] @ 0x8021c140 | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_8009348C, fn_800FE808, fn_800FE8C0 |
| `fn_80092DA0` | `0x80093170` | 976 | 7E | Linked detach/pose and bounce sequence variant. | 0x8021c12c[6] @ 0x8021c144 | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_8009348C, fn_800FE8C0 |
| `fn_80093170` | `0x80093480` | 784 | 7E | Detach linked actor, dispose effect, select terminal effect/fragment path and cleanup. | 0x8021c100[3] @ 0x8021c10c | fn_800F89C4, fn_801C8A50, fn_801C8C60, fn_800EA618, fn_8019CAC0, fn_800A1FE0, fn_80129D10, fn_800A2080, fn_800A1DF8, fn_800FE970, fn_800DD9A0 |
| `fn_80093480` | `0x80093484` | 4 | 7E | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c100[4] @ 0x8021c110 | — |
| `fn_80093484` | `0x80093488` | 4 | 7E | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c100[5] @ 0x8021c114 | — |
| `fn_80093488` | `0x8009348C` | 4 | 7E | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c100[6] @ 0x8021c118 | — |
| `fn_8009348C` | `0x80093534` | 168 | 7E | Allocate model-bound effect 0x104; subtype-dependent scalar, flags and stored link; exact C. | Direct-call helper; no static pointer entry found | fn_800C503C |
| `fn_80093534` | `0x800935FC` | 200 | 7F | Suspension/major dispatch, contact template submission and physics/contact; exact C. | registry 0x7f update @ 0x8021d3c0 | fn_800A28EC, fn_800A402C, fn_800A3E60, fn_800A3EB0, fn_800DD4C4 |
| `fn_800935FC` | `0x80093690` | 148 | 7F | Contact/health response with sound and state selection. | registry 0x7f contact @ 0x8021d3c0 | fn_800A270C, fn_80129E1C, fn_800FE8C0 |
| `fn_80093690` | `0x80093714` | 132 | 7F | Common setup, flag masks and template initialization. | 0x8021c2d0[0] @ 0x8021c2d0 | fn_800A3E34, fn_800DDA94 |
| `fn_80093714` | `0x800938E0` | 460 | 7F | Target-related direction/interpolation and state transition. | 0x8021c2ec[0] @ 0x8021c2ec | fn_800E9358, fn_800E9510, fn_800E90EC, func_801B5900, fn_800FE8C0 |
| `fn_800938E0` | `0x80093A64` | 388 | 7F | Substage delay/randomization, rotation update and local spawning helper. | 0x8021c2ec[1] @ 0x8021c2f0 | fn_8019D630, fn_80129E1C, fn_80093A64, fn_800FE8C0 |
| `fn_80093A64` | `0x80093CB0` | 588 | 7F | Effect/audio and transformed child spawn with movement/state configuration. | Direct-call helper; no static pointer entry found | fn_80005378, fn_801C8A50, fn_800C513C, fn_800C52FC, fn_800F89C4, fn_801C8C60, fn_8009F3C4, fn_800FE8D8, fn_800E90A4, func_801B5900 |
| `fn_80093CB0` | `0x80093CE8` | 56 | 7F | Dispatch two-entry action table 0x8021C2EC. | 0x8021c2d0[1] @ 0x8021c2d4 | — |
| `fn_80093CE8` | `0x80093D44` | 92 | 7F | Reset/response service and transition. | 0x8021c2d0[2] @ 0x8021c2d8 | fn_800FA450, fn_800A3F44, fn_800FE8C0 |
| `fn_80093D44` | `0x80093E40` | 252 | 7F | Action-gated terminal effects/sound and common cleanup. | 0x8021c2d0[3] @ 0x8021c2dc | fn_800C513C, fn_800C52FC, fn_80129E1C, fn_800A3FB8 |
| `fn_80093E40` | `0x80093E44` | 4 | 7F | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c2d0[4] @ 0x8021c2e0; 0x8021c2d0[5] @ 0x8021c2e4; 0x8021c2d0[6] @ 0x8021c2e8 | — |
| `fn_80093E44` | `0x80094050` | 524 | 80 | Context flag/gravity/bounce/floor update, major dispatch and contact template. | registry 0x80 update @ 0x8021d3c8 | fn_8019C5C0, fn_800FE808, fn_800A28EC, fn_800DD9A0 |
| `fn_80094050` | `0x80094158` | 264 | 80 | Contact displacement/motion and state transitions. | registry 0x80 contact @ 0x8021d3c8 | fn_800FE8C0, fn_800FE808 |
| `fn_80094158` | `0x800941DC` | 132 | 80 | Actor/template/health initialization. | 0x8021c3d4[0] @ 0x8021c3d4 | fn_800DD9A0 |
| `fn_800941DC` | `0x80094254` | 120 | 80 | Action-specific update and staged motion helper. | 0x8021c3d4[1] @ 0x8021c3d8 | fn_800943C4 |
| `fn_80094254` | `0x800943B8` | 356 | 80 | Response/health state, movement flags and transitions. | 0x8021c3d4[2] @ 0x8021c3dc | fn_800FE8C0 |
| `fn_800943B8` | `0x800943C4` | 12 | 80 | Short field/flag callback: li r0, 0x1; stb r0, 0x90(r3); blr | 0x8021c3d4[3] @ 0x8021c3e0 | — |
| `fn_800943C4` | `0x800944DC` | 280 | 80 | Three-substage movement decay and return to major 1. | Direct-call helper; no static pointer entry found | fn_800FE8C0 |
| `fn_800944DC` | `0x800945BC` | 224 | 82 | Suspension/state update, interpolation helper, effect cleanup and template service. | registry 0x82 update @ 0x8021d3d8 | fn_800A28EC, fn_80094784, fn_8019CAC0, fn_800A402C, fn_800A3E60, fn_800A3EB0, fn_800DD4C4 |
| `fn_800945BC` | `0x800945C0` | 4 | 82 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x82 contact @ 0x8021d3d8 | — |
| `fn_800945C0` | `0x800946B4` | 244 | 82 | Initialize template/effect link and timing/angle fields. | 0x8021c454[0] @ 0x8021c454 | fn_800A3E34, fn_800DDA94, fn_800C503C, fn_800C52FC |
| `fn_800946B4` | `0x800946B8` | 4 | 82 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c454[1] @ 0x8021c458 | — |
| `fn_800946B8` | `0x8009477C` | 196 | 82 | Response/transition and effect-position helper. | 0x8021c454[2] @ 0x8021c45c | fn_800A3F44, fn_800FE8C0, fn_80129D10, fn_80094978 |
| `fn_8009477C` | `0x80094780` | 4 | 82 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c454[3] @ 0x8021c460 | — |
| `fn_80094780` | `0x80094784` | 4 | 82 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c454[4] @ 0x8021c464; 0x8021c454[5] @ 0x8021c468; 0x8021c454[6] @ 0x8021c46c | — |
| `fn_80094784` | `0x80094978` | 500 | 82 | Timed linked effect position/flags and matrix interpolation. | Direct-call helper; no static pointer entry found | fn_80094978 |
| `fn_80094978` | `0x80094A4C` | 212 | 82 | Matrix-transformed effect allocation/configuration helper. | Direct-call helper; no static pointer entry found | fn_801C8A50, fn_800C513C, fn_800C52FC |
| `fn_80094A4C` | `0x80094B20` | 212 | 84/DE/DF/E2/E3/E6/E7/E8 | Shared-selector animation/state dispatcher, two update services and contact. | registry 0x84 update @ 0x8021d3e8; registry 0xde update @ 0x8021d6b8; registry 0xdf update @ 0x8021d6c0; registry 0xe2 update @ 0x8021d6d8; registry 0xe3 update @ 0x8021d6e0; registry 0xe6 update @ 0x8021d6f8; registry 0xe7 update @ 0x8021d700; registry 0xe8 update @ 0x8021d708 | fn_800A28EC, fn_8019C5C0, fn_800A39E0, fn_801A8DA8, fn_800DD4C4 |
| `fn_80094B20` | `0x80094B24` | 4 | 84/DE/DF/E2/E3/E6/E7/E8 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x84 contact @ 0x8021d3e8; registry 0xde contact @ 0x8021d6b8; registry 0xdf contact @ 0x8021d6c0; registry 0xe2 contact @ 0x8021d6d8; registry 0xe3 contact @ 0x8021d6e0; registry 0xe6 contact @ 0x8021d6f8; registry 0xe7 contact @ 0x8021d700; registry 0xe8 contact @ 0x8021d708 | — |
| `fn_80094B24` | `0x80094CFC` | 472 | 84/DE/DF/E2/E3/E6/E7/E8 | Initialize animation and three linked child/model pointers. | 0x8021c470[0] @ 0x8021c470 | fn_800F47C8, fn_800EA618 |
| `fn_80094CFC` | `0x80094D1C` | 32 | 84/DE/DF/E2/E3/E6/E7/E8 | Forward actor to animation tick 0x800E36CC; full ABI unresolved. | 0x8021c470[1] @ 0x8021c474 | fn_800E36CC |
| `fn_80094D1C` | `0x80094D4C` | 48 | 84/DE/DF/E2/E3/E6/E7/E8 | Clear activity byte +0x830 and select major 1/action 0. | 0x8021c470[2] @ 0x8021c478 | fn_800FE8C0 |
| `fn_80094D4C` | `0x80094D6C` | 32 | 84/DE/DF/E2/E3/E6/E7/E8 | Forward actor to local activity reset 0x80094D1C. | 0x8021c470[3] @ 0x8021c47c | fn_80094D1C |
| `fn_80094D6C` | `0x80094D70` | 4 | 84/DE/DF/E2/E3/E6/E7/E8 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c470[4] @ 0x8021c480; 0x8021c470[5] @ 0x8021c484 | — |
| `fn_80094D70` | `0x80094D90` | 32 | 84/DE/DF/E2/E3/E6/E7/E8 | Forward actor to animation tick 0x800E36CC; full ABI unresolved. | 0x8021c470[6] @ 0x8021c488 | fn_800E36CC |
| `fn_80094D90` | `0x80094E44` | 180 | 85 | Animation/state dispatcher and contact/update services. | registry 0x85 update @ 0x8021d3f0 | fn_800A28EC, fn_800A39E0, fn_801A8DA8, fn_8019C5C0, fn_800DD4C4 |
| `fn_80094E44` | `0x80094E48` | 4 | 85 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x85 contact @ 0x8021d3f0 | — |
| `fn_80094E48` | `0x80094EB0` | 104 | 85 | Initialize animation/resource fields and increment major state. | 0x8021c48c[0] @ 0x8021c48c | fn_800E348C |
| `fn_80094EB0` | `0x80094ED0` | 32 | 85 | Forward actor to animation tick 0x800E36CC; full ABI unresolved. | 0x8021c48c[1] @ 0x8021c490 | fn_800E36CC |
| `fn_80094ED0` | `0x80094F00` | 48 | 85 | Clear activity byte +0x830 and select major 1/action 0. | 0x8021c48c[2] @ 0x8021c494 | fn_800FE8C0 |
| `fn_80094F00` | `0x80094F20` | 32 | 85 | Forward actor to local activity reset 0x80094ED0. | 0x8021c48c[3] @ 0x8021c498 | fn_80094ED0 |
| `fn_80094F20` | `0x80094F24` | 4 | 85 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c48c[4] @ 0x8021c49c; 0x8021c48c[5] @ 0x8021c4a0 | — |
| `fn_80094F24` | `0x80094F44` | 32 | 85 | Forward actor to animation tick 0x800E36CC; full ABI unresolved. | 0x8021c48c[6] @ 0x8021c4a4 | fn_800E36CC |
| `fn_80094F44` | `0x8009500C` | 200 | 86 | Suspension/dispatch, two linked geometry frees on removal, physics/contact otherwise. | registry 0x86 update @ 0x8021d3f8 | fn_800A28EC, fn_8019CBF4, fn_800A402C, fn_800A3EB0, fn_800DD4C4 |
| `fn_8009500C` | `0x80095010` | 4 | 86 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x86 contact @ 0x8021d3f8 | — |
| `fn_80095010` | `0x800950B4` | 164 | 86 | Initialize contact template/timing and allocate two geometry objects. | 0x8021c4e0[0] @ 0x8021c4e0 | fn_800A3E34, fn_800DDA94, fn_8019CB30 |
| `fn_800950B4` | `0x800958FC` | 2120 | 86 | 2120-byte cyclic transformed sweep: 32-point history, geometry submissions, audio and linked effects. | 0x8021c4e0[1] @ 0x8021c4e4 | fn_800E90A4, func_801B5900, func_801B5398, fn_801C85D8, fn_801C8A50, fn_801C8C60, fn_8012A0C4, fn_8012A78C, fn_8012A688, fn_80126AC0, fn_8012A7CC, fn_800C513C, fn_800C52FC, fn_800D31B8, fn_80009AB4, fn_80009B30, fn_800DFE40 |
| `fn_800958FC` | `0x80095944` | 72 | 86 | Reset response and transition. | 0x8021c4e0[2] @ 0x8021c4e8 | fn_800A3F44, fn_800FE8C0 |
| `fn_80095944` | `0x80095948` | 4 | 86 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c4e0[3] @ 0x8021c4ec | — |
| `fn_80095948` | `0x8009594C` | 4 | 86 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c4e0[4] @ 0x8021c4f0; 0x8021c4e0[5] @ 0x8021c4f4; 0x8021c4e0[6] @ 0x8021c4f8 | — |
| `fn_8009594C` | `0x80095A4C` | 256 | 88 | Frame/freeze/major dispatcher, contact template and actor update. | registry 0x88 update @ 0x8021d408 | fn_800A28EC, fn_800A402C, fn_800DD9A0, fn_800DD4C4, fn_800A0A24 |
| `fn_80095A4C` | `0x80095A80` | 52 | 88 | Contact-gated response state transition. | registry 0x88 contact @ 0x8021d408 | fn_800FE8C0 |
| `fn_80095A80` | `0x80095BE4` | 356 | 88 | Subtype-dependent initialization of flags, scale/color and health. | 0x8021c4fc[0] @ 0x8021c4fc | fn_800DD9A0, fn_800FE8C0 |
| `fn_80095BE4` | `0x80095CC4` | 224 | 88 | Context/contact-conditioned activity/angle/flag changes. | 0x8021c4fc[1] @ 0x8021c500 | — |
| `fn_80095CC4` | `0x80095CFC` | 56 | 88 | State transition and linked flag update. | 0x8021c4fc[2] @ 0x8021c504 | fn_800FE8C0 |
| `fn_80095CFC` | `0x80096068` | 876 | 88 | Randomized terminal effect sequence and actor removal. | 0x8021c4fc[3] @ 0x8021c508 | fn_800F947C, fn_800C513C, fn_8019D630, fn_8019D704, fn_800A1198 |
| `fn_80096068` | `0x80096090` | 40 | 88 | Select major 1/action 0. | 0x8021c4fc[4] @ 0x8021c50c | fn_800FE8C0 |
| `fn_80096090` | `0x800960A0` | 16 | 88 | Short field/flag callback: lwz r0, 0x7a8(r3); oris r0, r0, 0x8000; stw r0, 0x7a8(r3); blr | 0x8021c4fc[5] @ 0x8021c510 | — |
| `fn_800960A0` | `0x800960C8` | 40 | 88 | Select major 1/action 0. | 0x8021c4fc[6] @ 0x8021c514 | fn_800FE8C0 |
| `fn_800960C8` | `0x800961D0` | 264 | 89 | Major dispatch, three child disposals, sound cleanup and contact service. | registry 0x89 update @ 0x8021d410 | fn_800A28EC, fn_8019C7CC, fn_8012A78C, fn_800A402C, fn_800A3E60, fn_800A3EB0, fn_800DD4C4, fn_800A0A24 |
| `fn_800961D0` | `0x800961D4` | 4 | 89 | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x89 contact @ 0x8021d410 | — |
| `fn_800961D4` | `0x80096408` | 564 | 89 | Initialize three linked actors, flags, effect link and controller state. | 0x8021c6a8[0] @ 0x8021c6a8 | fn_800A3E34, fn_800F47C8, fn_800EA618, fn_800FE8C0, fn_800A0D00, fn_8019D93C |
| `fn_80096408` | `0x80096530` | 296 | 89 | Action dispatch and timed/flag/effect updates. | 0x8021c6a8[1] @ 0x8021c6ac | fn_800FE8C0, fn_80097204, fn_800DDA94, fn_8019D93C |
| `fn_80096530` | `0x80096588` | 88 | 89 | Reset response and common child-sequence initiation. | 0x8021c6a8[2] @ 0x8021c6b0 | fn_800A3F44, fn_80096E88, fn_8019D960 |
| `fn_80096588` | `0x8009658C` | 4 | 89 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c6a8[3] @ 0x8021c6b4 | — |
| `fn_8009658C` | `0x80096590` | 4 | 89 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c6a8[4] @ 0x8021c6b8; 0x8021c6a8[5] @ 0x8021c6bc; 0x8021c6a8[6] @ 0x8021c6c0 | — |
| `fn_80096590` | `0x80096594` | 4 | 89 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c6c4[0] @ 0x8021c6c4 | — |
| `fn_80096594` | `0x8009661C` | 136 | 89 | Signed sound selector conversion, positioned sound setup/gate and child completion helper; exact C. | 0x8021c6c4[1] @ 0x8021c6c8 | fn_80126AC0, fn_8012A7CC, fn_8012A094, fn_80096F4C |
| `fn_8009661C` | `0x8009681C` | 512 | 89 | Sequence substages, child result state, timers and outcome-handler calls. | 0x8021c6c4[2] @ 0x8021c6cc | fn_80129E1C, fn_8009681C, fn_80097028, fn_800FE8C0 |
| `fn_8009681C` | `0x80096C0C` | 1008 | 89 | Outcome dispatch, table-selected event descriptors, rewards/effects and actor-7E spawning. | Direct-call helper; no static pointer entry found | fn_8018D608, fn_800F947C, fn_8018D690, fn_8005D5F4, fn_80129E1C, fn_800A0DB0, fn_800975D8 |
| `fn_80096C0C` | `0x80096CD8` | 204 | 89 | Substage timer/state transition helper. | 0x8021c6c4[3] @ 0x8021c6d0 | fn_800FE8C0 |
| `fn_80096CD8` | `0x80096E88` | 432 | 89 | Outcome/timeout/audio state sequence. | 0x8021c6c4[4] @ 0x8021c6d4 | fn_800FE8C0, fn_80129E1C, fn_8012A688 |
| `fn_80096E88` | `0x80096F4C` | 196 | 89 | Initialize/advance three child sequences and controller flags; externally called. | Direct-call helper; no static pointer entry found | fn_800FE8C0 |
| `fn_80096F4C` | `0x80097028` | 220 | 89 | Wait for all three child actions 5, compare result, stop audio and select next state. | Direct-call helper; no static pointer entry found | fn_8009752C, fn_8012A78C, fn_800FE8C0 |
| `fn_80097028` | `0x800970B0` | 136 | 89 | Check common result, clear three selected child entries and emit feedback. | Direct-call helper; no static pointer entry found | fn_8009752C, fn_800970B0 |
| `fn_800970B0` | `0x80097204` | 340 | 89 | Transform each of three child positions and emit effect 0x128; externally called. | Direct-call helper; no static pointer entry found | fn_801C8A50, fn_801C8C60, fn_800C513C, fn_800C52FC |
| `fn_80097204` | `0x8009752C` | 808 | 89 | Randomized transformed effect and angular/flag setup. | Direct-call helper; no static pointer entry found | fn_8019D630, fn_801C8A50, fn_800C513C, fn_800C52FC |
| `fn_8009752C` | `0x800975D8` | 172 | 89 | Three child indexed signed-byte result loads and equality test; typed-table compiler probe. | Direct-call helper; no static pointer entry found | — |
| `fn_800975D8` | `0x800976D0` | 248 | 89 | Spawn actor selector 0x7E with supplied position/velocities and parent/state links. | Direct-call helper; no static pointer entry found | fn_8009F3C4, fn_800FE8D8, fn_80129E1C |
| `fn_800976D0` | `0x800977B8` | 232 | 8A/A6/B7 | Major dispatch, linked resource/audio cleanup, template and contact. | registry 0x8a update @ 0x8021d418; registry 0xa6 update @ 0x8021d4f8; registry 0xb7 update @ 0x8021d580 | fn_800A28EC, fn_8019C7CC, fn_800A402C, fn_800A3E60, fn_800A3EB0, fn_800DD4C4, fn_800A0A24 |
| `fn_800977B8` | `0x8009783C` | 132 | 8A/A6/B7 | Contact/health response and state selection. | registry 0x8a contact @ 0x8021d418; registry 0xa6 contact @ 0x8021d4f8; registry 0xb7 contact @ 0x8021d580 | fn_800A270C, fn_800FE8C0 |
| `fn_8009783C` | `0x800979A4` | 360 | 8A/A6/B7 | Template/child setup, movement bounds, scale and major state. | 0x8021c7b8[0] @ 0x8021c7b8 | fn_800A3E34, fn_800DDA94, fn_800F47C8, fn_800EA618, fn_801A8D30 |
| `fn_800979A4` | `0x800984D4` | 2864 | 8A/A6/B7 | 2864-byte target/context-dependent motion: three sound modes, bound clamps, impacts/effects and geometry movement. | 0x8021c7b8[1] @ 0x8021c7bc | fn_800E90EC, func_801B5900, fn_8012A78C, fn_8012A688, fn_80126AC0, fn_8012A7CC, fn_800E9938, fn_800C513C, fn_800C52FC, fn_80129E1C, fn_80005378, func_801B5398, fn_800E9730 |
| `fn_800984D4` | `0x8009851C` | 72 | 8A/A6/B7 | Response/reset and state transition. | 0x8021c7b8[2] @ 0x8021c7c0 | fn_800A3F44, fn_800FE8C0 |
| `fn_8009851C` | `0x800986C0` | 420 | 8A/A6/B7 | Terminal effects, positional cleanup and common removal. | 0x8021c7b8[3] @ 0x8021c7c4 | fn_800C513C, fn_800C52FC, fn_801921F0, fn_80129D10, fn_800A3FB8 |
| `fn_800986C0` | `0x800986C4` | 4 | 8A/A6/B7 | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c7b8[4] @ 0x8021c7c8; 0x8021c7b8[5] @ 0x8021c7cc; 0x8021c7b8[6] @ 0x8021c7d0 | — |
| `fn_800986C4` | `0x8009871C` | 88 | 8B | Major dispatch and signed removal test. | registry 0x8b update @ 0x8021d420 | fn_800A402C |
| `fn_8009871C` | `0x80098720` | 4 | 8B | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x8b contact @ 0x8021d420 | — |
| `fn_80098720` | `0x80098768` | 72 | 8B | Initialize linked alpha/flags and select major/action state. | 0x8021c7d4[0] @ 0x8021c7d4 | fn_800FE8C0 |
| `fn_80098768` | `0x800987A0` | 56 | 8B | Dispatch two-entry action table 0x8021C7F0. | 0x8021c7d4[1] @ 0x8021c7d8 | — |
| `fn_800987A0` | `0x80098880` | 224 | 8B | Common timed visibility/bitmap/flag manipulation with substage byte. | Direct-call helper; no static pointer entry found | — |
| `fn_80098880` | `0x80098984` | 260 | 8B | Linked alpha decay, activity/removal flags and state transition. | 0x8021c7f0[0] @ 0x8021c7f0 | fn_800987A0, fn_800FE8C0 |
| `fn_80098984` | `0x80098A2C` | 168 | 8B | Companion linked alpha/activity update. | 0x8021c7f0[1] @ 0x8021c7f4 | fn_800987A0 |
| `fn_80098A2C` | `0x80098A30` | 4 | 8B | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c7d4[2] @ 0x8021c7dc | — |
| `fn_80098A30` | `0x80098A40` | 16 | 8B | Short field/flag callback: lwz r0, 0x7a8(r3); oris r0, r0, 0x8000; stw r0, 0x7a8(r3); blr | 0x8021c7d4[3] @ 0x8021c7e0 | — |
| `fn_80098A40` | `0x80098A44` | 4 | 8B | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c7d4[4] @ 0x8021c7e4 | — |
| `fn_80098A44` | `0x80098A48` | 4 | 8B | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c7d4[5] @ 0x8021c7e8 | — |
| `fn_80098A48` | `0x80098A4C` | 4 | 8B | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c7d4[6] @ 0x8021c7ec | — |
| `fn_80098A4C` | `0x80098BD8` | 396 | 8D | Frame/freeze/gravity/ground update, major dispatch and contact template. | registry 0x8d update @ 0x8021d430 | fn_800A28EC, fn_800A402C, fn_800DD9A0, fn_800DD4C4 |
| `fn_80098BD8` | `0x80098E14` | 572 | 8D | Contact/health response, attached model effect and hit reaction. | registry 0x8d contact @ 0x8021d430 | fn_800FE8C0, fn_8019D610, fn_800E90A4, fn_800A0C40, fn_800C503C, fn_800EA618 |
| `fn_80098E14` | `0x80098EBC` | 168 | 8D | Flags/template/model scalar/health/scale initialization. | 0x8021c7f8[0] @ 0x8021c7f8 | fn_800DD9A0, fn_801A8D30, fn_800A0740, fn_800FE8C0 |
| `fn_80098EBC` | `0x80098EF4` | 56 | 8D | Dispatch two-entry action table 0x8021C814. | 0x8021c7f8[1] @ 0x8021c7fc | — |
| `fn_80098EF4` | `0x80098EF8` | 4 | 8D | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c814[0] @ 0x8021c814 | — |
| `fn_80098EF8` | `0x80099300` | 1032 | 8D | 1032-byte staged launch, scale recovery and repeated bounces. | 0x8021c814[1] @ 0x8021c818 | fn_801A8D30, fn_800FE808, fn_800E9668, fn_800FE8C0 |
| `fn_80099300` | `0x80099354` | 84 | 8D | Clear motion flags and select state. | 0x8021c7f8[2] @ 0x8021c800 | fn_800FE8C0 |
| `fn_80099354` | `0x80099590` | 572 | 8D | Terminal fragment/effect selection and cleanup. | 0x8021c7f8[3] @ 0x8021c804 | fn_800A1FE0, fn_80129D10, fn_800A2080, fn_800A1DF8, fn_800DD9A0, fn_800FE970 |
| `fn_80099590` | `0x800995B8` | 40 | 8D | Select major 1/action 0. | 0x8021c7f8[4] @ 0x8021c808 | fn_800FE8C0 |
| `fn_800995B8` | `0x800995C8` | 16 | 8D | Short field/flag callback: lwz r0, 0x7a8(r3); oris r0, r0, 0x8000; stw r0, 0x7a8(r3); blr | 0x8021c7f8[5] @ 0x8021c80c | — |
| `fn_800995C8` | `0x800995CC` | 4 | 8D | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c7f8[6] @ 0x8021c810 | — |
| `fn_800995CC` | `0x80099680` | 180 | 8E | Suspension/major dispatcher, removal and physics/contact service. | registry 0x8e update @ 0x8021d438 | fn_800A28EC, fn_800A402C, fn_800A3EB0, fn_800DD4C4 |
| `fn_80099680` | `0x80099684` | 4 | 8E | Empty callback (blr); ABI and original callback name unrecovered. | registry 0x8e contact @ 0x8021d438 | — |
| `fn_80099684` | `0x80099700` | 124 | 8E | Common actor initialization and zeroed motion vector fields. | 0x8021c8c4[0] @ 0x8021c8c4 | fn_800A3E34 |
| `fn_80099700` | `0x80099874` | 372 | 8E | Target-relative transformed contact template. | 0x8021c8c4[1] @ 0x8021c8c8 | fn_800E90EC, func_801B5900, fn_800FE970, fn_800DD9A0 |
| `fn_80099874` | `0x800998BC` | 72 | 8E | Response/reset and transition. | 0x8021c8c4[2] @ 0x8021c8cc | fn_800A3F44, fn_800FE8C0 |
| `fn_800998BC` | `0x800998DC` | 32 | 8E | Forward actor to local response/reset 0x80099874. | 0x8021c8c4[3] @ 0x8021c8d0 | fn_80099874 |
| `fn_800998DC` | `0x800998E0` | 4 | 8E | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c8c4[4] @ 0x8021c8d4; 0x8021c8c4[5] @ 0x8021c8d8; 0x8021c8c4[6] @ 0x8021c8dc | — |
| `fn_800998E0` | `0x800999D0` | 240 | 8F + shared 90 response | Suspension/major dispatcher, linked disposal, state/subtype-gated template and contact; exact C. | registry 0x8f update @ 0x8021d440 | fn_800A28EC, fn_8019C7CC, fn_800A402C, fn_800A3E60, fn_800A3EB0, fn_800DD4C4 |
| `fn_800999D0` | `0x80099A28` | 88 | 8F + shared 90 response | Shared 8F/90 contact response derives actor flag from contact record flags. | registry 0x8f contact @ 0x8021d440; registry 0x90 contact @ 0x8021d448 | — |
| `fn_80099A28` | `0x80099AE4` | 188 | 8F + shared 90 response | Spawn child 0xC0, initialize flags and save starting position. | 0x8021c918[0] @ 0x8021c918 | fn_800A3E34, fn_800F47C8 |
| `fn_80099AE4` | `0x80099AE8` | 4 | 8F + shared 90 response | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c934[0] @ 0x8021c934 | — |
| `fn_80099AE8` | `0x80099C78` | 400 | 8F + shared 90 response | Three-substage lower, rotate/wait and transition; move linked geometry. | 0x8021c934[1] @ 0x8021c938 | memset_like, fn_80129D10, fn_800E9730, fn_8019D630, fn_800FE8C0 |
| `fn_80099C78` | `0x80099D34` | 188 | 8F + shared 90 response | Timed visibility hold and state selection on linked geometry. | 0x8021c934[2] @ 0x8021c93c | fn_800FE8C0 |
| `fn_80099D34` | `0x80099ECC` | 408 | 8F + shared 90 response | Three-substage raise, rotate/wait and transition; move linked geometry. | 0x8021c934[3] @ 0x8021c940 | memset_like, fn_80129D10, fn_800E9730, fn_8019D630, fn_800FE8C0 |
| `fn_80099ECC` | `0x80099F04` | 56 | 8F + shared 90 response | Dispatch four-entry action table 0x8021C934. | 0x8021c918[1] @ 0x8021c91c | — |
| `fn_80099F04` | `0x80099F8C` | 136 | 8F + shared 90 response | Response reset, contact flags, sound and alternate action transition. | 0x8021c918[2] @ 0x8021c920 | fn_800A3F44, fn_80005378, fn_800FE8C0 |
| `fn_80099F8C` | `0x80099F90` | 4 | 8F + shared 90 response | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c918[3] @ 0x8021c924 | — |
| `fn_80099F90` | `0x80099F94` | 4 | 8F + shared 90 response | Empty callback (blr); ABI and original callback name unrecovered. | 0x8021c918[4] @ 0x8021c928; 0x8021c918[5] @ 0x8021c92c; 0x8021c918[6] @ 0x8021c930 | — |
| `fn_80099F94` | `0x8009A108` | 372 | 91/96/B9 front | Frame/visibility-effect maintenance, freeze/major dispatch and selector-specific cleanup. | registry 0x91 update @ 0x8021d450; registry 0x96 update @ 0x8021d478; registry 0xb9 update @ 0x8021d590 | fn_8009A240, fn_8019CAC0, fn_800A28EC, fn_800A1C24, fn_800A402C, fn_800DD9A0, fn_800DD4C4 |
| `fn_8009A108` | `0x8009A240` | 312 | 91/96/B9 front | Contact/health response, saved-state restoration, effects/sound and removal. | registry 0x91 contact @ 0x8021d450; registry 0x96 contact @ 0x8021d478; registry 0xb9 contact @ 0x8021d590 | fn_800A270C, fn_8009AE8C, fn_800A2080, fn_80129D10 |
| `fn_8009A240` | `0x8009A2F0` | 176 | 91/96/B9 front | Allocate attached effect 0x105; link, randomized invocation and scalar/flag setup. | Direct-call helper; no static pointer entry found | fn_800C503C, fn_800EA618, fn_8019D630 |
| `fn_8009A2F0` | `0x8009A450` | 352 | 91/96/B9 front | Subtype/context-dependent health, templates, model scalar, effect and initial action. | 0x8021c944[0] @ 0x8021c944 | fn_800DD9A0, fn_801A8D30, fn_800A0740, fn_8009A450, fn_800FE8C0 |
| `fn_8009A450` | `0x8009A500` | 176 | 91/96/B9 front | Variant selects attached effect 0x11C/0x11F with conditional scalar fields; exact C. | Direct-call helper; no static pointer entry found | fn_800C503C |
| `fn_8009A500` | `0x8009A538` | 56 | 91/96/B9 front | Dispatch action table whose ten entries all lie beyond the supplied right edge. | 0x8021c944[1] @ 0x8021c948 | — |
