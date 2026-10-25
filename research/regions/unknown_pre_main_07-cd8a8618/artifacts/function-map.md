# Complete function map

All roles and unit names are reconstructed observations/interpretations, not recovered symbol names. Ends are exclusive. Full instructions, data and call PCs remain in inventory.json.

## game/esp_effects_tail

| Function | Exclusive end | Bytes | Reconstructed role | Incoming direct sites | Static callback entries |
|---|---|---:|---|---:|---|
| fn_800CFE14 | 0x800D05D4 | 1984 | ESP type 41: multistage linked actor/effect creation, contact-height query, event/audio and cleanup | 0 | 0x80220F40[41] (0x80220FE4) |
| fn_800D05D4 | 0x800D06FC | 296 | Type-41 spatial/event helper: enumerate targets, distance test and stage-event requests | 2 | — |
| fn_800D06FC | 0x800D079C | 160 | ESP type 42: flags, general tick, clamped halfword timer and five-state array | 0 | 0x80220F40[42] (0x80220FE8) |
| fn_800D079C | 0x800D0A44 | 680 | Type-42 state: trigonometric position/scale trajectory and phase counters | 0 | 0x802211E4[1] (0x802211E8) |
| fn_800D0A44 | 0x800D0BEC | 424 | Type-42 initialization: animation/render flags, scalar setup and audio | 0 | 0x802211E4[0] (0x802211E4) |
| fn_800D0BEC | 0x800D0E18 | 556 | Type-42 state: trigonometric movement, scale/fade progression and release | 0 | 0x802211E4[2] (0x802211EC) |
| fn_800D0E18 | 0x800D1044 | 556 | Type-42 state: timed effect/audio/camera-shake and release | 0 | 0x802211E4[3] (0x802211F0) |
| fn_800D1044 | 0x800D12A8 | 612 | Type-42 state: randomized direction/motion/scalars and release | 0 | 0x802211E4[4] (0x802211F4) |
| fn_800D12A8 | 0x800D1690 | 1000 | ESP type 43: attached effect spawning, randomized children, context gates and fade/expansion | 0 | 0x80220F40[43] (0x80220FEC) |
| fn_800D1690 | 0x800D1760 | 208 | ESP type 44: general tick, context gate and trigonometric scalar update | 0 | 0x80220F40[44] (0x80220FF0) |
| fn_800D1760 | 0x800D1824 | 196 | ESP type 45: fixed substate dispatch, attachment lifetime and alpha/RGB/scale removal tests | 0 | 0x80220F40[45] (0x80220FF4) |
| fn_800D1824 | 0x800D1858 | 52 | Type-45 initialization: animation initializer, render flag and substate advance | 0 | 0x802211F8[0] (0x802211F8) |
| fn_800D1858 | 0x800D1B28 | 720 | Type-45 state: matrix/vector motion, frame-scaled fade, animation and linked actor action invalidation | 0 | 0x802211F8[1] (0x802211FC); 0x802211F8[2] (0x80221200) |
| fn_800D1B28 | 0x800D1B48 | 32 | ESP type 46: general effect-tick forwarding wrapper | 0 | 0x80220F40[46] (0x80220FF8) |
| fn_800D1B48 | 0x800D1BE4 | 156 | ESP type 47: removal/context gate and fixed four-state dispatch | 0 | 0x80220F40[47] (0x80220FFC) |
| fn_800D1BE4 | 0x800D1C18 | 52 | Type-47 initialization: animation initializer, render flag and substate advance | 0 | 0x80221204[0] (0x80221204) |
| fn_800D1C18 | 0x800D1CF8 | 224 | Type-47 state: vector motion, stage-coordinate adjustment and animation tick | 0 | 0x80221204[1] (0x80221208) |
| fn_800D1CF8 | 0x800D1E58 | 352 | Type-47 state: rotation-derived motion using matrix/vector services | 0 | 0x80221204[2] (0x8022120C) |
| fn_800D1E58 | 0x800D1F14 | 188 | Type-47 state: scalar/position arithmetic and stage-counter transitions | 0 | 0x80221204[3] (0x80221210) |
| fn_800D1F14 | 0x800D2410 | 1276 | ESP type 48: sixteen-position history, trigonometric RGB, attached particle emission and fade | 0 | 0x80220F40[48] (0x80221000) |
| fn_800D2410 | 0x800D24C4 | 180 | ESP type 50: removal flag, fixed substate array and color/threshold helper | 0 | 0x80220F40[50] (0x80221008) |
| fn_800D24C4 | 0x800D24F8 | 52 | Type-50 initialization: animation initializer, render flag and substate advance | 0 | 0x80221214[0] (0x80221214) |
| fn_800D24F8 | 0x800D27F0 | 760 | Type-50 state: frame-scaled vector motion, damping and animation progression | 0 | 0x80221214[1] (0x80221218) |
| fn_800D27F0 | 0x800D2B98 | 936 | Type-50 helper: subtype/state-selected color/alpha/scalar ramps | 1 | — |
| fn_800D2B98 | 0x800D2C80 | 232 | Type-50 state: rotation-derived vector movement | 0 | 0x80221214[2] (0x8022121C) |
| fn_800D2C80 | 0x800D2D2C | 172 | ESP type 51: static state dispatch and scalar/alpha removal checks | 0 | 0x80220F40[51] (0x8022100C) |
| fn_800D2D2C | 0x800D2D94 | 104 | Type-51 initialization: animation, subtype-specific render/scale parameters and state advance | 0 | 0x80221220[0] (0x80221220) |
| fn_800D2D94 | 0x800D2F38 | 420 | Type-51 state: context-dependent motion/fade, sequential animation IDs and release | 0 | 0x80221220[1] (0x80221224); 0x80221220[2] (0x80221228) |
| fn_800D2F38 | 0x800D2FE4 | 172 | ESP type 52: delayed visibility, height threshold, child emission and general tick | 0 | 0x80220F40[52] (0x80221010) |
| fn_800D2FE4 | 0x800D3120 | 316 | Create/configure a type-52 ESP from integer position and mixed integer/float parameters | 66 | — |
| fn_800D3120 | 0x800D31B8 | 152 | Type-52 child emission: offset Y, allocate effect 0x128/type 0x34 and configure flags/scalars | 1 | — |

## game/draw_order_queue

| Function | Exclusive end | Bytes | Reconstructed role | Incoming direct sites | Static callback entries |
|---|---|---:|---|---:|---|
| fn_800D31B8 | 0x800D3268 | 176 | View-depth ordering key: subtract eye, dot with view direction, near clamp, integer bucket and bounds | 8 | — |
| fn_800D3268 | 0x800D32AC | 68 | Insert a self-data/draw-callback node into the bounded depth bucket linked list | 4 | — |
| fn_800D32AC | 0x800D3440 | 404 | Select drawing passes and external render setup from game flags; consume ordered queue | 1 | — |
| fn_800D3440 | 0x800D3580 | 320 | Two-pass queue traversal with flag masks and explicitly installed draw callbacks | 9 | — |
| fn_800D3580 | 0x800D35EC | 108 | Reset 1,046 sentinel buckets and link them in descending order, ending at null | 2 | — |

## game/etask_stage_control

| Function | Exclusive end | Bytes | Reconstructed role | Incoming direct sites | Static callback entries |
|---|---|---:|---|---:|---|
| fn_800D35EC | 0x800D3634 | 72 | ETASK types 0..16: gate and fixed major-state dispatch | 0 | 0x80221254[0] (0x80221254); 0x80221254[1] (0x80221258); 0x80221254[2] (0x8022125C); 0x80221254[3] (0x80221260); 0x80221254[4] (0x80221264); 0x80221254[5] (0x80221268); 0x80221254[6] (0x8022126C); 0x80221254[7] (0x80221270); 0x80221254[8] (0x80221274); 0x80221254[9] (0x80221278); 0x80221254[10] (0x8022127C); 0x80221254[11] (0x80221280); 0x80221254[12] (0x80221284); 0x80221254[13] (0x80221288); 0x80221254[14] (0x8022128C); 0x80221254[15] (0x80221290); 0x80221254[16] (0x80221294) |
| fn_800D3634 | 0x800D395C | 808 | ETASK completion: progression/active bits, queue ordering, bound actor cleanup and counters | 1 | 0x8022122C[2] (0x80221234) |
| fn_800D395C | 0x800D3BBC | 608 | ETASK initialization: paired bound actors/contact descriptors, difficulty-indexed settings and active bit | 0 | 0x8022122C[0] (0x8022122C); 0x80221238[0] (0x80221238) |
| fn_800D3BBC | 0x800D3E98 | 732 | ETASK action phases: screen transition requests, status/counter effects and completion flags | 0 | 0x8022122C[1] (0x80221230) |
| fn_800D3E98 | 0x800D40CC | 564 | ETASK effect helper: construct screen effects selected by descriptor/status fields | 2 | — |
| fn_800D40CC | 0x800D430C | 576 | ETASK effect helper: position/scalar templates and status display effects | 2 | — |
| fn_800D430C | 0x800D4840 | 1332 | ETASK status counter: animated tens/ones ESP replacement, difficulty-selected target and completion | 1 | — |
| fn_800D4840 | 0x800D4948 | 264 | Map descriptor/type codes to display resource IDs (fixed switch, not decimal extraction) | 1 | — |
| fn_800D4948 | 0x800D4AE8 | 416 | Build task status ESPs using descriptor/resource mapping and position templates | 2 | — |
| fn_800D4AE8 | 0x800D4B30 | 72 | ETASK types 17..19: gate and alternate fixed major-state dispatch | 0 | 0x80221254[17] (0x80221298); 0x80221254[18] (0x8022129C); 0x80221254[19] (0x802212A0) |
| fn_800D4B30 | 0x800D4CCC | 412 | Alternate ETASK completion: inherited completion handling and linked actor/context updates | 0 | 0x80221238[2] (0x80221240) |
| fn_800D4CCC | 0x800D4F44 | 632 | Alternate task action phases: transition/effect requests, timed scalar path and completion display | 0 | 0x80221238[1] (0x8022123C) |
| fn_800D4F44 | 0x800D53EC | 1192 | Alternate ETASK status counter: phased screen-effect creation/replacement and value updates | 1 | — |
| fn_800D53EC | 0x800D5664 | 632 | Construct alternate task status/result screen effects and numeric parameters | 1 | — |
| fn_800D5664 | 0x800D569C | 56 | Inline special ETASK major dispatch through four-entry array | 1 | — |
| fn_800D569C | 0x800D5714 | 120 | Special ETASK init: compute criteria/rating state, set flags and advance major | 0 | 0x80221244[0] (0x80221244) |
| fn_800D5714 | 0x800D58F0 | 476 | Special ETASK action: wait for remaining tasks, request transition, display criteria/results and clear | 0 | 0x80221244[1] (0x80221248) |
| fn_800D58F0 | 0x800D59C8 | 216 | Special ETASK action: transition request, timed effect helper and reset | 0 | 0x80221244[2] (0x8022124C) |
| fn_800D59C8 | 0x800D5A94 | 204 | Special ETASK action: audio/transition request, effect helper and reset | 0 | 0x80221244[3] (0x80221250) |
| fn_800D5A94 | 0x800D5D38 | 676 | Special task display: template-driven ESP creation and layout/scalars | 1 | — |
| fn_800D5D38 | 0x800D5FC4 | 652 | Special task display variant: ESP layout with randomized scalar | 2 | — |
| fn_800D5FC4 | 0x800D61AC | 488 | ETASK pool update: 0x120 stride, type dispatch, trigger/progression activation and inline results task | 1 | — |
| fn_800D61AC | 0x800D6204 | 88 | Count active ETASK records using signed-short limit and signed-byte result | 3 | — |
| fn_800D6204 | 0x800D6264 | 96 | Find active ETASK with matching type; signed-short index and 0x120-byte stride | 3 | — |
| fn_800D6264 | 0x800D62E0 | 124 | Compact ETASK order indices above removed index; clamp decremented signed halfword | 1 | — |
| fn_800D62E0 | 0x800D640C | 300 | Initialize inline result/criteria state and stage result service | 1 | — |
| fn_800D640C | 0x800D67D8 | 972 | Compute three thresholded criteria, rounded aggregate grade, stage reward lookup and history | 1 | — |
| fn_800D67D8 | 0x800D6CE4 | 1292 | Build staged criteria/grade/reward ESP overlay; input/timer completion | 1 | — |
| fn_800D6CE4 | 0x800D6DDC | 248 | Create/configure a screen-space ESP with mixed integer/float input | 49 | — |
| fn_800D6DDC | 0x800D71D0 | 1012 | Create numeric screen display from decimal digits and resource/layout parameters | 6 | — |
| fn_800D71D0 | 0x800D73B8 | 488 | Create another numeric screen display using digit/layout/scale parameters | 3 | — |
| fn_800D73B8 | 0x800D741C | 100 | Adjust result criterion counter for input codes 0/7, set criterion flag and clamp counter to 0..30000 | 12 | — |
| fn_800D741C | 0x800D7464 | 72 | Increment run/task counter and current room/task history halfword | 1 | — |
| fn_800D7464 | 0x800D74AC | 72 | Snapshot player/task counters through external helpers into inline result state | 2 | — |
| fn_800D74AC | 0x800D74F0 | 68 | Reset 4-by-10 bytes of stage/task history to value five | 1 | — |
| fn_800D74F0 | 0x800D7520 | 48 | Game-mode-gated forwarding call to ETASK pool update | 1 | — |
| fn_800D7520 | 0x800D75D4 | 180 | Stage-indexed setup descriptors: reset relevant work, loop 0x4C records and register through external service | 1 | — |
| fn_800D75D4 | 0x800D7698 | 196 | Select matching active ETASK types for countdown/deactivation/completion transition | 47 | — |
| fn_800D7698 | 0x800D7704 | 108 | Query matching active/flagged ETASK countdown, otherwise minus one | 2 | — |
| fn_800D7704 | 0x800D79D8 | 724 | Spawn/configure temporary bound actor, contact template and helper allocation for stage task | 10 | — |
| fn_800D79D8 | 0x800D7A54 | 124 | Release linked bound-actor helper and the actor | 10 | — |
| fn_800D7A54 | 0x800D7E1C | 968 | Staged scene/task transition: audio readiness, screen ESP, timers/fade and context flag restoration | 9 | — |

## game/stage_lifecycle_support

| Function | Exclusive end | Bytes | Reconstructed role | Incoming direct sites | Static callback entries |
|---|---|---:|---|---:|---|
| fn_800D7E1C | 0x800D7F10 | 244 | Stage/room route-setup registry dispatch through static descriptor and second-level callback arrays | 1 | — |
| fn_800D7F10 | 0x800D7FA8 | 152 | Clear route sample flags, build samples, snapshot route and store handle | 0 | — |
| fn_800D7FA8 | 0x800D804C | 164 | Route setup variant: mark a selected waypoint, build and snapshot route | 0 | — |
| fn_800D804C | 0x800D8108 | 188 | Route setup variant: mark selected waypoints, build with explicit parameters and snapshot route | 0 | — |
| fn_800D8108 | 0x800D81CC | 196 | Allocate aligned route snapshot; copy 0x1C waypoint/0x10 sample arrays and flush cache | 3 | — |
| fn_800D81CC | 0x800D8224 | 88 | Restore route counts/pointers from a saved snapshot handle | 1 | — |
| fn_800D8224 | 0x800D8318 | 244 | Select actor cue category from actor kind/type and game character code | 2 | — |
| fn_800D8318 | 0x800D8414 | 252 | Play timed actor cue records: category lookup, two output channels, cursor and countdown | 2 | — |
| fn_800D8414 | 0x800D8464 | 80 | Advance/skip timed cue records by a requested tick count | 2 | — |
| fn_800D8464 | 0x800D84C0 | 92 | Bind two relative cue streams to actor control state and initialize output bytes | 118 | — |
| fn_800D84C0 | 0x800D8528 | 104 | Tick enabled actor cue channels through the cue player | 2 | — |
| fn_800D8528 | 0x800D8590 | 104 | Advance actor cue channels by one tick through skip helper | 4 | — |
| fn_800D8590 | 0x800D8618 | 136 | Enumerate actors and tick cue channels for eligible kinds | 1 | — |
| fn_800D8618 | 0x800D868C | 116 | Enumerate actors and clear cue state for eligible kinds | 1 | — |
| fn_800D868C | 0x800D88E4 | 600 | Persistent gameplay loop: input pause toggle, audio/overlay handling, phase update and frame service | 0 | — |
| fn_800D88E4 | 0x800D8B60 | 636 | Remap input button bits in five context input words under game/settings gates | 1 | — |
| fn_800D8B60 | 0x800D8B9C | 60 | Dispatch two gameplay phases using context byte +0xC1 and fixed function array | 1 | — |
| fn_800D8B9C | 0x800D8CF0 | 340 | Gameplay phase zero: reset task history, game/audio service setup, load stage and advance phase | 0 | 0x80223358[0] (0x80223358) |
| fn_800D8CF0 | 0x800D8D60 | 112 | Gameplay phase one: transition check, full frame update and partial-update helper | 0 | 0x80223358[1] (0x8022335C) |
| fn_800D8D60 | 0x800D9044 | 740 | Game frame orchestration: actor/ESP/event/contact/camera/audio/model updates and end-of-frame reset | 2 | — |
| fn_800D9044 | 0x800D907C | 56 | Partial frame update: selected scene/coordinate/effect/camera services | 1 | — |
| fn_800D907C | 0x800D90E8 | 108 | Enumerate actor group and run per-record pre-frame helper | 1 | — |
| fn_800D90E8 | 0x800D9234 | 332 | Enumerate actor group, clear response state, update model/scene work and selected actor transforms | 1 | — |
| fn_800D9234 | 0x800D9354 | 288 | Enumerate actor group, update frame fields/model transforms and game context gates | 1 | — |
| fn_800D9354 | 0x800D94E0 | 396 | Stage/room transition state and input/context gating | 1 | — |
| fn_800D94E0 | 0x800D9A08 | 1320 | Stage reset/load orchestration: retain/checkpoint state, clear pools, initialize subsystems, route and actors | 2 | — |
| fn_800D9A08 | 0x800D9AB4 | 172 | Stage transition/audio readiness gate, resource release and stage reload | 1 | — |
| fn_800D9AB4 | 0x800D9B70 | 188 | Conditional checkpoint/stage state reset and saved state transfer | 2 | — |
| fn_800D9B70 | 0x800D9CDC | 364 | Clear transient game context, player storage, allocated work pools and ESP active bitset | 2 | — |
| fn_800D9CDC | 0x800DA094 | 952 | Traverse active work pools and release actors, effects, models, parts and associated resources | 1 | — |
| fn_800DA094 | 0x800DA2FC | 616 | Allocate labeled MU/EM/OM/SCR/ESP/PRIM/LIGHT/COLLISION/SCE/PARTS/MODEL/MEMORY/ETASK/TEXOBJ work | 1 | — |
| fn_800DA2FC | 0x800DA38C | 144 | Copy stage scalar table and select initial context +0xB8 value | 2 | — |
| fn_800DA38C | 0x800DA3EC | 96 | Game-mode-gated timer updates and saturated stage elapsed-frame count | 1 | — |

## game/contact_collision_service

| Function | Exclusive end | Bytes | Reconstructed role | Incoming direct sites | Static callback entries |
|---|---|---:|---|---:|---|
| fn_800DA3EC | 0x800DAB60 | 1908 | Main actor/contact collision update: snapshots, pair tests, floor/ceiling/attached-shape queries and ESP contacts | 1 | — |
| fn_800DAB60 | 0x800DABA4 | 68 | Post-contact stage: collision bounds, player and linked transform adjustment helpers | 1 | — |
| fn_800DABA4 | 0x800DAD44 | 416 | Per-frame dynamic contact/player position adjustments and vertical geometry query | 1 | — |
| fn_800DAD44 | 0x800DADDC | 152 | Query player contact pool and vertical geometry using shared player state | 1 | — |
| fn_800DADDC | 0x800DAF24 | 328 | Route/camera-coordinate contact adjustment with distance and coordinate services | 4 | — |
| fn_800DAF24 | 0x800DB128 | 516 | Player/world contact adjustment, transforms and horizontal/vertical geometry queries | 1 | — |
| fn_800DB128 | 0x800DB468 | 832 | Actor/player contact result handling, position update and selected context/response fields | 1 | — |
| fn_800DB468 | 0x800DB65C | 500 | Build linked-part matrix/vector contact query from actor geometry | 1 | — |
| fn_800DB65C | 0x800DB794 | 312 | Contact geometry helper: select contact pool and construct transformed bounds/normal parameters | 1 | — |
| fn_800DB794 | 0x800DBCE8 | 1364 | Dynamic actor-pair contact tests: pool selection, geometry checks, response records and result helper | 1 | — |
| fn_800DBCE8 | 0x800DBE2C | 324 | Geometric pair helper: contact/actor shape checks and conditional response updates | 2 | — |
| fn_800DBE2C | 0x800DC4DC | 1712 | Swept horizontal/triangle contact query over 0x54 collision records and 0x48 triangles; nearest result | 4 | — |
| fn_800DC4DC | 0x800DC5D8 | 252 | Build swept contact broad bounds from vectors, extent and distance | 3 | — |
| fn_800DC5D8 | 0x800DCA78 | 1184 | Vertical/floor collision geometry query over game collision records and triangles | 7 | — |
| fn_800DCA78 | 0x800DCE58 | 992 | Opposite vertical/ceiling collision geometry query with masks and output fields | 3 | — |
| fn_800DCE58 | 0x800DCFA8 | 336 | Temporary shape/contact descriptor and swept geometry query | 1 | — |
| fn_800DCFA8 | 0x800DD14C | 420 | Transform attached contact shape and run horizontal swept geometry query | 1 | — |
| fn_800DD14C | 0x800DD228 | 220 | Transform attached contact shape and run vertical collision query | 5 | — |
| fn_800DD228 | 0x800DD43C | 532 | Actor contact/position response: normal, route-coordinate adjustment and model propagation | 2 | — |
| fn_800DD43C | 0x800DD4C4 | 136 | Toggle double-buffered contact bank and clear two 0x60-byte contact pools | 1 | — |
| fn_800DD4C4 | 0x800DD4F4 | 48 | Reset actor contact-response storage through external clear routine | 110 | — |
| fn_800DD4F4 | 0x800DD574 | 128 | Transform active contacts' local positions into world positions | 2 | — |
| fn_800DD574 | 0x800DD5F8 | 132 | Copy active contacts' current world positions to previous positions | 1 | — |
| fn_800DD5F8 | 0x800DD838 | 576 | Find/choose contact slot and import shape descriptor/scalars/flags into a 0x60 record | 2 | — |
| fn_800DD838 | 0x800DD9A0 | 360 | Create contact record from explicit descriptor and transform/attachment parameters | 5 | — |
| fn_800DD9A0 | 0x800DDA94 | 244 | Choose pool, create actor contact, bind attachment matrix, transform and initialize previous position | 593 | — |
| fn_800DDA94 | 0x800DDAF0 | 92 | Convenience wrapper to create actor contact from template/explicit fields | 37 | — |
| fn_800DDAF0 | 0x800DDB4C | 92 | Convenience wrapper around player/contact reference-position reset | 4 | — |
| fn_800DDB4C | 0x800DDBAC | 96 | Reset selected actor-relative vector/state through shared player and external state helper | 2 | — |
| fn_800DDBAC | 0x800DDCC4 | 280 | Select global/actor/linked contact pool and capacity; missing linked storage returns one | 29 | — |
| fn_800DDCC4 | 0x800DDD14 | 80 | Distance/extent test for contact geometry input | 1 | — |
| fn_800DDD14 | 0x800DDE20 | 268 | Point/segment geometry helper with distance, normalization and scaling | 1 | — |
| fn_800DDE20 | 0x800DE3A8 | 1416 | Swept finite-radius segment versus triangle: Y slab clipping, projected edges and intersection output | 1 | — |
| fn_800DE3A8 | 0x800DE4D4 | 300 | Matrix/vector contact helper constructing transformed coordinates and normalized/scaled direction | 2 | — |
| fn_800DE4D4 | 0x800DE5C4 | 240 | Matrix/vector contact helper constructing transformed points and normalized direction | 1 | — |
| fn_800DE5C4 | 0x800DE66C | 168 | Rotation-matrix construction and transformed contact geometry helper | 8 | — |
| fn_800DE66C | 0x800DE9A4 | 824 | Point/triangle geometric predicate using distance and normalized directions | 1 | — |
| fn_800DE9A4 | 0x800DEA40 | 156 | Wrapper selecting fixed geometry parameters for point/triangle predicate | 2 | — |
| fn_800DEA40 | 0x800DEAA8 | 104 | Triangle/segment intersection wrapper combining plane and bounded intersection tests | 3 | — |
| fn_800DEAA8 | 0x800DEB10 | 104 | Compute triangle plane and test segment intersection | 10 | — |
| fn_800DEB10 | 0x800DEC64 | 340 | Plane/segment intersection and scalar bounds helper | 2 | — |
| fn_800DEC64 | 0x800DECF8 | 148 | Projected edge/intersection scalar classification helper | 1 | — |
| fn_800DECF8 | 0x800DEFE4 | 748 | Finite-radius edge/segment contact: projected distances, endpoints and intersection selection | 1 | — |
| fn_800DEFE4 | 0x800DF13C | 344 | Projected point/line distance and scalar output helper | 4 | — |
| fn_800DF13C | 0x800DF1AC | 112 | Compute normalized triangle normal from vector differences and cross product | 4 | — |
| fn_800DF1AC | 0x800DF310 | 356 | Projected triangle membership/bounds computation with epsilon handling | 2 | — |
| fn_800DF310 | 0x800DF370 | 96 | Signed triangle-plane distance via normal and dot product | 4 | — |
| fn_800DF370 | 0x800DF3D0 | 96 | Triangle-normal dot product against segment direction | 1 | — |
| fn_800DF3D0 | 0x800DF594 | 452 | Triangle/point side tests using cross/dot products | 1 | — |
| fn_800DF594 | 0x800DF608 | 116 | Projected segment-side predicate using line/dot helpers | 1 | — |
| fn_800DF608 | 0x800DF83C | 564 | Bounded plane/segment intersection and triangle membership helper | 1 | — |
| fn_800DF83C | 0x800DF928 | 236 | Collision-linked geometry/resource operation using external parts/model services | 8 | — |
| fn_800DF928 | 0x800DFDBC | 1172 | Update active collision record geometry/transforms and broad bounds | 5 | — |
| fn_800DFDBC | 0x800DFE40 | 132 | Query active contact's transformed world Y plus extent Y, otherwise zero | 2 | — |
| fn_800DFE40 | 0x800DFFE0 | 416 | Sample up to 32 contacts at 40-unit steps along a segment; template flags and contact registration | 2 | — |
| fn_800DFFE0 | 0x800E0178 | 408 | Configure chain/linked-part constraints using length, target vectors, transforms and axis/sign flags | 2 | — |

