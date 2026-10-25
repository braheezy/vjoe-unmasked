"""Generate the complete semantic index from observed assembly and table membership."""
from pathlib import Path
import json
HERE=Path(__file__).resolve().parent
ROLES_TEXT='''
80003480|Reset camera parameters through the default and additive-offset reset helpers.
800034A4|Initialize camera parameter floats at context +0x1AF4..0x1C68 and clear camera flags.
80003568|Zero additive camera offsets +0x1BA4..0x1BCC and clear their enable bit.
800035B0|Initialize camera mode/target to actor record 0x802C6280, then construct a view.
8000365C|Clear and attach a camera sequence block at context +0x1CA0.
800036B8|Set camera sequence mode byte and shared interpolation scales, clearing an enable bit.
800036DC|Set the active camera sequence cursor at context +0x1CA4.
800036E8|Step a 0x20-byte camera frame after a 0x10-byte clip header; set eye/target, convert degrees to radians, advance/stop the sequence.
800037B4|Return whether camera sequence flags at +0x1CA0 are zero.
800037C8|Stop the camera sequence by clearing its flags.
800037D8|Select camera tracking parameters from context flags, camera mode and target/player position.
80003B90|Reset camera smoothing/history arrays and their counter at +0x1C54.
80003BD4|Apply camera constraint/parameter records at context +0x1DE4 using target position and stage flags.
80003FEC|Update camera, construct perspective projection, rotate the up vector, apply shake and build the look-at matrix.
800041B8|Add shake offsets to eye/target and call the external look-at matrix routine.
80004214|Main camera update: mode transitions, parameter mixing, stage-coordinate target transform and damped eye/target tracking.
80004FF8|Configure a camera position and related target/angle/distance parameters; enable override flags.
80005078|Configure camera eye/target vectors and interpolation defaults; enable override flags.
800050EC|Set the three camera mode bytes at context +0x1BF6..0x1BF8.
80005108|Select camera presets and mode transitions from integer modes and player/stage state.
80005378|Allocate one of four 0x44-byte camera shake records, snapshotting eye/target vectors and timing/amplitude fields.
80005490|Clear one camera shake record after unsigned 0..3 index validation.
800054D8|Clear all four camera shake records using a signed-short induction variable.
80005530|Choose an active shake record, advance/fold its timing, randomize displacement and produce camera eye/target offsets.
8000583C|Allocate a game object, set flags/float payload and initialize its vector at +0x20; helper adjacent to camera services.
800058E8|Compare camera/target direction against a supplied vector through projection, normalization and a dot product.
800059C8|Damped vector tracking with separate horizontal/vertical modes, speed limiting and an orientation correction.
80005C8C|Recover camera distance and angle parameters from current eye/target and the actor yaw.
80005DB0|Apply stage-coordinate conversion to selected actor-like objects and enabled 0x388-byte records.
80005E84|Transform an actor-like object's stage-relative position/orientation using the shared route-coordinate helpers.
80006260|Transform an enabled 0x388-byte stage record using the same route-coordinate helpers.
800067D0|Convert stage-relative position/rotation and optional offsets into world vectors; optional output pointers.
80006A60|Interpolate route samples from context +0xC90, normalize periodic coordinates, and derive position/orientation bases.
80006D98|Set camera attenuation at +0x1BCC from absolute target-coordinate distance, threshold and scale.
80006DD8|Generate selected route sample sequence, set wrap flag and accumulate its total length into +0xC9C.
80007034|Generate two route sample sequences with shared interpolation and accumulated route length.
80007464|Interpolate route sample points from neighboring waypoint vectors and sampling counts.
80007738|Wrap player and selected stage-actor position/paired vectors on periodic stages.
8000783C|Wrap a vector and optional paired vector into the shared stage period in Z.
800078C0|Move position/paired Z values into the periodic interval nearest the player stage coordinate.
80007970|Return a periodic signed coordinate difference, with bounded correction loops.
80007A40|Set card operation code 2, run its stepper, and reset substate bytes on completion.
80007A84|Set card operation code 1, run its stepper, and reset substate bytes on completion.
80007AC8|Set card operation code 3, run its stepper, and reset substate bytes on completion.
80007B0C|Card operation state machine: mount/check/open/create/read/write/status, validate save data and map errors.
80007FB8|Normalize card result codes -3/-2/-1 while preserving other errors.
80007FE8|Set application card-status fields in the 0x6C-byte block and store its cache lines.
80008058|Initialize save common block and ten 0x400-byte slots, checksums and shadow copies; set save magic 0x19711019.
800081F4|Dispatch global card state callback table 0x8020E4A0 using the current state byte.
80008264|Set the card state and substate bytes.
80008278|Card initial state: retry/poll, set shared buffers and choose the next mode.
8000831C|Initialize the second card slot/state path.
80008360|Interactive card operation stepper: mount/check/open/read, recover shadow data and apply loaded game options.
800086A4|Unmount both card slots and reset selected-slot/system flags.
800086F0|Card error/choice state: display dialog, process input and choose a subsequent state.
80008820|Two-stage card error/confirmation dialog and state transition handler.
80008980|Card error acknowledgement with sound/input handling and subsequent state selection.
80008AAC|Route card availability checks and a dialog result into states 4 or 0.
80008B30|Select card error dialog/slot state from availability and result codes.
80008C38|Display terminal card error state and route back to retry/reset states.
80008D30|Delete application save or format a card, poll completion and map results into states.
80008E1C|Validate common save checksum and recover the 0x400-byte block from its shadow; print backup diagnostic.
80008F38|Validate one save slot and recover its 0x400-byte shadow; print indexed backup diagnostic.
80009050|Check status-block sentinel fields at +0x30/+0x38.
80009080|XOR checksum of size/4 words with game seed 0x20030528.
800090C0|Map CARD and application-specific errors to global dialog/state codes.
80009194|Set and clear the 0x6C-byte global card context, then initialize the external CARD subsystem.
800091D4|Probe both card channels and record availability, memory size and sector-size compatibility.
800092BC|Draw/poll a card progress prompt and advance its frame counter.
80009314|Create a card UI sprite/effect at supplied coordinates and adjust its flags for nonzero X.
80009384|Build card dialog resources from 0x10-byte records, current slot and game selection fields.
80009728|Handle card dialog prompts, controller confirmation/cancel/navigation, sounds and return selection status.
80009A7C|Create a fixed card UI resource (ID 0x3F4) through the shared UI helper.
80009AB4|Initialize primitive descriptor type 0, two vectors, colors/width and attachment parameters.
80009B30|Initialize primitive descriptor type 2 with four vector slots, colors and attachment parameters.
80009BF4|Initialize primitive descriptor type 3 with four vector slots, colors and attachment parameters.
80009CB8|Render a camera-facing line/ribbon as four computed colored vertices with a configured GX pipeline.
80009F60|Render a colored three-vertex primitive, optionally selecting a blend state.
8000A090|Render a colored four-vertex primitive, optionally selecting a blend state.
8000A1E0|Render a four-vertex overlay/screen-space primitive after orthographic pipeline setup.
8000A3F0|Set game projection, color/blend state, model transforms, view concatenation and GX position matrix.
8000A54C|Set viewport/scissor and orthographic projection, color/blend state and overlay vertex pipeline.
8000A76C|Draw a fixed 512-by-448 colored overlay using signed-short FIFO coordinates.
8000A7F0|Draw the fixed overlay while temporarily disabling and then restoring depth-related GX settings.
8000A898|Initialize disc/file and font-display services, then print the FST address.
8000A8D8|Clear file-loader control, request, completion and staging buffers.
8000A99C|Route file-load flags; queue MRAM/ARAM requests, optionally wait while rendering loading presentation, and align returned sizes.
8000AC3C|Wrap file loading with one synchronous/asynchronous flag family (0x101/1).
8000AC70|Wrap file loading with a second transfer flag family (0x4101/0x4001).
8000ACA4|Wrap file loading with the 0x8101/0x8001 flag family and save an extra loader parameter.
8000ACF8|Read a loader control/status field from the shared control block.
8000AD08|Read the saved extra loader parameter at control block +0x10.
8000AD18|Copy a read chunk to main RAM, advance completion byte count and flush destination cache lines.
8000AD88|ARAM completion callback: clear pending flag and advance transfer count from request +0x18.
8000ADC4|Start an aligned asynchronous ARAM transfer with the application completion callback.
8000AE3C|DVD completion callback: clear pending flag and map cancellation/error/short-read results to request flags.
8000AE90|Request stage 0: open DVD entry, read/interpret an initial header and initialize destination/remaining-length state.
8000B110|Request stage 1: read aligned chunks into 0x805C8000, dispatch main-RAM/ARAM transfer backend and advance progress.
8000B350|Request stage 2: close DVD entry and set completion/error status for the request slot.
8000B3CC|Drive static request-stage callbacks until the active request is complete, then clear active state.
8000B460|Resolve a file path/entry and query size using separate DVD open/close services.
8000B4BC|Allocate and queue a prioritized load request, with file lookup and rendering-filter diagnostic/reset behavior.
8000B5AC|Insert a request in priority order into the doubly linked pending list.
8000B650|Start a queued loader job via the game scheduler and poll disc errors.
8000B6AC|DVD cancellation callback: decrement the loader's outstanding-cancel counter.
8000B6C4|Cancel pending and active transfers, mark completion slots and wait for asynchronous cancellation.
8000B780|Allocate and clear a 0x94-byte request record and its rotating 0x10-byte completion slot.
8000B844|Return completion/error/pending status and optionally copy three completion fields.
8000B8B8|Poll DVD drive state, suspend game/audio presentation as needed and draw a translated disc-error message.
8000BA48|Update staged loading presentation with game effects, random movement and timing state.
8000BD5C|Wait/advance loading presentation, reset it and snapshot current stage IDs.
8000BE1C|Match 43 five-byte stage-transition records and select loading-presentation mode.
8000BF14|Reset loading-presentation state and the previous-stage snapshot bytes.
8000BF5C|Configure orthographic GX drawing state for the disc-error display.
8000C078|Initialize ROM-font support and cache glyph textures/metrics for 13 predefined message-line records.
8000C14C|Clear one 0x120-byte glyph image, invoke the separate SDK glyph rasterizer and return the advanced source-text pointer.
8000C1A8|Draw a selected disc-error message by iterating cached glyphs and sending textured quads to the GX FIFO.
8000C398|Bind/configure one glyph texture and its GX texture/vertex pipeline.
8000C4E0|Shared actor update: camera/time context, seven-way major-state dispatch, effect references and contact/hitbox setup.
8000C8E4|Shared actor contact/damage handling: snapshot state, inspect contact/health flags and choose action/reaction transitions.
8000CEC4|Major state 0: initialize actor-kind-specific health, scale, hitboxes, animation, flags and initial action.
8000D55C|Major state 1 wrapper: shared checks/cleanup, kind-dependent action remaps and 49-entry action dispatch.
8000D71C|Common action 0: staged animation, player-facing/movement decisions and terrain/state transitions.
8000DD44|Shared vector/spatial predicate used by multiple common action handlers.
8000DE04|Common action 2: six-stage animation/motion/attack sequence, projectile/effect creation, collision windows and cleanup.
8000EA0C|Common action 3: staged animations 0x0D/0x12/0x13/0x14, movement/hit processing and action selection.
8000EFD8|Common action 4: staged animations, movement, sound/contact setup and transition to major/action 1/1.
8000F3E0|Common action 5: animation/movement stage with completion-driven return to common actions.
8000F5C8|Common action 6: animation 0x27 and completion branches to actions 0x1E/1/7.
8000F6AC|Common action 7: animation 0x2B, effect/contact cleanup, sound and return to action 1.
8000F8C4|Common action 8: staged animation 4 and return to action 1.
8000FA10|Common action 9: actor-kind-dependent animation and interpolation/movement stages.
8000FEE0|Common action 10: animation 7, movement/facing and action selection.
800101AC|Common action 11: staged animations 2/3, float interpolation and movement/cleanup transitions.
800105C0|Common action 20: kind-dependent animation/movement sequence with sounds and actor-flag restoration.
80010B38|Common action 21: kind-dependent staged animation and float interpolation/movement.
80010F30|Common action 22: animations 0x3B/0x3C, completion checks and return to action 3.
8001108C|Common action 23: animations 9/10/11, movement, sound and several common action transitions.
80011488|Common action 24: start kind-dependent animation 0x44 or 8, increment substage and tick animation.
80011524|Common action 25: animation 0x40, linked-object setup, facing/movement and completion transition.
8001171C|Common action 26: multi-stage animations 0x41/0x42, linked effect 0x123, oscillatory motion and cleanup.
80011DC0|Common action 39: long staged animation/movement sequence with acceleration, sound and landing/state transitions.
800123FC|Major state 2: restore reaction flags, dispatch common reaction table and decrement/reset a timer.
80012538|Shared reaction setup: sounds, counter 1800/3600 and attached effect ID 0x105 at selected model locations.
80012724|Shared cleanup: clear +0x7A8 bit 0x200/counter/sound handle; write 0.95f to 32 referenced effects and clear the references.
800127A4|Major state 3: actor removal/reward/effect and sound handling with type-specific cases.
80012DE4|Major state 4 wrapper: tick shared animation service.
80012E04|Major state 5 wrapper: tick shared animation service.
80012E24|Major state 6 wrapper: tick shared animation service immediately before the existing common-action tail.
'''
def main():
 inv=json.loads((HERE/'artifacts/inventory.json').read_text())
 plan=json.loads((HERE/'proposal.json').read_text())
 roles={int(l.split('|',1)[0],16):l.split('|',1)[1] for l in ROLES_TEXT.strip().splitlines()}
 assert len(roles)==len(inv)==149
 assert set(roles)=={f['address'] for f in inv}
 tables=json.loads((HERE/'artifacts/tables.json').read_text())
 rows=['# Complete function map','','All 149 function extents are observed and checked against the linked DOL. Responsibilities and suggested unit names are reconstructed. No canonical symbol names change. End addresses are exclusive. A state/action index is an observed table position; animation/effect labels remain behavioral interpretations.','','| Original function / start | Exclusive end | Bytes | Proposed unit | Observed behavior / reconstructed responsibility |','|---|---|---:|---|---|']
 records=[]
 for f in inv:
  seg=next(s for s in plan['segments'] if int(s['start'],16)<=f['address']<int(s['end'],16))
  role=roles[f['address']]
  memberships=[dict(table=t['name'],table_start=t['start'],index=r['index'],pointer_address=r['address']) for t in tables for r in t['records'] if f['name'] in r.get('functions',[])]
  records.append(dict(function=f['name'],start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",bytes=f['size'],unit=seg['unit'],responsibility=role,table_memberships=memberships,original_sha256=f['linked_sha256'],calls=f['calls']))
  rows.append(f"| `{f['name']}` | `0x{f['end']:08X}` | {f['size']} | `{seg['unit']}` | {role} |")
 (HERE/'function-map.md').write_text('\n'.join(rows)+'\n')
 (HERE/'artifacts/functions-annotated.json').write_text(json.dumps(records,indent=2)+'\n')
 print(f'Annotated {len(inv)} functions / {sum(f["size"] for f in inv):,} bytes')
if __name__=='__main__':main()
