# Complete scoped function map

Names below are reconstructed responsibilities; canonical function identities remain unchanged. All extents are original, start inclusive/end exclusive. Full instruction and caller/data surveys are generated under `artifacts/`.

| Function | Start | End | Bytes | Proposed unit | Observed responsibility |
|---|---|---|---:|---|---|
| `fn_800AB2D0` | `0x800AB2D0` | `0x800AB9A4` | 1748 | `game/actor_controller_a5_tail` | A5 action 1: ten-substage timer/position/angle sequence with indexed motion rows and child spawning. |
| `fn_800AB9A4` | `0x800AB9A4` | `0x800ABB84` | 480 | `game/actor_controller_a5_tail` | A5 action 2: attached actor disposal, audio, gravity/ground clamp and health countdown. |
| `fn_800ABB84` | `0x800ABB84` | `0x800ABF9C` | 1048 | `game/actor_controller_a5_tail` | A5 action 3: thirty-one-substage repeated movement/spawn/turn/fade sequence. |
| `fn_800ABF9C` | `0x800ABF9C` | `0x800AC398` | 1020 | `game/actor_controller_a5_tail` | A5 major 3: health-conditioned six-effect randomized burst, link cleanup and actor disposal. |
| `fn_800AC398` | `0x800AC398` | `0x800AC39C` | 4 | `game/actor_controller_a5_tail` | A5 repeated empty major callbacks (2/4/5/6); four-byte blr, not compiler evidence. |
| `fn_800AC39C` | `0x800AC39C` | `0x800AC454` | 184 | `game/actor_controller_a5_tail` | A5 helper used by previous-container action 0: conditional child spawn/configuration; exact 184-byte probe. |
| `fn_800AC454` | `0x800AC454` | `0x800AC5D4` | 384 | `game/actor_controller_a5_tail` | A5 helper used by actions 1/3: alternating offset, matrix/vector transform, child spawn and mode audio. |
| `fn_800AC5D4` | `0x800AC5D4` | `0x800AC6C8` | 244 | `game/actor_controllers_a7_a8` | Registered A7 update: frame/gate/height clamp, seven-state dispatch and cleanup; exact 244-byte probe. |
| `fn_800AC6C8` | `0x800AC6C8` | `0x800AC784` | 188 | `game/actor_controllers_a7_a8` | Registered A7 response: contact/mode gate, health reset and four flag-priority action transitions. |
| `fn_800AC784` | `0x800AC784` | `0x800AC838` | 180 | `game/actor_controllers_a7_a8` | A7 major 0: actor flags/template/model scalar/health initialization, motion and state transition. |
| `fn_800AC838` | `0x800AC838` | `0x800AC870` | 56 | `game/actor_controllers_a7_a8` | A7 major 1: action byte +0x91 dispatch through fixed array 0x8021E274. |
| `fn_800AC870` | `0x800AC870` | `0x800AC8B8` | 72 | `game/actor_controllers_a7_a8` | A7 action 0: reference-height threshold transition to major 3. |
| `fn_800AC8B8` | `0x800AC8B8` | `0x800AD018` | 1888 | `game/actor_controllers_a7_a8` | A7 action 1: four-substage gravity/bounce, scale/angle clamps, target proximity and template changes. |
| `fn_800AD018` | `0x800AD018` | `0x800AD01C` | 4 | `game/actor_controllers_a7_a8` | A7 major 2: empty callback, no compiler evidence. |
| `fn_800AD01C` | `0x800AD01C` | `0x800AD118` | 252 | `game/actor_controllers_a7_a8` | A7 major 3: removal/effect helper, audio, scale reset and timed cleanup flag. |
| `fn_800AD118` | `0x800AD118` | `0x800AD11C` | 4 | `game/actor_controllers_a7_a8` | A7 major 4: empty callback, no compiler evidence. |
| `fn_800AD11C` | `0x800AD11C` | `0x800AD120` | 4 | `game/actor_controllers_a7_a8` | A7 major 5: empty callback, no compiler evidence. |
| `fn_800AD120` | `0x800AD120` | `0x800AD124` | 4 | `game/actor_controllers_a7_a8` | A7 major 6: empty callback, no compiler evidence. |
| `fn_800AD124` | `0x800AD124` | `0x800AD15C` | 56 | `game/actor_controllers_a7_a8` | Registered A8 update: four-state fixed callback array 0x8021E35C. |
| `fn_800AD15C` | `0x800AD15C` | `0x800AD1BC` | 96 | `game/actor_controllers_a7_a8` | A8 major 0: flags and subtype-indexed context-bitset angle initialization; exact 96-byte corroborating C probe. |
| `fn_800AD1BC` | `0x800AD1BC` | `0x800AD3C4` | 520 | `game/actor_controllers_a7_a8` | A8 major 1: bitset/proximity trigger, two action substates, angle ramp and countdown plus audio/event calls. |
| `fn_800AD3C4` | `0x800AD3C4` | `0x800AD3D0` | 12 | `game/actor_controllers_a7_a8` | A8 major 2: sets major byte +0x90 to one; twelve-byte callback, no compiler evidence. |
| `fn_800AD3D0` | `0x800AD3D0` | `0x800AD3DC` | 12 | `game/actor_controllers_a7_a8` | A8 major 3: sets major byte +0x90 to one; twelve-byte callback, no compiler evidence. |
| `fn_800AD3DC` | `0x800AD3DC` | `0x800AD870` | 1172 | `game/actor_controller_a9_front` | Registered A9 update: subtype/gates/gravity, major dispatch, linked actor synchronization and templates. |
| `fn_800AD870` | `0x800AD870` | `0x800ADA58` | 488 | `game/actor_controller_a9_front` | Registered A9 response: collision flags, health/damage, linked effect cleanup and response-state routing. |
| `fn_800ADA58` | `0x800ADA58` | `0x800ADB88` | 304 | `game/actor_controller_a9_front` | A9 major 0: subtype-dependent template/animation/health initialization and state selection. |
| `fn_800ADB88` | `0x800ADB88` | `0x800ADC24` | 156 | `game/actor_controller_a9_front` | A9 major 1: 41-action dispatcher and health thresholds selecting phase halfword +0x9B8. |
| `fn_800ADC24` | `0x800ADC24` | `0x800ADC84` | 96 | `game/actor_controller_a9_front` | A9 helper: global/actor flag priorities and boolean transition result; exact 96-byte corroboration. |
| `fn_800ADC84` | `0x800ADC84` | `0x800ADD10` | 140 | `game/actor_controller_a9_front` | A9 helper: phase-conditioned first/repeated action selection and sequence counter. |
| `fn_800ADD10` | `0x800ADD10` | `0x800ADD54` | 68 | `game/actor_controller_a9_front` | A9 helper: actor flag +0x178 transition and boolean result. |
| `fn_800ADD54` | `0x800ADD54` | `0x800AE1F0` | 1180 | `game/actor_controller_a9_front` | A9 helper: phase/sequence/difficulty-sensitive action selector with sequence increment or reset. |
| `fn_800AE1F0` | `0x800AE1F0` | `0x800AE3B4` | 452 | `game/actor_controller_a9_front` | A9 action 0: idle/setup, target-relative turning, timer, global priority and short action selector. |
| `fn_800AE3B4` | `0x800AE3B4` | `0x800AE92C` | 1400 | `game/actor_controller_a9_front` | A9 action 22: target-relative movement, repeated timed/effect phases and difficulty-sensitive next state. |
| `fn_800AE92C` | `0x800AE92C` | `0x800AED08` | 988 | `game/actor_controller_a9_front` | A9 actions 39/40: staged target movement/animation/audio and repeated next-state choice. |
| `fn_800AED08` | `0x800AED08` | `0x800AED34` | 44 | `game/actor_controller_a9_front` | A9 shared helper: increment substage byte +0x93 and apply cyclic indexed height offset. |
| `fn_800AED34` | `0x800AED34` | `0x800AED84` | 80 | `game/actor_controller_a9_front` | A9 action 23: initial effect callback setup then shared effect update. |
| `fn_800AED84` | `0x800AED84` | `0x800AEF38` | 436 | `game/actor_controller_a9_front` | A9 action 26: timed reaction/recovery, short accumulation +0xFB4, turn toward target and transition. |
| `fn_800AEF38` | `0x800AEF38` | `0x800AEFD0` | 152 | `game/actor_controller_a9_front` | A9 action 27: staged animation/effect/audio completion transition; exact 152-byte primary probe. |
| `fn_800AEFD0` | `0x800AEFD0` | `0x800AF2E4` | 788 | `game/actor_controller_a9_front` | A9 actions 25/30/31: subtype/state-sensitive animation, turning and temporary vector-motion setup. |
| `fn_800AF2E4` | `0x800AF2E4` | `0x800AF4A4` | 448 | `game/actor_controller_a9_front` | A9 action 1: active setup/target turning/cyclic height with long sequence selector. |
| `fn_800AF4A4` | `0x800AF4A4` | `0x800AFAB8` | 1556 | `game/actor_controller_a9_front` | A9 actions 2/3: matrix-relative vectors, seven substages, timed animation/movement and area effects. |
| `fn_800AFAB8` | `0x800AFAB8` | `0x800AFF0C` | 1108 | `game/actor_controller_a9_front` | A9 action 34: related six-substage motion/animation/effects with changing shared template scale. |
| `fn_800AFF0C` | `0x800AFF0C` | `0x800B0438` | 1324 | `game/actor_controller_a9_front` | A9 actions 4/32: local 128-byte motion table, angle-sector selection, trajectories and chained transitions. |
| `fn_800B0438` | `0x800B0438` | `0x800B04F4` | 188 | `game/actor_controller_a9_front` | A9 local helper: float angle thresholds return eight discrete sectors, used by fn_800AFF0C. |
| `fn_800B04F4` | `0x800B04F4` | `0x800B099C` | 1192 | `game/actor_controller_a9_front` | A9 actions 5/6/7: four-substage animation/movement, child spawn and trig-based destination setup. |
| `fn_800B099C` | `0x800B099C` | `0x800B0B40` | 420 | `game/actor_controller_a9_front` | A9 action 8: animation-linked model effect then four linked actor spawn requests. |
| `fn_800B0B40` | `0x800B0B40` | `0x800B0E1C` | 732 | `game/actor_controller_a9_front` | A9 action 9: linked child modes 1/2, templates, audio and countdown/next state. |
| `fn_800B0E1C` | `0x800B0E1C` | `0x800B0FD0` | 436 | `game/actor_controller_a9_front` | A9 helper: effect 0x2B8 creation/configuration, target-relative intensity, random variation and pointer result. |
| `fn_800B0FD0` | `0x800B0FD0` | `0x800B10A8` | 216 | `game/actor_controller_a9_front` | A9 helper: allocation-bitset effect pool traversal, ID query and optional effect reset/deletion. |
| `fn_800B10A8` | `0x800B10A8` | `0x800B1444` | 924 | `game/actor_controller_a9_front` | A9 shared helper: child request 0xA9, mode-specific vectors/terrain queries and reciprocal actor links. |
| `fn_800B1444` | `0x800B1444` | `0x800B1524` | 224 | `game/actor_controller_a9_front` | A9 shared helper: request 0xA9 subtype 12 from two vectors/float, health/flags/target configuration. |
