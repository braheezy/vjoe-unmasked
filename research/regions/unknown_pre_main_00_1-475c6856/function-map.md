# Complete function map

All extents are observed in the split assembly and verified against the DOL. Numeric table membership is observed; semantic responsibility labels are reconstructed. This map covers all 61 functions exactly. End addresses are exclusive.

| Function | End | Bytes | Proposed unit | Observed behavior / reconstructed responsibility |
|---|---|---:|---|---|
| `fn_80012E44` | `0x80013018` | 468 | `game/actor_common_actions_tail` | Bone-index loop; creates attached effects using the requested effect ID. |
| `fn_80013018` | `0x800133F8` | 992 | `game/actor_common_actions_tail` | Kind 0x0F coordination: linked actor scan, proximity/facing and next-action selection. |
| `fn_800133F8` | `0x800137E0` | 1000 | `game/actor_common_actions_tail` | Common next-action selector; kind/subtype cases, random choice and player-side counter. |
| `fn_800137E0` | `0x80013800` | 32 | `game/actor_common_actions_tail` | Boolean comparison of actor floats +0xB1C and +0x2D4. |
| `fn_80013800` | `0x80013A64` | 612 | `game/actor_common_actions_tail` | Height/terrain comparisons and common action/substate transitions. |
| `fn_80013A64` | `0x80013C10` | 428 | `game/actor_common_actions_tail` | Common action 1 wrapper; movement/delay checks and seven-way substate dispatch. |
| `fn_80013C10` | `0x80013F14` | 772 | `game/actor_common_actions_tail` | Action 1 substate 0: facing, animation 2/0x8A, movement and next-substate decisions. |
| `fn_80013F14` | `0x800141F0` | 732 | `game/actor_common_actions_tail` | Action 1 substate 1: facing, animation 5/0x75, flag helper and movement. |
| `fn_800141F0` | `0x800145F8` | 1032 | `game/actor_common_actions_tail` | Action 1 substate 2: animation 6/0x76, flag helper and next-action selection. |
| `fn_800145F8` | `0x80014A3C` | 1092 | `game/actor_common_actions_tail` | Action 1 substate 3: animation 8/0x74, terrain/height and next-action decisions. |
| `fn_80014A3C` | `0x80014BD4` | 408 | `game/actor_common_actions_tail` | Action 1 substate 4: animation 3, movement and substate reset. |
| `fn_80014BD4` | `0x80014DD0` | 508 | `game/actor_common_actions_tail` | Action 1 substate 5: facing, animation 2/0x8A and terrain-dependent transitions. |
| `fn_80014DD0` | `0x80014EF8` | 296 | `game/actor_common_actions_tail` | Action 1 substate 6: animation 6/0x49 and movement/substate transition. |
| `fn_80014EF8` | `0x80015054` | 348 | `game/actor_common_actions_tail` | Randomized effect spawn around the actor; effect ID supplied by caller. |
| `fn_80015054` | `0x8001560C` | 1464 | `game/actor_common_actions_tail` | Current/maximum health threshold checks, effect spawning and flag/sound changes. |
| `fn_8001560C` | `0x80015F7C` | 2416 | `game/actor_common_actions_tail` | Common action 40: multi-stage reaction, health/effects, animation and next action. |
| `fn_80015F7C` | `0x80016638` | 1724 | `game/actor_common_actions_tail` | Common action 41: multi-stage reaction with attached effect/transform and motion. |
| `fn_80016638` | `0x80016FC0` | 2440 | `game/actor_common_actions_tail` | Common action 42: large kind-dependent reaction, health/effects and state selection. |
| `fn_80016FC0` | `0x80017588` | 1480 | `game/actor_common_actions_tail` | Common action 43: reaction/movement, countdown setup and vector helper. |
| `fn_80017588` | `0x80017C78` | 1776 | `game/actor_common_actions_tail` | Common action 44: reaction, attached effects, movement and terminal-state tests. |
| `fn_80017C78` | `0x8001815C` | 1252 | `game/actor_common_actions_tail` | Common action 45: reaction, attached effects, movement and terminal-state tests. |
| `fn_8001815C` | `0x8001887C` | 1824 | `game/actor_common_actions_tail` | Common action 46: reaction, attached effects, movement and terminal-state tests. |
| `fn_8001887C` | `0x800189E4` | 360 | `game/actor_common_actions_tail` | Common action 47: two-stage animation/sound/vector setup, countdown and recovery transition. |
| `fn_800189E4` | `0x80018CE0` | 764 | `game/actor_common_actions_tail` | Common action 48: randomized animation, timers, health/terrain checks and flag restoration. |
| `fn_80018CE0` | `0x80018CF0` | 16 | `game/actor_common_actions_tail` | Clears selected actor flag bits at +0x17C (mask 0xFFC0FFFF). |
| `fn_80018CF0` | `0x80018DA8` | 184 | `game/actor_common_actions_tail` | Kind-specific two-pair flag update; special service call for kind 0x14. |
| `fn_80018DA8` | `0x80018E80` | 216 | `game/actor_common_actions_tail` | Kind/subtype-dependent countdown +0x7DC and flag +0x7A8 setup. |
| `fn_80018E80` | `0x80019184` | 772 | `game/actor_controller_01_b3` | Controller 01/B3 update: physics/bounds, major-state dispatch and collision descriptors. |
| `fn_80019184` | `0x800194B0` | 812 | `game/actor_controller_01_b3` | Controller 01/B3 contact/damage callback; nearby actor checks and health/state responses. |
| `fn_800194B0` | `0x800196C8` | 536 | `game/actor_controller_01_b3` | Major state 0 initializer: health, collision, animation, attached object and display setup. |
| `fn_800196C8` | `0x80019778` | 176 | `game/actor_controller_01_b3` | Major state 1 wrapper: fourteen-way action dispatch and contact-state flag. |
| `fn_80019778` | `0x80019A50` | 728 | `game/actor_controller_01_b3` | Action 0: staged animation, facing/movement and next-action transition. |
| `fn_80019A50` | `0x8001A168` | 1816 | `game/actor_controller_01_b3` | Action 1: target-facing movement, distance checks and shared action routing. |
| `fn_8001A168` | `0x8001AADC` | 2420 | `game/actor_controller_01_b3` | Action 2: jump/vertical motion, collision activation and attached effect ID 0x128. |
| `fn_8001AADC` | `0x8001B1B4` | 1752 | `game/actor_controller_01_b3` | Action 3: staged movement/target interaction and shared next-action routing. |
| `fn_8001B1B4` | `0x8001B8C0` | 1804 | `game/actor_controller_01_b3` | Action 4: staged attack/movement, world effects and collision activation. |
| `fn_8001B8C0` | `0x8001B924` | 100 | `game/actor_controller_01_b3` | Proximity and player packed state 1/6 predicate; returns 2 or 0. |
| `fn_8001B924` | `0x8001BE60` | 1340 | `game/actor_controller_01_b3` | Action 5: staged movement, kind-specific animation and proximity predicate. |
| `fn_8001BE60` | `0x8001C094` | 564 | `game/actor_controller_01_b3` | Action 6: randomized sound, staged animation and next-action/event transition. |
| `fn_8001C094` | `0x8001C8D0` | 2108 | `game/actor_controller_01_b3` | Action 7: distance/trajectory calculations, staged animation and attached effects. |
| `fn_8001C8D0` | `0x8001CD14` | 1092 | `game/actor_controller_01_b3` | Action 8: animation/movement stages and spawned actor/object interaction. |
| `fn_8001CD14` | `0x8001CF60` | 588 | `game/actor_controller_01_b3` | Action 9: animation, effect/timer helpers and next-action routing. |
| `fn_8001CF60` | `0x8001D398` | 1080 | `game/actor_controller_01_b3` | Action 10: related-actor lookup, animation/movement and attachment updates. |
| `fn_8001D398` | `0x8001DC6C` | 2260 | `game/actor_controller_01_b3` | Action 11: large facing/vertical movement sequence with distance-dependent variants. |
| `fn_8001DC6C` | `0x8001DFB4` | 840 | `game/actor_controller_01_b3` | Action 12: staged animation, attached effect creation and next-action/event transition. |
| `fn_8001DFB4` | `0x8001E41C` | 1128 | `game/actor_controller_01_b3` | Action 13: randomized sound, attachment/effects and distance-dependent action routing. |
| `fn_8001E41C` | `0x8001E4A4` | 136 | `game/actor_controller_01_b3` | Major state 2 wrapper: static reaction table, countdown expiry/clamp and flag clear. |
| `fn_8001E4A4` | `0x8001E79C` | 760 | `game/actor_controller_01_b3` | Timed reaction entries 0..6: animation/sound and recovery routing. |
| `fn_8001E79C` | `0x8001E9A8` | 524 | `game/actor_controller_01_b3` | Timed reaction entry 7: distinct animation/sound and recovery routing. |
| `fn_8001E9A8` | `0x8001EAB8` | 272 | `game/actor_controller_01_b3` | Major state 3 terminal sequence: disables contact, stages a timer and marks removal. |
| `fn_8001EAB8` | `0x8001EAD8` | 32 | `game/actor_controller_01_b3` | Major state 4 animation-tick wrapper. |
| `fn_8001EAD8` | `0x8001EAF8` | 32 | `game/actor_controller_01_b3` | Major state 5 animation-tick wrapper. |
| `fn_8001EAF8` | `0x8001EB18` | 32 | `game/actor_controller_01_b3` | Major state 6 animation-tick wrapper. |
| `fn_8001EB18` | `0x8001EC2C` | 276 | `game/actor_controller_01_b3` | Shared next-action routing: mode tests, alternating 6/7 and limited action 5 repetitions. |
| `fn_8001EC2C` | `0x8001EDFC` | 464 | `game/actor_controller_02_b2_front` | Controller 02/B2 update: bounds, major-state dispatch and collision descriptors. |
| `fn_8001EDFC` | `0x8001F030` | 564 | `game/actor_controller_02_b2_front` | Controller 02/B2 contact/damage callback: hit flags, health deltas and reaction/death states. |
| `fn_8001F030` | `0x8001F174` | 324 | `game/actor_controller_02_b2_front` | Major state 0 initializer: health, animation remapping, collision and display setup. |
| `fn_8001F174` | `0x8001F330` | 444 | `game/actor_controller_02_b2_front` | Major state 1 wrapper: target vector selection and twelve-way action dispatch. |
| `fn_8001F330` | `0x8001F6E8` | 952 | `game/actor_controller_02_b2_front` | Action 0: staged animation, facing/movement and timer/state changes. |
| `fn_8001F6E8` | `0x8001FDBC` | 1748 | `game/actor_controller_02_b2_front` | Action 1: target following, phase-driven vertical oscillation and timer/state changes. |
| `fn_8001FDBC` | `0x800200EC` | 816 | `game/actor_controller_02_b2_front` | Action 2: staged movement and timed effect ID 0x203 plus collision activation. |
