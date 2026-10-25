# Complete function map

All ranges are start-inclusive/end-exclusive. Registry labels are hex selectors; common action indices are decimal. These are observed callback roles and reconstructed responsibilities, not recovered source filenames. The generated operation survey preserves stores, comparisons, constants and call PCs for every function.

| Function | End | Bytes | Family | Positive membership / caller | Observed responsibility |
|---|---|---:|---|---|---|
| `fn_80070094` | `0x8007012C` | 152 | 26 | registry 26 update @ 0x8021D0F8 | 26 update: context suspension, major-array dispatch, frozen path, negative lifecycle flag removal. Exact C. |
| `fn_8007012C` | `0x80070130` | 4 | 26 | registry 26 response @ 0x8021D0F8 | Empty blr callback; not compiler evidence. |
| `fn_80070130` | `0x80070184` | 84 | 26 | 26 major[0] @ 0x80219598 | 26 initialize flags/contact template and advance major state. |
| `fn_80070184` | `0x800701C4` | 64 | 26 | 26 major[1] @ 0x8021959C | Copy a grandparent-linked position through +0x1060 and add fixed height. |
| `fn_800701C4` | `0x800701EC` | 40 | 26 | 26 major[2] @ 0x802195A0 | Fixed state transition callback. |
| `fn_800701EC` | `0x800701F8` | 12 | 26 | 26 major[3] @ 0x802195A4 | Clear actor flags +0x8C to zero. |
| `fn_800701F8` | `0x800701FC` | 4 | 26 | 26 major[4] @ 0x802195A8; 26 major[5] @ 0x802195AC; 26 major[6] @ 0x802195B0 | Empty blr callback; not compiler evidence. |
| `fn_800701FC` | `0x80070368` | 364 | 27 | registry 27 update @ 0x8021D100 | 27 update plus gravity/ground clamp, linked child cleanup and contact/model service. |
| `fn_80070368` | `0x8007036C` | 4 | 27 | registry 27 response @ 0x8021D100 | Empty blr callback; not compiler evidence. |
| `fn_8007036C` | `0x80070698` | 812 | 27 | 27 major[0] @ 0x802195B4 | Copy local spawn records; create linked actor and child chain, install +0x1060/+0x1064... links and initialize pose. |
| `fn_80070698` | `0x80070B54` | 1212 | 27 | 27 major[1] @ 0x802195B8 | 27 multi-action/substage movement, angular changes, linked actor transforms and occupancy-dependent height. |
| `fn_80070B54` | `0x80070B7C` | 40 | 27 | 27 major[2] @ 0x802195BC | Fixed state transition callback. |
| `fn_80070B7C` | `0x80070BA4` | 40 | 27 | 27 major[3] @ 0x802195C0 | Fixed state transition callback. |
| `fn_80070BA4` | `0x80070BA8` | 4 | 27 | 27 major[4] @ 0x802195C4; 27 major[5] @ 0x802195C8; 27 major[6] @ 0x802195CC | Empty blr callback; not compiler evidence. |
| `fn_80070BA8` | `0x80070C50` | 168 | 27 | direct helper: fn_80070698 @ 0x80070B38 | Cache position then apply a randomized vector offset. |
| `fn_80070C50` | `0x80070D30` | 224 | 27 | direct helper: fn_80070698 @ 0x80070B20 | List and target occupancy tests with signed-byte count; lower/raise actor height at frame-scaled rate. Exact 224-byte C. |
| `fn_80070D30` | `0x80070DBC` | 140 | 29 | registry 29 update @ 0x8021D110 | 29 update: suspension/major-array dispatch, frozen path and common model/contact maintenance. |
| `fn_80070DBC` | `0x80070DC0` | 4 | 29 | registry 29 response @ 0x8021D110 | Empty blr callback; not compiler evidence. |
| `fn_80070DC0` | `0x80070E1C` | 92 | 29 | 29 major[0] @ 0x802195D0 | 29 initialize flags and a linked transform record through actor setup helpers. |
| `fn_80070E1C` | `0x800711C4` | 936 | 29 | 29 major[1] @ 0x802195D4 | 29 trigger bits drive oscillatory angle substages, damping, counters and shared context flag reset. |
| `fn_800711C4` | `0x800711EC` | 40 | 29 | 29 major[2] @ 0x802195D8 | Fixed state transition callback. |
| `fn_800711EC` | `0x80071214` | 40 | 29 | 29 major[3] @ 0x802195DC | Fixed state transition callback. |
| `fn_80071214` | `0x80071218` | 4 | 29 | 29 major[4] @ 0x802195E0; 29 major[5] @ 0x802195E4; 29 major[6] @ 0x802195E8 | Empty blr callback; not compiler evidence. |
| `fn_80071218` | `0x80071300` | 232 | 2A | registry 2A update @ 0x8021D118 | 2A update: major dispatch, linked child cleanup, conditional contact service and removal. |
| `fn_80071300` | `0x80071304` | 4 | 2A | registry 2A response @ 0x8021D118 | Empty blr callback; not compiler evidence. |
| `fn_80071304` | `0x8007152C` | 552 | 2A | 2A major[0] @ 0x80219694 | 2A initializer creates parent/model and linked actors, sets flags and cached fields. |
| `fn_8007152C` | `0x80071BD4` | 1704 | 2A | 2A major[1] @ 0x80219698 | 2A coordinated motion: templates, linked actors/list peers, subtype/context gates, fade bytes, sound and angular reset. |
| `fn_80071BD4` | `0x80071BFC` | 40 | 2A | 2A major[2] @ 0x8021969C | Fixed state transition callback. |
| `fn_80071BFC` | `0x80071C00` | 4 | 2A | 2A major[3] @ 0x802196A0 | Empty blr callback; not compiler evidence. |
| `fn_80071C00` | `0x80071C04` | 4 | 2A | 2A major[4] @ 0x802196A4; 2A major[5] @ 0x802196A8; 2A major[6] @ 0x802196AC | Empty blr callback; not compiler evidence. |
| `fn_80071C04` | `0x80071CC4` | 192 | 2C | registry 2C update @ 0x8021D128 | 2C update: major dispatch, early-state template, frozen path and lifecycle maintenance. |
| `fn_80071CC4` | `0x80071CC8` | 4 | 2C | registry 2C response @ 0x8021D128 | Empty blr callback; not compiler evidence. |
| `fn_80071CC8` | `0x80071D1C` | 84 | 2C | 2C major[0] @ 0x80219790 | 2C initializer sets contact template, health-like halfword, flags and major state. |
| `fn_80071D1C` | `0x80071D48` | 44 | 2C | 2C major[1] @ 0x80219794 | Run shared fall helper only when action byte +0x91 equals one. |
| `fn_80071D48` | `0x80071DC0` | 120 | 2C | 2C major[2] @ 0x80219798 | Substage fall helper and completion-dependent state/health reset. |
| `fn_80071DC0` | `0x80071E84` | 196 | 2C | 2C major[3] @ 0x8021979C | 2C terminal effect, sound, template and lifecycle state transition. |
| `fn_80071E84` | `0x80071E88` | 4 | 2C | 2C major[4] @ 0x802197A0; 2C major[5] @ 0x802197A4; 2C major[6] @ 0x802197A8 | Empty blr callback; not compiler evidence. |
| `fn_80071E88` | `0x80071F08` | 128 | 2C | direct helper: fn_80071D1C @ 0x80071D34, fn_80071D48 @ 0x80071D88 | Ground+80 clamp with accelerated downward movement and boolean completion. Research C candidate remains unmatched. |
| `fn_80071F08` | `0x8007200C` | 260 | 2D/2F/BB/D6 | registry 2D update @ 0x8021D130; registry 2F update @ 0x8021D140; registry BB update @ 0x8021D5A0; registry D6 update @ 0x8021D678 | 2D/2F/BB/D6 update with context gate, frozen path, contact-template maintenance and removal. |
| `fn_8007200C` | `0x80072094` | 136 | 2D/2F/BB/D6 | registry 2D response @ 0x8021D130; registry 2F response @ 0x8021D140; registry BB response @ 0x8021D5A0; registry D6 response @ 0x8021D678 | Contact flags route shared family to major states. |
| `fn_80072094` | `0x800722A0` | 524 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[0] @ 0x802197AC | Initialize template, dimensions, fade, animation, child actor and state. |
| `fn_800722A0` | `0x80072D74` | 2772 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[1] @ 0x802197B0 | 2772-byte animated movement/contact handler: transformed offsets, slow-context effects, timed state limits and subtype/kind-specific contact patterns. |
| `fn_80072D74` | `0x8007306C` | 760 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[2] @ 0x802197B4 | Fade/death progression, effect release and terminal state selection. |
| `fn_8007306C` | `0x8007307C` | 16 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[3] @ 0x802197B8 | Set high lifecycle bit 0x80000000 in actor +0x7A8. |
| `fn_8007307C` | `0x80073080` | 4 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[4] @ 0x802197BC | Empty blr callback; not compiler evidence. |
| `fn_80073080` | `0x80073294` | 532 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[5] @ 0x802197C0 | Create randomized terminal effects around actor position, play sound, update context marker. |
| `fn_80073294` | `0x80073298` | 4 | 2D/2F/BB/D6 | 2D/2F/BB/D6 major[6] @ 0x802197C4 | Empty blr callback; not compiler evidence. |
| `fn_80073298` | `0x800733FC` | 356 | 2E | registry 2E update @ 0x8021D138 | 2E update: gravity/ground flags, major table, frozen path and contact templates. |
| `fn_800733FC` | `0x80073490` | 148 | 2E | 2E major[0] @ 0x80219A68 | Initialize two contact templates, flags, timers, health and major state. Exact 148-byte C. |
| `fn_80073490` | `0x80073494` | 4 | 2E | 2E major[1] @ 0x80219A6C | Empty blr callback; not compiler evidence. |
| `fn_80073494` | `0x800736F0` | 604 | 2E | 2E major[2] @ 0x80219A70 | 2E subtype/substage proximity and motion; context marker, sound and state changes. |
| `fn_800736F0` | `0x800738B4` | 452 | 2E | 2E major[3] @ 0x80219A74 | Spawn randomized breakup effects, sound and hide/terminal flags. |
| `fn_800738B4` | `0x800738B8` | 4 | 2E | 2E major[4] @ 0x80219A78; 2E major[5] @ 0x80219A7C; 2E major[6] @ 0x80219A80 | Empty blr callback; not compiler evidence. |
| `fn_800738B8` | `0x80073944` | 140 | 30/31 | registry 30 update @ 0x8021D148; registry 31 update @ 0x8021D150 | 30/31 major-dispatch update and ordinary contact/model maintenance. |
| `fn_80073944` | `0x80073948` | 4 | 30/31 | registry 30 response @ 0x8021D148; registry 31 response @ 0x8021D150 | Empty blr callback; not compiler evidence. |
| `fn_80073948` | `0x80073978` | 48 | 30/31 | 30/31 major[0] @ 0x80219B64 | 30/31 flags, health and short-timer initialization. |
| `fn_80073978` | `0x80073AE4` | 364 | 30/31 | 30/31 major[1] @ 0x80219B68 | 30/31 subtype/substage switch: linked actor updates, opposite motion helpers and contact template. |
| `fn_80073AE4` | `0x80073B68` | 132 | 30/31 | 30/31 major[2] @ 0x80219B6C | Kind-dependent terminal-state and lifecycle flags. |
| `fn_80073B68` | `0x80073B90` | 40 | 30/31 | 30/31 major[3] @ 0x80219B70 | Fixed state transition callback. |
| `fn_80073B90` | `0x80073B94` | 4 | 30/31 | 30/31 major[4] @ 0x80219B74; 30/31 major[5] @ 0x80219B78; 30/31 major[6] @ 0x80219B7C | Empty blr callback; not compiler evidence. |
| `fn_80073B94` | `0x80073CA8` | 276 | 30/31 | direct helper: fn_80073978 @ 0x80073AA0 | Staged movement in one direction with sound, wait count and terminal state. |
| `fn_80073CA8` | `0x80073DBC` | 276 | 30/31 | direct helper: fn_80073978 @ 0x80073AAC | Opposite-direction counterpart of 0x80073B94. |
| `fn_80073DBC` | `0x80074114` | 856 | 32/43/98 | registry 32 update @ 0x8021D158; registry 43 update @ 0x8021D1E0; registry 98 update @ 0x8021D488 | 32/43/98 update: stage-context subtype gates, linked actor markers, health, model and contact service. |
| `fn_80074114` | `0x80074140` | 44 | 32/43/98 | direct helper: fn_80073DBC @ 0x80073EFC, fn_80073DBC @ 0x80073FC0, fn_80073DBC @ 0x8007403C, fn_80073DBC @ 0x800740B8 | Reset flags and actor short counters for the 32/43/98 family. |
| `fn_80074140` | `0x80074144` | 4 | 32/43/98 | registry 32 response @ 0x8021D158; registry 43 response @ 0x8021D1E0; registry 98 response @ 0x8021D488 | Empty blr callback; not compiler evidence. |
| `fn_80074144` | `0x800741FC` | 184 | 32/43/98 | 32/43/98 major[0] @ 0x80219D08 | Initializer invokes local flag helper and configures state/counters. |
| `fn_800741FC` | `0x80074210` | 20 | 32/43/98 | direct helper: fn_80074144 @ 0x8007419C | Clear +0x830 and set +0x7A8 to one. |
| `fn_80074210` | `0x80074284` | 116 | 32/43/98 | 32/43/98 major[1] @ 0x80219D0C | Enter major 2 on contact flag or tracked target relation except subtype 3. |
| `fn_80074284` | `0x8007450C` | 648 | 32/43/98 | 32/43/98 major[2] @ 0x80219D10 | Eight-substage target-relative movement and linked actor lifecycle; event/context completion. |
| `fn_8007450C` | `0x80074534` | 40 | 32/43/98 | 32/43/98 major[3] @ 0x80219D14 | Fixed state transition callback. |
| `fn_80074534` | `0x80074538` | 4 | 32/43/98 | 32/43/98 major[4] @ 0x80219D18; 32/43/98 major[5] @ 0x80219D1C; 32/43/98 major[6] @ 0x80219D20 | Empty blr callback; not compiler evidence. |
| `fn_80074538` | `0x8007467C` | 324 | 32/43/98 | direct helper: fn_80074284 @ 0x8007438C | Target-relative coordinate/motion helper for one direction. |
| `fn_8007467C` | `0x800747C4` | 328 | 32/43/98 | direct helper: fn_80074284 @ 0x80074398 | Opposite-direction coordinate/motion helper. |
| `fn_800747C4` | `0x80074948` | 388 | 32/43/98 | direct helper: fn_80074284 @ 0x800743B0 | Timed/link-controlled actor spawning and sound for one direction. |
| `fn_80074948` | `0x80074ACC` | 388 | 32/43/98 | direct helper: fn_80074284 @ 0x800743C8 | Opposite-direction actor spawning and sound counterpart. |
| `fn_80074ACC` | `0x80074C0C` | 320 | 33/34 | registry 33 update @ 0x8021D160; registry 34 update @ 0x8021D168 | 33/34 update and tracked target action conditions, three contact templates and child cleanup. |
| `fn_80074C0C` | `0x80074C10` | 4 | 33/34 | registry 33 response @ 0x8021D160; registry 34 response @ 0x8021D168 | Empty blr callback; not compiler evidence. |
| `fn_80074C10` | `0x80074CE0` | 208 | 33/34 | 33/34 major[0] @ 0x80219EE4 | Initialize contact/health flags, optionally spawn linked actor for kinds 33/34 and advance major state. |
| `fn_80074CE0` | `0x80074CF4` | 20 | 33/34 | direct helper: fn_80074C10 @ 0x80074C48 | Clear +0x830 and set +0x7A8 to one. |
| `fn_80074CF4` | `0x80074E34` | 320 | 33/34 | 33/34 major[1] @ 0x80219EE8 | Action/substage handling using math, attached effects and next-state transition. |
| `fn_80074E34` | `0x80074E68` | 52 | 33/34 | 33/34 major[2] @ 0x80219EEC | Enter major 3 if subtype bit 0x80 is clear. |
| `fn_80074E68` | `0x80075030` | 456 | 33/34 | 33/34 major[3] @ 0x80219EF0 | Copy three spawn records, emit effect 0x126, choose spawned actor by kind, alter stage-linked actors and enter terminal state. |
| `fn_80075030` | `0x80075034` | 4 | 33/34 | 33/34 major[4] @ 0x80219EF4; 33/34 major[5] @ 0x80219EF8; 33/34 major[6] @ 0x80219EFC | Empty blr callback; not compiler evidence. |
| `fn_80075034` | `0x80075098` | 100 | dormant array 0x80219FE0 | dormant major-like array; no direct symbol-start consumer established[0] @ 0x80219FE0 | Dormant major-like initializer with local flag helper, health, timer and state byte. |
| `fn_80075098` | `0x800750AC` | 20 | dormant array 0x80219FE0 | direct helper: fn_80075034 @ 0x80075068 | Dormant initializer helper: clear +0x830 and set +0x7A8 to one. |
| `fn_800750AC` | `0x800750F0` | 68 | dormant array 0x80219FE0 | dormant major-like array; no direct symbol-start consumer established[1] @ 0x80219FE4 | Dormant action: kind +0x94 == 0x35 and signed contact +0x6EA > 0 select major state 3; consumer unresolved. |
| `fn_800750F0` | `0x80075118` | 40 | dormant array 0x80219FE0 | dormant major-like array; no direct symbol-start consumer established[2] @ 0x80219FE8 | Fixed state transition callback. |
| `fn_80075118` | `0x80075148` | 48 | dormant array 0x80219FE0 | dormant major-like array; no direct symbol-start consumer established[3] @ 0x80219FEC | Dormant terminal callback: clear +0x8C flags and enter major/action zero; consumer unresolved. |
| `fn_80075148` | `0x8007514C` | 4 | dormant array 0x80219FE0 | dormant major-like array; no direct symbol-start consumer established[4] @ 0x80219FF0; dormant major-like array; no direct symbol-start consumer established[5] @ 0x80219FF4; dormant major-like array; no direct symbol-start consumer established[6] @ 0x80219FF8 | Empty blr callback; not compiler evidence. |
| `fn_8007514C` | `0x80075218` | 204 | 37/92 | registry 37 update @ 0x8021D180; registry 92 update @ 0x8021D458 | 37/92 update, kind-dependent custom contact record service and model maintenance. |
| `fn_80075218` | `0x80075324` | 268 | 37/92 | registry 37 response @ 0x8021D180; registry 92 response @ 0x8021D458 | 37/92 contact response operates on custom collision data and state. |
| `fn_80075324` | `0x8007534C` | 40 | 37/92 | 37/92 major[0] @ 0x8021A0DC | Initialize custom contact/state fields without a call. |
| `fn_8007534C` | `0x80075418` | 204 | 37/92 | 37/92 major[1] @ 0x8021A0E0 | Stage-code 0x04010000 gate: target/ground relation toggles context bit and sound. |
| `fn_80075418` | `0x80075460` | 72 | 37/92 | 37/92 major[2] @ 0x8021A0E4 | Reset marker, clear custom collision and transition to initial state. |
| `fn_80075460` | `0x80075488` | 40 | 37/92 | 37/92 major[3] @ 0x8021A0E8 | Fixed state transition callback. |
| `fn_80075488` | `0x8007548C` | 4 | 37/92 | 37/92 major[4] @ 0x8021A0EC; 37/92 major[5] @ 0x8021A0F0; 37/92 major[6] @ 0x8021A0F4 | Empty blr callback; not compiler evidence. |
| `fn_8007548C` | `0x80075644` | 440 | 38/39 | registry 38 update @ 0x8021D188; registry 39 update @ 0x8021D190 | 38/39 gravity/context-gated major update, target-relative logic and contact templates. |
| `fn_80075644` | `0x80075760` | 284 | 38/39 | registry 38 response @ 0x8021D188; registry 39 response @ 0x8021D190 | 38/39 collision response with shared hit service and state choices. |
| `fn_80075760` | `0x8007595C` | 508 | 38/39 | 38/39 major[0] @ 0x8021A0F8 | Initialize templates, model scaling, angles and family state. |
| `fn_8007595C` | `0x80075994` | 56 | 38/39 | 38/39 major[1] @ 0x8021A0FC | Dispatch two-entry action array by actor +0x91. |
| `fn_80075994` | `0x80075B10` | 380 | 38/39 | 38/39 major-1 actions[0] @ 0x8021A114 | Staged orientation/trig adjustment and next state. |
| `fn_80075B10` | `0x80075C6C` | 348 | 38/39 | 38/39 major-1 actions[1] @ 0x8021A118 | Timer/orientation/context movement and next-state selection. |
| `fn_80075C6C` | `0x80075CB8` | 76 | 38/39 | 38/39 major[2] @ 0x8021A100 | For kind 39 dispatch seven-entry action array; other kinds call shared 0x80075CB8. |
| `fn_80075CB8` | `0x80075F80` | 712 | 38/39 | kind 39 major-2 actions[0] @ 0x8021A11C; kind 39 major-2 actions[1] @ 0x8021A120; kind 39 major-2 actions[3] @ 0x8021A128 | Turn smoothing, angle wrap, multi-bounce terrain checks and contact query. |
| `fn_80075F80` | `0x8007631C` | 924 | 38/39 | kind 39 major-2 actions[4] @ 0x8021A12C | Related bounce/turning action with sounds, target-relative position and contact queries. |
| `fn_8007631C` | `0x8007675C` | 1088 | 38/39 | kind 39 major-2 actions[2] @ 0x8021A124; kind 39 major-2 actions[5] @ 0x8021A130 | Terrain/model movement with sounds and contact query; same procedural actor layout. |
| `fn_8007675C` | `0x80076A7C` | 800 | 38/39 | kind 39 major-2 actions[6] @ 0x8021A134 | Turn smoothing and model/terrain movement variant. |
| `fn_80076A7C` | `0x80077070` | 1524 | 38/39 | 38/39 major[3] @ 0x8021A104 | Death/breakup: object interaction, randomized fragment effects, target relation and removal. |
| `fn_80077070` | `0x80077098` | 40 | 38/39 | 38/39 major[4] @ 0x8021A108 | Fixed state transition callback. |
| `fn_80077098` | `0x800770A8` | 16 | 38/39 | 38/39 major[5] @ 0x8021A10C | Set high lifecycle bit 0x80000000 in actor +0x7A8. |
| `fn_800770A8` | `0x800770D0` | 40 | 38/39 | 38/39 major[6] @ 0x8021A110 | Fixed state transition callback. |
| `fn_800770D0` | `0x800771D0` | 256 | 3A | registry 3A update @ 0x8021D198 | 3A update: frame copy, ground clamp, global pause gate, templates and lifecycle service. |
| `fn_800771D0` | `0x80077468` | 664 | 3A | registry 3A response @ 0x8021D198 | 3A response: health/state conditions, scale interpolation, model transform and proximity. |
| `fn_80077468` | `0x800774F8` | 144 | 3A | 3A major[0] @ 0x8021A218 | 3A initialize flags, contact template, model scalar, health, angle and state. Exact 144-byte C. |
| `fn_800774F8` | `0x800775E4` | 236 | 3A | 3A major[1] @ 0x8021A21C | Model transformation and orientation/trig helper. |
| `fn_800775E4` | `0x8007762C` | 72 | 3A | 3A major[2] @ 0x8021A220 | Set actor flag and dispatch an action table whose seven entries repeat one transition. |
| `fn_8007762C` | `0x80077654` | 40 | 3A | 3A actions, all entries same terminal transition[0] @ 0x8021A234; 3A actions, all entries same terminal transition[1] @ 0x8021A238; 3A actions, all entries same terminal transition[2] @ 0x8021A23C; 3A actions, all entries same terminal transition[3] @ 0x8021A240; 3A actions, all entries same terminal transition[4] @ 0x8021A244; 3A actions, all entries same terminal transition[5] @ 0x8021A248; 3A actions, all entries same terminal transition[6] @ 0x8021A24C | Fixed state transition callback. |
| `fn_80077654` | `0x80077C2C` | 1496 | 3A | 3A major[3] @ 0x8021A224 | 1496-byte terminal handler: copy initializer, five randomized fragment types, effect/target services and cleanup. |
| `fn_80077C2C` | `0x80077C54` | 40 | 3A | 3A major[4] @ 0x8021A228 | Fixed state transition callback. |
| `fn_80077C54` | `0x80077C64` | 16 | 3A | 3A major[5] @ 0x8021A22C | Set high lifecycle bit 0x80000000 in actor +0x7A8. |
| `fn_80077C64` | `0x80077C68` | 4 | 3A | 3A major[6] @ 0x8021A230 | Empty blr callback; not compiler evidence. |
| `fn_80077C68` | `0x80077E0C` | 420 | 3B | registry 3B update @ 0x8021D1A0 | 3B update: gravity/ground state, major table, template and lifecycle management. |
| `fn_80077E0C` | `0x80077E7C` | 112 | 3B | registry 3B response @ 0x8021D1A0 | 3B response routes collision flags to states. |
| `fn_80077E7C` | `0x80077F1C` | 160 | 3B | 3B major[0] @ 0x8021A2C0 | 3B initialize flags, templates, scalar, health and state. |
| `fn_80077F1C` | `0x8007805C` | 320 | 3B | 3B major[1] @ 0x8021A2C4 | Frame-scaled trig/orientation and state motion. |
| `fn_8007805C` | `0x8007807C` | 32 | 3B | 3B major[2] @ 0x8021A2C8 | Direct wrapper to 0x8007807C, preserving original argument interface. |
| `fn_8007807C` | `0x80078220` | 420 | 3B | direct helper: fn_8007805C @ 0x80078068 | Substage terrain/model checks and contact query. |
| `fn_80078220` | `0x80078D38` | 2840 | 3B | 3B major[3] @ 0x8021A2CC | 2840-byte terminal action emits several randomized fragment loops, two contact queries and marks removal. |
| `fn_80078D38` | `0x80078D60` | 40 | 3B | 3B major[4] @ 0x8021A2D0 | Fixed state transition callback. |
| `fn_80078D60` | `0x80078D70` | 16 | 3B | 3B major[5] @ 0x8021A2D4 | Set high lifecycle bit 0x80000000 in actor +0x7A8. |
| `fn_80078D70` | `0x80078D74` | 4 | 3B | 3B major[6] @ 0x8021A2D8 | Empty blr callback; not compiler evidence. |
| `fn_80078D74` | `0x80078EF0` | 380 | 3E | registry 3E update @ 0x8021D1B8 | 3E update: frame gravity, terrain clamp, major table and contact service. |
| `fn_80078EF0` | `0x80078F90` | 160 | 3E | 3E major[0] @ 0x8021A464 | 3E initialize templates, pose cache, counters, flags and major state. |
| `fn_80078F90` | `0x8007910C` | 380 | 3E | 3E major[1] @ 0x8021A468 | Trig-based motion with cached position and angle/counter changes. |
| `fn_8007910C` | `0x80079134` | 40 | 3E | 3E major[2] @ 0x8021A46C | Fixed state transition callback. |
| `fn_80079134` | `0x8007924C` | 280 | 3E | 3E major[3] @ 0x8021A470 | Vector distance/transform, sound and terminal effect creation. |
| `fn_8007924C` | `0x80079250` | 4 | 3E | 3E major[4] @ 0x8021A474; 3E major[5] @ 0x8021A478; 3E major[6] @ 0x8021A47C | Empty blr callback; not compiler evidence. |
| `fn_80079250` | `0x80079468` | 536 | 3F/5C | registry 3F update @ 0x8021D1C0; registry 5C update @ 0x8021D2A8 | 3F/5C update: subtype gravity/contact, major dispatch, sound handle cleanup and removal. |
| `fn_80079468` | `0x80079474` | 12 | 3F/5C | registry 3F response @ 0x8021D1C0; registry 5C response @ 0x8021D2A8 | Clear actor marker byte +0x830. |
| `fn_80079474` | `0x80079520` | 172 | 3F/5C | 3F/5C major[0] @ 0x8021A560 | 3F/5C initialize contact templates, flags/health and major state. |
| `fn_80079520` | `0x80079558` | 56 | 3F/5C | 3F/5C major[1] @ 0x8021A564 | Three-entry subtype dispatch to 0x80079558 or 0x800797E8. |
| `fn_80079558` | `0x800797E8` | 656 | 3F/5C | 3F/5C subtype actions[0] @ 0x8021A57C; 3F/5C subtype actions[1] @ 0x8021A580 | Substage sound/handle gates and actor spawning. |
| `fn_800797E8` | `0x80079AE0` | 760 | 3F/5C | 3F/5C subtype actions[2] @ 0x8021A584 | Timed sound/contact templates and local effect-offset helper. |
| `fn_80079AE0` | `0x80079BB4` | 212 | 3F/5C | direct helper: fn_800797E8 @ 0x80079988 | Compute effect emission positions and invoke three helper variants. |
| `fn_80079BB4` | `0x80079C40` | 140 | 3F/5C | direct helper: fn_80079AE0 @ 0x80079B30, fn_80079AE0 @ 0x80079B64, fn_80079AE0 @ 0x80079B98 | Effect creation/configuration for supplied offset/variant. |
| `fn_80079C40` | `0x80079C7C` | 60 | 3F/5C | 3F/5C major[2] @ 0x8021A568 | Enter major/action zero and reset health-like +0xFAC to 10000. |
| `fn_80079C7C` | `0x80079D08` | 140 | 3F/5C | 3F/5C major[3] @ 0x8021A56C | Terminal effect/sound and actor release. |
| `fn_80079D08` | `0x80079D0C` | 4 | 3F/5C | 3F/5C major[4] @ 0x8021A570; 3F/5C major[5] @ 0x8021A574; 3F/5C major[6] @ 0x8021A578 | Empty blr callback; not compiler evidence. |
| `fn_80079D0C` | `0x80079E48` | 316 | 42 | registry 42 update @ 0x8021D1D8 | 42 update with gravity/context gates, template, major dispatch and lifecycle service. |
| `fn_80079E48` | `0x80079E90` | 72 | 42 | registry 42 response @ 0x8021D1D8 | Accumulate frame time and call hit service when signed contact halfword is nonzero. |
| `fn_80079E90` | `0x80079F3C` | 172 | 42 | 42 major[0] @ 0x8021A588 | 42 initialize contact/model/animation and state. |
| `fn_80079F3C` | `0x80079F74` | 56 | 42 | 42 major[1] @ 0x8021A58C | Single-entry action array dispatch. |
| `fn_80079F74` | `0x8007A5B0` | 1596 | 42 | direct helper: fn_8007A898 @ 0x8007ABE8, fn_8007A898 @ 0x8007ABF4, fn_8007A898 @ 0x8007AC00, fn_8007A898 @ 0x8007AC0C | 1596-byte context-dependent contact/template helper for variants 2..5; stack copies and dimension changes. |
| `fn_8007A5B0` | `0x8007A898` | 744 | 42 | direct helper: fn_8007A898 @ 0x8007AC44, fn_8007A898 @ 0x8007AC50, fn_8007A898 @ 0x8007AC5C, fn_8007A898 @ 0x8007AC68, fn_8007A898 @ 0x8007ACA0, fn_8007A898 @ 0x8007ACAC, fn_8007A898 @ 0x8007ACB8, fn_8007A898 @ 0x8007ACC4 | Emit/configure effects for variant/attachment positions with randomized values. |
| `fn_8007A898` | `0x8007ACE0` | 1096 | 42 | 42 major-1 action[0] @ 0x8021A5A4 | 1096-byte animation/timer behavior; context-sensitive smoothing and four-way contact/effect calls. |
| `fn_8007ACE0` | `0x8007AD08` | 40 | 42 | 42 major[2] @ 0x8021A590 | Fixed state transition callback. |
| `fn_8007AD08` | `0x8007ADA0` | 152 | 42 | 42 major[3] @ 0x8021A594 | Terminal effect/object event, sound and lifecycle service. |
| `fn_8007ADA0` | `0x8007ADA4` | 4 | 42 | 42 major[4] @ 0x8021A598 | Empty blr callback; not compiler evidence. |
| `fn_8007ADA4` | `0x8007ADA8` | 4 | 42 | 42 major[5] @ 0x8021A59C | Empty blr callback; not compiler evidence. |
| `fn_8007ADA8` | `0x8007ADC8` | 32 | 42 | 42 major[6] @ 0x8021A5A0 | Animation-update wrapper retained as table callback. |
| `fn_8007ADC8` | `0x8007B110` | 840 | 45 | registry 45 update @ 0x8021D1F0 | 45 update: subtype-indexed context bits, alternate attached effects and trig-based byte colors, collision service. |
| `fn_8007B110` | `0x8007B114` | 4 | 45 | registry 45 response @ 0x8021D1F0 | Empty blr callback; not compiler evidence. |
| `fn_8007B114` | `0x8007B278` | 356 | 45 | 45 major[0] @ 0x8021A7A0 | 45 initialize custom collision and two model-attached effects. |
| `fn_8007B278` | `0x8007B368` | 240 | 45 | 45 major[1] @ 0x8021A7A4 | Compute a frame/phase value from game-context counters. |
| `fn_8007B368` | `0x8007B4C4` | 348 | 45 | 45 major[2] @ 0x8021A7A8 | Release custom collision, set subtype context bit, sound, timer and terminal state. |
| `fn_8007B4C4` | `0x8007B4C8` | 4 | 45 | 45 major[3] @ 0x8021A7AC | Empty blr callback; not compiler evidence. |
| `fn_8007B4C8` | `0x8007B4CC` | 4 | 45 | 45 major[4] @ 0x8021A7B0; 45 major[5] @ 0x8021A7B4; 45 major[6] @ 0x8021A7B8 | Empty blr callback; not compiler evidence. |
| `fn_8007B4CC` | `0x8007B594` | 200 | 46 | registry 46 update @ 0x8021D1F8 | 46 update caches frame factor at 0x8033811C and applies custom collision service. |
| `fn_8007B594` | `0x8007B598` | 4 | 46 | registry 46 response @ 0x8021D1F8 | Empty blr callback; not compiler evidence. |
| `fn_8007B598` | `0x8007B5E4` | 76 | 46 | 46 major[0] @ 0x8021A864 | Initialize custom collision and advance state. |
| `fn_8007B5E4` | `0x8007B5E8` | 4 | 46 | 46 major[1] @ 0x8021A868 | Empty blr callback; not compiler evidence. |
| `fn_8007B5E8` | `0x8007B784` | 412 | 46 | 46 major[2] @ 0x8021A86C | 46 context-driven removal and motion/fade substages; collision release and camera-like event call. |
| `fn_8007B784` | `0x8007B788` | 4 | 46 | 46 major[3] @ 0x8021A870 | Empty blr callback; not compiler evidence. |
| `fn_8007B788` | `0x8007B78C` | 4 | 46 | 46 major[4] @ 0x8021A874; 46 major[5] @ 0x8021A878; 46 major[6] @ 0x8021A87C | Empty blr callback; not compiler evidence. |
| `fn_8007B78C` | `0x8007B854` | 200 | 47 | registry 47 update @ 0x8021D200 | 47 update caches frame factor at 0x80338120 and applies custom collision service. |
| `fn_8007B854` | `0x8007B858` | 4 | 47 | registry 47 response @ 0x8021D200 | Empty blr callback; not compiler evidence. |
| `fn_8007B858` | `0x8007B8B0` | 88 | 47 | 47 major[0] @ 0x8021A928 | Initialize custom collision, flags and major state. |
| `fn_8007B8B0` | `0x8007B8B4` | 4 | 47 | 47 major[1] @ 0x8021A92C | Empty blr callback; not compiler evidence. |
| `fn_8007B8B4` | `0x8007BA10` | 348 | 47 | 47 major[2] @ 0x8021A930 | 47 motion/fade substages with sound, custom collision release and removal. |
| `fn_8007BA10` | `0x8007BA14` | 4 | 47 | 47 major[3] @ 0x8021A934 | Empty blr callback; not compiler evidence. |
| `fn_8007BA14` | `0x8007BA18` | 4 | 47 | 47 major[4] @ 0x8021A938; 47 major[5] @ 0x8021A93C; 47 major[6] @ 0x8021A940 | Empty blr callback; not compiler evidence. |
| `fn_8007BA18` | `0x8007BB24` | 268 | 48/49 | registry 48 update @ 0x8021D208; registry 49 update @ 0x8021D210 | 48/49 update and kind-dependent contact templates. |
| `fn_8007BB24` | `0x8007BBBC` | 152 | 48/49 | registry 48 response @ 0x8021D208; registry 49 response @ 0x8021D210 | Contact and absolute target delta <=150.0 gate; decrement signed halfword by 101 and choose state. Exact 152-byte C. |
| `fn_8007BBBC` | `0x8007BC10` | 84 | 48/49 | 48/49 major[0] @ 0x8021AA24 | Initialize scalar/health/flags and advance major state. |
| `fn_8007BC10` | `0x8007BEC8` | 696 | 48/49 | 48/49 major[1] @ 0x8021AA28 | Kind-48 context-triggered shake/rotation substages, randomized coordinate offsets and event bits. |
| `fn_8007BEC8` | `0x8007BEF0` | 40 | 48/49 | 48/49 major[2] @ 0x8021AA2C | Fixed state transition callback. |
| `fn_8007BEF0` | `0x8007BF50` | 96 | 48/49 | 48/49 major[3] @ 0x8021AA30 | Set lifecycle/event flags then transition. |
| `fn_8007BF50` | `0x8007BF54` | 4 | 48/49 | 48/49 major[4] @ 0x8021AA34; 48/49 major[5] @ 0x8021AA38; 48/49 major[6] @ 0x8021AA3C | Empty blr callback; not compiler evidence. |
| `fn_8007BF54` | `0x8007C084` | 304 | 4A | registry 4A update @ 0x8021D218 | 4A gravity/terrain update with template/state and contact services. |
| `fn_8007C084` | `0x8007C0DC` | 88 | 4A | registry 4A response @ 0x8021D218 | 4A contact response calls hit service or state selection. |
| `fn_8007C0DC` | `0x8007C100` | 36 | 4A | 4A major[0] @ 0x8021AA78 | Initialize fields/flags and major state. |
| `fn_8007C100` | `0x8007C104` | 4 | 4A | 4A major[1] @ 0x8021AA7C | Empty blr callback; not compiler evidence. |
| `fn_8007C104` | `0x8007C23C` | 312 | 4A | 4A major[2] @ 0x8021AA80 | Terrain-triggered bounce progression using model matrix and decaying vertical motion. |
| `fn_8007C23C` | `0x8007C8A0` | 1636 | 4A | 4A major[3] @ 0x8021AA84 | 1636-byte target-direction breakup/fragment loops, optional child spawn and terminal cleanup. |
| `fn_8007C8A0` | `0x8007C8A4` | 4 | 4A | 4A major[4] @ 0x8021AA88; 4A major[5] @ 0x8021AA8C; 4A major[6] @ 0x8021AA90 | Empty blr callback; not compiler evidence. |
| `fn_8007C8A4` | `0x8007C958` | 180 | 4B | registry 4B update @ 0x8021D220 | 4B major dispatch, cached frame factor 0x80338124 and custom collision service. |
| `fn_8007C958` | `0x8007C9A4` | 76 | 4B | 4B major[0] @ 0x8021AA94 | 4B custom collision initialization and advance major state. |
| `fn_8007C9A4` | `0x8007C9A8` | 4 | 4B | 4B major[1] @ 0x8021AA98 | Empty blr callback; not compiler evidence. |
| `fn_8007C9A8` | `0x8007C9D0` | 40 | 4B | 4B major[2] @ 0x8021AA9C | Fixed state transition callback. |
| `fn_8007C9D0` | `0x8007C9D4` | 4 | 4B | 4B major[3] @ 0x8021AAA0 | Empty blr callback; not compiler evidence. |
| `fn_8007C9D4` | `0x8007C9D8` | 4 | 4B | 4B major[4] @ 0x8021AAA4; 4B major[5] @ 0x8021AAA8; 4B major[6] @ 0x8021AAAC | Empty blr callback; not compiler evidence. |
| `fn_8007C9D8` | `0x8007CA90` | 184 | common actions 27..30 / effects | direct helper: fn_8007EFF8 @ 0x8007F0F8 | Create two 0x22C model/joint effects and configure flags, signed halfword and float parameters. Exact 184-byte C. |
| `fn_8007CA90` | `0x8007CB6C` | 220 | common actions 27..30 / effects | direct helper: fn_8007E134 @ 0x8007E4E8, fn_8007E588 @ 0x8007E858, fn_8007E8DC @ 0x8007EBAC, fn_8007EC30 @ 0x8007EF68, fn_8007F4C8 @ 0x8007FD84, fn_800800A8 @ 0x80080B0C | Related two-effect configuration plus actor marker/control flag reset; used by following actions and right neighbor. |
| `fn_8007CB6C` | `0x8007CD2C` | 448 | common actions 27..30 / effects | common action 27 substages[0] @ 0x8021AAB0 | Common action-27 substage 0: animation and target-relative approach/state transition. |
| `fn_8007CD2C` | `0x8007CF28` | 508 | common actions 27..30 / effects | common action 27 substages[1] @ 0x8021AAB4 | Common action-27 substage 1: animation/motion transition variant. |
| `fn_8007CF28` | `0x8007D264` | 828 | common actions 27..30 / effects | common action 27 substages[2] @ 0x8021AAB8 | Common action-27 substage 2: animation, contact/motion and shared action decisions. |
| `fn_8007D264` | `0x8007D540` | 732 | common actions 27..30 / effects | common action 27 substages[3] @ 0x8021AABC | Common action-27 substage 3: animation, target-relative movement and shared action decisions. |
| `fn_8007D540` | `0x8007D6D8` | 408 | common actions 27..30 / effects | common action 27 substages[4] @ 0x8021AAC0 | Common action-27 substage 4: animation/turn/motion sequence. |
| `fn_8007D6D8` | `0x8007D898` | 448 | common actions 27..30 / effects | common action 27 substages[5] @ 0x8021AAC4 | Common action-27 substage 5: animation and target/motion decision helper. |
| `fn_8007D898` | `0x8007D994` | 252 | common actions 27..30 / effects | common action 27 substages[6] @ 0x8021AAC8 | Common action-27 substage 6: fall-through animation setup, timer/distance gate, frame-scaled movement. Exact 252-byte C. |
| `fn_8007D994` | `0x8007DC48` | 692 | common actions 27..30 / effects | common action 27 substages[7] @ 0x8021AACC | Common action-27 substage 7: animation and timed movement/state progression. |
| `fn_8007DC48` | `0x8007DFB4` | 876 | common actions 27..30 / effects | common action 27 substages[8] @ 0x8021AAD0 | Common action-27 substage 8: animated motion, sound/effects and state decision. |
| `fn_8007DFB4` | `0x8007E134` | 384 | common actions 27..30 / effects | common actions, outside consumer[27] @ 0x802140C8 | Common action 27: target-height/context gates, absolute distance and mode for nine-entry +0x92 substage dispatch. |
| `fn_8007E134` | `0x8007E588` | 1108 | common actions 27..30 / effects | direct helper: fn_8007EFF8 @ 0x8007F488 | Common action-28 support variant: +0x93 animation stages, kind-specific pose/effects and combo-state completion. |
| `fn_8007E588` | `0x8007E8DC` | 852 | common actions 27..30 / effects | direct helper: fn_8007EFF8 @ 0x8007F494 | Common action-28 support variant with animation, transformed projectiles/effects and completion. |
| `fn_8007E8DC` | `0x8007EC30` | 852 | common actions 27..30 / effects | direct helper: fn_8007EFF8 @ 0x8007F4A0 | Common action-28 support variant with related animation/effects sequence. |
| `fn_8007EC30` | `0x8007EFF8` | 968 | common actions 27..30 / effects | direct helper: fn_8007EFF8 @ 0x8007F4AC | Common action-28 support variant with related animation/effects and combo-state completion. |
| `fn_8007EFF8` | `0x8007F4C8` | 1232 | common actions 27..30 / effects | common actions, outside consumer[28] @ 0x802140CC | Common action 28: +0x92 staged animation, effect link cleanup and branch to four +0x93 variant handlers. |
| `fn_8007F4C8` | `0x8007FE48` | 2432 | common actions 27..30 / effects | common actions, outside consumer[29] @ 0x802140D0 | Common action 29: large staged animation/motion, context/variant gates, paired effect links and frame-specific spawned effects. |
| `fn_8007FE48` | `0x800800A8` | 608 | common actions 27..30 / effects | common actions, outside consumer[30] @ 0x802140D4 | Common action 30: six-substage animation sequence, countdown repeats, kind-dependent control flags and state transition. |
