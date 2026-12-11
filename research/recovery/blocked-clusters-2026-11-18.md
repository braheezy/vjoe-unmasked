# Blocked function triage

Snapshot of 196 blocked functions. Groups below use explicit terms in failure notes or open dependencies. A function can appear in several groups. Membership is a research lead, not proof of a common fix.

## GX decoder compiler profile — 11 

- dolphin/gx/fn_801EF968
- dolphin/gx/fn_801F0348
- dolphin/gx/fn_801F15D0
- dolphin/gx/fn_801F1714
- dolphin/gx/fn_801F20A8
- dolphin/gx/fn_801F2DB4
- dolphin/gx/fn_801F32F8
- dolphin/gx/fn_801F38C0
- dolphin/gx/fn_801F4C7C
- dolphin/gx/fn_801F4CA0
- dolphin/gx/fn_801F5128

## Switch table relocation — 12 

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D9F20
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC1C4
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC484
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DDC70
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E031C
- dolphin/gx/fn_801E8A80
- dolphin/gx/fn_801E9158
- dolphin/gx/fn_801E94B0
- dolphin/gx/fn_801E98C4
- dolphin/gx/fn_801E9BE0
- dolphin/gx/fn_801EB444
- dolphin/gx/fn_801EECF4

## Static data placement — 11 

- runtime/scalar_math/func_801B45C0
- runtime/scalar_math/func_801B60EC
- runtime/scalar_math/func_801B698C
- runtime/scalar_math/func_801B7384
- dolphin/os_exi/fn_801C2394
- dolphin/os_exi/fn_801C47C4
- dolphin/si_dvd/fn_801CCB6C
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CDB5C
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CE4D4
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CF7AC
- dolphin/gx/GXInit

## Peephole setting — 0 


## Compiler runtime or math inside GX — 13 

- dolphin/gx/fn_801F5554
- dolphin/gx/fn_801F55B0
- dolphin/gx/fn_801F5600
- dolphin/gx/fn_801F5620
- dolphin/gx/fn_801F59AC
- dolphin/gx/fn_801F5AD8
- dolphin/gx/fn_801F6208
- dolphin/gx/fn_801F6288
- dolphin/gx/fn_801F673C
- dolphin/gx/fn_801F6758
- dolphin/gx/fn_801F678C
- dolphin/gx/fn_801F6908
- dolphin/gx/fn_801F69E8

## Full inventory

- game/actor_controller_01_b3/fn_800194B0 — Fresh final ProDG 3.9.3 -O3 check retains 536 bytes with six differing bytes: cmpwi and flag store are reversed at +0x48/+0x4c. No improvement after 161 structured probes and bounded permuter searches. Best candidate and scheduler evidence preserved; no promotion.
- redhot/main_sub/fn_800E518C — Fresh ProDG 3.9.3 -O3 check retains 1884 bytes and 25 differing bytes; every byte from offset 0x17C through return matches. 221 structured probes and two bounded setup searches found no improvement. Candidate preserved; not promoted.
- redhot/main_sub/fn_800E58E8 — Fresh ProDG 3.9.3 -O3 check retains 992 bytes, frame 0x70, and 165 differing bytes; packing interval 0x204..0x337 remains exact. 70 structured probes found no improvement. Candidate preserved; not promoted.
- redhot/movie/fn_800E7168 — Retained the ABI-compatible 584-byte candidate with 27 initialization-byte differences. Fresh RTL identifies scheduling and local address-register allocation differences; no promotion.
- redhot/mvpl_sub/fn_800ED1D0 — Final ProDG 3.9.3 -O3 check retains 2076 bytes with 75 differences. Best candidate unchanged; fresh paired RTL evidence identifies the late address as a pre-reload scheduling tie. No promotion.
- game/stage_progression_support/fn_80113124 — ABI-correct candidate remains 3,116 bytes with eight differing bytes at +0x70/+0x74. Fresh receipt 22e8b26d46f643bda46637be939622c6; candidate and notes preserved, source unit unchanged, no promotion.
- game/upgrade_shop/fn_8011E47C — Improved from 10 to 8 differing bytes across 1356 bytes. Fresh ProDG 3.9.3 -O3 receipt e2ff68ab5cc14af6870d8a1af0bc09b2 confirms only two setup initializers remain swapped. Best candidate preserved; no promotion.
- game/upgrade_shop/fn_8011EF08 — Fresh ProDG 3.9.3 -O3 receipt 26433f6c4ce747b6ab2702b46131547e confirms 1024 bytes with 4 differing bytes: two idle-loop updates remain swapped. Best candidate preserved; no promotion.
- audio/sound_debugger_body/fn_801283A4 — Shared ABI correction is present. Improved the restored candidate from75 to16 differing bytes at the original1440-byte size. Remaining differences are table-address register allocation and scheduling in the voice-scan setup; candidate preserved, not promoted.
- game/stage_scene_events_001_026/fn_80133ACC — Improved from 16 to 8 differing bytes at 1,264 bytes. Fresh receipt dd790c24e6f94111a917472e2bea85cc confirms exact first and third loops; only the second-loop initializer swap remains. Best candidate preserved; not promoted.
- game/stage_event_027_sequence/fn_8013C228 — Preserved the best 7956-byte candidate at 16 differing bytes across eight instructions. Fresh pinned-compiler check confirms no improvement this pass; source, diagnostics and search evidence saved. Not promoted.
- game/stage_event_027_sequence/fn_8013E638 — Fresh pinned-compiler scratch check matches all 1184 bytes. Promotion remains blocked by fn_8013F12C’s incompatible fn_800D2FE4 declaration and three old-order calls; repairing that neighboring body is outside this workspace scope.
- game/stage_scene_events_028_054_front/fn_80148A48 — Final fresh 57cdd437ee174c639eac863b87887714 confirms valid 588-byte candidate/eight differences at +0x160..0x167. Invalid restored clobber candidate rejected; no promotion.
- game/stage_scene_events_028_054_front/fn_80148EC8 — Final fresh c38169df2ead4942b7857cb5c1158e84 confirms 1384 bytes/four differences from adjacent float-load order. Valid baseline preserved; no promotion.
- game/stage_scene_events_028_054_front/fn_80149430 — Final fresh 6f1a76cb719a46089176d4f1b96493ea confirms 1480 bytes/ten differences at +0x1F0..0x1FB, solely animation argument setup. Valid baseline preserved; no promotion.
- game/stage_scene_events_054_05e/fn_8014EDB4 — Fresh ProDG 3.9.3 -O3 check reproduced 4432 bytes with 16 differences in two call-argument schedules. Correct candidate and evidence preserved; not promoted.
- game/stage_scene_events_054_05e/fn_8015202C — Fresh ProDG 3.9.3 -O3 check retains 500 bytes with 11 call-setup differences. Best candidate preserved unpromoted; detailed diagnostics identify the scheduler tie-break causing the store/immediate reversal.
- game/stage_actor_environment_events/fn_8015A8AC — Fresh final check 4e871068562b449cb8bdfc4d9561b55d confirms 1044 bytes / 6 differences, unchanged: only the adjacent blend-store/timer-zero swap. Best candidate preserved; no promotion.
- game/stage_scene_events_91_f7/fn_801665E4 — Fresh ProDG 3.9.3 -O3: 1,188 bytes, 4 differing bytes. Best candidate preserved; not promoted.
- game/stage_scene_events_91_f7/fn_8016C734 — Fresh ProDG 3.9.3 -O3: 10,776 bytes, 24 differing bytes. Improved from 40. Best candidate preserved; not promoted.
- game/stage_scene_events_91_f7/fn_8016F25C — Fresh ProDG 3.9.3 -O3: 7,820 bytes, 4 differing bytes. Improved from 28. Best candidate preserved; not promoted.
- game/stage_scene_events_91_f7/fn_801739A8 — Fresh ProDG 3.9.3 -O3: 3,996 bytes, 2 differing bytes. Best candidate preserved; not promoted.
- game/stage_scene_events_91_f7/fn_80174A58 — Fresh ProDG 3.9.3 -O3: 7,440 bytes, 8 differing bytes. Improved from 31. Best candidate preserved; not promoted.
- game/stage_scene_events_91_f7/fn_801768A0 — Fresh ProDG 3.9.3 -O3: 3,456 bytes, 6 differing bytes. Best candidate preserved; not promoted.
- game/stage_scene_events_91_f7/fn_801799C4 — Fresh ProDG 3.9.3 -O3: 856 bytes, 18 differing bytes. Best candidate preserved; not promoted.
- game/stage_scene_menu_events/fn_801832C0 — Preserved the 1024-byte candidate with four differences confined to swapped final height/angle loads. Fresh pinned receipt 78b4971c06a34fee932410e72cb0f300; not promoted.
- game/stage_event_services/fn_8018CD04 — Final receipt fe44bfe5e3714a1c9374e2d1d7b7beb0 confirms 1,272 bytes with eight differences at +0x2C/+0x30. A fresh alternative repairs that pair but leaves only lfs/extsb reversed at +0x3C/+0x40. Both candidates preserved; no promotion.
- game/stage_scene_events_116_11c/fn_8019B58C — Fresh ProDG 3.9.3 -O3 receipt e65ae9034ae949b5ab6437604484cd56: 2416 bytes, six differences. li r3,2 and stw r7,8(r10) remain exchanged. Best candidate preserved unchanged; not promoted.
- game/title_menu_control/fn_8019DA58 — Fresh receipt 977aa86eabaf4bb8bda0adf54722c9ba confirms 660 bytes with six differences, solely two reversed constant loads. Best candidate and a new six-byte alternative preserved; not promoted.
- game/screen_effects_tail/fn_801AE72C — Fresh ordinary check 9ac03e95f56a449fa630fe1b8a8dfec2 compiles and relocates successfully. Path-length failure no longer occurs. Candidate remains blocked on 173 codegen byte differences; no promotion or new attempt launched.
- runtime/debug_monitor_support/func_801B03C8 — 228/240 bytes, 212 differing bytes. CPU-context candidate retains frame and global-address differences.
- runtime/debug_monitor_support/func_801B04B8 — 100/100 bytes, 58 differing bytes. Const-correct variadic declaration leaves frame, address and callback differences unchanged.
- runtime/debug_monitor_support/func_801B051C — Reduced diagnostic only:136/592 bytes,576 differences. Original invalid exits retain context in r31; normal exit restores incoming r31.
- runtime/debug_monitor_support/func_801B0D5C — 20/24 bytes, 12 differing bytes. Diagnostic lacks the caller-required CR0/r3/r4 outputs.
- runtime/debug_monitor_support/func_801B1FD8 — 56/56 bytes, 18 differing bytes. Diagnostic returns r3; original requires r12/r10/r0 outputs and preserved live registers.
- runtime/debug_monitor_support/func_801B2674 — 48/44 bytes, 33 differing bytes. Frame ordering, address formation and genuine variadic-call CR setup differ.
- runtime/debug_monitor_support/func_801B2700 — 380/340 bytes, 329 differing bytes. Original retains r5/r6 across read-word and deselect calls.
- runtime/debug_monitor_support/func_801B2854 — 72/72 bytes, 21 differing bytes. Call sequence matches; frame ordering and handler address formation differ.
- runtime/debug_monitor_support/func_801B289C — 144/136 bytes, 119 differing bytes. Original retains r5 across deselect; pinned C saves the result in r31.
- runtime/debug_monitor_support/func_801B2924 — 400/444 bytes, 406 differing bytes. Original retains r5 across poll and uses descending register saves.
- runtime/debug_monitor_support/func_801B2AE0 — 380/408 bytes, 367 differing bytes. Original retains r5 across poll and uses descending register saves.
- runtime/debug_monitor_support/func_801B2C80 — 84/84 bytes, 44 differing bytes. Typed interrupt forwarding retains frame and global-address differences.
- runtime/debug_monitor_support/func_801B2D28 — 20/20 bytes, 3 differing bytes. Only andi. versus clrlwi. remains; local bitfield-write search did not improve it.
- runtime/debug_monitor_support/func_801B2D3C — 64/64 bytes, 21 differing bytes. MMIO/call body matches; r4 LR framing differs from pinned r0 framing.
- runtime/debug_monitor_support/func_801B2D7C — 52/52 bytes, 21 differing bytes. MMIO/call body matches; r4 LR framing differs from pinned r0 framing.
- runtime/debug_monitor_support/func_801B2DB0 — 60/60 bytes, 21 differing bytes. MMIO/call body matches; r4 LR framing differs from pinned r0 framing.
- runtime/debug_monitor_support/func_801B2DEC — 48/48 bytes, 23 differing bytes. MMIO/call body matches; r4 LR framing differs from pinned r0 framing.
- runtime/debug_monitor_support/func_801B2E1C — 80/80 bytes, 14 differing bytes. All 64 bytes after the four-instruction prologue match.
- runtime/debug_monitor_support/func_801B2E6C — 112/112 bytes, 14 differing bytes. All 96 bytes after the four-instruction prologue match.
- runtime/debug_monitor_support/func_801B2EDC — 104/104 bytes, 14 differing bytes. All 88 bytes after the four-instruction prologue match.
- runtime/debug_monitor_support/func_801B2F44 — 100/100 bytes, 19 differing bytes. All 64 protocol-body bytes match; save set and frame ordering differ.
- runtime/debug_monitor_support/func_801B2FA8 — 112/112 bytes, 14 differing bytes. All 96 bytes after the four-instruction prologue match.
- runtime/debug_monitor_support/func_801B3018 — 104/104 bytes, 14 differing bytes. All 88 bytes after the four-instruction prologue match.
- runtime/debug_monitor_support/func_801B3080 — 164/164 bytes, 14 differing bytes. All 148 bytes after the four-instruction prologue match.
- runtime/scalar_math/func_801B45C0 — Preserved an fdlibm-style pow candidate. Fresh ProDG 3.9.3 -O3 check differs: 2064 versus 2072 bytes, 1642 differing bytes. Nothing promoted.
- runtime/scalar_math/func_801B4DD8 — codex worker timed out after 900 seconds
- runtime/scalar_math/func_801B5900 — Improved the preserved 268-byte candidate from 53 to 40 byte differences under ProDG 3.9.3 -O3. Fresh receipt 96f4cdc8c7e34a0fbd46eda1b6883cc6 confirms remaining differences. Candidates and notes preserved; no promotion.
- runtime/scalar_math/func_801B60EC — Preserved π/2 reduction candidates and evidence. Fresh ProDG 3.9.3 -O3 check produces 868 bytes with 426 differing bytes. No promotion or canonical edits.
- runtime/scalar_math/func_801B65E4 — Preserved π/2 reduction candidates and ABI evidence. Natural C emits 856/848 bytes but fails literal relocation: compiled .rodata bias corresponds to original .sdata. Explicit conversions relocate but remain DIFF. Nothing promoted.
- runtime/scalar_math/func_801B698C — Preserved a complete fdlibm-style reduction candidate. ProDG compiles 2220 bytes versus 2188 original; comparison stops because literal mapping excludes original .sdata constants. No promotion.
- runtime/scalar_math/func_801B7384 — Preserved full C reconstruction and seven experiment receipts. Native conversions encounter unsupported .sdata literal mapping. Explicit union conversions relocate but remain non-exact: final check produced 2160/2188 bytes with 1757 positional differences. No promotion.
- runtime/c_library_support/memset_like — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- runtime/c_library_support/func_801B9444 — Review rejected; candidate and history preserved
- runtime/c_library_support/func_801BA884 — build/GVJE08/obj/check/runtime/c_library_support/func_801BBC50.c:33: conflicting types for `fn_801F5600'
build/GVJE08/obj/check/runtime/c_library_support/func_801BBC50.c:26: previous declaration of `fn_801F5600'
ERROR runtime/c_library_support/func_801BBC50: compiler failed; see diagnostics above.
- runtime/c_library_support/func_801BA95C — codex worker timed out after 900 seconds
- dolphin/processor_os_startup/func_801BD854 — Fresh ordinary check remains 36/40 bytes with 9 differences. Real preceding FPR context gives diagnostic equality for all 40 bytes; a declaration alone does not, and current extraction discards the definition. Clean candidate preserved; no promotion.
- dolphin/processor_os_startup/func_801BD87C — Preserved adapted ClearArena C. Ordinary check differs by 20 bytes across five register moves. Authentic preceding SDK functions produce exact target bytes, confirming missing compilation context. No promotion performed.
- dolphin/processor_os_startup/fn_801BD9A4 — Reconstructed SDK InquiryCallback. Fresh isolated check differs by three bytes in one branch instruction. Preceding assembly context yields exact callback bytes diagnostically; candidate and evidence preserved, unpromoted.
- dolphin/os_exi/func_801BD9E0 — Reconstructed OSInit with pinned CodeWarrior 1.2.5n. Ordinary checking rejects generated ...bss.0 relocation. Independently resolving it through the verified original BSS anchor reproduces all 984 bytes exactly. Candidate and evidence preserved in scratch; nothing promoted.
- dolphin/os_exi/debug_panic — Fresh 300-byte literal candidate remains blocked on ...data.0; all 92 pool bytes equal the original referenced storage. No promotion.
- dolphin/os_exi/func_801BFE10 — ### mwcceppc.exe Compiler:
#    File: build\GVJE08\obj\check\dolphin\os_exi\fn_801C47B8.c
# ------------------------------------------------------------
#     240: extern SDKu32 lbl_80316D90[20];
#   Error:                               ^
#   identifier 'lbl_80316D90' redeclared
#   was declared as: 'void (*)(unsigned short, struct OSContext *, ...)[17]'
#   now declared as: 'unsigned long[20]'
#   Too many errors printed, aborting program

User break, cancelled...
ERROR dolphin/os_exi/fn_801C47B8: compiler failed; see diagnostics above.
- dolphin/os_exi/fn_801C0028 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/os_exi/fn_801C0704 — Improved from 211 to 207 differing bytes at 820 bytes. Fresh check 6935a4b263e34b6289dd0ae4f6b3472a confirms remaining register and scheduling differences. Candidate and evidence preserved under attempt3; no promotion.
- dolphin/os_exi/fn_801C1F84 — Reconstructed OSGetResetButtonState. Ordinary check cannot resolve __div2i. A scratch-only alias diagnostic reproduces all 664 bytes exactly; candidates and evidence preserved without promotion.
- dolphin/os_exi/fn_801C2394 — Ordinary extern candidate remains 308 bytes with four differences at +0x24. The recovered 308-byte static candidate still fails on ...bss.0; no promotion.
- dolphin/os_exi/fn_801C41E0 — Preserved OSTicksToCalendarTime candidates and evidence. Authentic preceding SDK assembly produces exact 516-byte target equality in a research probe; ordinary isolated checks remain blocked. Nothing promoted.
- dolphin/os_exi/fn_801C43E4 — Preserved a 736-byte C candidate. Diagnostic resolution of __div2i to fn_801B3170 matches every original byte; ordinary try rejects the unresolved helper symbol. Evidence saved in scratch; no promotion performed.
- dolphin/os_exi/fn_801C47C4 — Reconstructed reboot path and preserved candidates. Fresh ordinary check remains 832 bytes with 530 differing bytes. Static-storage diagnostic reduces differences to 63, but requires unsupported BSS relocation mapping. No promotion.
- dolphin/os_exi/fn_801C4B04 — Applied patch to 'src/dolphin/os_exi.c' with conflicts.
U src/dolphin/os_exi.c
- dolphin/os_exi/fn_801C4BF8 — Applied patch to 'src/dolphin/os_exi.c' with conflicts.
U src/dolphin/os_exi.c
- dolphin/os_exi/fn_801C5598 — Applied patch to 'src/dolphin/os_exi.c' with conflicts.
U src/dolphin/os_exi.c
- dolphin/os_exi/fn_801C5A64 — Applied patch to 'src/dolphin/os_exi.c' with conflicts.
U src/dolphin/os_exi.c
- dolphin/os_exi/fn_801C5D4C — Applied patch to 'src/dolphin/os_exi.c' with conflicts.
U src/dolphin/os_exi.c
- dolphin/os_exi/fn_801C5F20 — Applied patch to 'src/dolphin/os_exi.c' with conflicts.
U src/dolphin/os_exi.c
- dolphin/os_exi/fn_801C6130 — Review rejected; candidate and history preserved
- dolphin/si_dvd/fn_801C6B10 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/si_dvd/fn_801C85D8 — Donor-compatible float C remains 108/112 bytes with 83 differences; the restored double-temporary probe differs by 23 bytes. Authentic preceding matrix code still gives exact 112-byte diagnostic equality, but ordinary extraction cannot retain that context. No promotion.
- dolphin/si_dvd/fn_801C87F8 — Preserved C_MTXLookAt adaptation with existing ABI. Ordinary pinned compilation differs by 35 bytes across 396 bytes. Genuine donor source prefix produces exact symbol bytes, confirming translation-unit context sensitivity. No promotion.
- dolphin/si_dvd/fn_801C8984 — Preserved light-perspective matrix candidate. Ordinary check produces 204 bytes with 40 differences; authentic SDK translation-unit context reproduces all 204 bytes exactly. Not promoted.
- dolphin/si_dvd/fn_801C91F8 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/si_dvd/fn_801C9A3C — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/si_dvd/fn_801CB9F4 — ### mwcceppc.exe Compiler:
#    File: build\GVJE08\obj\check\dolphin\si_dvd\fn_801CBAA0.c
# ------------------------------------------------------------
#     155: extern volatile int lbl_80338390;
#   Error:                                 ^
#   identifier 'lbl_80338390' redeclared
#   was declared as: 'int'
#   now declared as: 'volatile int'
#   Too many errors printed, aborting program

User break, cancelled...
ERROR dolphin/si_dvd/fn_801CBAA0: compiler failed; see diagnostics above.
- dolphin/si_dvd/fn_801CBB00 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/si_dvd/fn_801CC6E4 — Preserved reconstructed C and 11 experiments. Ordinary checking fails on compiler-local .data string-pool relocation ...data.0. A diagnostic verifies all 112 pool bytes against the original and reproduces all 360 instruction bytes; this is not an ordinary MATCH. No promotion performed.
- dolphin/si_dvd/fn_801CC88C — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/si_dvd/fn_801CCB6C — Current restored candidate remains 132 bytes with 35 differences. Static-table context still gives exact diagnostic bytes but fails ordinary relocation on ...bss.0. New alias/constraint probes and a bounded argument-lifetime search found no improvement. No promotion.
- dolphin/si_dvd/fn_801CCDF0 — codex worker timed out after 900 seconds
- dolphin/si_dvd/fn_801CD68C — codex worker timed out after 900 seconds
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CDB5C — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CDB5C/experiments/e128accb8c3646dd835dd08901564efb/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801CDB5C
expected size: 0x4B0
compiled size: 0x4B0
DIFF
mismatched bytes: 375
  +0x0099: expected BD, got 9D
  +0x009D: expected DD, got BD
  +0x00A1: expected A5, got 84
  +0x00A5: expected C5, got A4
  +0x00A6: expected 2B, got 23
  +0x00A9: expected A3, got 83
  +0x00AD: expected DD, got BD
  +0x00B1: expected BD, got 9D
  +0x00B5: expected C6, got A5
  +0x00B9: expected A5, got 84
  +0x00BD: expected C5, got A4
  +0x00BE: expected 2B, got 23
  +0x00C1: expected A3, got 83
  +0x00C5: expected BD, got 9D
  +0x00C9: expected DD, got BD
  +0x00CD: expected A5, got 84
  +0x00D1: expected C5, got A4
  +0x00D2: expected 2B, got 23
  +0x00D5: expected A3, got 83
  +0x00D9: expected DD, got BD
  +0x00DD: expected BD, got 9D
  +0x00E1: expected C6, got A5
  +0x00E5: expected A5, got 84
  +0x00E9: expected C5, got A4
  +0x00EA: expected 2B, got 23
  +0x00ED: expected A3, got 83
  +0x00F1: expected BD, got 9D
  +0x00F5: expected DD, got BD
  +0x00F9: expected A5, got 84
  +0x00FD: expected C5, got A4
  +0x00FE: expected 2B, got 23
  +0x0101: expected A3, got 83

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CE4D4 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CE4D4/experiments/be1908959d394e0782a50b7a3e122311/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801CE4D4
expected size: 0x828
compiled size: 0x8B8
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CF7AC — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CF7AC/experiments/025c2244c1444e358f369609a59d488c/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801CF7AC
expected size: 0x32C
compiled size: 0x32C
DIFF
mismatched bytes: 420
  +0x0041: expected A5, got A6
  +0x009D: expected 86, got 87
  +0x00A4: expected 3C, got 57
  +0x00A5: expected 04, got A5
  +0x00A6: expected F8, got 10
  +0x00A7: expected 00, got 3A
  +0x00A8: expected 57, got 3C
  +0x00A9: expected A4, got 04
  +0x00AA: expected 10, got F8
  +0x00AB: expected 3A, got 00
  +0x00AC: expected 28, got 7C
  +0x00AD: expected 00, got 9E
  +0x00AE: expected 00, got 2A
  +0x00AF: expected 00, got 14
  +0x00B0: expected 7C, got 28
  +0x00B1: expected DE, got 00
  +0x00B2: expected 21, got 00
  +0x00B3: expected 2E, got 00
  +0x00B4: expected 40, got 90
  +0x00B5: expected 82, got E4
  +0x00B7: expected 0C, got 00
  +0x00B8: expected 54, got 40
  +0x00B9: expected C0, got 82
  +0x00BA: expected 01, got 00
  +0x00BB: expected CF, got 0C
  +0x00BC: expected 40, got 54
  +0x00BD: expected 82, got E0
  +0x00BE: expected 00, got 01
  +0x00BF: expected 58, got CF
  +0x00C0: expected 80, got 40
  +0x00C1: expected AD, got 82
  +0x00C2: expected 8E, got 00

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CFE10 — SDK51 audit: error: Unmapped relocation target ...bss.0 in /work/scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801CFE10/experiments/6fe1e3fb9879481c9ddd590961c6ff16/fn_801CFE10.o

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D49A8 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D49A8/experiments/cf3097cbfc964f148744a17ef50b99cf/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D49A8
expected size: 0x340
compiled size: 0x340
DIFF
mismatched bytes: 18
  +0x0004: expected 38, got 3C
  +0x0005: expected 60, got 80
  +0x0006: expected 00, got 80
  +0x0007: expected 00, got 32
  +0x0010: expected 3C, got 38
  +0x0011: expected 80, got 60
  +0x0012: expected 80, got 00
  +0x0013: expected 32, got 00
  +0x001C: expected 93, got 38
  +0x001D: expected E1, got 84
  +0x001E: expected 00, got C2
  +0x001F: expected 1C, got E0
  +0x0020: expected 3B, got 93
  +0x0021: expected E4, got E1
  +0x0022: expected C2, got 00
  +0x0023: expected E0, got 1C
  +0x0024: expected 38, got 3B
  +0x0025: expected 9F, got E4

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D4CFC — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D4CFC/experiments/2d76a02a05f749609ea93a222a388adc/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D4CFC
expected size: 0x3F8
compiled size: 0x3F8
DIFF
mismatched bytes: 4
  +0x0025: expected 00, got 04
  +0x0029: expected 04, got 80
  +0x002D: expected 80, got 84
  +0x002E: expected 22, got 02

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D58C4 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D58C4/experiments/8c6a937b675548c28b65b2a4409a3007/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D58C4
expected size: 0x268
compiled size: 0x26C
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6438 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6438/experiments/cff261461a0d4f8ab6a37bf39d626332/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D6438
expected size: 0x4EC
compiled size: 0x4EC
DIFF
mismatched bytes: 132
  +0x0049: expected 7E, got 74
  +0x00C9: expected 7E, got 74
  +0x00E1: expected A3, got E3
  +0x00F1: expected 35, got 77
  +0x00F5: expected 1E, got 54
  +0x00F8: expected 3A, got 3B
  +0x00F9: expected FE, got 34
  +0x00FD: expected 95, got D7
  +0x0100: expected 3B, got 3A
  +0x0101: expected E0, got A0
  +0x0105: expected 40, got 80
  +0x0109: expected A0, got E0
  +0x0111: expected 5A, got 5C
  +0x0115: expected 7C, got BE
  +0x0119: expected 53, got 93
  +0x011D: expected 80, got C0
  +0x0125: expected 7B, got 7D
  +0x0128: expected 7E, got 7F
  +0x0129: expected DE, got 14
  +0x012D: expected 23, got 03
  +0x0131: expected 30, got 11
  +0x0135: expected 16, got 38
  +0x0139: expected 03, got 23
  +0x013A: expected 83, got 8B
  +0x0149: expected 76, got 78
  +0x014D: expected B0, got B1
  +0x0155: expected 76, got 78
  +0x015D: expected D6, got D8
  +0x0161: expected B6, got B8
  +0x0165: expected 23, got 03
  +0x0169: expected 16, got 18
  +0x0171: expected 76, got 78

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6CC0 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D6CC0/experiments/db460bfb8ec5437192c296bc1d03be29/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D6CC0
expected size: 0x50C
compiled size: 0x4D4
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D72C8 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D72C8/experiments/4c6e9faf41b14aeea762ead0823be2cf/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D72C8
expected size: 0x70
compiled size: 0x70
DIFF
mismatched bytes: 16
  +0x0010: expected 93, got 7C
  +0x0011: expected C1, got 7F
  +0x0012: expected 00, got 1B
  +0x0013: expected 10, got 78
  +0x0014: expected 7C, got 93
  +0x0015: expected 7F, got C1
  +0x0016: expected 1B, got 00
  +0x0017: expected 78, got 10
  +0x0048: expected 7C, got 3B
  +0x0049: expected 7F, got E3
  +0x004A: expected 1B, got 00
  +0x004B: expected 78, got 00
  +0x004C: expected 7F, got 38
  +0x004D: expected C3, got 7E
  +0x004E: expected F3, got 00
  +0x004F: expected 78, got 00

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D73F8 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D73F8/experiments/fc356af8ebfe49ee9cdae63abf3fece3/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D73F8
expected size: 0x104
compiled size: 0xFC
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D74FC — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D74FC/experiments/e8222c445ceb47039aaca4b694d8e14a/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D74FC
expected size: 0x40C
compiled size: 0x40C
DIFF
mismatched bytes: 36
  +0x0022: expected 10, got 20
  +0x002A: expected 20, got 18
  +0x0032: expected 18, got 10
  +0x0061: expected 1C, got 1A
  +0x006D: expected 1C, got 1A
  +0x0075: expected 1A, got 1B
  +0x007D: expected 1A, got 1B
  +0x0085: expected 1B, got 1C
  +0x008D: expected 1B, got 1C
  +0x00D1: expected 80, got 5A
  +0x00D2: expected 07, got 00
  +0x0109: expected 83, got 63
  +0x010D: expected 93, got 74
  +0x0111: expected 7A, got 9A
  +0x0115: expected 63, got 83
  +0x0116: expected 9B, got A3
  +0x0129: expected B3, got B4
  +0x013D: expected 9A, got BA
  +0x0141: expected 83, got 63
  +0x014D: expected BA, got 9A
  +0x0189: expected 04, got 05
  +0x0195: expected 05, got 04
  +0x01DA: expected E0, got D0
  +0x028D: expected 1A, got 04
  +0x0291: expected 04, got 1A
  +0x0301: expected 57, got 77
  +0x0305: expected 77, got 97
  +0x034D: expected 97, got 77
  +0x0351: expected 60, got 80
  +0x0381: expected 74, got 73
  +0x038D: expected 74, got 73
  +0x0399: expected 14, got 13

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D7EA4 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D7EA4/experiments/7031c6afcf414360a1e973ed31d2dec7/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D7EA4
expected size: 0xFC
compiled size: 0xE4
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8058 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8058/experiments/37dcd8d60a15476485410b148e578685/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D8058
expected size: 0x70
compiled size: 0x70
DIFF
mismatched bytes: 6
  +0x0054: expected 38, got 80
  +0x0055: expected 60, got 01
  +0x0057: expected 01, got 1C
  +0x0058: expected 80, got 38
  +0x0059: expected 01, got 60
  +0x005B: expected 1C, got 01

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8FE8 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D8FE8/experiments/2a5b77b7db1d454a828a7feba8408f71/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D8FE8
expected size: 0x4D4
compiled size: 0x4D8
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D9E30 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D9E30/experiments/85914101113042268198ca17232b79ff/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D9E30
expected size: 0x70
compiled size: 0x70
DIFF
mismatched bytes: 6
  +0x0054: expected 38, got 80
  +0x0055: expected 60, got 01
  +0x0057: expected 01, got 1C
  +0x0058: expected 80, got 38
  +0x0059: expected 01, got 60
  +0x005B: expected 1C, got 01

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D9EA0 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D9EA0/experiments/253b8b3c69ad4c8a8a98897c9a5119aa/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801D9EA0
expected size: 0x80
compiled size: 0x80
DIFF
mismatched bytes: 28
  +0x0010: expected 93, got 3B
  +0x0011: expected C1, got E4
  +0x0013: expected 10, got 00
  +0x0014: expected 7C, got 93
  +0x0015: expected 7E, got C1
  +0x0016: expected 1B, got 00
  +0x0017: expected 78, got 10
  +0x0018: expected 7C, got 3B
  +0x0019: expected 9F, got C3
  +0x001A: expected 23, got 00
  +0x001B: expected 78, got 00
  +0x001D: expected 1F, got 04
  +0x002C: expected 7F, got 38
  +0x002D: expected E4, got 9F
  +0x002E: expected FB, got 00
  +0x002F: expected 78, got 00
  +0x003C: expected 7F, got 38
  +0x003D: expected E4, got 9F
  +0x003E: expected FB, got 00
  +0x003F: expected 78, got 00
  +0x004C: expected 7F, got 38
  +0x004D: expected E4, got 9F
  +0x004E: expected FB, got 00
  +0x004F: expected 78, got 00
  +0x005C: expected 7F, got 38
  +0x005D: expected E4, got 9F
  +0x005E: expected FB, got 00
  +0x005F: expected 78, got 00

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801D9F20 — SDK51 audit: error: Unsupported local .data object ...data.0: not a complete intra-function ADDR32 jump table

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC1C4 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC1C4/experiments/2d4bc6a6ad3748e8afc393f3835aa408/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DC1C4
expected size: 0x2C0
compiled size: 0x2C0
DIFF
mismatched bytes: 6
  +0x0041: expected 20, got 80
  +0x0045: expected 40, got 60
  +0x0049: expected 60, got 40
  +0x004D: expected 80, got 20
  +0x005D: expected 80, got A0
  +0x0061: expected A0, got 80

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC484 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DC484/experiments/ff3e764b088b4e938f28ba692ed2ec68/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DC484
expected size: 0x2D8
compiled size: 0x2D8
DIFF
mismatched bytes: 8
  +0x0274: expected 38, got 56
  +0x0275: expected 95, got A4
  +0x0276: expected 00, got 04
  +0x0277: expected 00, got 3E
  +0x0278: expected 38, got 56
  +0x0279: expected B4, got 85
  +0x027A: expected 00, got 04
  +0x027B: expected 00, got 3E

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DD16C — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DD16C/experiments/69b02a3ecece421086d197e6b949a7d1/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DD16C
expected size: 0x2A8
compiled size: 0x2A8
DIFF
mismatched bytes: 9
  +0x0134: expected 3B, got 7F
  +0x0135: expected A0, got 9F
  +0x0136: expected 00, got 02
  +0x0137: expected 00, got 14
  +0x0139: expected DD, got A0
  +0x013C: expected 7F, got 3B
  +0x013D: expected 9F, got C0
  +0x013E: expected 02, got 00
  +0x013F: expected 14, got 00

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DDC70 — SDK51 audit: error: Local jump tables require matching function extent

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DDE60 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DE144 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DE724 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DE724/experiments/03c921c133e44899821b2468b43df9d8/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DE724
expected size: 0x128
compiled size: 0x128
DIFF
mismatched bytes: 57
  +0x0003: expected C0, got B8
  +0x001D: expected C3, got E3
  +0x0021: expected 80, got C0
  +0x0029: expected E0, got 80
  +0x0031: expected 06, got 07
  +0x0039: expected C4, got E6
  +0x003C: expected 39, got 38
  +0x003D: expected 27, got C4
  +0x0044: expected 88, got 89
  +0x0045: expected E3, got 03
  +0x0053: expected 34, got 3C
  +0x0054: expected 54, got 55
  +0x0055: expected E7, got 08
  +0x0059: expected 03, got 23
  +0x0063: expected 30, got 38
  +0x0064: expected 7C, got 7D
  +0x0065: expected 88, got 09
  +0x0066: expected 3A, got 42
  +0x0069: expected E3, got 83
  +0x006F: expected 3C, got 44
  +0x0070: expected 88, got 89
  +0x0071: expected 04, got 08
  +0x0075: expected E8, got 84
  +0x007B: expected 38, got 40
  +0x007C: expected 7D, got 7C
  +0x007D: expected 07, got 80
  +0x0080: expected 54, got 55
  +0x0081: expected 00, got 08
  +0x0085: expected 86, got E7
  +0x0086: expected 02, got 42
  +0x008F: expected 30, got 38
  +0x0091: expected E7, got 00

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DEC84 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DEC84/experiments/b5df806212aa4844abfdafa7a428a1b7/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DEC84
expected size: 0x274
compiled size: 0x274
DIFF
mismatched bytes: 152
  +0x0003: expected 88, got E8
  +0x0007: expected 74, got 14
  +0x000B: expected 70, got 10
  +0x0025: expected C3, got E3
  +0x0085: expected 08, got 48
  +0x0090: expected 7D, got 1D
  +0x0091: expected 48, got 00
  +0x0092: expected F0, got 00
  +0x0093: expected 50, got 0E
  +0x0094: expected 55, got 7D
  +0x0095: expected 28, got 6C
  +0x0096: expected 08, got 5A
  +0x0097: expected 36, got 14
  +0x0098: expected 1C, got 55
  +0x0099: expected 00, got 29
  +0x009A: expected 00, got 08
  +0x009B: expected 0E, got 36
  +0x009C: expected 7D, got 54
  +0x009D: expected 6C, got 60
  +0x009E: expected 5A, got 08
  +0x009F: expected 14, got 36
  +0x00A1: expected 08, got 4A
  +0x00A2: expected 52, got F0
  +0x00A3: expected 14, got 50
  +0x00A4: expected 7D, got 7C
  +0x00A5: expected 08, got 6B
  +0x00A6: expected 5A, got 4A
  +0x00A8: expected 39, got 7C
  +0x00A9: expected 28, got 63
  +0x00AA: expected 00, got 52
  +0x00AB: expected 02, got 14
  +0x00AC: expected 7D, got 38

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DF54C — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801DF54C/experiments/19a5a01e56474c4e88338a32dc302c86/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DF54C
expected size: 0x2B0
compiled size: 0x2B4
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E031C — SDK51 audit: error: Unsupported local .data object ...data.0: not a complete intra-function ADDR32 jump table

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E1450 — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E1450/experiments/50fe4a40ba3f44dbae142f19d73dd4fb/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801E1450
expected size: 0xAC
compiled size: 0xB0
DIFF

- dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E385C — SDK51 audit: experiment: scratch/dolphin/vi_pad_ai_ar_ax_dsp_card/fn_801E385C/experiments/8777033a39604f63aba669de88742e1c/result.json
dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801E385C
expected size: 0xAC
compiled size: 0xAC
DIFF
mismatched bytes: 9
  +0x003D: expected C0, got E0
  +0x0045: expected 1E, got 1F
  +0x0049: expected E3, got C3
  +0x0069: expected 7E, got 7F
  +0x0075: expected 7E, got 7F
  +0x007D: expected 1E, got 1F
  +0x0081: expected 7E, got 7F
  +0x0085: expected E3, got C3
  +0x0086: expected FB, got F3

- dolphin/gx/GXInit — Preserved reconstructed candidates and evidence. Static-storage context reproduces all 2,192 bytes diagnostically, but ordinary checking rejects the unmapped BSS pool. No source promotion.
- dolphin/gx/GXSetGPFifo — MATCH dolphin/gx.fn_801F40D8 size=0x24
MATCH dolphin/gx.fn_801EAD14 size=0x28
MATCH dolphin/gx.fn_801EA478 size=0x28
MATCH dolphin/gx.fn_801ECE08 size=0x28
DIFF  dolphin/gx.__GXFlushTextureState expected=0x24 compiled=0x24
      mismatched bytes: 14
      +0x0004: expected 80, got 3C
      +0x0005: expected 8D, got A0
      +0x0006: expected A4, got CC
      +0x0007: expected 00, got 01
      +0x0008: expected 3C, got 98
      +0x0009: expected A0, got 05
      +0x000A: expected CC, got 80
      +0x000B: expected 01, got 00
- dolphin/gx/fn_801E8A80 — Preserved GXSetVtxDescv-style candidate and relocation evidence. Compilation succeeds, but ordinary checking rejects compiler-local jump table @63. Candidate is 880 bytes versus 884 original; nothing promoted.
- dolphin/gx/fn_801E9158 — Preserved a GXSetVtxAttrFmt candidate. Pinned CodeWarrior compilation produces 864 bytes versus 856 original bytes; ordinary checking stops on unsupported local jump-table relocation @21. Evidence saved under scratch/dolphin/gx/fn_801E9158/jump-table-blocker/. Nothing promoted.
- dolphin/gx/fn_801E94B0 — Preserved a donor-based GXSetVtxAttrFmtv candidate and evidence in scratch. Assigned CodeWarrior compilation succeeds at 884/888 bytes, but comparison stops on an unsupported local jump-table relocation. Codegen differences also remain; nothing promoted.
- dolphin/gx/fn_801E98C4 — Preserved a 640-byte GXGetVtxAttrFmt candidate. Independently validated switch-table relocation produces exact diagnostic bytes, but ordinary checking rejects the compiler-local .data table. No promotion.
- dolphin/gx/fn_801E9BE0 — Preserved a GXSetTexCoordGen2 candidate and evidence. Compilation succeeds, but comparison rejects anonymous .data switch-table relocation @68. Candidate is 744 bytes versus 720; no promotion performed.
- dolphin/gx/GXSetMisc — Worker interrupted before recording a result: Command '['git', 'worktree', 'add', '--detach', '/state/jobs/dc73220fc21c46968cceaf853bbf3f1d/work/build/GVJE08/harness/worktrees/dolphin/gx/GXSetMisc-remote-dc73220fc21c46968cceaf853bbf3f1d-attempt1', 'HEAD']' returned non-zero exit status 128.
- dolphin/gx/fn_801EAE6C — Final assigned-profile check b5af7ec458c347638d3da1db0f66d990 confirms 104 bytes with four r0/r7 operand differences. Best candidate restored; evidence preserved under attempt3. No promotion.
- dolphin/gx/fn_801EAED4 — MATCH dolphin/gx.fn_801F40D8 size=0x24
MATCH dolphin/gx.fn_801EAD14 size=0x28
MATCH dolphin/gx.fn_801EA478 size=0x28
MATCH dolphin/gx.fn_801ECE08 size=0x28
DIFF  dolphin/gx.__GXFlushTextureState expected=0x24 compiled=0x24
      mismatched bytes: 14
      +0x0004: expected 80, got 3C
      +0x0005: expected 8D, got A0
      +0x0006: expected A4, got CC
      +0x0007: expected 00, got 01
      +0x0008: expected 3C, got 98
      +0x0009: expected A0, got 05
      +0x000A: expected CC, got 80
      +0x000B: expected 01, got 00
- dolphin/gx/fn_801EB274 — MATCH dolphin/gx.fn_801F40D8 size=0x24
MATCH dolphin/gx.fn_801EAD14 size=0x28
MATCH dolphin/gx.fn_801EA478 size=0x28
MATCH dolphin/gx.fn_801ECE08 size=0x28
DIFF  dolphin/gx.__GXFlushTextureState expected=0x24 compiled=0x24
      mismatched bytes: 14
      +0x0004: expected 80, got 3C
      +0x0005: expected 8D, got A0
      +0x0006: expected A4, got CC
      +0x0007: expected 00, got 01
      +0x0008: expected 3C, got 98
      +0x0009: expected A0, got 05
      +0x000A: expected CC, got 80
      +0x000B: expected 01, got 00
- dolphin/gx/fn_801EB444 — Preserved reconstructed spotlight attenuation C and evidence. Ordinary check rejects MWCC local jump-table relocation @29; codegen differences also remain (404 versus 400 bytes). No promotion performed.
- dolphin/gx/fn_801EB980 — Preserved the reconstructed texture-format switch. Compilation produces 100 bytes and all 61 expected table target offsets, but the ordinary check rejects compiler-local .data relocation @31. No promotion performed.
- dolphin/gx/fn_801EC060 — MATCH dolphin/gx.fn_801F40D8 size=0x24
MATCH dolphin/gx.fn_801EAD14 size=0x28
MATCH dolphin/gx.fn_801EA478 size=0x28
MATCH dolphin/gx.fn_801ECE08 size=0x28
DIFF  dolphin/gx.__GXFlushTextureState expected=0x24 compiled=0x24
      mismatched bytes: 14
      +0x0004: expected 80, got 3C
      +0x0005: expected 8D, got A0
      +0x0006: expected A4, got CC
      +0x0007: expected 00, got 01
      +0x0008: expected 3C, got 98
      +0x0009: expected A0, got 05
      +0x000A: expected CC, got 80
      +0x000B: expected 01, got 00
- dolphin/gx/fn_801ECEDC — Improved candidate to 204/204 bytes with six differences in tail scheduling and register allocation. Fresh pinned check 3c8cdd469378407093171199f2929845 confirms DIFF. Candidate and evidence preserved; no promotion.
- dolphin/gx/fn_801ED374 — The patch is narrowly scoped and has genuine exact 84-byte match evidence for the submitted body. The function signature does not match the available GXSetAlphaCompare type evidence, so the ABI review is incomplete.; The definition uses int for the fifth parameter ref1, while the inspected SDK declaration uses u8. The assembly’s masking shows only the low byte is used, but does not support widening the parameter type. Several callers also declare the fourth parameter as unsigned char although the evidence supports an int comparison enum; these cross-unit declaration discrepancies are recorded in the attempt notes and remain unresolved.
- dolphin/gx/fn_801ED44C — MATCH dolphin/gx.fn_801F40D8 size=0x24
MATCH dolphin/gx.fn_801EAD14 size=0x28
MATCH dolphin/gx.fn_801EA478 size=0x28
MATCH dolphin/gx.fn_801ECE08 size=0x28
DIFF  dolphin/gx.__GXFlushTextureState expected=0x24 compiled=0x24
      mismatched bytes: 14
      +0x0004: expected 80, got 3C
      +0x0005: expected 8D, got A0
      +0x0006: expected A4, got CC
      +0x0007: expected 00, got 01
      +0x0008: expected 3C, got 98
      +0x0009: expected A0, got 05
      +0x000A: expected CC, got 80
      +0x000B: expected 01, got 00
- dolphin/gx/fn_801ED654 — Small-data relocation recheck reaches comparison: expected size: 0x21C
compiled size: 0x20C
DIFF
- dolphin/gx/fn_801EDCFC — MATCH dolphin/gx.fn_801F40D8 size=0x24
MATCH dolphin/gx.fn_801EAD14 size=0x28
MATCH dolphin/gx.fn_801EA478 size=0x28
MATCH dolphin/gx.fn_801ECE08 size=0x28
DIFF  dolphin/gx.__GXFlushTextureState expected=0x24 compiled=0x24
      mismatched bytes: 14
      +0x0004: expected 80, got 3C
      +0x0005: expected 8D, got A0
      +0x0006: expected A4, got CC
      +0x0007: expected 00, got 01
      +0x0008: expected 3C, got 98
      +0x0009: expected A0, got 05
      +0x000A: expected CC, got 80
      +0x000B: expected 01, got 00
- dolphin/gx/fn_801EE1D0 — Small-data relocation recheck reaches comparison: expected size: 0x104
compiled size: 0x104
DIFF
mismatched bytes: 18
  +0x0035: expected 6D, got 2D
  +0x0039: expected 40, got 00
  +0x003C: expected C0, got C1
  +0x003D: expected 0D, got 6D
  +0x0041: expected 2D, got 4D
  +0x0047: expected F2, got 72
  +0x004D: expected E4, got 04
  +0x004F: expected F2, got 72
  +0x0054: expected ED, got EC
  +0x0055: expected 01, got E1
  +0x0059: expected C0, got CB
  +0x0062: expected 38, got 00
  +0x0069: expected 00, got 0B
  +0x006D: expected AA, got A8
  +0x006F: expected F2, got 72
  +0x0075: expected 69, got 6A
  +0x0076: expected 40, got 38
  +0x007D: expected 49, got 4A
- dolphin/gx/fn_801EECF4 — Preserved reconstructed counter/metric candidate and diagnostics. Byte comparison stops at an unsupported compiler-local jump-table relocation; counter sampling also retains codegen differences. Nothing promoted.
- dolphin/gx/fn_801EF968 — Reconstructed the recursive decoding-tree builder. Fresh pinned MWCC check remains DIFF: 1536 versus 1556 bytes, with different stack/save conventions suggesting a compiler-profile mismatch. Candidates and evidence preserved; source unchanged.
- dolphin/gx/fn_801EFF7C — Preserved candidate freshly rechecks at 96 bytes with 11 differences from a three-instruction scheduling rotation. Final receipt: 6db4e6d38c4b49fd98a73248d43f87a4. Evidence saved; no promotion.
- dolphin/gx/fn_801F001C — Preserved C reconstruction and experiment receipts. Final pinned MWCC check produces 116 bytes versus 112 original, with persistent frame, pointer-copy, addressing, and epilogue differences. No promotion.
- dolphin/gx/fn_801F008C — codex worker timed out after 900 seconds
- dolphin/gx/fn_801F0348 — Preserved a Huffman image-decoder candidate: 440 versus 472 bytes, with 416 differing bytes. Suspected compiler optimization/profile mismatch remains unproved. No source promotion or canonical edits.
- dolphin/gx/fn_801F0520 — Preserved best138.c: 924/928 bytes, 138 differing bytes, improved from 139. Fresh receipt 5b38cc99d0c9466eab2884c58e6e0e15. No promotion.
- dolphin/gx/fn_801F08C0 — Fresh CodeWarrior 1.2.5n check confirms 280 bytes with 17 differences in vertical-pass register allocation and scheduling. Best candidate restored and preserved; no promotion.
- dolphin/gx/fn_801F0B88 — Preserved C reconstruction and eight pinned-profile checks. Best fresh check emits 556 versus 552 bytes, with 429 differing bytes. Persistent entry, frame, and epilogue differences suggest an unproven compiler-profile mismatch. Nothing promoted.
- dolphin/gx/fn_801F0DB0 — Preserved 632-byte C candidate; final pinned CodeWarrior check differs by 82 bytes. Frame layout and entry/exit scheduling remain incompatible. No promotion.
- dolphin/gx/fn_801F1028 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/gx/fn_801F15D0 — Preserved reconstructed C and evidence in scratch. Best fresh check: 324 bytes, 71 differences. Four source shapes retain a probable compiler mismatch: pinned MWCC emits a 32-byte mflr-first frame versus the original 16-byte stwu-first frame. No promotion.
- dolphin/gx/fn_801F1714 — Preserved C candidate and five checks. Final check differs: 216 compiled bytes versus 220 original. Assigned MWCC emits a 56-byte frame with stmw/lmw; original uses a 32-byte frame with _savegpr_27/_restgpr_27. Nothing promoted.
- dolphin/gx/fn_801F17F0 — Preserved reconstruction and four check receipts. Best candidate is 244 bytes with 202 differing bytes. Original uses save/restore helper calls; assigned MWCC emits stmw/lmw. No replacement promoted.
- dolphin/gx/fn_801F18E4 — Pinned MWCC emits 32/36 bytes: 27 differing overlapping bytes and 4 missing bytes. Original unrolled indexed-update copies remain unmatched. Candidate preserved; no promotion.
- dolphin/gx/fn_801F1908 — Preserved improved candidate and 68 probes. Fresh pinned MWCC check: 312 versus 292 bytes, 258 differing bytes. No promotion; compiler mismatch remains unproved.
- dolphin/gx/fn_801F1A2C — Preserved pipelined packed-byte averaging C. Final assigned MWCC check: 336 bytes versus 276 expected, with 296 differing bytes. No promotion.
- dolphin/gx/fn_801F1B40 — Preserved valid packed interpolation C and evidence in scratch. Final pinned CodeWarrior check produced 396 bytes versus 372, with 339 differing bytes. No promotion.
- dolphin/gx/fn_801F1CB4 — Preserved a 1,012-byte candidate with 197 differing bytes, improved from 207. Fresh receipt: e78252fb31b64e2a900f6c0526d09017. Remaining differences involve frame size, registers, and scheduling. No promotion.
- dolphin/gx/fn_801F20A8 — Preserved reconstructed C and evidence. Fresh pinned check produced 1804 bytes versus 1704 expected. Target uses a 0xD0 frame and register-save helpers; candidate uses a 0xF8 frame and stmw/lmw. Compiler-profile mismatch suspected; nothing promoted.
- dolphin/gx/fn_801F2750 — Remote worker infrastructure: Runner heartbeat expired; evidence retained on runner
- dolphin/gx/fn_801F29C8 — Preserved candidate freshly rechecked: 1008 bytes versus 1004, with 149 differing bytes. Pixel section remains exact. Saved all experiments and checkpoint; no promotion.
- dolphin/gx/fn_801F2DB4 — Preserved candidate produces 396 bytes with 74 differing bytes. The 128-byte summation sequence matches exactly; persistent frame and save/restore differences suggest a compiler-profile mismatch. Nothing promoted.
- dolphin/gx/fn_801F2F40 — Preserved reconstructed C and evidence. Best same-size candidate differs in 430/520 bytes. Suspected compiler-profile mismatch: assigned MWCC emits stmw/lmw with a 0x68 frame; original uses save/restore helpers with a 0x50 frame. Nothing promoted.
- dolphin/gx/fn_801F32F8 — Preserved reconstructed Huffman/run-length decoder and evidence in scratch. Fresh pinned MWCC check produced 1476/1480 bytes with 882 differing bytes. Persistent stack/save conventions suggest a compiler-profile mismatch. No promotion.
- dolphin/gx/fn_801F38C0 — Preserved a three-plane motion-decoder candidate. Best check produced 1528 versus 1524 bytes with 1264 differing bytes. All probes emit stmw/lmw instead of the original save/restore helper calls. No promotion.
- dolphin/gx/fn_801F3EB4 — Reconstructed clamp and reciprocal table initialization. Final pinned CodeWarrior check produced 672 bytes versus 548 expected, with 579 differing bytes. Candidates and evidence preserved in assigned scratch; nothing promoted.
- dolphin/gx/fn_801F40FC — Pinned MWCC 1.2.5n final check remains 104 bytes with 37 differences. Restored incoming C/header exactly and preserved all evidence. Final receipt: 9a97ffdf971b4c438964bf6cc36fc5d4. No promotion.
- dolphin/gx/fn_801F4164 — Preserved improved 1,732-byte candidate: fresh MWCC 1.2.5n check reports 259 differing bytes, down from 275. Stack, register allocation, and scheduling remain unmatched. Source stub remains unpromoted.
- dolphin/gx/fn_801F4828 — Preserved reconstructed C and experiment evidence. Fresh assigned-profile check produces 1108 bytes with 102 byte differences; 824 consecutive table-initialization bytes match. Persistent 40-byte versus original 32-byte frame warrants compiler investigation. Nothing promoted.
- dolphin/gx/fn_801F4C7C — Pinned MWCC emits 36/36 bytes with 24 differing bytes. Its 8-byte frame differs from the original 16-byte frame; entry/exit ordering also differs. Candidate preserved; no promotion.
- dolphin/gx/fn_801F4CA0 — Preserved reconstructed C and 11 checks. Best candidate is 1156/1160 bytes with 155 differences. Pinned compiler consistently generates different stack frames and register saves. Nothing promoted.
- dolphin/gx/fn_801F5128 — Preserved ADPCM decoder reconstruction and seven pinned MWCC checks. Best candidate is 1072 versus 1068 bytes, with 908 differing bytes. Compiler assignment is suspect but unproven. No promotion performed.
- dolphin/gx/fn_801F5554 — Preserved console-write candidate and evidence in scratch. Three CodeWarrior source shapes produced identical 100-byte output versus the original 92 bytes. Assembly and existing region research suggest a runtime compiler classification mismatch. Nothing promoted.
- dolphin/gx/fn_801F55B0 — Preserved the reconstructed file-output dispatcher and experiment evidence. Best candidate is 80 bytes with 64 differing bytes. Persistent prologue/epilogue differences and existing runtime research suggest a compiler-profile mismatch. No promotion or canonical edits.
- dolphin/gx/fn_801F5600 — Pinned MWCC emits 32/32 bytes with 20 differing bytes, all in compiler-generated entry/exit ordering. Candidate preserved; no promotion.
- dolphin/gx/fn_801F5620 — Preserved a reconstructed double fmod candidate and five fresh MWCC checks. All differ from the 908-byte oracle. Assembly and existing region evidence suggest an SN runtime compiler mismatch; no source was promoted.
- dolphin/gx/fn_801F59AC — Reconstructed fdlibm-style log10. Assigned MWCC probes retain systematic prologue and fused-arithmetic differences. Closest candidate: 276/300 bytes, 256 byte differences. Candidates and evidence preserved; nothing promoted.
- dolphin/gx/fn_801F5AD8 — Preserved a complete fdlibm-style powf candidate. Fresh assigned-profile check resolves all relocations but produces 1900 versus 1840 bytes, with 1683 differing bytes. Systematic prologue, CR, and arithmetic differences suggest a compiler-classification mismatch. Evidence remains in scratch; nothing promoted.
- dolphin/gx/fn_801F6208 — Preserved tanf-like reconstruction and seven pinned MWCC checks. Final candidate produces 124/128 bytes with 102 differing bytes; relocations resolve. Systematic compiler-style differences remain. Nothing promoted.
- dolphin/gx/fn_801F6288 — Preserved logarithm reconstruction and 10 experiments. Clean assigned-profile check produces 684 bytes versus 656; no promotion. Compiler mismatch is suspected but unproven.
- dolphin/gx/fn_801F6518 — Reconstructed float tangent kernel and preserved candidates. Fresh pinned-profile check produces 596 bytes versus 548 original. All candidates lack the original’s 17 fused multiply-add instructions and differ in stack setup, indicating a compiler-profile mismatch. Nothing promoted.
- dolphin/gx/fn_801F673C — Pinned MWCC emits 32/28 bytes: 18 differing overlapping bytes and 4 excess bytes. Indexed load, bit test and registers remain unmatched. Candidate preserved; no promotion.
- dolphin/gx/fn_801F6758 — Pinned MWCC emits 52/52 bytes with 30 differing bytes in stack framing, argument setup and registers. SDA21 and REL24 resolve. Candidate preserved; no promotion. Downstream integer-result ABI is now supported by explicit count returns.
- dolphin/gx/fn_801F678C — Preserved an aligned-word memcmp candidate and four fresh CodeWarrior checks. Best result is 136/144 bytes with 110 differing bytes. Evidence suggests a runtime compiler boundary within the coarse GX unit; no promotion.
- dolphin/gx/fn_801F681C — Preserved overlap-safe memory-copy C. Diagnostic ProDG 3.9.3 -O3 reproduces all 236 bytes exactly; assigned MWCC produces 512 bytes. No promotion or canonical edits.
- dolphin/gx/fn_801F6908 — Reconstructed strncmp behavior. Seven pinned MWCC checks differ; final candidate emits 204/224 bytes. Original patterns resemble integrated ProDG runtime strcmp. Candidates and evidence preserved; no promotion.
- dolphin/gx/fn_801F69E8 — Reconstructed strncpy semantics and preserved three candidates. All differ under pinned MWCC; libc neighbors and instruction patterns suggest an SN/ProDG runtime tail. Compiler identity remains unproven. Nothing promoted.
