# Blocked-function audit, November 25

> [Final outcomes](index.md) cover the completed build. Intermediate distances below refer to earlier candidates.


Surveyed the full 71-entry blocked ledger after the SN monitor retention. The
monitor entry was already investigated separately. The title-menu saved exact
candidate went directly to the normal submission checks; the other 69 entries
were inspected by the scan below. Compiler assignments and comparison rules
were unchanged. No assembly-retention decisions were made in this pass.

## Recovery candidates

- `game/title_menu_control.fn_8019DA58`: recovered the stronger exact experiment
  `d47b8634e99e4de0a7271055fd10f130` from the timed-out sixth attempt (660 bytes).
  Submission `422fc488cb0843a3baebce78be0ee318` supplies independent review and
  promoted-source, unit and full-DOL verification. All passed; integrated.
- `dolphin/os_exi.func_801BD9E0`: checkpoint C matches all 984 bytes. Its initial
  submission dropped the `OSInitDriveStorage lbl_80316D40` definition and failed
  promoted-source checking at 976 bytes. Resubmitted with the existing explicit
  per-function pragma context around the storage definition and function.
  Corrected submission `a2fc619763dc4753a4e8d2262bc14e99` passes fresh scratch
  and promoted-source checks. Its independent reviewer rejected the declaration
  of `lbl_80338258` as a pointer: assembly stores a byte-derived scalar there
  and puts its address in `lbl_80338254`. The next submission declares it as
  `SDKu32`, removes the integer-to-pointer cast, and takes its address directly.
  Final submission `8d231a6b8b544f0fb59dbce07a30c344` passed independent review,
  exact scratch/promoted checks and all 127 unit replacement checks, then
  integrated through the coordinator. Scratch equality alone was not accepted.

## Rechecks

Each row checks the latest checkpoint and, when distinct, its lowest-distance
saved experiment. This is not an exhaustive search through older attempts.
Scores count differing overlapping bytes plus absolute size difference.
A missing score means no comparison could be completed. Full inputs, output
objects and byte receipts remain VM-local under
`build/GVJE08/blocked-audit-nov25/results.json` and its per-function directories.
The scan and follow-up generators are in `scratch/blocked-audit-nov25/`.

| Unit | Function | Best fresh score | Checks |
| --- | --- | ---: | ---: |
| audio/sound_debugger_body | fn_801283A4 | 2 | 2 |
| dolphin/gx | fn_801ECEDC | 6 | 1 |
| dolphin/gx | fn_801ED654 | 7 | 1 |
| dolphin/gx | fn_801EF968 | 1325 | 1 |
| dolphin/gx | fn_801F008C | 612 | 1 |
| dolphin/gx | fn_801F0348 | 416 | 1 |
| dolphin/gx | fn_801F0520 | 138 | 1 |
| dolphin/gx | fn_801F09D8 | 285 | 1 |
| dolphin/gx | fn_801F1028 | 471 | 1 |
| dolphin/gx | fn_801F12C8 | 408 | 1 |
| dolphin/gx | fn_801F1714 | 124 | 1 |
| dolphin/gx | fn_801F17F0 | 202 | 1 |
| dolphin/gx | fn_801F1CB4 | 197 | 1 |
| dolphin/gx | fn_801F20A8 | 1469 | 1 |
| dolphin/gx | fn_801F2750 | 265 | 1 |
| dolphin/gx | fn_801F29C8 | 149 | 1 |
| dolphin/gx | fn_801F2F40 | 345 | 1 |
| dolphin/gx | fn_801F3148 | 324 | 1 |
| dolphin/gx | fn_801F32F8 | 882 | 1 |
| dolphin/gx | fn_801F38C0 | 1264 | 1 |
| dolphin/gx | fn_801F3EB4 | 417 | 1 |
| dolphin/gx | fn_801F4164 | 259 | 1 |
| dolphin/gx | fn_801F4CA0 | 155 | 1 |
| dolphin/gx | fn_801F5620 | 684 | 1 |
| dolphin/gx | fn_801F59AC | 256 | 1 |
| dolphin/gx | fn_801F5AD8 | 1683 | 1 |
| dolphin/gx | fn_801F6208 | 102 | 1 |
| dolphin/gx | fn_801F6288 | 576 | 1 |
| dolphin/gx | fn_801F6518 | 538 | 1 |
| dolphin/os_exi | fn_801C0704 | 165 | 2 |
| dolphin/os_exi | fn_801C0A38 | 5 | 1 |
| dolphin/os_exi | fn_801C2394 | local BSS relocation | 1 |
| dolphin/os_exi | fn_801C41E0 | 28 | 2 |
| dolphin/os_exi | fn_801C47C4 | 63 | 1 |
| dolphin/os_exi | func_801BD9E0 | 0 | 1 |
| dolphin/si_dvd | fn_801C6B10 | missing checkpoint | 0 |
| dolphin/si_dvd | fn_801CCDF0 | 48 | 2 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801CDB5C | 172 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801CF7AC | 420 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801CFE10 | 17 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801D49A8 | 18 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801D58C4 | 219 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801D6438 | 76 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801D8FE8 | 49 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801DD16C | 9 | 1 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | fn_801E1450 | 144 | 1 |
| game/actor_controller_01_b3 | fn_800194B0 | 6 | 2 |
| game/actor_controller_03_b4 | fn_80026184 | 2 | 1 |
| game/save_load_menu | fn_8011A468 | 4 | 2 |
| game/screen_effects_tail | fn_801AE72C | 173 | 2 |
| game/stage_actor_environment_events | fn_8015A8AC | 6 | 2 |
| game/stage_scene_events_001_026 | fn_80133ACC | 8 | 2 |
| game/stage_scene_events_116_11c | fn_8019B58C | 6 | 2 |
| game/stage_scene_events_91_f7 | fn_801665E4 | 4 | 1 |
| game/stage_scene_events_91_f7 | fn_8016C734 | 8 | 1 |
| game/stage_scene_events_91_f7 | fn_801768A0 | 6 | 2 |
| game/stage_scene_events_91_f7 | fn_801799C4 | 18 | 1 |
| game/stage_scene_menu_events | fn_801832C0 | 4 | 2 |
| redhot/main_sub | fn_800E518C | 25 | 2 |
| redhot/main_sub | fn_800E58E8 | 165 | 2 |
| redhot/movie | fn_800E7168 | 27 | 1 |
| redhot/mvpl_sub | fn_800ED1D0 | 75 | 2 |
| runtime/scalar_math | func_801B45C0 | 1311 | 1 |
| runtime/scalar_math | func_801B4DD8 | 29 | 2 |
| runtime/scalar_math | func_801B5900 | 20 | 1 |
| runtime/scalar_math | func_801B60EC | 414 | 2 |
| runtime/scalar_math | func_801B65E4 | 484 | 1 |
| runtime/scalar_math | func_801B698C | 873 | 1 |
| runtime/scalar_math | func_801B7384 | 1197 | 1 |

## Follow-up findings

`fn_801ECEDC` remains six bytes away at 204 bytes. Sixteen typed-slot-pointer
variants tested its saved next hypothesis: carrying the BP slot through the
loop, deriving its adjacent map word as `slot[-1]`, and varying the final load.
They scored 59–118, worse than the preserved baseline. No source was promoted.
The isolated inputs and receipts are in that function’s `slot-probes/` directory.

`fn_801C2394` still fails on an unmapped local `.bss` relocation; it needs
storage-identity evidence. `fn_801C6B10` has no local checkpoint after its remote
runner failure. `fn_801832C0` has a parse error in the latest scratch C, but its
saved best experiment still compiles and differs by four bytes. `fn_801C41E0`
has an unresolved `__mod2i` in its latest candidate; its saved alternative
compiles with 28 differing bytes. Preserve those alternatives when resuming.

## Final outcome

Both recovered C functions are independently approved and integrated: 660 bytes
for `fn_8019DA58` and 984 bytes for `func_801BD9E0`, totaling 1,644 bytes.
The final native build validated 5,383 replacements and passed the full DOL
comparison. A separate complete byte comparison also passed; the original and
rebuilt DOL SHA-1 is `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
The canonical ledger now has 69 blocked functions, down from 71 at the start
of this pass. No new retained-assembly decisions were made.
