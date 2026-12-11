# Synth controller, AX reverb and Hudson decoder recovery

## Dolphin audio

All three functions use the existing Dolphin SDK CodeWarrior GC/1.2.5n profile with its release optimization flags (`-O4,p`).

| Function | Role | Original text | Previous byte differences |
| --- | --- | ---: | ---: |
| `fn_801DD16C` | MIDI controller dispatch | 680 bytes | 9 |
| `fn_801D6438` | Three-channel high-quality reverb initialization | 1,260 bytes | 76 |
| `fn_801D8FE8` | Four-channel high-quality reverb initialization | 1,236 bytes | 49 |

The synth controller stores each incoming value in the channel's controller table. On sustain-pedal release it walks the 128 key slots for that channel. Other controller numbers release all channel notes or update volume, expression and auxiliary-send attenuation. Compiling the two note-release paths as explicit inline functions reproduced the original register lifetimes. The C entry point accepts the same byte pointer as the existing callers. The note table and voice flags stay in the existing synth state. [SDK controller source](https://github.com/doldecomp/dolsdk2004/blob/2328b4164b1a98422a2255d83ce9a5a7548990cc/src/syn/synctrl.c)

Both reverb functions share a delay-line layout and two inline helpers. One allocates and clears the sample buffer, the other converts a lag in samples to a wrapping byte offset. The three-channel initializer takes an extra crosstalk parameter. The four-channel version uses its own length table and initializes twelve comb and twelve all-pass filters. Each original table stays with its split data owner. After sharing the delay-line type, the neighboring reverb update routines `fn_801D6924` and `fn_801D94BC` reproduced all 524 and 488 bytes respectively. [Three-channel reference](https://github.com/doldecomp/melee/blob/18a0aaad565d8c6433df1d2e0907b2a04698a6ad/libs/dolphin/src/dolphin/axfx/reverb_hi.c) · [Four-channel reference](https://github.com/doldecomp/dolsdk2004/blob/2328b4164b1a98422a2255d83ce9a5a7548990cc/src/axfx/reverb_hi_4ch.c)

## Hudson movie decoder

Two functions in the coarse `dolphin/gx` unit have exact counterparts in the Hudson `HVQM4DEC.A.o` archive member (SHA-256 `560c9d8869f1907d2ba94bc2d88461342bb768bc5d092dd85739e773926327b8`). Its CodeWarrior producer comment starts with `436f646557617272696f720a02040201`. Resolving all seven branch relocations in `MCBlockDecMCNest` reproduced 520 retail bytes. Resolving four branches and the two address relocations in `spread_PB_descMap` reproduced 1,480 bytes. The 24-byte decoder transition table at `lbl_8020E374` also matched. As a control, the same archive's `HVQM4SetBuffer` was 1,128 bytes against 1,732 in this DOL. The two proven functions now select the project's existing `movie-decoder-c` profile (GC/1.3, `-O4,p`). Several CodeWarrior releases reproduce neighboring decoder routines, so the historical retail compiler revision remains open. [Compiler release comparison](../compiler-probes/release-identification/README.md)

| Retail function | Archive symbol | Differing bytes with GC/1.2.5n | Differing bytes with GC/1.3 | Saved C experiment |
| --- | --- | ---: | ---: | --- |
| `fn_801F2F40` | `MCBlockDecMCNest` | 383 | 85 | `6b97b5b2999e4cce883ecb3b25e2d335` |
| `fn_801F32F8` | `spread_PB_descMap` | 1,332 | 155 | `191f3a659e684bc0989f5ec038d0bf7e` |

Each row compares the same recovered C under both compiler profiles. Both functions retain their blocked status. For `spread_PB_descMap`, a consistent substitution of nine general-purpose registers accounts for every difference across 370 instructions. This narrows the remaining source work to register allocation. For `MCBlockDecMCNest`, all 130 opcodes, immediates and branch targets agree. Four instructions at offsets `+0x40`, `+0x48`, `+0x68` and `+0x70` require a different temporary register beyond the consistent register mapping elsewhere. All four compute the initial reference pointer in the two branches. Both saved comparisons use the unmodified retail bytes.

## Verification

Each audio function passed a fresh scratch comparison, a promoted-source check and independent review. The final combined audio unit passed byte checks for all 327 registered functions.

| Function | Exact scratch experiment | Approved review |
| --- | --- | --- |
| `fn_801DD16C` | `e7be5c26db5d410fa90eb89366ef156d` | Attempt 7 |
| `fn_801D6438` | `5c8079bd901f41bd97d894864267be89` | Attempt 6 |
| `fn_801D8FE8` | `a242c57cffdf4a3280f78942f3109b6d` | Attempt 6 |

The final native build reproduced all 2,452,928 bytes of the disc DOL, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The factory ended at 5,421 integrated C functions, 31 blocked functions and 200 retained assembly decisions.
