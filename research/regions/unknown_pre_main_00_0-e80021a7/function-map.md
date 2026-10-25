# Complete function map

All 149 function extents are observed and checked against the linked DOL. Responsibilities and suggested unit names are reconstructed. No canonical symbol names change. End addresses are exclusive. A state/action index is an observed table position; animation/effect labels remain behavioral interpretations.

| Original function / start | Exclusive end | Bytes | Proposed unit | Observed behavior / reconstructed responsibility |
|---|---|---:|---|---|
| `fn_80003480` | `0x800034A4` | 36 | `game/camera_and_stage_coordinates` | Reset camera parameters through the default and additive-offset reset helpers. |
| `fn_800034A4` | `0x80003568` | 196 | `game/camera_and_stage_coordinates` | Initialize camera parameter floats at context +0x1AF4..0x1C68 and clear camera flags. |
| `fn_80003568` | `0x800035B0` | 72 | `game/camera_and_stage_coordinates` | Zero additive camera offsets +0x1BA4..0x1BCC and clear their enable bit. |
| `fn_800035B0` | `0x8000365C` | 172 | `game/camera_and_stage_coordinates` | Initialize camera mode/target to actor record 0x802C6280, then construct a view. |
| `fn_8000365C` | `0x800036B8` | 92 | `game/camera_and_stage_coordinates` | Clear and attach a camera sequence block at context +0x1CA0. |
| `fn_800036B8` | `0x800036DC` | 36 | `game/camera_and_stage_coordinates` | Set camera sequence mode byte and shared interpolation scales, clearing an enable bit. |
| `fn_800036DC` | `0x800036E8` | 12 | `game/camera_and_stage_coordinates` | Set the active camera sequence cursor at context +0x1CA4. |
| `fn_800036E8` | `0x800037B4` | 204 | `game/camera_and_stage_coordinates` | Step a 0x20-byte camera frame after a 0x10-byte clip header; set eye/target, convert degrees to radians, advance/stop the sequence. |
| `fn_800037B4` | `0x800037C8` | 20 | `game/camera_and_stage_coordinates` | Return whether camera sequence flags at +0x1CA0 are zero. |
| `fn_800037C8` | `0x800037D8` | 16 | `game/camera_and_stage_coordinates` | Stop the camera sequence by clearing its flags. |
| `fn_800037D8` | `0x80003B90` | 952 | `game/camera_and_stage_coordinates` | Select camera tracking parameters from context flags, camera mode and target/player position. |
| `fn_80003B90` | `0x80003BD4` | 68 | `game/camera_and_stage_coordinates` | Reset camera smoothing/history arrays and their counter at +0x1C54. |
| `fn_80003BD4` | `0x80003FEC` | 1048 | `game/camera_and_stage_coordinates` | Apply camera constraint/parameter records at context +0x1DE4 using target position and stage flags. |
| `fn_80003FEC` | `0x800041B8` | 460 | `game/camera_and_stage_coordinates` | Update camera, construct perspective projection, rotate the up vector, apply shake and build the look-at matrix. |
| `fn_800041B8` | `0x80004214` | 92 | `game/camera_and_stage_coordinates` | Add shake offsets to eye/target and call the external look-at matrix routine. |
| `fn_80004214` | `0x80004FF8` | 3556 | `game/camera_and_stage_coordinates` | Main camera update: mode transitions, parameter mixing, stage-coordinate target transform and damped eye/target tracking. |
| `fn_80004FF8` | `0x80005078` | 128 | `game/camera_and_stage_coordinates` | Configure a camera position and related target/angle/distance parameters; enable override flags. |
| `fn_80005078` | `0x800050EC` | 116 | `game/camera_and_stage_coordinates` | Configure camera eye/target vectors and interpolation defaults; enable override flags. |
| `fn_800050EC` | `0x80005108` | 28 | `game/camera_and_stage_coordinates` | Set the three camera mode bytes at context +0x1BF6..0x1BF8. |
| `fn_80005108` | `0x80005378` | 624 | `game/camera_and_stage_coordinates` | Select camera presets and mode transitions from integer modes and player/stage state. |
| `fn_80005378` | `0x80005490` | 280 | `game/camera_and_stage_coordinates` | Allocate one of four 0x44-byte camera shake records, snapshotting eye/target vectors and timing/amplitude fields. |
| `fn_80005490` | `0x800054D8` | 72 | `game/camera_and_stage_coordinates` | Clear one camera shake record after unsigned 0..3 index validation. |
| `fn_800054D8` | `0x80005530` | 88 | `game/camera_and_stage_coordinates` | Clear all four camera shake records using a signed-short induction variable. |
| `fn_80005530` | `0x8000583C` | 780 | `game/camera_and_stage_coordinates` | Choose an active shake record, advance/fold its timing, randomize displacement and produce camera eye/target offsets. |
| `fn_8000583C` | `0x800058E8` | 172 | `game/camera_and_stage_coordinates` | Allocate a game object, set flags/float payload and initialize its vector at +0x20; helper adjacent to camera services. |
| `fn_800058E8` | `0x800059C8` | 224 | `game/camera_and_stage_coordinates` | Compare camera/target direction against a supplied vector through projection, normalization and a dot product. |
| `fn_800059C8` | `0x80005C8C` | 708 | `game/camera_and_stage_coordinates` | Damped vector tracking with separate horizontal/vertical modes, speed limiting and an orientation correction. |
| `fn_80005C8C` | `0x80005DB0` | 292 | `game/camera_and_stage_coordinates` | Recover camera distance and angle parameters from current eye/target and the actor yaw. |
| `fn_80005DB0` | `0x80005E84` | 212 | `game/camera_and_stage_coordinates` | Apply stage-coordinate conversion to selected actor-like objects and enabled 0x388-byte records. |
| `fn_80005E84` | `0x80006260` | 988 | `game/camera_and_stage_coordinates` | Transform an actor-like object's stage-relative position/orientation using the shared route-coordinate helpers. |
| `fn_80006260` | `0x800067D0` | 1392 | `game/camera_and_stage_coordinates` | Transform an enabled 0x388-byte stage record using the same route-coordinate helpers. |
| `fn_800067D0` | `0x80006A60` | 656 | `game/camera_and_stage_coordinates` | Convert stage-relative position/rotation and optional offsets into world vectors; optional output pointers. |
| `fn_80006A60` | `0x80006D98` | 824 | `game/camera_and_stage_coordinates` | Interpolate route samples from context +0xC90, normalize periodic coordinates, and derive position/orientation bases. |
| `fn_80006D98` | `0x80006DD8` | 64 | `game/camera_and_stage_coordinates` | Set camera attenuation at +0x1BCC from absolute target-coordinate distance, threshold and scale. |
| `fn_80006DD8` | `0x80007034` | 604 | `game/camera_and_stage_coordinates` | Generate selected route sample sequence, set wrap flag and accumulate its total length into +0xC9C. |
| `fn_80007034` | `0x80007464` | 1072 | `game/camera_and_stage_coordinates` | Generate two route sample sequences with shared interpolation and accumulated route length. |
| `fn_80007464` | `0x80007738` | 724 | `game/camera_and_stage_coordinates` | Interpolate route sample points from neighboring waypoint vectors and sampling counts. |
| `fn_80007738` | `0x8000783C` | 260 | `game/camera_and_stage_coordinates` | Wrap player and selected stage-actor position/paired vectors on periodic stages. |
| `fn_8000783C` | `0x800078C0` | 132 | `game/camera_and_stage_coordinates` | Wrap a vector and optional paired vector into the shared stage period in Z. |
| `fn_800078C0` | `0x80007970` | 176 | `game/camera_and_stage_coordinates` | Move position/paired Z values into the periodic interval nearest the player stage coordinate. |
| `fn_80007970` | `0x80007A40` | 208 | `game/camera_and_stage_coordinates` | Return a periodic signed coordinate difference, with bounded correction loops. |
| `fn_80007A40` | `0x80007A84` | 68 | `game/save_card_service` | Set card operation code 2, run its stepper, and reset substate bytes on completion. |
| `fn_80007A84` | `0x80007AC8` | 68 | `game/save_card_service` | Set card operation code 1, run its stepper, and reset substate bytes on completion. |
| `fn_80007AC8` | `0x80007B0C` | 68 | `game/save_card_service` | Set card operation code 3, run its stepper, and reset substate bytes on completion. |
| `fn_80007B0C` | `0x80007FB8` | 1196 | `game/save_card_service` | Card operation state machine: mount/check/open/create/read/write/status, validate save data and map errors. |
| `fn_80007FB8` | `0x80007FE8` | 48 | `game/save_card_service` | Normalize card result codes -3/-2/-1 while preserving other errors. |
| `fn_80007FE8` | `0x80008058` | 112 | `game/save_card_service` | Set application card-status fields in the 0x6C-byte block and store its cache lines. |
| `fn_80008058` | `0x800081F4` | 412 | `game/save_card_service` | Initialize save common block and ten 0x400-byte slots, checksums and shadow copies; set save magic 0x19711019. |
| `fn_800081F4` | `0x80008264` | 112 | `game/save_card_service` | Dispatch global card state callback table 0x8020E4A0 using the current state byte. |
| `fn_80008264` | `0x80008278` | 20 | `game/save_card_service` | Set the card state and substate bytes. |
| `fn_80008278` | `0x8000831C` | 164 | `game/save_card_service` | Card initial state: retry/poll, set shared buffers and choose the next mode. |
| `fn_8000831C` | `0x80008360` | 68 | `game/save_card_service` | Initialize the second card slot/state path. |
| `fn_80008360` | `0x800086A4` | 836 | `game/save_card_service` | Interactive card operation stepper: mount/check/open/read, recover shadow data and apply loaded game options. |
| `fn_800086A4` | `0x800086F0` | 76 | `game/save_card_service` | Unmount both card slots and reset selected-slot/system flags. |
| `fn_800086F0` | `0x80008820` | 304 | `game/save_card_service` | Card error/choice state: display dialog, process input and choose a subsequent state. |
| `fn_80008820` | `0x80008980` | 352 | `game/save_card_service` | Two-stage card error/confirmation dialog and state transition handler. |
| `fn_80008980` | `0x80008AAC` | 300 | `game/save_card_service` | Card error acknowledgement with sound/input handling and subsequent state selection. |
| `fn_80008AAC` | `0x80008B30` | 132 | `game/save_card_service` | Route card availability checks and a dialog result into states 4 or 0. |
| `fn_80008B30` | `0x80008C38` | 264 | `game/save_card_service` | Select card error dialog/slot state from availability and result codes. |
| `fn_80008C38` | `0x80008D30` | 248 | `game/save_card_service` | Display terminal card error state and route back to retry/reset states. |
| `fn_80008D30` | `0x80008E1C` | 236 | `game/save_card_service` | Delete application save or format a card, poll completion and map results into states. |
| `fn_80008E1C` | `0x80008F38` | 284 | `game/save_card_service` | Validate common save checksum and recover the 0x400-byte block from its shadow; print backup diagnostic. |
| `fn_80008F38` | `0x80009050` | 280 | `game/save_card_service` | Validate one save slot and recover its 0x400-byte shadow; print indexed backup diagnostic. |
| `fn_80009050` | `0x80009080` | 48 | `game/save_card_service` | Check status-block sentinel fields at +0x30/+0x38. |
| `fn_80009080` | `0x800090C0` | 64 | `game/save_card_service` | XOR checksum of size/4 words with game seed 0x20030528. |
| `fn_800090C0` | `0x80009194` | 212 | `game/save_card_service` | Map CARD and application-specific errors to global dialog/state codes. |
| `fn_80009194` | `0x800091D4` | 64 | `game/save_card_service` | Set and clear the 0x6C-byte global card context, then initialize the external CARD subsystem. |
| `fn_800091D4` | `0x800092BC` | 232 | `game/save_card_service` | Probe both card channels and record availability, memory size and sector-size compatibility. |
| `fn_800092BC` | `0x80009314` | 88 | `game/save_card_service` | Draw/poll a card progress prompt and advance its frame counter. |
| `fn_80009314` | `0x80009384` | 112 | `game/save_card_service` | Create a card UI sprite/effect at supplied coordinates and adjust its flags for nonzero X. |
| `fn_80009384` | `0x80009728` | 932 | `game/save_card_service` | Build card dialog resources from 0x10-byte records, current slot and game selection fields. |
| `fn_80009728` | `0x80009A7C` | 852 | `game/save_card_service` | Handle card dialog prompts, controller confirmation/cancel/navigation, sounds and return selection status. |
| `fn_80009A7C` | `0x80009AB4` | 56 | `game/save_card_service` | Create a fixed card UI resource (ID 0x3F4) through the shared UI helper. |
| `fn_80009AB4` | `0x80009B30` | 124 | `game/primitive_and_overlay_render` | Initialize primitive descriptor type 0, two vectors, colors/width and attachment parameters. |
| `fn_80009B30` | `0x80009BF4` | 196 | `game/primitive_and_overlay_render` | Initialize primitive descriptor type 2 with four vector slots, colors and attachment parameters. |
| `fn_80009BF4` | `0x80009CB8` | 196 | `game/primitive_and_overlay_render` | Initialize primitive descriptor type 3 with four vector slots, colors and attachment parameters. |
| `fn_80009CB8` | `0x80009F60` | 680 | `game/primitive_and_overlay_render` | Render a camera-facing line/ribbon as four computed colored vertices with a configured GX pipeline. |
| `fn_80009F60` | `0x8000A090` | 304 | `game/primitive_and_overlay_render` | Render a colored three-vertex primitive, optionally selecting a blend state. |
| `fn_8000A090` | `0x8000A1E0` | 336 | `game/primitive_and_overlay_render` | Render a colored four-vertex primitive, optionally selecting a blend state. |
| `fn_8000A1E0` | `0x8000A3F0` | 528 | `game/primitive_and_overlay_render` | Render a four-vertex overlay/screen-space primitive after orthographic pipeline setup. |
| `fn_8000A3F0` | `0x8000A54C` | 348 | `game/primitive_and_overlay_render` | Set game projection, color/blend state, model transforms, view concatenation and GX position matrix. |
| `fn_8000A54C` | `0x8000A76C` | 544 | `game/primitive_and_overlay_render` | Set viewport/scissor and orthographic projection, color/blend state and overlay vertex pipeline. |
| `fn_8000A76C` | `0x8000A7F0` | 132 | `game/primitive_and_overlay_render` | Draw a fixed 512-by-448 colored overlay using signed-short FIFO coordinates. |
| `fn_8000A7F0` | `0x8000A898` | 168 | `game/primitive_and_overlay_render` | Draw the fixed overlay while temporarily disabling and then restoring depth-related GX settings. |
| `fn_8000A898` | `0x8000A8D8` | 64 | `game/disc_loader_and_loading_display` | Initialize disc/file and font-display services, then print the FST address. |
| `fn_8000A8D8` | `0x8000A99C` | 196 | `game/disc_loader_and_loading_display` | Clear file-loader control, request, completion and staging buffers. |
| `fn_8000A99C` | `0x8000AC3C` | 672 | `game/disc_loader_and_loading_display` | Route file-load flags; queue MRAM/ARAM requests, optionally wait while rendering loading presentation, and align returned sizes. |
| `fn_8000AC3C` | `0x8000AC70` | 52 | `game/disc_loader_and_loading_display` | Wrap file loading with one synchronous/asynchronous flag family (0x101/1). |
| `fn_8000AC70` | `0x8000ACA4` | 52 | `game/disc_loader_and_loading_display` | Wrap file loading with a second transfer flag family (0x4101/0x4001). |
| `fn_8000ACA4` | `0x8000ACF8` | 84 | `game/disc_loader_and_loading_display` | Wrap file loading with the 0x8101/0x8001 flag family and save an extra loader parameter. |
| `fn_8000ACF8` | `0x8000AD08` | 16 | `game/disc_loader_and_loading_display` | Read a loader control/status field from the shared control block. |
| `fn_8000AD08` | `0x8000AD18` | 16 | `game/disc_loader_and_loading_display` | Read the saved extra loader parameter at control block +0x10. |
| `fn_8000AD18` | `0x8000AD88` | 112 | `game/disc_loader_and_loading_display` | Copy a read chunk to main RAM, advance completion byte count and flush destination cache lines. |
| `fn_8000AD88` | `0x8000ADC4` | 60 | `game/disc_loader_and_loading_display` | ARAM completion callback: clear pending flag and advance transfer count from request +0x18. |
| `fn_8000ADC4` | `0x8000AE3C` | 120 | `game/disc_loader_and_loading_display` | Start an aligned asynchronous ARAM transfer with the application completion callback. |
| `fn_8000AE3C` | `0x8000AE90` | 84 | `game/disc_loader_and_loading_display` | DVD completion callback: clear pending flag and map cancellation/error/short-read results to request flags. |
| `fn_8000AE90` | `0x8000B110` | 640 | `game/disc_loader_and_loading_display` | Request stage 0: open DVD entry, read/interpret an initial header and initialize destination/remaining-length state. |
| `fn_8000B110` | `0x8000B350` | 576 | `game/disc_loader_and_loading_display` | Request stage 1: read aligned chunks into 0x805C8000, dispatch main-RAM/ARAM transfer backend and advance progress. |
| `fn_8000B350` | `0x8000B3CC` | 124 | `game/disc_loader_and_loading_display` | Request stage 2: close DVD entry and set completion/error status for the request slot. |
| `fn_8000B3CC` | `0x8000B460` | 148 | `game/disc_loader_and_loading_display` | Drive static request-stage callbacks until the active request is complete, then clear active state. |
| `fn_8000B460` | `0x8000B4BC` | 92 | `game/disc_loader_and_loading_display` | Resolve a file path/entry and query size using separate DVD open/close services. |
| `fn_8000B4BC` | `0x8000B5AC` | 240 | `game/disc_loader_and_loading_display` | Allocate and queue a prioritized load request, with file lookup and rendering-filter diagnostic/reset behavior. |
| `fn_8000B5AC` | `0x8000B650` | 164 | `game/disc_loader_and_loading_display` | Insert a request in priority order into the doubly linked pending list. |
| `fn_8000B650` | `0x8000B6AC` | 92 | `game/disc_loader_and_loading_display` | Start a queued loader job via the game scheduler and poll disc errors. |
| `fn_8000B6AC` | `0x8000B6C4` | 24 | `game/disc_loader_and_loading_display` | DVD cancellation callback: decrement the loader's outstanding-cancel counter. |
| `fn_8000B6C4` | `0x8000B780` | 188 | `game/disc_loader_and_loading_display` | Cancel pending and active transfers, mark completion slots and wait for asynchronous cancellation. |
| `fn_8000B780` | `0x8000B844` | 196 | `game/disc_loader_and_loading_display` | Allocate and clear a 0x94-byte request record and its rotating 0x10-byte completion slot. |
| `fn_8000B844` | `0x8000B8B8` | 116 | `game/disc_loader_and_loading_display` | Return completion/error/pending status and optionally copy three completion fields. |
| `fn_8000B8B8` | `0x8000BA48` | 400 | `game/disc_loader_and_loading_display` | Poll DVD drive state, suspend game/audio presentation as needed and draw a translated disc-error message. |
| `fn_8000BA48` | `0x8000BD5C` | 788 | `game/disc_loader_and_loading_display` | Update staged loading presentation with game effects, random movement and timing state. |
| `fn_8000BD5C` | `0x8000BE1C` | 192 | `game/disc_loader_and_loading_display` | Wait/advance loading presentation, reset it and snapshot current stage IDs. |
| `fn_8000BE1C` | `0x8000BF14` | 248 | `game/disc_loader_and_loading_display` | Match 43 five-byte stage-transition records and select loading-presentation mode. |
| `fn_8000BF14` | `0x8000BF5C` | 72 | `game/disc_loader_and_loading_display` | Reset loading-presentation state and the previous-stage snapshot bytes. |
| `fn_8000BF5C` | `0x8000C078` | 284 | `game/disc_loader_and_loading_display` | Configure orthographic GX drawing state for the disc-error display. |
| `fn_8000C078` | `0x8000C14C` | 212 | `game/disc_loader_and_loading_display` | Initialize ROM-font support and cache glyph textures/metrics for 13 predefined message-line records. |
| `fn_8000C14C` | `0x8000C1A8` | 92 | `game/disc_loader_and_loading_display` | Clear one 0x120-byte glyph image, invoke the separate SDK glyph rasterizer and return the advanced source-text pointer. |
| `fn_8000C1A8` | `0x8000C398` | 496 | `game/disc_loader_and_loading_display` | Draw a selected disc-error message by iterating cached glyphs and sending textured quads to the GX FIFO. |
| `fn_8000C398` | `0x8000C4E0` | 328 | `game/disc_loader_and_loading_display` | Bind/configure one glyph texture and its GX texture/vertex pipeline. |
| `fn_8000C4E0` | `0x8000C8E4` | 1028 | `game/actor_common_actions_front` | Shared actor update: camera/time context, seven-way major-state dispatch, effect references and contact/hitbox setup. |
| `fn_8000C8E4` | `0x8000CEC4` | 1504 | `game/actor_common_actions_front` | Shared actor contact/damage handling: snapshot state, inspect contact/health flags and choose action/reaction transitions. |
| `fn_8000CEC4` | `0x8000D55C` | 1688 | `game/actor_common_actions_front` | Major state 0: initialize actor-kind-specific health, scale, hitboxes, animation, flags and initial action. |
| `fn_8000D55C` | `0x8000D71C` | 448 | `game/actor_common_actions_front` | Major state 1 wrapper: shared checks/cleanup, kind-dependent action remaps and 49-entry action dispatch. |
| `fn_8000D71C` | `0x8000DD44` | 1576 | `game/actor_common_actions_front` | Common action 0: staged animation, player-facing/movement decisions and terrain/state transitions. |
| `fn_8000DD44` | `0x8000DE04` | 192 | `game/actor_common_actions_front` | Shared vector/spatial predicate used by multiple common action handlers. |
| `fn_8000DE04` | `0x8000EA0C` | 3080 | `game/actor_common_actions_front` | Common action 2: six-stage animation/motion/attack sequence, projectile/effect creation, collision windows and cleanup. |
| `fn_8000EA0C` | `0x8000EFD8` | 1484 | `game/actor_common_actions_front` | Common action 3: staged animations 0x0D/0x12/0x13/0x14, movement/hit processing and action selection. |
| `fn_8000EFD8` | `0x8000F3E0` | 1032 | `game/actor_common_actions_front` | Common action 4: staged animations, movement, sound/contact setup and transition to major/action 1/1. |
| `fn_8000F3E0` | `0x8000F5C8` | 488 | `game/actor_common_actions_front` | Common action 5: animation/movement stage with completion-driven return to common actions. |
| `fn_8000F5C8` | `0x8000F6AC` | 228 | `game/actor_common_actions_front` | Common action 6: animation 0x27 and completion branches to actions 0x1E/1/7. |
| `fn_8000F6AC` | `0x8000F8C4` | 536 | `game/actor_common_actions_front` | Common action 7: animation 0x2B, effect/contact cleanup, sound and return to action 1. |
| `fn_8000F8C4` | `0x8000FA10` | 332 | `game/actor_common_actions_front` | Common action 8: staged animation 4 and return to action 1. |
| `fn_8000FA10` | `0x8000FEE0` | 1232 | `game/actor_common_actions_front` | Common action 9: actor-kind-dependent animation and interpolation/movement stages. |
| `fn_8000FEE0` | `0x800101AC` | 716 | `game/actor_common_actions_front` | Common action 10: animation 7, movement/facing and action selection. |
| `fn_800101AC` | `0x800105C0` | 1044 | `game/actor_common_actions_front` | Common action 11: staged animations 2/3, float interpolation and movement/cleanup transitions. |
| `fn_800105C0` | `0x80010B38` | 1400 | `game/actor_common_actions_front` | Common action 20: kind-dependent animation/movement sequence with sounds and actor-flag restoration. |
| `fn_80010B38` | `0x80010F30` | 1016 | `game/actor_common_actions_front` | Common action 21: kind-dependent staged animation and float interpolation/movement. |
| `fn_80010F30` | `0x8001108C` | 348 | `game/actor_common_actions_front` | Common action 22: animations 0x3B/0x3C, completion checks and return to action 3. |
| `fn_8001108C` | `0x80011488` | 1020 | `game/actor_common_actions_front` | Common action 23: animations 9/10/11, movement, sound and several common action transitions. |
| `fn_80011488` | `0x80011524` | 156 | `game/actor_common_actions_front` | Common action 24: start kind-dependent animation 0x44 or 8, increment substage and tick animation. |
| `fn_80011524` | `0x8001171C` | 504 | `game/actor_common_actions_front` | Common action 25: animation 0x40, linked-object setup, facing/movement and completion transition. |
| `fn_8001171C` | `0x80011DC0` | 1700 | `game/actor_common_actions_front` | Common action 26: multi-stage animations 0x41/0x42, linked effect 0x123, oscillatory motion and cleanup. |
| `fn_80011DC0` | `0x800123FC` | 1596 | `game/actor_common_actions_front` | Common action 39: long staged animation/movement sequence with acceleration, sound and landing/state transitions. |
| `fn_800123FC` | `0x80012538` | 316 | `game/actor_common_actions_front` | Major state 2: restore reaction flags, dispatch common reaction table and decrement/reset a timer. |
| `fn_80012538` | `0x80012724` | 492 | `game/actor_common_actions_front` | Shared reaction setup: sounds, counter 1800/3600 and attached effect ID 0x105 at selected model locations. |
| `fn_80012724` | `0x800127A4` | 128 | `game/actor_common_actions_front` | Shared cleanup: clear +0x7A8 bit 0x200/counter/sound handle; write 0.95f to 32 referenced effects and clear the references. |
| `fn_800127A4` | `0x80012DE4` | 1600 | `game/actor_common_actions_front` | Major state 3: actor removal/reward/effect and sound handling with type-specific cases. |
| `fn_80012DE4` | `0x80012E04` | 32 | `game/actor_common_actions_front` | Major state 4 wrapper: tick shared animation service. |
| `fn_80012E04` | `0x80012E24` | 32 | `game/actor_common_actions_front` | Major state 5 wrapper: tick shared animation service. |
| `fn_80012E24` | `0x80012E44` | 32 | `game/actor_common_actions_front` | Major state 6 wrapper: tick shared animation service immediately before the existing common-action tail. |
