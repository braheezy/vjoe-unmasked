# GX texture initialization recovery

Target: `dolphin/gx/fn_801EBC08` (628 bytes), preserved TWW GXInitTexObj candidate, unchanged Dolphin compiler profile.

The initial candidate had 11 differing bytes. A calibrated permuter run (score 277, 69 trials, 21 compiler errors, 60 seconds with two jobs) found no improvement. Six expression/type variants did not improve the baseline.

Removing unused `u32 c, d` declarations reduced the mismatch to one byte: this MWCC build retained eight bytes of stack allocation for those declarations. The final difference was the address extraction at function offset 0x154. Original `extrwi r0,r27,25,2` extracts pointer bits 2 through 26: `((u32)imagePtr & 0x3fffffffU) >> 5`. The donor candidate used an unmasked shift. Applying that mask produced exact equality.

Ordinary MATCH receipt: `scratch/dolphin/gx/fn_801EBC08/experiments/2de562574c9b4fb39345c5e4b932d8c7/result.json`. Original source preserved as `fn_801EBC08.before-recovery.c`. Experiments recorded in `scratch/gx-texture-shapes.json` and `scratch/gx-texture-layout.json`. Permuter session: `build/GVJE08/permuter/dolphin/gx/fn_801EBC08/recovery-20261117-49c083af`.

Submission `4b83055f946243768024373216290fef` passed independent review, private promoted/unit checks and canonical integration. Full DOL build/diff passed with original SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Function integrated; canonical counts: {"blocked": 257, "integrated": 4966, "ready": 155, "submitted": 145}.
