# Complete function map

All 177 extents are start-inclusive/end-exclusive, contiguous, canonical-symbol checked and original-DOL checked. Responsibilities and names are reconstructed. Stage/room numbers are raw indices, not recovered episode titles. Every function inherits its proposed group disposition; no symbol is renamed. Some detailed UI/resource semantics remain hypotheses as stated in the report.

## game/player_actions_tail

Category `game_c`, confidence `medium`, proposed factory readiness `True`.

| Function / inclusive start | Exclusive end | Bytes | Observed role / bounded interpretation |
| --- | --- | ---: | --- |
| [fn_80108C50](artifacts/functions/fn_80108C50.s) / `0x80108C50` | `0x80109480` | 2096 | player action 0x18 runner |
| [fn_80109480](artifacts/functions/fn_80109480.s) / `0x80109480` | `0x80109558` | 216 | spawn/configure player-associated effect using fn_800C503C; helper of action 0x19/0x1A |
| [fn_80109558](artifacts/functions/fn_80109558.s) / `0x80109558` | `0x8010955C` | 4 | player action 0x19 selector |
| [fn_8010955C](artifacts/functions/fn_8010955C.s) / `0x8010955C` | `0x80109940` | 996 | player action 0x19 runner |
| [fn_80109940](artifacts/functions/fn_80109940.s) / `0x80109940` | `0x80109998` | 88 | player action 0x1A selector |
| [fn_80109998](artifacts/functions/fn_80109998.s) / `0x80109998` | `0x80109E10` | 1144 | player action 0x1A runner |
| [fn_80109E10](artifacts/functions/fn_80109E10.s) / `0x80109E10` | `0x80109E14` | 4 | player action 0x1B selector |
| [fn_80109E14](artifacts/functions/fn_80109E14.s) / `0x80109E14` | `0x8010A040` | 556 | player action 0x1B runner |
| [fn_8010A040](artifacts/functions/fn_8010A040.s) / `0x8010A040` | `0x8010A044` | 4 | player action 0x1C selector |
| [fn_8010A044](artifacts/functions/fn_8010A044.s) / `0x8010A044` | `0x8010A2A8` | 612 | player action 0x1C runner |
| [fn_8010A2A8](artifacts/functions/fn_8010A2A8.s) / `0x8010A2A8` | `0x8010A3A8` | 256 | player action 0x1D selector |
| [fn_8010A3A8](artifacts/functions/fn_8010A3A8.s) / `0x8010A3A8` | `0x8010A744` | 924 | player action 0x1D runner |
| [fn_8010A744](artifacts/functions/fn_8010A744.s) / `0x8010A744` | `0x8010A748` | 4 | player action 0x1E selector |
| [fn_8010A748](artifacts/functions/fn_8010A748.s) / `0x8010A748` | `0x8010AF28` | 2016 | player action 0x1E runner |
| [fn_8010AF28](artifacts/functions/fn_8010AF28.s) / `0x8010AF28` | `0x8010B000` | 216 | input/unlock/state gate, float timer, and transition to action 0x1F; exact 216-byte C |
| [fn_8010B000](artifacts/functions/fn_8010B000.s) / `0x8010B000` | `0x8010B030` | 48 | player action 0x1F selector |
| [fn_8010B030](artifacts/functions/fn_8010B030.s) / `0x8010B030` | `0x8010B58C` | 1372 | player action 0x1F runner |
| [fn_8010B58C](artifacts/functions/fn_8010B58C.s) / `0x8010B58C` | `0x8010B7C4` | 568 | player action 0x20 selector |
| [fn_8010B7C4](artifacts/functions/fn_8010B7C4.s) / `0x8010B7C4` | `0x8010B988` | 452 | player action 0x20 runner |
| [fn_8010B988](artifacts/functions/fn_8010B988.s) / `0x8010B988` | `0x8010B98C` | 4 | player action 0x21 selector |
| [fn_8010B98C](artifacts/functions/fn_8010B98C.s) / `0x8010B98C` | `0x8010BAB0` | 292 | player action 0x21 runner |
| [fn_8010BAB0](artifacts/functions/fn_8010BAB0.s) / `0x8010BAB0` | `0x8010BAB4` | 4 | player action 0x22 selector |
| [fn_8010BAB4](artifacts/functions/fn_8010BAB4.s) / `0x8010BAB4` | `0x8010BD10` | 604 | player action 0x22 runner |
| [fn_8010BD10](artifacts/functions/fn_8010BD10.s) / `0x8010BD10` | `0x8010BEC0` | 432 | player secondary action 0 runner |
| [fn_8010BEC0](artifacts/functions/fn_8010BEC0.s) / `0x8010BEC0` | `0x8010C010` | 336 | player secondary action 1 runner |
| [fn_8010C010](artifacts/functions/fn_8010C010.s) / `0x8010C010` | `0x8010C3DC` | 972 | player secondary action 2 runner |
| [fn_8010C3DC](artifacts/functions/fn_8010C3DC.s) / `0x8010C3DC` | `0x8010C714` | 824 | player secondary action 3 runner |
| [fn_8010C714](artifacts/functions/fn_8010C714.s) / `0x8010C714` | `0x8010C870` | 348 | randomized player-associated effects; helper of secondary action 4 |
| [fn_8010C870](artifacts/functions/fn_8010C870.s) / `0x8010C870` | `0x8010CA54` | 484 | player secondary action 4 runner |
| [fn_8010CA54](artifacts/functions/fn_8010CA54.s) / `0x8010CA54` | `0x8010CFB4` | 1376 | player secondary action 5 runner |
| [fn_8010CFB4](artifacts/functions/fn_8010CFB4.s) / `0x8010CFB4` | `0x8010D06C` | 184 | player secondary action 6 runner |
| [fn_8010D06C](artifacts/functions/fn_8010D06C.s) / `0x8010D06C` | `0x8010D1B8` | 332 | player secondary action 7 runner |
| [fn_8010D1B8](artifacts/functions/fn_8010D1B8.s) / `0x8010D1B8` | `0x8010D1BC` | 4 | player secondary action 8 runner |
| [fn_8010D1BC](artifacts/functions/fn_8010D1BC.s) / `0x8010D1BC` | `0x8010D1C0` | 4 | empty initialization hook; called by stage lifecycle initializer |
| [fn_8010D1C0](artifacts/functions/fn_8010D1C0.s) / `0x8010D1C0` | `0x8010D424` | 612 | initialize global player state, scene/model/resource links and OM children |
| [fn_8010D424](artifacts/functions/fn_8010D424.s) / `0x8010D424` | `0x8010DBB8` | 1940 | global player tick, lifecycle dispatch, movement and contact descriptor submission |
| [fn_8010DBB8](artifacts/functions/fn_8010DBB8.s) / `0x8010DBB8` | `0x8010DF1C` | 868 | player lifecycle 0 initialization, history/resource setup and HUD construction |
| [fn_8010DF1C](artifacts/functions/fn_8010DF1C.s) / `0x8010DF1C` | `0x8010DF88` | 108 | player lifecycle 1: paired selector/runner dispatch and history maintenance |
| [fn_8010DF88](artifacts/functions/fn_8010DF88.s) / `0x8010DF88` | `0x8010DFD4` | 76 | player lifecycle 2: secondary action dispatch; variant-dependent position update |
| [fn_8010DFD4](artifacts/functions/fn_8010DFD4.s) / `0x8010DFD4` | `0x8010E7CC` | 2040 | player lifecycle 3: large animation/meter/effects state sequence |
| [fn_8010E7CC](artifacts/functions/fn_8010E7CC.s) / `0x8010E7CC` | `0x8010E7D0` | 4 | empty player lifecycle 4 callback |
| [fn_8010E7D0](artifacts/functions/fn_8010E7D0.s) / `0x8010E7D0` | `0x8010E7D4` | 4 | empty player lifecycle 5 callback |
| [fn_8010E7D4](artifacts/functions/fn_8010E7D4.s) / `0x8010E7D4` | `0x8010E7F4` | 32 | player lifecycle 6: call animation-step service |
| [fn_8010E7F4](artifacts/functions/fn_8010E7F4.s) / `0x8010E7F4` | `0x8010EC04` | 1040 | player lifecycle 7 substate 0: camera/effect/animation sequence |
| [fn_8010EC04](artifacts/functions/fn_8010EC04.s) / `0x8010EC04` | `0x8010EC3C` | 56 | player lifecycle 7 substate dispatcher through 0x80226A4C |
| [fn_8010EC3C](artifacts/functions/fn_8010EC3C.s) / `0x8010EC3C` | `0x8010ECAC` | 112 | configure UI node flags, optional color state, and position snapshot (widely reused) |
| [fn_8010ECAC](artifacts/functions/fn_8010ECAC.s) / `0x8010ECAC` | `0x8010EDCC` | 288 | spawn/configure player HUD resource nodes |
| [fn_8010EDCC](artifacts/functions/fn_8010EDCC.s) / `0x8010EDCC` | `0x8010F5F8` | 2092 | build/rebuild player HUD, bars/icons and two-digit counters |
| [fn_8010F5F8](artifacts/functions/fn_8010F5F8.s) / `0x8010F5F8` | `0x8010F614` | 28 | clear two player action-configuration bit ranges |
| [fn_8010F614](artifacts/functions/fn_8010F614.s) / `0x8010F614` | `0x8010F73C` | 296 | select player action-bit configuration from context and record conditions |
| [fn_8010F73C](artifacts/functions/fn_8010F73C.s) / `0x8010F73C` | `0x8010F878` | 316 | normalize action bit indices, select mode-specific groups and set configuration bits; probe remains DIFF |
| [fn_8010F878](artifacts/functions/fn_8010F878.s) / `0x8010F878` | `0x8010F9EC` | 372 | initialize linked effect pose/motion data for player effect family A |
| [fn_8010F9EC](artifacts/functions/fn_8010F9EC.s) / `0x8010F9EC` | `0x8010FB48` | 348 | replace/spawn player-linked effects in family A, configure and issue sound cue |
| [fn_8010FB48](artifacts/functions/fn_8010FB48.s) / `0x8010FB48` | `0x8010FC98` | 336 | replace/spawn player-linked effect from family A descriptor table |
| [fn_8010FC98](artifacts/functions/fn_8010FC98.s) / `0x8010FC98` | `0x8010FE0C` | 372 | initialize linked effect pose/motion data for player effect family B |
| [fn_8010FE0C](artifacts/functions/fn_8010FE0C.s) / `0x8010FE0C` | `0x8010FF68` | 348 | replace/spawn player-linked effects in family B, configure and issue sound cue |
| [fn_8010FF68](artifacts/functions/fn_8010FF68.s) / `0x8010FF68` | `0x801100B8` | 336 | replace/spawn player-linked effect from family B descriptor table |

## game/stage_progression_support

Category `game_c`, confidence `medium`, proposed factory readiness `True`.

| Function / inclusive start | Exclusive end | Bytes | Observed role / bounded interpretation |
| --- | --- | ---: | --- |
| [fn_801100B8](artifacts/functions/fn_801100B8.s) / `0x801100B8` | `0x801100F0` | 56 | embedded recovery-flow lifecycle dispatcher (context record +0x164) |
| [fn_801100F0](artifacts/functions/fn_801100F0.s) / `0x801100F0` | `0x80110140` | 80 | recovery initialization: clear player auxiliary state, stop owned sound and advance lifecycle |
| [fn_80110140](artifacts/functions/fn_80110140.s) / `0x80110140` | `0x80110620` | 1248 | large loss/recovery flow: player animation, context gates, timers, camera/effect transitions |
| [fn_80110620](artifacts/functions/fn_80110620.s) / `0x80110620` | `0x80110668` | 72 | recovery choice-state dispatcher plus context +0xA70 mask 0x08000000 |
| [fn_80110668](artifacts/functions/fn_80110668.s) / `0x80110668` | `0x80110920` | 696 | two-choice recovery interface, confirmation/cancel and sound/effect completion paths |
| [fn_80110920](artifacts/functions/fn_80110920.s) / `0x80110920` | `0x80110B7C` | 604 | alternate recovery choice interface and timeout/confirmation paths |
| [fn_80110B7C](artifacts/functions/fn_80110B7C.s) / `0x80110B7C` | `0x80110BF0` | 116 | clear 16/32 UI-node pointer groups and optional node animation flags; probe remains DIFF |
| [fn_80110BF0](artifacts/functions/fn_80110BF0.s) / `0x80110BF0` | `0x80110DAC` | 444 | animate/color a selected UI-node range using mode-dependent floating behavior |
| [fn_80110DAC](artifacts/functions/fn_80110DAC.s) / `0x80110DAC` | `0x80110EFC` | 336 | exit/clear embedded recovery flow and context gates |
| [fn_80110EFC](artifacts/functions/fn_80110EFC.s) / `0x80110EFC` | `0x80111244` | 840 | player animation/effect sequence used during recovery |
| [fn_80111244](artifacts/functions/fn_80111244.s) / `0x80111244` | `0x801112FC` | 184 | transform player-relative effect coordinates using matrix/vector services |
| [fn_801112FC](artifacts/functions/fn_801112FC.s) / `0x801112FC` | `0x8011142C` | 304 | spawn recovery UI node group A from packed descriptors |
| [fn_8011142C](artifacts/functions/fn_8011142C.s) / `0x8011142C` | `0x80111544` | 280 | spawn recovery UI node group B from packed descriptors |
| [fn_80111544](artifacts/functions/fn_80111544.s) / `0x80111544` | `0x8011172C` | 488 | spawn/configure alternate recovery banner/choice group |
| [fn_8011172C](artifacts/functions/fn_8011172C.s) / `0x8011172C` | `0x801118C4` | 408 | spawn/configure recovery banner/choice group |
| [fn_801118C4](artifacts/functions/fn_801118C4.s) / `0x801118C4` | `0x80111C04` | 832 | spawn randomized recovery presentation nodes and optional shared effects |
| [fn_80111C04](artifacts/functions/fn_80111C04.s) / `0x80111C04` | `0x80111C98` | 148 | null-checked UI-node animation and flags initialization |
| [fn_80111C98](artifacts/functions/fn_80111C98.s) / `0x80111C98` | `0x80111DCC` | 308 | clear recovery record and restore checkpoint/progression snapshot through fn_8011A468 |
| [fn_80111DCC](artifacts/functions/fn_80111DCC.s) / `0x80111DCC` | `0x80111EE0` | 276 | change actor/player visibility/resource flags from global context conditions |
| [fn_80111EE0](artifacts/functions/fn_80111EE0.s) / `0x80111EE0` | `0x80111F18` | 56 | embedded secondary flow lifecycle dispatcher (context record +0x36C) |
| [fn_80111F18](artifacts/functions/fn_80111F18.s) / `0x80111F18` | `0x801121DC` | 708 | secondary player/stage transition flow: timers, context masks, animation and UI construction |
| [fn_801121DC](artifacts/functions/fn_801121DC.s) / `0x801121DC` | `0x801123EC` | 528 | animation and position completion test during secondary transition |
| [fn_801123EC](artifacts/functions/fn_801123EC.s) / `0x801123EC` | `0x80112430` | 68 | two independent context-flag gates for stage actor-state overrides; exact 68-byte C |
| [fn_80112430](artifacts/functions/fn_80112430.s) / `0x80112430` | `0x801125C8` | 408 | apply per-stage descriptor overrides to actor pool (stride 0x1270), bitmaps and state/animation |
| [fn_801125C8](artifacts/functions/fn_801125C8.s) / `0x801125C8` | `0x801126EC` | 292 | release matching per-stage actor overrides and clear context flag |
| [fn_801126EC](artifacts/functions/fn_801126EC.s) / `0x801126EC` | `0x80112758` | 108 | step embedded secondary/recovery flows and report completion condition |
| [fn_80112758](artifacts/functions/fn_80112758.s) / `0x80112758` | `0x80112794` | 60 | context-flag gate for embedded recovery dispatcher |
| [fn_80112794](artifacts/functions/fn_80112794.s) / `0x80112794` | `0x801128E0` | 332 | select stage/room setup properties and reset progression/scene state |
| [fn_801128E0](artifacts/functions/fn_801128E0.s) / `0x801128E0` | `0x80113124` | 2116 | construct stage/player transition presentation from many UI resource IDs |
| [fn_80113124](artifacts/functions/fn_80113124.s) / `0x80113124` | `0x80113D50` | 3116 | RESULT progression grid with copied KIDS/ADULTS/@-RATED labels, per-character/difficulty tables and completion flags |
| [fn_80113D50](artifacts/functions/fn_80113D50.s) / `0x80113D50` | `0x80113FE0` | 656 | animate progression display node groups and selection/flash state |
| [fn_80113FE0](artifacts/functions/fn_80113FE0.s) / `0x80113FE0` | `0x80114120` | 320 | render/position progression counters through shared numeric/text primitive helpers |
| [fn_80114120](artifacts/functions/fn_80114120.s) / `0x80114120` | `0x80114B28` | 2568 | animated stage results/tallies, stage-indexed awards and currency updates |
| [fn_80114B28](artifacts/functions/fn_80114B28.s) / `0x80114B28` | `0x80114B70` | 72 | test whether counted progression-display status bytes are all zero |
| [fn_80114B70](artifacts/functions/fn_80114B70.s) / `0x80114B70` | `0x80114B88` | 24 | test context +0x9D0 against 249 |
| [fn_80114B88](artifacts/functions/fn_80114B88.s) / `0x80114B88` | `0x80114F54` | 972 | stage/room 0/0 setup callback (static registry 0x8023AC74) |
| [fn_80114F54](artifacts/functions/fn_80114F54.s) / `0x80114F54` | `0x801151B8` | 612 | stage/room 0/1 setup callback (static registry 0x8023AC74) |
| [fn_801151B8](artifacts/functions/fn_801151B8.s) / `0x801151B8` | `0x80115524` | 876 | stage/room 0/2 setup callback (static registry 0x8023AC74) |
| [fn_80115524](artifacts/functions/fn_80115524.s) / `0x80115524` | `0x80115528` | 4 | stage/room 0/3 setup callback (static registry 0x8023AC74) |
| [fn_80115528](artifacts/functions/fn_80115528.s) / `0x80115528` | `0x8011552C` | 4 | stage/room 0/4 setup callback (static registry 0x8023AC74) |
| [fn_8011552C](artifacts/functions/fn_8011552C.s) / `0x8011552C` | `0x801156D8` | 428 | stage/room 1/0 setup callback (static registry 0x8023AC74) |
| [fn_801156D8](artifacts/functions/fn_801156D8.s) / `0x801156D8` | `0x801158B0` | 472 | stage/room 1/1 setup callback (static registry 0x8023AC74) |
| [fn_801158B0](artifacts/functions/fn_801158B0.s) / `0x801158B0` | `0x80115A00` | 336 | stage/room 1/2 setup callback (static registry 0x8023AC74) |
| [fn_80115A00](artifacts/functions/fn_80115A00.s) / `0x80115A00` | `0x80115A04` | 4 | stage/room 1/3 setup callback (static registry 0x8023AC74) |
| [fn_80115A04](artifacts/functions/fn_80115A04.s) / `0x80115A04` | `0x80115A5C` | 88 | stage/room 2/0 setup callback (static registry 0x8023AC74) |
| [fn_80115A5C](artifacts/functions/fn_80115A5C.s) / `0x80115A5C` | `0x80115AE4` | 136 | stage/room 2/1 setup callback (static registry 0x8023AC74) |
| [fn_80115AE4](artifacts/functions/fn_80115AE4.s) / `0x80115AE4` | `0x80115CDC` | 504 | stage/room 2/2 setup callback (static registry 0x8023AC74) |
| [fn_80115CDC](artifacts/functions/fn_80115CDC.s) / `0x80115CDC` | `0x80115CE0` | 4 | stage/room 3/0 setup callback (static registry 0x8023AC74) |
| [fn_80115CE0](artifacts/functions/fn_80115CE0.s) / `0x80115CE0` | `0x80115D60` | 128 | stage/room 3/1 setup callback (static registry 0x8023AC74) |
| [fn_80115D60](artifacts/functions/fn_80115D60.s) / `0x80115D60` | `0x80115D74` | 20 | stage/room 3/2 setup callback (static registry 0x8023AC74) |
| [fn_80115D74](artifacts/functions/fn_80115D74.s) / `0x80115D74` | `0x80115EF4` | 384 | stage/room 3/3 setup callback (static registry 0x8023AC74) |
| [fn_80115EF4](artifacts/functions/fn_80115EF4.s) / `0x80115EF4` | `0x80116008` | 276 | stage/room 3/4 setup callback (static registry 0x8023AC74) |
| [fn_80116008](artifacts/functions/fn_80116008.s) / `0x80116008` | `0x8011612C` | 292 | stage/room 4/0 setup callback (static registry 0x8023AC74) |
| [fn_8011612C](artifacts/functions/fn_8011612C.s) / `0x8011612C` | `0x801169FC` | 2256 | stage/room 4/1 setup callback (static registry 0x8023AC74) |
| [fn_801169FC](artifacts/functions/fn_801169FC.s) / `0x801169FC` | `0x80116A64` | 104 | stage/room 4/2 setup callback (static registry 0x8023AC74) |
| [fn_80116A64](artifacts/functions/fn_80116A64.s) / `0x80116A64` | `0x80116A68` | 4 | stage/room 5/0 setup callback (static registry 0x8023AC74) |
| [fn_80116A68](artifacts/functions/fn_80116A68.s) / `0x80116A68` | `0x80116BB0` | 328 | stage/room 5/1 setup callback (static registry 0x8023AC74) |
| [fn_80116BB0](artifacts/functions/fn_80116BB0.s) / `0x80116BB0` | `0x80116C1C` | 108 | stage/room 5/2 setup callback (static registry 0x8023AC74) |
| [fn_80116C1C](artifacts/functions/fn_80116C1C.s) / `0x80116C1C` | `0x80116D10` | 244 | stage/room 5/3 setup callback (static registry 0x8023AC74) |
| [fn_80116D10](artifacts/functions/fn_80116D10.s) / `0x80116D10` | `0x80116D48` | 56 | stage/room 5/4 setup callback (static registry 0x8023AC74) |
| [fn_80116D48](artifacts/functions/fn_80116D48.s) / `0x80116D48` | `0x80116F88` | 576 | stage/room 5/5 setup callback (static registry 0x8023AC74) |
| [fn_80116F88](artifacts/functions/fn_80116F88.s) / `0x80116F88` | `0x80116FB0` | 40 | stage/room 5/6 setup callback (static registry 0x8023AC74) |
| [fn_80116FB0](artifacts/functions/fn_80116FB0.s) / `0x80116FB0` | `0x80116FB4` | 4 | stage/room 6/0 setup callback (static registry 0x8023AC74) |
| [fn_80116FB4](artifacts/functions/fn_80116FB4.s) / `0x80116FB4` | `0x80116FB8` | 4 | stage/room 6/1 setup callback (static registry 0x8023AC74) |
| [fn_80116FB8](artifacts/functions/fn_80116FB8.s) / `0x80116FB8` | `0x80116FBC` | 4 | stage/room 6/2 setup callback (static registry 0x8023AC74) |
| [fn_80116FBC](artifacts/functions/fn_80116FBC.s) / `0x80116FBC` | `0x80116FE4` | 40 | stage/room 6/3 setup callback (static registry 0x8023AC74) |
| [fn_80116FE4](artifacts/functions/fn_80116FE4.s) / `0x80116FE4` | `0x8011710C` | 296 | stage/room 6/4 setup callback (static registry 0x8023AC74) |
| [fn_8011710C](artifacts/functions/fn_8011710C.s) / `0x8011710C` | `0x80117224` | 280 | load data/eme6.dat, eme3.dat or eme7.dat and update stage resource pointer by character code |
| [fn_80117224](artifacts/functions/fn_80117224.s) / `0x80117224` | `0x80117228` | 4 | stage/room 6/5 setup callback (static registry 0x8023AC74) |
| [fn_80117228](artifacts/functions/fn_80117228.s) / `0x80117228` | `0x8011722C` | 4 | stage/room 8/0 setup callback (static registry 0x8023AC74) |
| [fn_8011722C](artifacts/functions/fn_8011722C.s) / `0x8011722C` | `0x80117264` | 56 | stage/room 8/1 setup callback (static registry 0x8023AC74) |
| [fn_80117264](artifacts/functions/fn_80117264.s) / `0x80117264` | `0x80117268` | 4 | stage/room 8/2 setup callback (static registry 0x8023AC74) |
| [fn_80117268](artifacts/functions/fn_80117268.s) / `0x80117268` | `0x80117798` | 1328 | stage/room 9/0 setup callback (static registry 0x8023AC74) |
| [fn_80117798](artifacts/functions/fn_80117798.s) / `0x80117798` | `0x8011779C` | 4 | stage/room 9/1 setup callback (static registry 0x8023AC74) |
| [fn_8011779C](artifacts/functions/fn_8011779C.s) / `0x8011779C` | `0x80117854` | 184 | stage/room 9/2 setup callback (static registry 0x8023AC74) |
| [fn_80117854](artifacts/functions/fn_80117854.s) / `0x80117854` | `0x801178F4` | 160 | stage/room 9/3 setup callback (static registry 0x8023AC74) |
| [fn_801178F4](artifacts/functions/fn_801178F4.s) / `0x801178F4` | `0x801178F8` | 4 | stage/room 9/4 setup callback (static registry 0x8023AC74) |
| [fn_801178F8](artifacts/functions/fn_801178F8.s) / `0x801178F8` | `0x80117934` | 60 | replace the first matching ID in a 0x18-stride runtime resource list |
| [fn_80117934](artifacts/functions/fn_80117934.s) / `0x80117934` | `0x80117C3C` | 776 | materialize 0x18-byte runtime resource records from 0x20-byte packed descriptors and loaded files |
| [fn_80117C3C](artifacts/functions/fn_80117C3C.s) / `0x80117C3C` | `0x80117DDC` | 416 | initialize three resource lists; character-specific ID remaps; reset actor/OM pools |
| [fn_80117DDC](artifacts/functions/fn_80117DDC.s) / `0x80117DDC` | `0x80117E48` | 108 | lookup first (actor) runtime resource by ID and return +0x14 pointer |
| [fn_80117E48](artifacts/functions/fn_80117E48.s) / `0x80117E48` | `0x80117EB4` | 108 | lookup second (OM) runtime resource by ID and return +0x14 pointer; exact 108-byte C |
| [fn_80117EB4](artifacts/functions/fn_80117EB4.s) / `0x80117EB4` | `0x80117F20` | 108 | lookup third runtime resource list by ID and return +0x14 pointer |
| [fn_80117F20](artifacts/functions/fn_80117F20.s) / `0x80117F20` | `0x80118124` | 516 | load selected stage archive, resolve resource indices and load formatted stage message/effect filename |
| [fn_80118124](artifacts/functions/fn_80118124.s) / `0x80118124` | `0x801181B4` | 144 | initialize selected stage resource descriptor and event descriptor, with common lifecycle setup |
| [fn_801181B4](artifacts/functions/fn_801181B4.s) / `0x801181B4` | `0x8011825C` | 168 | invoke static stage/room setup callback and create common actor/transition presentation |
| [fn_8011825C](artifacts/functions/fn_8011825C.s) / `0x8011825C` | `0x80118274` | 24 | resolve indexed file offset relative to context +0xA5C resource base |
| [fn_80118274](artifacts/functions/fn_80118274.s) / `0x80118274` | `0x8011828C` | 24 | replace indexed file offset relative to context +0xA5C resource base |

## game/save_load_menu

Category `game_c`, confidence `high`, proposed factory readiness `True`.

| Function / inclusive start | Exclusive end | Bytes | Observed role / bounded interpretation |
| --- | --- | ---: | --- |
| [fn_8011828C](artifacts/functions/fn_8011828C.s) / `0x8011828C` | `0x80118BC0` | 2356 | in-game save/card screen state machine, ten-slot checksums/recovery, selection and rendering |
| [fn_80118BC0](artifacts/functions/fn_80118BC0.s) / `0x80118BC0` | `0x8011930C` | 1868 | title-side load/card screen state machine, slot selection, validation and completion transition |
| [fn_8011930C](artifacts/functions/fn_8011930C.s) / `0x8011930C` | `0x801193A0` | 148 | card dialog result/channel selection and cancel transition; exact 148-byte C |
| [fn_801193A0](artifacts/functions/fn_801193A0.s) / `0x801193A0` | `0x8011960C` | 620 | confirm slot reset, checksum/shadow copy, asynchronous card write and dialog/result handling |
| [fn_8011960C](artifacts/functions/fn_8011960C.s) / `0x8011960C` | `0x80119788` | 380 | confirm game-file deletion, call SDK with VIEWTIFULJOEUSA and poll completion |
| [fn_80119788](artifacts/functions/fn_80119788.s) / `0x80119788` | `0x801197F8` | 112 | removed-card/retry dialog and confirmation transition |
| [fn_801197F8](artifacts/functions/fn_801197F8.s) / `0x801197F8` | `0x801198BC` | 196 | card result/dialog handler with selected-game metadata refresh |
| [fn_801198BC](artifacts/functions/fn_801198BC.s) / `0x801198BC` | `0x80119984` | 200 | card confirmation/result transition helper |
| [fn_80119984](artifacts/functions/fn_80119984.s) / `0x80119984` | `0x80119B30` | 428 | two-stage card-format confirmation, SDK request/poll and completion dialogs |
| [fn_80119B30](artifacts/functions/fn_80119B30.s) / `0x80119B30` | `0x80119B94` | 100 | reset 0x10-byte menu state at 0x802D0C00 and card service state fields |
| [fn_80119B94](artifacts/functions/fn_80119B94.s) / `0x80119B94` | `0x80119F50` | 956 | construct selected game save data, title/comment/calendar metadata and icon/banner data |
| [fn_80119F50](artifacts/functions/fn_80119F50.s) / `0x80119F50` | `0x8011A03C` | 236 | refresh title and formatted calendar comment in card data buffer |
| [fn_8011A03C](artifacts/functions/fn_8011A03C.s) / `0x8011A03C` | `0x8011A15C` | 288 | serialize game options/progress fields into common save buffer |
| [fn_8011A15C](artifacts/functions/fn_8011A15C.s) / `0x8011A15C` | `0x8011A244` | 232 | copy current progress into persistent snapshot 0x802D8C20 and refresh checkpoint snapshot |
| [fn_8011A244](artifacts/functions/fn_8011A244.s) / `0x8011A244` | `0x8011A328` | 228 | copy current progress into checkpoint snapshot 0x802D8FD0 |
| [fn_8011A328](artifacts/functions/fn_8011A328.s) / `0x8011A328` | `0x8011A468` | 320 | restore persistent progress snapshot, reset collection state and initialize difficulty-dependent count +0xF2 (life-like) |
| [fn_8011A468](artifacts/functions/fn_8011A468.s) / `0x8011A468` | `0x8011A628` | 448 | restore checkpoint snapshot, reset player/collection state and conditionally request scene transition |
| [fn_8011A628](artifacts/functions/fn_8011A628.s) / `0x8011A628` | `0x8011A63C` | 20 | set two menu state bytes and reset selection/auxiliary byte |
| [fn_8011A63C](artifacts/functions/fn_8011A63C.s) / `0x8011A63C` | `0x8011A884` | 584 | build common save/load screen resource nodes |
| [fn_8011A884](artifacts/functions/fn_8011A884.s) / `0x8011A884` | `0x8011B2FC` | 2680 | render one save slot, calendar/date/time, character/difficulty/progression icons and selection styles |

## game/menu_widgets

Category `game_c`, confidence `high`, proposed factory readiness `True`.

| Function / inclusive start | Exclusive end | Bytes | Observed role / bounded interpretation |
| --- | --- | ---: | --- |
| [fn_8011B2FC](artifacts/functions/fn_8011B2FC.s) / `0x8011B2FC` | `0x8011B354` | 88 | remove non-null nodes from 15-entry widget group; exact 88-byte C |
| [fn_8011B354](artifacts/functions/fn_8011B354.s) / `0x8011B354` | `0x8011B394` | 64 | scale 15 optional widget nodes, factor 1.5 for resource 0x34C; exact 64-byte C |
| [fn_8011B394](artifacts/functions/fn_8011B394.s) / `0x8011B394` | `0x8011B53C` | 424 | animate a widget group with wave or coordinate-placement modes |
| [fn_8011B53C](artifacts/functions/fn_8011B53C.s) / `0x8011B53C` | `0x8011B5E0` | 164 | set widget color/alpha and visibility policy, including special resource cases |
| [fn_8011B5E0](artifacts/functions/fn_8011B5E0.s) / `0x8011B5E0` | `0x8011B688` | 168 | widget color/alpha policy plus draw-order halfword assignment |
| [fn_8011B688](artifacts/functions/fn_8011B688.s) / `0x8011B688` | `0x8011B87C` | 500 | create resource glyph nodes from text and eight-byte glyph metrics; advance internal coordinate cursor |
| [fn_8011B87C](artifacts/functions/fn_8011B87C.s) / `0x8011B87C` | `0x8011B8BC` | 64 | scan 45 eight-byte glyph records by character code |
| [fn_8011B8BC](artifacts/functions/fn_8011B8BC.s) / `0x8011B8BC` | `0x8011B954` | 152 | remove active ESP/UI pool entries matching signed tag +0xC9 |

## game/scr_scene

Category `game_c`, confidence `high`, proposed factory readiness `True`.

| Function / inclusive start | Exclusive end | Bytes | Observed role / bounded interpretation |
| --- | --- | ---: | --- |
| [fn_8011B954](artifacts/functions/fn_8011B954.s) / `0x8011B954` | `0x8011BCA8` | 852 | initialize stage SCR pool, relative scene data, route/camera auxiliaries and model workspace |
| [fn_8011BCA8](artifacts/functions/fn_8011BCA8.s) / `0x8011BCA8` | `0x8011C268` | 1472 | instantiate SCR records from 0x14-byte packed placements, resolve model/material resources and set +0x7B8 IDs |
| [fn_8011C268](artifacts/functions/fn_8011C268.s) / `0x8011C268` | `0x8011C75C` | 1268 | tick SCR pool, camera-facing transforms, opacity/distance policies and model updates |
| [fn_8011C75C](artifacts/functions/fn_8011C75C.s) / `0x8011C75C` | `0x8011C894` | 312 | context-dependent SCR flags and packed color-byte scaling; exact 312-byte C |

