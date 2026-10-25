# Complete scoped function map

All 97 functions are included in address order; ends are exclusive. Extents/bytes are observations checked against the original DOL. Numeric callback membership is observed; responsibility descriptions are reconstructed. See report.md for evidence strength and uncertainties.

| Function | End | Bytes | Responsibility | Table membership |
|---|---|---:|---|---|

Proposed unit: `game/actor_controller_02_b2_tail`. Category game C compatible; medium confidence; factory review recommended.

| Function | End | Bytes | Responsibility | Table membership |
|---|---|---:|---|---|
| `fn_800200EC` | `0x80020B5C` | 2672 | Multi-stage movement/attack; bone-effect callback, actor spawning, collision descriptor 0x80214F44 and player interaction. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [3] |
| `fn_80020B5C` | `0x80020E30` | 724 | Animation 1/11, target-facing movement and return to action 1. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [4] |
| `fn_80020E30` | `0x800213E0` | 1456 | Animation 8/9/10, attached effect 0x203, collision descriptor 0x80214F0C and transition to action 6. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [5] |
| `fn_800213E0` | `0x80021654` | 628 | Target-facing/vertical motion, countdown, next-action router and animation-frame effect helper. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [6] |
| `fn_80021654` | `0x80021900` | 684 | Target-facing/vertical motion with actions 0/1/3 selection and animation-frame effects. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [7] |
| `fn_80021900` | `0x80021BF4` | 756 | Animation 8/9/10, attached effect 0x203, contact activation and actions 0/6/7 routing. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [8] |
| `fn_80021BF4` | `0x80021C3C` | 72 | Static reaction dispatch using action byte +0x91; clears actor flag 0x1000. | 02/B2 major @ 0x80214DA8 [2] |
| `fn_80021C3C` | `0x800223F8` | 1980 | Large reaction sequence with motion, random effects, health/context checks and shared action routing. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [9]; 02/B2 reactions @ 0x80214DE8 [0] |
| `fn_800223F8` | `0x80022564` | 364 | Reaction recovery; starts timed sound/bone effects, changes animation and resumes action 6. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [10]; 02/B2 reactions @ 0x80214DE8 [1] |
| `fn_80022564` | `0x80022D08` | 1956 | Ten-stage reaction/recovery; gravity, attached effects, health drain, motion and alternating routing. | 02/B2 contiguous action-dispatch view: 9 primary slots + 3 reaction slots @ 0x80214DC4 [11]; 02/B2 reactions @ 0x80214DE8 [2] |
| `fn_80022D08` | `0x80022EF0` | 488 | Starts sound/timer and up to six effect 0x105 attachments at model bones. | Helper / direct callers |
| `fn_80022EF0` | `0x80022F70` | 128 | Stops sound handle, clears timer/flag and expires six attached effects. | Helper / direct callers |
| `fn_80022F70` | `0x80023104` | 404 | Terminal sequence: kind-dependent event, timer stages, sounds and removal flag. | 02/B2 major @ 0x80214DA8 [3] |
| `fn_80023104` | `0x80023108` | 4 | Four-byte no-op major-state entry; excluded as compiler proof. | 02/B2 major @ 0x80214DA8 [4] |
| `fn_80023108` | `0x8002314C` | 68 | State-reset/animation-tick wrapper through fn_800FE8D8 and fn_800E36CC. | 02/B2 major @ 0x80214DA8 [5] |
| `fn_8002314C` | `0x8002316C` | 32 | Animation-tick wrapper; excluded as primary compiler proof. | 02/B2 major @ 0x80214DA8 [6] |
| `fn_8002316C` | `0x800232C4` | 344 | Signed bone-index loop creates requested effects and stores handles at +0x8B4. | Helper / direct callers |
| `fn_800232C4` | `0x80023370` | 172 | Exact branch-rich next-action selector: active mode, predicate(30), alternating actions 4/5 or action 0. | Helper / direct callers |
| `fn_80023370` | `0x800237F8` | 1160 | At animation frames 5/11/17, randomized position/ground-related effect creation. | Helper / direct callers |

Proposed unit: `game/actor_controller_03_b4`. Category game C compatible; medium confidence; factory review recommended.

| Function | End | Bytes | Responsibility | Table membership |
|---|---|---:|---|---|
| `fn_800237F8` | `0x80023AC4` | 716 | Registered controller update: gravity/bounds, major dispatch, timers and collision descriptor processing. | Helper / direct callers |
| `fn_80023AC4` | `0x80023D60` | 668 | Registered contact/damage callback: contact arrays, health deltas and reaction/death transitions. | Helper / direct callers |
| `fn_80023D60` | `0x80023E98` | 312 | Initializer: kind-specific health 5000/7000, difficulty scaling, collision and animation setup. | 03/B4 major @ 0x80214F7C [0] |
| `fn_80023E98` | `0x80023F88` | 240 | Action dispatcher with timer/health regeneration and attached-effect cleanup. | 03/B4 major @ 0x80214F7C [1] |
| `fn_80023F88` | `0x800242AC` | 804 | Initial animation, actor/player spatial-sector selection, timed motion and action choice. | 03/B4 actions @ 0x80214F98 [0] |
| `fn_800242AC` | `0x80024CA8` | 2556 | Large target/sector-dependent pursuit and jump sequence with vector transforms and action cycling. | 03/B4 actions @ 0x80214F98 [1] |
| `fn_80024CA8` | `0x80024EAC` | 516 | Animation 3/22 and spawned attached actor, timed animation completion then action 0. | 03/B4 actions @ 0x80214F98 [2] |
| `fn_80024EAC` | `0x80025894` | 2536 | Large sector/trajectory attack: effect 0x119/0x23C, timed collision windows, vector movement. | 03/B4 actions @ 0x80214F98 [3] |
| `fn_80025894` | `0x80025D7C` | 1256 | Animation 15, randomized/spawned actor activity, collision descriptor 0x802152F8 and action 0. | 03/B4 actions @ 0x80214F98 [4] |
| `fn_80025D7C` | `0x80025F9C` | 544 | Animation 12/13/14 sequence with sound, motion/flags and return to action 0. | 03/B4 actions @ 0x80214F98 [5] |
| `fn_80025F9C` | `0x80026184` | 488 | Animation 24, attached effect 0x23C, countdown/flag cleanup and action 0. | 03/B4 actions @ 0x80214F98 [6] |
| `fn_80026184` | `0x80026920` | 1948 | Staged animation 4/5/16, facing interpolation, collision descriptor 0x802152F8 and actor spawning. | 03/B4 actions @ 0x80214F98 [7] |
| `fn_80026920` | `0x80026F6C` | 1612 | Staged animation 17/18/19, attached actor/collision descriptor 0x802153A0, next-action selection. | 03/B4 actions @ 0x80214F98 [8] |
| `fn_80026F6C` | `0x80027578` | 1548 | Spatial-sector-dependent movement, staged animation 4/5/24 and attached effect 0x23C. | 03/B4 actions @ 0x80214F98 [9] |
| `fn_80027578` | `0x800276F8` | 384 | Animation 15, timed collision descriptor 0x802152F8 and return to action 0. | 03/B4 actions @ 0x80214F98 [10] |
| `fn_800276F8` | `0x80027784` | 140 | Exact static reaction dispatcher, float countdown <=0, expiry service and flag clear. | 03/B4 major @ 0x80214F7C [2] |
| `fn_80027784` | `0x800279B8` | 564 | Common reaction slots 0..6: animation 20, sound/timed effects and mode-dependent action choice. | 03/B4 reactions @ 0x80214FC4 [0,1,2,3,4,5,6] |
| `fn_800279B8` | `0x80027B04` | 332 | Reaction slot 7: animation 23, attached effect 0x126 and return to action 0. | 03/B4 reactions @ 0x80214FC4 [7] |
| `fn_80027B04` | `0x80027C40` | 316 | Reaction slot 8: animation 23, context/actor flags, attached effect and return to action 0. | 03/B4 reactions @ 0x80214FC4 [8] |
| `fn_80027C40` | `0x80027D4C` | 268 | Terminal/removal sequence using timer and cleanup service. | 03/B4 major @ 0x80214F7C [3] |
| `fn_80027D4C` | `0x80027D6C` | 32 | Animation-tick wrapper for major state 4. | 03/B4 major @ 0x80214F7C [4] |
| `fn_80027D6C` | `0x80027D8C` | 32 | Animation-tick wrapper for major state 5. | 03/B4 major @ 0x80214F7C [5] |
| `fn_80027D8C` | `0x80027DAC` | 32 | Animation-tick wrapper for major state 6. | 03/B4 major @ 0x80214F7C [6] |
| `fn_80027DAC` | `0x80027DD4` | 40 | Sets major/action 1/7; no use as compiler-family evidence. | Helper / direct callers |
| `fn_80027DD4` | `0x80027E28` | 84 | Spatial sector classification from height and longitudinal position: boundaries 0/1800/3100. | Helper / direct callers |
| `fn_80027E28` | `0x800280D0` | 680 | Starts sound/timer and up to nine effect 0x105 bone attachments. | Helper / direct callers |
| `fn_800280D0` | `0x80028150` | 128 | Stops sound handle, clears timer/flag and expires nine attached effects; last 03/B4 function. | Helper / direct callers |

Proposed unit: `game/actor_controller_04_b5`. Category game C compatible; medium confidence; factory review recommended.

| Function | End | Bytes | Responsibility | Table membership |
|---|---|---:|---|---|
| `fn_80028150` | `0x800285F4` | 1188 | Registered update: gravity/bounds, angle wrapping, subordinate handles and collision processing. | Helper / direct callers |
| `fn_800285F4` | `0x80028828` | 564 | Registered contact/damage callback; subtype gate, linked actor loss and damage/death reactions. | Helper / direct callers |
| `fn_80028828` | `0x80028980` | 344 | Initializer: health/difficulty, subtype paths, collision, animation/attachment setup, normalize kind to 4. | 04/B5 major @ 0x802155F8 [0] |
| `fn_80028980` | `0x80028A14` | 148 | Exact action dispatch plus health thresholds 1333/2666 and phase/reset halfwords. | 04/B5 major @ 0x802155F8 [1] |
| `fn_80028A14` | `0x80028AD4` | 192 | Common next-action selection using spatial sector and actor flags. | Helper / direct callers |
| `fn_80028AD4` | `0x80028EC4` | 1008 | Randomized phase/sector-based action routing; can delegate to fn_80028EC4. | Helper / direct callers |
| `fn_80028EC4` | `0x800291A4` | 736 | Randomized action routing and shared movement/state helpers. | Helper / direct callers |
| `fn_800291A4` | `0x80029394` | 496 | Action 0/17: action selector, flag configuration, animation, facing and movement decisions. | 04/B5 actions @ 0x80215618 [0,17] |
| `fn_80029394` | `0x8002983C` | 1192 | Shared actions 1/7/19/23: animation/facing, randomized sound and linked actor/vector activity. | 04/B5 actions @ 0x80215618 [1,7,19,23] |
| `fn_8002983C` | `0x80029B94` | 856 | Action 9: animation/facing, random sound and shared controller movement/transition helpers. | 04/B5 actions @ 0x80215618 [9] |
| `fn_80029B94` | `0x80029C88` | 244 | Uses sector and random slot to select from the 44-triple coordinate table 0x802153E8. | Helper / direct callers |
| `fn_80029C88` | `0x80029EE8` | 608 | Actions 16/24: animation/facing, movement checks and recovery transition. | 04/B5 actions @ 0x80215618 [16,24] |
| `fn_80029EE8` | `0x80029F08` | 32 | Forwards to shared handler fn_800B2EBC; no use as compiler evidence. | 04/B5 actions @ 0x80215618 [14] |
| `fn_80029F08` | `0x8002A570` | 1640 | Action 15: staged animation, facing, matrix/vector calculations and state transition. | 04/B5 actions @ 0x80215618 [15] |
| `fn_8002A570` | `0x8002A82C` | 700 | Action 22: world-position/facing calculations, flags, attached effect and subordinate spawn. | 04/B5 actions @ 0x80215618 [22] |
| `fn_8002A82C` | `0x8002A958` | 300 | Action 2: animation/sound, linked actor spawn through fn_8002D854 and next state. | 04/B5 actions @ 0x80215618 [2] |
| `fn_8002A958` | `0x8002AA94` | 316 | Actions 3/13: related animation/sound and linked actor spawn/recovery. | 04/B5 actions @ 0x80215618 [3,13] |
| `fn_8002AA94` | `0x8002B338` | 2212 | Actions 4/6/10/20: phase-dependent multi-spawn patterns, effects, actor/context flags and facing. | 04/B5 actions @ 0x80215618 [4,6,10,20] |
| `fn_8002B338` | `0x8002BA18` | 1760 | Action 5: sector/random coordinate selection, subordinate handle lifecycle, animation-driven relocation. | 04/B5 actions @ 0x80215618 [5] |
| `fn_8002BA18` | `0x8002BD30` | 792 | Action 8: movement/animation, effect creation and contact descriptor 0x8021579C. | 04/B5 actions @ 0x80215618 [8] |
| `fn_8002BD30` | `0x8002C1AC` | 1148 | Action 21: staged animation, collision descriptors, actor spawning and attachment updates. | 04/B5 actions @ 0x80215618 [21] |
| `fn_8002C1AC` | `0x8002C26C` | 192 | Reaction dispatcher: countdown, clears actor flags and static +0x91 array dispatch. | 04/B5 major @ 0x802155F8 [2] |
| `fn_8002C26C` | `0x8002C488` | 540 | Reaction 0: facing, animation/sound, common movement helpers and recovery transition. | 04/B5 reactions @ 0x802156AC [0] |
| `fn_8002C488` | `0x8002C7D4` | 844 | Reaction 1: animation/random sound, countdown/movement and state recovery. | 04/B5 reactions @ 0x802156AC [1] |
| `fn_8002C7D4` | `0x8002CB24` | 848 | Reaction 2: animation/random decisions, countdown/movement and recovery. | 04/B5 reactions @ 0x802156AC [2] |
| `fn_8002CB24` | `0x8002CF00` | 988 | Reaction slots 3..6: common staged animation, sound, facing/timers and movement. | 04/B5 reactions @ 0x802156AC [3,4,5,6] |
| `fn_8002CF00` | `0x8002D09C` | 412 | Reaction 7: facing, animation/sound and state transition. | 04/B5 reactions @ 0x802156AC [7] |
| `fn_8002D09C` | `0x8002D41C` | 896 | Reaction 8: staged animation/random sound, countdown/facing and movement. | 04/B5 reactions @ 0x802156AC [8] |
| `fn_8002D41C` | `0x8002D43C` | 32 | Animation-tick wrapper for major state 6. | 04/B5 major @ 0x802155F8 [6] |
| `fn_8002D43C` | `0x8002D580` | 324 | Terminal sequence with effect/timer cleanup and removal flag. | 04/B5 major @ 0x802155F8 [3] |
| `fn_8002D580` | `0x8002D5A0` | 32 | Shared animation-tick wrapper for major states 4/5. | 04/B5 major @ 0x802155F8 [4,5] |
| `fn_8002D5A0` | `0x8002D67C` | 220 | Clears/configures flags, creates subtype-zero attached model/object and visual setup. | Helper / direct callers |
| `fn_8002D67C` | `0x8002D854` | 472 | Spawns kind 0xA4 subordinate with subtype, target-vector tables and parent/link fields. | Helper / direct callers |
| `fn_8002D854` | `0x8002D9E8` | 404 | Spawns kind 0xA5 linked actor; random variants and reciprocal +0x106C pointers. | Helper / direct callers |
| `fn_8002D9E8` | `0x8002DAF0` | 264 | Action 18: staged animation, timed fade at +0x277 and removal flag. | 04/B5 actions @ 0x80215618 [18] |
| `fn_8002DAF0` | `0x8002DBE0` | 240 | Spawns kind 4/B5 subtype 1 and sets health/flags/visual byte for a subordinate. | Helper / direct callers |
| `fn_8002DBE0` | `0x8002DCF4` | 276 | Exact kind-dependent paired flag selector; external reuse by other actor handlers is explicit. | Helper / direct callers |
| `fn_8002DCF4` | `0x8002DDA0` | 172 | Wraps longitudinal position by context width and classifies four spatial sectors; external reuse. | Helper / direct callers |

Proposed unit: `game/actor_controller_05_front`. Category game C compatible; medium confidence; factory review recommended.

| Function | End | Bytes | Responsibility | Table membership |
|---|---|---:|---|---|
| `fn_8002DDA0` | `0x8002DDC0` | 32 | Controller-05 state-setter forwarding helper; all observed callers belong to 05, including continuation. | Helper / direct callers |
| `fn_8002DDC0` | `0x8002E06C` | 684 | Registered 05 update: physics/bounds, major dispatch, player link and paired effect/contact maintenance. | Helper / direct callers |
| `fn_8002E06C` | `0x8002E330` | 708 | Registered 05 contact callback: guarded reactions, health/damage, secondary gauge +0x9DC and state restore. | Helper / direct callers |
| `fn_8002E330` | `0x8002E4B0` | 384 | 05 initializer: health 6000/9000, difficulty scaling, three contact descriptors, animation and flags. | 05 major @ 0x80215844 [0] |
| `fn_8002E4B0` | `0x8002E5B8` | 264 | Exact action dispatch, gated collision descriptors and health thresholds 1500/4000 into phase +0x9BA. | 05 major @ 0x80215844 [1] |
| `fn_8002E5B8` | `0x8002E8A8` | 752 | Action 0: shared facing/state selection, animation/motion and controller service calls. | 05 actions @ 0x80215864 [0] |
| `fn_8002E8A8` | `0x8002EA7C` | 468 | Action 1: animation/sound, float facing interpolation/wrap, movement and terrain-flag transitions. | 05 actions @ 0x80215864 [1] |
| `fn_8002EA7C` | `0x8002ECC8` | 588 | Action 2: coordinate/vector effect activity, animation/sound and transition through 05 helper. | 05 actions @ 0x80215864 [2] |
| `fn_8002ECC8` | `0x8002F080` | 952 | Action 3: animation, callback effect setup, collision descriptor and movement/state changes. | 05 actions @ 0x80215864 [3] |
| `fn_8002F080` | `0x8002F578` | 1272 | Action 4: health-phase-dependent attack, facing/motion, collision, player interaction and callback setup. | 05 actions @ 0x80215864 [4] |
| `fn_8002F578` | `0x8002F810` | 664 | Actions 5/6: collision descriptors and position/motion helpers; transitions through 05 helper. | 05 actions @ 0x80215864 [5,6] |
| `fn_8002F810` | `0x8002F854` | 68 | Action 7 height guard: chooses action 2 or delegates to fn_8002F854. | 05 actions @ 0x80215864 [7] |
| `fn_8002F854` | `0x800300D4` | 2176 | Large action-7 body: approach, repeated animation/attack substages, contact descriptors and effect capture. | Helper / direct callers |
