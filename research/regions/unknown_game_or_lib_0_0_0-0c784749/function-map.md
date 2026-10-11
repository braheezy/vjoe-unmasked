# Complete function map

All 114 original symbols retain their identities. Aliases and field names below are reconstructed descriptions, not recovered filenames or symbol changes. Each group has a proposed `game_c` disposition subject to independent review. Bounds are inclusive/exclusive; every row links its original instructions. Caller and data-reference sites are preserved in [inventory.json](artifacts/inventory.json) and [callers.json](artifacts/callers.json).

## audio/stream_and_sound_support

78 functions; 10,592 bytes; confidence medium; proposed factory ready with `fn_8012587C`.

| Original symbol / start | End exclusive | Bytes | Reconstructed alias | Observed behavior |
| --- | --- | ---: | --- | --- |
| [fn_8012426C](artifacts/fn_8012426C.txt) | `0x801242A0` | 52 | `stream_flags_for_request` | Lookup stream request; return signed flags halfword or -1. |
| [fn_801242A0](artifacts/fn_801242A0.txt) | `0x801242F0` | 80 | `stream_transition_pending` | Lookup request; test flag 0x100 and request bits 1..3; absent returns -1. |
| [fn_801242F0](artifacts/fn_801242F0.txt) | `0x80124320` | 48 | `stream_request_exists` | Return whether four-slot request lookup succeeds. |
| [fn_80124320](artifacts/fn_80124320.txt) | `0x80124354` | 52 | `stream_assign_aram` | Index 0x14C slot; store ARAM base and related nibble address fields +0x6C..+0x78. |
| [fn_80124354](artifacts/fn_80124354.txt) | `0x80124408` | 180 | `stream_tick_all` | Iterate four active slots; DVD health, requests, seven-state callback dispatch, dirty voice parameters. |
| [fn_80124408](artifacts/fn_80124408.txt) | `0x80124434` | 44 | `stream_state_idle` | Idle state invokes cancellation/global-halt check. |
| [fn_80124434](artifacts/fn_80124434.txt) | `0x801244B0` | 124 | `stream_state_prepare` | Prepare file/DMA buffers or handle cancellation; transition toward playback. |
| [fn_801244B0](artifacts/fn_801244B0.txt) | `0x8012453C` | 140 | `stream_state_play` | Playing state advances fades/cursor, handles errors and buffer refills. |
| [fn_8012453C](artifacts/fn_8012453C.txt) | `0x801245A4` | 104 | `stream_state_finish` | Watch left voice state +0x146 and final positions; transition to release/end processing. |
| [fn_801245A4](artifacts/fn_801245A4.txt) | `0x80124604` | 96 | `stream_state_release` | Wait for DVD/DMA in-flight flags to clear; close embedded file, release voices, set state 5. |
| [fn_80124604](artifacts/fn_80124604.txt) | `0x8012468C` | 136 | `stream_state_recover` | Restore saved state +0x0A, resume voices and refill/recover after state 6. |
| [fn_8012468C](artifacts/fn_8012468C.txt) | `0x80124768` | 220 | `stream_consume_controls` | Process global halt and per-stream request bits for prepare/start, volume restore and fades. |
| [fn_80124768](artifacts/fn_80124768.txt) | `0x8012478C` | 36 | `stream_enter_prepare` | Set state 1 and flags; clear request bit 0. |
| [fn_8012478C](artifacts/fn_8012478C.txt) | `0x801247F4` | 104 | `stream_start_prepared` | Clear playback indices; initialize mixing/start voices; select state 2/3 and set flags. |
| [fn_801247F4](artifacts/fn_801247F4.txt) | `0x80124810` | 28 | `stream_restore_volume` | Restore +0x46 from +0x42 scaled by 256; mark dirty volume. |
| [fn_80124810](artifacts/fn_80124810.txt) | `0x80124870` | 96 | `stream_begin_fade` | Compute signed fade step from duration/target with nonzero-step guard; set fade flag 0x100. |
| [fn_80124870](artifacts/fn_80124870.txt) | `0x801248F8` | 136 | `stream_step_fade` | Advance either fade mode, clamp to target, clear mode flag; zero target invokes stop. |
| [fn_801248F8](artifacts/fn_801248F8.txt) | `0x80124934` | 60 | `stream_advance_volume` | Add signed step, clamp against target by direction, store volume and mark dirty. |
| [fn_80124934](artifacts/fn_80124934.txt) | `0x80124974` | 64 | `stream_check_halt` | Global flag 0x20 invokes cancellation and returns 1. |
| [fn_80124974](artifacts/fn_80124974.txt) | `0x801249BC` | 72 | `stream_cancel` | Cancel embedded asynchronous DVD command if active, then stop transition. |
| [fn_801249BC](artifacts/fn_801249BC.txt) | `0x801249FC` | 64 | `stream_begin_stop` | Mute/stop voices, set state 4, clear playing flag 0x10. |
| [fn_801249FC](artifacts/fn_801249FC.txt) | `0x80124A30` | 52 | `stream_clear_error_when_idle` | Clear flag 0x8000 only when error and DVD active/queued bytes are zero. |
| [fn_80124A30](artifacts/fn_80124A30.txt) | `0x80124B18` | 232 | `stream_submit_dvd_read` | Read embedded DVD file asynchronously into indexed main-memory buffer; callback fn_80124C60; advance file position/loop. |
| [fn_80124B18](artifacts/fn_80124B18.txt) | `0x80124C60` | 328 | `stream_submit_aram_dma` | Enqueue left/right ARQ requests at +0x10C/+0x12C; callback fn_80124CEC; update DMA ring state. |
| [fn_80124C60](artifacts/fn_80124C60.txt) | `0x80124CEC` | 140 | `stream_dvd_complete` | Match embedded DVD +0xD0 against four slots; clear active/read queue, handle negative completion statuses, advance buffer indices. |
| [fn_80124CEC](artifacts/fn_80124CEC.txt) | `0x80124DD8` | 236 | `stream_dma_complete` | Match left/right embedded requests; clear DMA active, advance ring and queued counters, mark initial buffers ready. |
| [fn_80124DD8](artifacts/fn_80124DD8.txt) | `0x80124E84` | 172 | `stream_track_cursor` | Read AX address +0x1B2; compute chunk index and positions; invoke chunk boundary handler. |
| [fn_80124E84](artifacts/fn_80124E84.txt) | `0x80124FA0` | 284 | `stream_chunk_boundary` | Update chunk positions; select looping, terminal silence, or final-block voice address/history updates. |
| [fn_80124FA0](artifacts/fn_80124FA0.txt) | `0x801250C4` | 292 | `stream_apply_loop_history` | Update stereo ADPCM history and loop/end addresses at wrap. |
| [fn_801250C4](artifacts/fn_801250C4.txt) | `0x80125158` | 148 | `stream_use_terminal_silence` | Point voice loops at shared silent ARAM location from sound control +0x0C. |
| [fn_80125158](artifacts/fn_80125158.txt) | `0x80125254` | 252 | `stream_apply_last_block` | Configure final-block ADPCM history, end and loop windows per channel/format. |
| [fn_80125254](artifacts/fn_80125254.txt) | `0x801252E4` | 144 | `stream_prepare_ax_voices` | Forward stream and incoming channel to allocator; set initial positions and configure voices; r4 ABI matters. |
| [fn_801252E4](artifacts/fn_801252E4.txt) | `0x8012532C` | 72 | `stream_set_oneshot_window` | Store initial one-shot nibble/address window. |
| [fn_8012532C](artifacts/fn_8012532C.txt) | `0x80125390` | 100 | `stream_set_loop_window` | Choose looping/silent initial address window from stream metadata. |
| [fn_80125390](artifacts/fn_80125390.txt) | `0x80125648` | 696 | `stream_configure_ax_voices` | 696-byte stereo/mono AX address, ADPCM, SRC and mode setup; sampleRate/32000 scaled by 65536; unsigned float conversion. |
| [fn_80125648](artifacts/fn_80125648.txt) | `0x80125724` | 220 | `stream_acquire_voice_pair` | Claim application voice records and SDK AX voices at priority 31; mono gate, four failure diagnostics; incoming channel retained. |
| [fn_80125724](artifacts/fn_80125724.txt) | `0x8012587C` | 344 | `stream_start_mix` | Initialize fade/volume, AUX and stereo/mono mixer parameters; start AX voices. |
| [fn_8012587C](artifacts/fn_8012587C.txt) | `0x80125904` | 136 | `stream_stop_ax_voices` | Zero volume, recompute attenuation; conditional stop for running left/right voices, mono gate. Exact 136-byte C probe. |
| [fn_80125904](artifacts/fn_80125904.txt) | `0x80125978` | 116 | `stream_resume_ax_voices` | Set recovery fade flag, recompute attenuation and resume each applicable AX voice. |
| [fn_80125978](artifacts/fn_80125978.txt) | `0x80125A00` | 136 | `stream_release_voice_pair` | Tear down mixer/AX voices; clear associated application registry records. |
| [fn_80125A00](artifacts/fn_80125A00.txt) | `0x80125A48` | 72 | `stream_reset_slots` | Byte-clear four 0x14C stream records; assign slot indices. |
| [fn_80125A48](artifacts/fn_80125A48.txt) | `0x80125A98` | 80 | `stream_find_request` | Scan four active stream records for request ID at +4. |
| [fn_80125A98](artifacts/fn_80125A98.txt) | `0x80125AD4` | 60 | `stream_reap_finished` | Clear slots whose state is 5. |
| [fn_80125AD4](artifacts/fn_80125AD4.txt) | `0x80125B94` | 192 | `stream_compute_attenuation` | Combine stream volume with BGM/SE and master selectors, divide by 127, map to attenuation table. |
| [fn_80125B94](artifacts/fn_80125B94.txt) | `0x80125BD4` | 64 | `stream_choose_pan` | Select authored pan or center 127 from sound-output mode. |
| [fn_80125BD4](artifacts/fn_80125BD4.txt) | `0x80125CD0` | 252 | `stream_check_dvd_health` | Interpret DVD command statuses and queue depth; set error bits and shared diagnostic error. |
| [fn_80125CD0](artifacts/fn_80125CD0.txt) | `0x80125D74` | 164 | `stream_enter_recovery` | Store fade target/step, mute AX voices, save state and enter recovery state 6. |
| [fn_80125D74](artifacts/fn_80125D74.txt) | `0x80125E6C` | 248 | `stream_apply_dirty_parameters` | Apply dirty attenuation, pan and AUX B mixer updates to channels; clear dirty byte. |
| [fn_80125E6C](artifacts/fn_80125E6C.txt) | `0x80125EA4` | 56 | `sound_request_pause_all` | Set sound-control +0x24 bit 0x10; call stream mode-3 control fn_80124154. |
| [fn_80125EA4](artifacts/fn_80125EA4.txt) | `0x80125EE4` | 64 | `sound_request_resume_all` | Set +0x24 bit 0x20; call stream/request mode-3 controls fn_80124130 and fn_80122A08. |
| [fn_80125EE4](artifacts/fn_80125EE4.txt) | `0x80125F40` | 92 | `sound_set_master_selectors` | Write any of six halfword volume controls +0x2E..+0x38 selected by bit mask; value shifted by 8. |
| [fn_80125F40](artifacts/fn_80125F40.txt) | `0x80125F9C` | 92 | `sound_get_master_selector` | Read selected master volume halfword and shift down by 8. |
| [fn_80125F9C](artifacts/fn_80125F9C.txt) | `0x80125FB0` | 20 | `sound_volume_to_attenuation` | Index 128-entry signed attenuation table at 0x8023B870. |
| [fn_80125FB0](artifacts/fn_80125FB0.txt) | `0x80126028` | 120 | `sound_attenuation_to_volume` | Scan attenuation thresholds; return zero for <=-904; failure diagnostic and -1 fallback. |
| [fn_80126028](artifacts/fn_80126028.txt) | `0x8012608C` | 100 | `sound_random_byte` | Update packed short seed +0x26 with signed shifts/arithmetic; return low byte. |
| [fn_8012608C](artifacts/fn_8012608C.txt) | `0x80126138` | 172 | `sound_randomized_range` | Choose range from signed short endpoints +0x0A/+0x0C using sound random byte and narrow/wide range cases. |
| [fn_80126138](artifacts/fn_80126138.txt) | `0x801261E4` | 172 | `sound_debug_state_reset` | Clear 0x860-byte debugger state at 0x8030B220; assign selection defaults and list/cache pointers. Initializer remains in support group. |
| [fn_801261E4](artifacts/fn_801261E4.txt) | `0x80126248` | 100 | `sound_voice_registry_reset` | Initialize 64 records of stride 0x20 at 0x802DB7B4, voice index and MIDI fields -1. |
| [fn_80126248](artifacts/fn_80126248.txt) | `0x801262CC` | 132 | `sound_voice_release_owner` | For MIDI owner, issue note-off-like command via fn_801238E8; otherwise stop synth voice via fn_80121E50. |
| [fn_801262CC](artifacts/fn_801262CC.txt) | `0x80126350` | 132 | `sound_claim_stream_voice` | Claim indexed free 0x20-byte voice record; assign stream request, type 3, priority 127 and default bank/request IDs. |
| [fn_80126350](artifacts/fn_80126350.txt) | `0x801263E4` | 148 | `sound_claim_midi_voice` | Call priority allocator, initialize owner/type 2 fields and routing; incoming r4 is forwarded. |
| [fn_801263E4](artifacts/fn_801263E4.txt) | `0x8012658C` | 424 | `sound_priority_allocate` | 424-byte bounded allocator: free slot first, minimum signed priority, greatest age tie-break, type/flag gates, steal/release if permitted. |
| [fn_8012658C](artifacts/fn_8012658C.txt) | `0x801265D4` | 72 | `sound_find_voice_request` | Scan 64 active type-1 voice records for owner/request ID. |
| [fn_801265D4](artifacts/fn_801265D4.txt) | `0x80126628` | 84 | `sound_find_voice_bank_entry` | Scan 64 active type-1 records for unsigned halfword bank/entry pair. Exact 84-byte C probe. |
| [fn_80126628](artifacts/fn_80126628.txt) | `0x80126698` | 112 | `sound_find_midi_note_voice` | Match active type-2 records on player/channel/note bytes. |
| [fn_80126698](artifacts/fn_80126698.txt) | `0x80126740` | 168 | `sound_flush_requested_stop` | If global stop requested, clear request buffers and stop 64 synth voices of stride 0x7C; update shared stop flags. |
| [fn_80126740](artifacts/fn_80126740.txt) | `0x801267AC` | 108 | `sound_reset_request_buffers` | Clear two banks of 64 request records of stride 0x28; initialize slot index. |
| [fn_801267AC](artifacts/fn_801267AC.txt) | `0x801268AC` | 256 | `sound_apply_request_overrides` | Copy seven byte and three halfword overrides from control +0x3A..+0x48 when selected; otherwise assign -1 defaults. |
| [fn_801268AC](artifacts/fn_801268AC.txt) | `0x80126908` | 92 | `sound_find_free_request` | Select current 64-record request buffer using control +0x18; find unused record unless halted. |
| [fn_80126908](artifacts/fn_80126908.txt) | `0x8012695C` | 84 | `sound_find_request_tag` | Scan selected request buffer for active type-2 tag at +0x0C. |
| [fn_8012695C](artifacts/fn_8012695C.txt) | `0x801269BC` | 96 | `sound_find_request_bank_entry` | Scan selected request buffer for active type-2 bank/request pair at +8/+0x0A. |
| [fn_801269BC](artifacts/fn_801269BC.txt) | `0x80126A00` | 68 | `sound_register_packed_bank` | Install bank header and three relative-offset pointers into 0x20-byte registry at 0x802DDEB4. |
| [fn_80126A00](artifacts/fn_80126A00.txt) | `0x80126A34` | 52 | `stream_register_packed_bank` | Install header and two relative-offset pointers into 0x10-byte registry at 0x802DE2B4. |
| [fn_80126A34](artifacts/fn_80126A34.txt) | `0x80126A70` | 60 | `sound_resolve_entry_bank` | Follow packed high-4-bit bank/low-12-bit entry links; return owning bank record. |
| [fn_80126A70](artifacts/fn_80126A70.txt) | `0x80126AA0` | 48 | `sound_resolve_entry` | Follow packed links; return 0x18-byte sound entry. |
| [fn_80126AA0](artifacts/fn_80126AA0.txt) | `0x80126AC0` | 32 | `stream_get_bank_entry` | Return indexed 0x10-byte stream bank entry. |
| [fn_80126AC0](artifacts/fn_80126AC0.txt) | `0x80126B14` | 84 | `sound_get_entry_volume` | Return authored signed volume byte +6 or derive from linked wavetable region. |
| [fn_80126B14](artifacts/fn_80126B14.txt) | `0x80126BCC` | 184 | `sound_get_wavetable_volume_pan` | Resolve bank/entry and patch/region/articulation; return attenuation converted to volume or articulation pan byte. |

## audio/sound_debugger_body

28 functions; 11,532 bytes; confidence high; proposed factory ready with `fn_8012927C`.

| Original symbol / start | End exclusive | Bytes | Reconstructed alias | Observed behavior |
| --- | --- | ---: | --- | --- |
| [fn_80126BCC](artifacts/fn_80126BCC.txt) | `0x80126C5C` | 144 | `sound_debug_edit_scalar` | Descriptor type 0/1/8 edits halfword/byte through wrap helper; type 8 limit adjustment. |
| [fn_80126C5C](artifacts/fn_80126C5C.txt) | `0x80126CEC` | 144 | `sound_debug_edit_packed_pair` | Edit selected high/low packed 8-bit field according to selected debugger parameter. |
| [fn_80126CEC](artifacts/fn_80126CEC.txt) | `0x80126D80` | 148 | `sound_debug_edit_bank_link` | Edit high 4-bit bank or low 12-bit entry of packed link. |
| [fn_80126D80](artifacts/fn_80126D80.txt) | `0x80126DE8` | 104 | `sound_debug_toggle_flag` | Derive mask for descriptor types 3..7; changed-key bits toggle pointed halfword. Exact 104-byte C probe. |
| [fn_80126DE8](artifacts/fn_80126DE8.txt) | `0x80126DEC` | 4 | `sound_debug_edit_noop` | Four-byte empty callback in initialized editor table; not compiler admission evidence. |
| [fn_80126DEC](artifacts/fn_80126DEC.txt) | `0x80126EA4` | 184 | `sound_debug_wrap_short` | Apply small/large step from descriptor, directional changed keys and absolute choices; wrap to min/max. |
| [fn_80126EA4](artifacts/fn_80126EA4.txt) | `0x8012702C` | 392 | `sound_debug_edit_effect_float` | Select float parameter table/AUX record; apply key-controlled steps/range and flag dirty effect. |
| [fn_8012702C](artifacts/fn_8012702C.txt) | `0x80127150` | 292 | `sound_debug_edit_effect_integer` | Select integer chorus/delay parameter descriptor; step/clamp and mark AUX dirty. |
| [fn_80127150](artifacts/fn_80127150.txt) | `0x80127278` | 296 | `sound_debug_render_page` | Dispatch selected normal/MIDI/wavetable page and selected-field marker using debugger state and sound bank records. |
| [fn_80127278](artifacts/fn_80127278.txt) | `0x8012733C` | 196 | `sound_debug_render_entry_header` | Display dummy/type/request/note/flag header for selected sound entry. |
| [fn_8012733C](artifacts/fn_8012733C.txt) | `0x80127874` | 1336 | `sound_debug_render_sound_entry` | 1336-byte sound entry view: PATCH, NOTE, channel, priority, AUX, pan, volume, pitch, link and DLS/synth/AX values. |
| [fn_80127874](artifacts/fn_80127874.txt) | `0x80127B5C` | 744 | `sound_debug_render_midi_request` | 744-byte MIDI request/player view; TOP/NOW/LOP, tempo and state; lookup active player then fade display. |
| [fn_80127B5C](artifacts/fn_80127B5C.txt) | `0x80127C14` | 184 | `sound_debug_render_fade` | Display OUT/NOW/FDE/SPD fields of selected playback record. |
| [fn_80127C14](artifacts/fn_80127C14.txt) | `0x80128218` | 1540 | `sound_debug_render_stream` | 1540-byte stream inspection: DVD/DMA queues, nibble positions, stereo/type, parameters, loop/sample rate, four-slot state and fade. |
| [fn_80128218](artifacts/fn_80128218.txt) | `0x801282E4` | 204 | `sound_debug_draw_selection` | Draw selection marker at column/row derived from selected parameter +0x28 and page kind, unless flags disable it. |
| [fn_801282E4](artifacts/fn_801282E4.txt) | `0x801283A4` | 192 | `sound_debug_render_stream_slots` | Enumerate four 0x14C streams; NO MOVE versus seven state labels from 0x8023BFE8 and byte colors 0x80337848. |
| [fn_801283A4](artifacts/fn_801283A4.txt) | `0x80128944` | 1440 | `sound_debug_render_midi_channels` | 1440-byte 16-channel TRACK/NOTE ON/PRIO/PROG/VOL/EXPRESS/PAN/PITCH/MOD/HOLD/AUX matrix. |
| [fn_80128944](artifacts/fn_80128944.txt) | `0x80128D38` | 1012 | `sound_debug_render_wavetable` | 1012-byte WTREGION/WTART/WTSAMPLE fields, ADPCM index and encoded-length conversion; then envelope view. |
| [fn_80128D38](artifacts/fn_80128D38.txt) | `0x80128DEC` | 180 | `sound_debug_resolve_wavetable` | Resolve patch/region/articulation/sample/ADPCM pointers into debugger cache +0x73C..+0x750. |
| [fn_80128DEC](artifacts/fn_80128DEC.txt) | `0x80128F6C` | 384 | `sound_debug_render_envelope` | Display ADSR-like control/attack/release and playback volume/fade fields for selected synth voice. |
| [fn_80128F6C](artifacts/fn_80128F6C.txt) | `0x80128FBC` | 80 | `sound_debug_find_synth_voice` | Resolve selected request through voice registry; cache synth pointer +0x754 or use fallback. |
| [fn_80128FBC](artifacts/fn_80128FBC.txt) | `0x8012927C` | 704 | `sound_debug_render_aux` | 704-byte AUX A/B effect/status/allocation view and dispatch; display I.S.S.(SIT)/Stream(RIT) routing labels. |
| [fn_8012927C](artifacts/fn_8012927C.txt) | `0x80129384` | 264 | `sound_debug_render_reverb_hi` | Print six float high-reverb settings using game variadic renderer. Exact 264-byte C probe; unused first callback parameter retained. |
| [fn_80129384](artifacts/fn_80129384.txt) | `0x80129468` | 228 | `sound_debug_render_reverb_std` | Print five standard reverb float settings through variadic renderer. |
| [fn_80129468](artifacts/fn_80129468.txt) | `0x80129504` | 156 | `sound_debug_render_chorus` | Print three integer chorus fields. |
| [fn_80129504](artifacts/fn_80129504.txt) | `0x80129678` | 372 | `sound_debug_render_delay` | Print three-channel delay time/feedback/output integer fields. |
| [fn_80129678](artifacts/fn_80129678.txt) | `0x8012975C` | 228 | `sound_debug_render_reverb_dpl2` | Print five DPL2 reverb float settings. |
| [fn_8012975C](artifacts/fn_8012975C.txt) | `0x801298D8` | 380 | `sound_debug_render_master_volumes` | 380-byte six-selector BGM/SE/stream master volume view and current selection arrow. |

## game/stage_audio_controls_front

8 functions; 1,348 bytes; confidence high; proposed factory ready with `fn_801298D8`.

| Original symbol / start | End exclusive | Bytes | Reconstructed alias | Observed behavior |
| --- | --- | ---: | --- | --- |
| [fn_801298D8](artifacts/fn_801298D8.txt) | `0x80129984` | 172 | `game_audio_initialize` | Initialize AR/ARQ/sound, four ARAM slot bases and six master volumes. Exact 172-byte C probe. |
| [fn_80129984](artifacts/fn_80129984.txt) | `0x80129B5C` | 472 | `game_audio_load_stage_banks` | 472-byte stage filename patch/load: BGM and voice .bkr, SE .pcm/.blk; align arena and register banks. |
| [fn_80129B5C](artifacts/fn_80129B5C.txt) | `0x80129B94` | 56 | `game_audio_reset_effects` | Reset shared control, configure delay bus A, disable bus B. |
| [fn_80129B94](artifacts/fn_80129B94.txt) | `0x80129C20` | 140 | `game_audio_select_stage_effects` | Clear four game selection halfwords to -1; choose bus-B reverb/off from stage/game state; always bus-A delay. |
| [fn_80129C20](artifacts/fn_80129C20.txt) | `0x80129C9C` | 124 | `game_audio_configure_delay` | Populate three-channel bus-A delay parameters +0x418..+0x438; select bus 0/type 4. |
| [fn_80129C9C](artifacts/fn_80129C9C.txt) | `0x80129D10` | 116 | `game_audio_configure_reverb` | Populate bus-B standard reverb float parameters +0x328..+0x33C; select bus 1/type 2. |
| [fn_80129D10](artifacts/fn_80129D10.txt) | `0x80129DC8` | 184 | `game_audio_request` | Gate request on game flag, remap bank-0 entries, set pan/AUX overrides, invoke fn_8012032C; 652 direct call sites in 274 functions. |
| [fn_80129DC8](artifacts/fn_80129DC8.txt) | `0x80129E1C` | 84 | `game_audio_request_special` | Gate on game flag, set mode and override flags, invoke shared request wrapper. Exact 84-byte C probe. |

