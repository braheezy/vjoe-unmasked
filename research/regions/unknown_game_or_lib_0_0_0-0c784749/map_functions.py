"""Attach explicitly reconstructed responsibilities to every original symbol."""
from pathlib import Path
import json
session=Path(__file__).resolve().parent
functions=json.loads((session/'artifacts/inventory.json').read_text())
# No aliases below are claimed to be recovered names or written to symbols.txt.
rows='''
8012426C|stream_flags_for_request|Lookup stream request; return signed flags halfword or -1.
801242A0|stream_transition_pending|Lookup request; test flag 0x100 and request bits 1..3; absent returns -1.
801242F0|stream_request_exists|Return whether four-slot request lookup succeeds.
80124320|stream_assign_aram|Index 0x14C slot; store ARAM base and related nibble address fields +0x6C..+0x78.
80124354|stream_tick_all|Iterate four active slots; DVD health, requests, seven-state callback dispatch, dirty voice parameters.
80124408|stream_state_idle|Idle state invokes cancellation/global-halt check.
80124434|stream_state_prepare|Prepare file/DMA buffers or handle cancellation; transition toward playback.
801244B0|stream_state_play|Playing state advances fades/cursor, handles errors and buffer refills.
8012453C|stream_state_finish|Watch left voice state +0x146 and final positions; transition to release/end processing.
801245A4|stream_state_release|Wait for DVD/DMA in-flight flags to clear; close embedded file, release voices, set state 5.
80124604|stream_state_recover|Restore saved state +0x0A, resume voices and refill/recover after state 6.
8012468C|stream_consume_controls|Process global halt and per-stream request bits for prepare/start, volume restore and fades.
80124768|stream_enter_prepare|Set state 1 and flags; clear request bit 0.
8012478C|stream_start_prepared|Clear playback indices; initialize mixing/start voices; select state 2/3 and set flags.
801247F4|stream_restore_volume|Restore +0x46 from +0x42 scaled by 256; mark dirty volume.
80124810|stream_begin_fade|Compute signed fade step from duration/target with nonzero-step guard; set fade flag 0x100.
80124870|stream_step_fade|Advance either fade mode, clamp to target, clear mode flag; zero target invokes stop.
801248F8|stream_advance_volume|Add signed step, clamp against target by direction, store volume and mark dirty.
80124934|stream_check_halt|Global flag 0x20 invokes cancellation and returns 1.
80124974|stream_cancel|Cancel embedded asynchronous DVD command if active, then stop transition.
801249BC|stream_begin_stop|Mute/stop voices, set state 4, clear playing flag 0x10.
801249FC|stream_clear_error_when_idle|Clear flag 0x8000 only when error and DVD active/queued bytes are zero.
80124A30|stream_submit_dvd_read|Read embedded DVD file asynchronously into indexed main-memory buffer; callback fn_80124C60; advance file position/loop.
80124B18|stream_submit_aram_dma|Enqueue left/right ARQ requests at +0x10C/+0x12C; callback fn_80124CEC; update DMA ring state.
80124C60|stream_dvd_complete|Match embedded DVD +0xD0 against four slots; clear active/read queue, handle negative completion statuses, advance buffer indices.
80124CEC|stream_dma_complete|Match left/right embedded requests; clear DMA active, advance ring and queued counters, mark initial buffers ready.
80124DD8|stream_track_cursor|Read AX address +0x1B2; compute chunk index and positions; invoke chunk boundary handler.
80124E84|stream_chunk_boundary|Update chunk positions; select looping, terminal silence, or final-block voice address/history updates.
80124FA0|stream_apply_loop_history|Update stereo ADPCM history and loop/end addresses at wrap.
801250C4|stream_use_terminal_silence|Point voice loops at shared silent ARAM location from sound control +0x0C.
80125158|stream_apply_last_block|Configure final-block ADPCM history, end and loop windows per channel/format.
80125254|stream_prepare_ax_voices|Forward stream and incoming channel to allocator; set initial positions and configure voices; r4 ABI matters.
801252E4|stream_set_oneshot_window|Store initial one-shot nibble/address window.
8012532C|stream_set_loop_window|Choose looping/silent initial address window from stream metadata.
80125390|stream_configure_ax_voices|696-byte stereo/mono AX address, ADPCM, SRC and mode setup; sampleRate/32000 scaled by 65536; unsigned float conversion.
80125648|stream_acquire_voice_pair|Claim application voice records and SDK AX voices at priority 31; mono gate, four failure diagnostics; incoming channel retained.
80125724|stream_start_mix|Initialize fade/volume, AUX and stereo/mono mixer parameters; start AX voices.
8012587C|stream_stop_ax_voices|Zero volume, recompute attenuation; conditional stop for running left/right voices, mono gate. Exact 136-byte C probe.
80125904|stream_resume_ax_voices|Set recovery fade flag, recompute attenuation and resume each applicable AX voice.
80125978|stream_release_voice_pair|Tear down mixer/AX voices; clear associated application registry records.
80125A00|stream_reset_slots|Byte-clear four 0x14C stream records; assign slot indices.
80125A48|stream_find_request|Scan four active stream records for request ID at +4.
80125A98|stream_reap_finished|Clear slots whose state is 5.
80125AD4|stream_compute_attenuation|Combine stream volume with BGM/SE and master selectors, divide by 127, map to attenuation table.
80125B94|stream_choose_pan|Select authored pan or center 127 from sound-output mode.
80125BD4|stream_check_dvd_health|Interpret DVD command statuses and queue depth; set error bits and shared diagnostic error.
80125CD0|stream_enter_recovery|Store fade target/step, mute AX voices, save state and enter recovery state 6.
80125D74|stream_apply_dirty_parameters|Apply dirty attenuation, pan and AUX B mixer updates to channels; clear dirty byte.
80125E6C|sound_request_pause_all|Set sound-control +0x24 bit 0x10; call stream mode-3 control fn_80124154.
80125EA4|sound_request_resume_all|Set +0x24 bit 0x20; call stream/request mode-3 controls fn_80124130 and fn_80122A08.
80125EE4|sound_set_master_selectors|Write any of six halfword volume controls +0x2E..+0x38 selected by bit mask; value shifted by 8.
80125F40|sound_get_master_selector|Read selected master volume halfword and shift down by 8.
80125F9C|sound_volume_to_attenuation|Index 128-entry signed attenuation table at 0x8023B870.
80125FB0|sound_attenuation_to_volume|Scan attenuation thresholds; return zero for <=-904; failure diagnostic and -1 fallback.
80126028|sound_random_byte|Update packed short seed +0x26 with signed shifts/arithmetic; return low byte.
8012608C|sound_randomized_range|Choose range from signed short endpoints +0x0A/+0x0C using sound random byte and narrow/wide range cases.
80126138|sound_debug_state_reset|Clear 0x860-byte debugger state at 0x8030B220; assign selection defaults and list/cache pointers. Initializer remains in support group.
801261E4|sound_voice_registry_reset|Initialize 64 records of stride 0x20 at 0x802DB7B4, voice index and MIDI fields -1.
80126248|sound_voice_release_owner|For MIDI owner, issue note-off-like command via fn_801238E8; otherwise stop synth voice via fn_80121E50.
801262CC|sound_claim_stream_voice|Claim indexed free 0x20-byte voice record; assign stream request, type 3, priority 127 and default bank/request IDs.
80126350|sound_claim_midi_voice|Call priority allocator, initialize owner/type 2 fields and routing; incoming r4 is forwarded.
801263E4|sound_priority_allocate|424-byte bounded allocator: free slot first, minimum signed priority, greatest age tie-break, type/flag gates, steal/release if permitted.
8012658C|sound_find_voice_request|Scan 64 active type-1 voice records for owner/request ID.
801265D4|sound_find_voice_bank_entry|Scan 64 active type-1 records for unsigned halfword bank/entry pair. Exact 84-byte C probe.
80126628|sound_find_midi_note_voice|Match active type-2 records on player/channel/note bytes.
80126698|sound_flush_requested_stop|If global stop requested, clear request buffers and stop 64 synth voices of stride 0x7C; update shared stop flags.
80126740|sound_reset_request_buffers|Clear two banks of 64 request records of stride 0x28; initialize slot index.
801267AC|sound_apply_request_overrides|Copy seven byte and three halfword overrides from control +0x3A..+0x48 when selected; otherwise assign -1 defaults.
801268AC|sound_find_free_request|Select current 64-record request buffer using control +0x18; find unused record unless halted.
80126908|sound_find_request_tag|Scan selected request buffer for active type-2 tag at +0x0C.
8012695C|sound_find_request_bank_entry|Scan selected request buffer for active type-2 bank/request pair at +8/+0x0A.
801269BC|sound_register_packed_bank|Install bank header and three relative-offset pointers into 0x20-byte registry at 0x802DDEB4.
80126A00|stream_register_packed_bank|Install header and two relative-offset pointers into 0x10-byte registry at 0x802DE2B4.
80126A34|sound_resolve_entry_bank|Follow packed high-4-bit bank/low-12-bit entry links; return owning bank record.
80126A70|sound_resolve_entry|Follow packed links; return 0x18-byte sound entry.
80126AA0|stream_get_bank_entry|Return indexed 0x10-byte stream bank entry.
80126AC0|sound_get_entry_volume|Return authored signed volume byte +6 or derive from linked wavetable region.
80126B14|sound_get_wavetable_volume_pan|Resolve bank/entry and patch/region/articulation; return attenuation converted to volume or articulation pan byte.
80126BCC|sound_debug_edit_scalar|Descriptor type 0/1/8 edits halfword/byte through wrap helper; type 8 limit adjustment.
80126C5C|sound_debug_edit_packed_pair|Edit selected high/low packed 8-bit field according to selected debugger parameter.
80126CEC|sound_debug_edit_bank_link|Edit high 4-bit bank or low 12-bit entry of packed link.
80126D80|sound_debug_toggle_flag|Derive mask for descriptor types 3..7; changed-key bits toggle pointed halfword. Exact 104-byte C probe.
80126DE8|sound_debug_edit_noop|Four-byte empty callback in initialized editor table; not compiler admission evidence.
80126DEC|sound_debug_wrap_short|Apply small/large step from descriptor, directional changed keys and absolute choices; wrap to min/max.
80126EA4|sound_debug_edit_effect_float|Select float parameter table/AUX record; apply key-controlled steps/range and flag dirty effect.
8012702C|sound_debug_edit_effect_integer|Select integer chorus/delay parameter descriptor; step/clamp and mark AUX dirty.
80127150|sound_debug_render_page|Dispatch selected normal/MIDI/wavetable page and selected-field marker using debugger state and sound bank records.
80127278|sound_debug_render_entry_header|Display dummy/type/request/note/flag header for selected sound entry.
8012733C|sound_debug_render_sound_entry|1336-byte sound entry view: PATCH, NOTE, channel, priority, AUX, pan, volume, pitch, link and DLS/synth/AX values.
80127874|sound_debug_render_midi_request|744-byte MIDI request/player view; TOP/NOW/LOP, tempo and state; lookup active player then fade display.
80127B5C|sound_debug_render_fade|Display OUT/NOW/FDE/SPD fields of selected playback record.
80127C14|sound_debug_render_stream|1540-byte stream inspection: DVD/DMA queues, nibble positions, stereo/type, parameters, loop/sample rate, four-slot state and fade.
80128218|sound_debug_draw_selection|Draw selection marker at column/row derived from selected parameter +0x28 and page kind, unless flags disable it.
801282E4|sound_debug_render_stream_slots|Enumerate four 0x14C streams; NO MOVE versus seven state labels from 0x8023BFE8 and byte colors 0x80337848.
801283A4|sound_debug_render_midi_channels|1440-byte 16-channel TRACK/NOTE ON/PRIO/PROG/VOL/EXPRESS/PAN/PITCH/MOD/HOLD/AUX matrix.
80128944|sound_debug_render_wavetable|1012-byte WTREGION/WTART/WTSAMPLE fields, ADPCM index and encoded-length conversion; then envelope view.
80128D38|sound_debug_resolve_wavetable|Resolve patch/region/articulation/sample/ADPCM pointers into debugger cache +0x73C..+0x750.
80128DEC|sound_debug_render_envelope|Display ADSR-like control/attack/release and playback volume/fade fields for selected synth voice.
80128F6C|sound_debug_find_synth_voice|Resolve selected request through voice registry; cache synth pointer +0x754 or use fallback.
80128FBC|sound_debug_render_aux|704-byte AUX A/B effect/status/allocation view and dispatch; display I.S.S.(SIT)/Stream(RIT) routing labels.
8012927C|sound_debug_render_reverb_hi|Print six float high-reverb settings using game variadic renderer. Exact 264-byte C probe; unused first callback parameter retained.
80129384|sound_debug_render_reverb_std|Print five standard reverb float settings through variadic renderer.
80129468|sound_debug_render_chorus|Print three integer chorus fields.
80129504|sound_debug_render_delay|Print three-channel delay time/feedback/output integer fields.
80129678|sound_debug_render_reverb_dpl2|Print five DPL2 reverb float settings.
8012975C|sound_debug_render_master_volumes|380-byte six-selector BGM/SE/stream master volume view and current selection arrow.
801298D8|game_audio_initialize|Initialize AR/ARQ/sound, four ARAM slot bases and six master volumes. Exact 172-byte C probe.
80129984|game_audio_load_stage_banks|472-byte stage filename patch/load: BGM and voice .bkr, SE .pcm/.blk; align arena and register banks.
80129B5C|game_audio_reset_effects|Reset shared control, configure delay bus A, disable bus B.
80129B94|game_audio_select_stage_effects|Clear four game selection halfwords to -1; choose bus-B reverb/off from stage/game state; always bus-A delay.
80129C20|game_audio_configure_delay|Populate three-channel bus-A delay parameters +0x418..+0x438; select bus 0/type 4.
80129C9C|game_audio_configure_reverb|Populate bus-B standard reverb float parameters +0x328..+0x33C; select bus 1/type 2.
80129D10|game_audio_request|Gate request on game flag, remap bank-0 entries, set pan/AUX overrides, invoke fn_8012032C; 652 direct call sites in 274 functions.
80129DC8|game_audio_request_special|Gate on game flag, set mode and override flags, invoke shared request wrapper. Exact 84-byte C probe.
'''
roles={}
for row in rows.strip().splitlines():
 address,alias,description=row.split('|',2)
 roles[int(address,16)]=(alias,description)
assert set(roles)=={f['address'] for f in functions},('missing',{hex(f['address']) for f in functions if f['address'] not in roles})
plan=json.loads((session/'proposal.json').read_text())
lines=['# Complete function map','', 'All 114 original symbols retain their identities. Aliases and field names below are reconstructed descriptions, not recovered filenames or symbol changes. Each group has a proposed `game_c` disposition subject to independent review. Bounds are inclusive/exclusive; every row links its original instructions. Caller and data-reference sites are preserved in [inventory.json](artifacts/inventory.json) and [callers.json](artifacts/callers.json).', '']
records=[]
for seg in plan['segments']:
 start,end=int(seg['start'],16),int(seg['end'],16)
 group=[f for f in functions if start<=f['address']<end]
 lines += [f"## {seg['unit']}",'',f"{len(group)} functions; {end-start:,} bytes; confidence {seg['confidence']}; proposed factory ready with `{seg['probe_function']}`.",'','| Original symbol / start | End exclusive | Bytes | Reconstructed alias | Observed behavior |','| --- | --- | ---: | --- | --- |']
 for f in group:
  alias,description=roles[f['address']]
  lines.append(f"| [{f['name']}](artifacts/{f['name']}.txt) | `0x{f['end']:08X}` | {f['size']} | `{alias}` | {description} |")
  records.append(dict(function=f['name'],start=f"0x{f['address']:08X}",end=f"0x{f['end']:08X}",size=f['size'],unit=seg['unit'],category=seg['category'],alias=alias,observed_responsibility=description,linked_sha256=f['linked_sha256']))
 lines.append('')
(session/'function-map.md').write_text('\n'.join(lines)+'\n')
(session/'artifacts/function-dispositions.json').write_text(json.dumps(records,indent=2)+'\n')
print(json.dumps(dict(functions=len(records),bytes=sum(r['size'] for r in records))))
