# Blocked font, scene and synth functions, November 30

The factory had 64 blocked functions at the start. Three had instruction differences confined to a small part of the function. The fourth, the font initializer, uses the same tiled glyph addressing as the font texel decoder. All comparisons used the assigned compiler and original relocated instruction bytes.

| Function | Original size | Differing bytes before | Differing bytes after |
| --- | ---: | ---: | ---: |
| `game/stage_scene_events_91_f7.fn_801665E4` | 1,188 | 4 | 0 |
| `dolphin/os_exi.fn_801C0A38` | 772 | 5 | 0 |
| `dolphin/os_exi.fn_801C0704` | 820 | 165 | 0 |
| `dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801DD16C` | 680 | 9 | 9 |

## Exact C replacements

The scene event sets the player's initial coordinates and copies two of them into other player fields. The original ends that block by storing X at offset `0x184`, then Y at `0x188`. Splitting the chained assignments and writing X, Y and Z before their two copies let ProDG schedule both stores correctly. The exact source also drops two floating-point register annotations from the archived candidate. The scratch receipt is `3c13454160b6404faf9e33e962a66ab0` and the independent review is in scene attempt 9.

In the font texel decoder, the saved CodeWarrior output exchanged the two operands of both a multiply and an AND. Inlining the destination nibble mask into the final pixel expression fixed the AND. Computing the tile pitch and source-row address before the per-pixel X coordinates fixed the multiply at `+0x234`. The four palette bytes have a single four-element array in the font header. The first exact submission lost an inline helper during source extraction. The second uses complete inline declarations and the font initializer's header layout. Its scratch receipt is `90a2531ad6a24292ae35248f26c5c00b`.

The font initializer first reached 16 differing bytes by using the existing sheet quotient to calculate the remainder and computing a signed tile pitch before each of the four destination addresses. The preserved seventh attempt records that intermediate result. Reconstructing the four writes as a single loop moved the eight-byte texel patch to the original stack offset, `r1+0x1c`. Computing the glyph column as `remainder - row * sheetColumn` left a swap between `r8` and `r30`. Declaring Y, X, row and remainder in that order recovered the original allocation and all 820 bytes. The shared font layout and cached encoding helper are declared before both font functions. Initializer attempt 8 passed independent review with scratch receipt `4a737e72d3e544b1a32ceebd9e57a179`. The two original word loads copy the halfwords `2abe 003d 003d 003d` into the local glyph patch.

## Remaining C candidate

For the synth controller, all nine differing bytes are in the three instructions at `+0x134` through `+0x13c`. The original initializes the sustain-loop counter, copies its zero to the null-slot register, then forms the note-row address. The saved candidate computes the address first and materializes two zeroes separately. Tests covered indexed note rows, explicit cursors, alternate sustain guards, inlined release and clear helpers, and local declaration orders. The closest source still differs in those same three instructions. Per-variant measurements are under `build/GVJE08/nov30-spike/fn_801DD16C/`.

## Final verification

All three reviews approved their replacements. The scene unit passed 162 replacement checks, and the font unit passed 130 with both font functions present. The final native build validated the manifest with 5,391 replacements. A separate byte comparison matched all 2,452,928 bytes of the rebuilt DOL against the disc original, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The final factory ledger has 61 blocked functions and 200 retained assembly decisions.
