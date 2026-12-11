# C references for the Hudson decoder and SN math routines

Three functions in the GVJE08 `dolphin/gx` split appear by name in Pikmin's HVQM4 decoder. The three adjacent math targets have C references in the Mario Kart: Double Dash decompilation or historical newlib. The comparisons below use the GVJE08 function's assigned compiler and resolve relocations before comparing retail instructions.

| GVJE08 | C reference | Result |
| --- | --- | --- |
| `fn_801F20A8` | [Pikmin `PrediAotBlock`](https://github.com/projectPiki/pikmin/blob/9a2163626a269ae7c699fc195cf91a5ca791044d/src/hvqm4dec/hvqm4dec.c#L1644) | 1,704 of 1,704 bytes match. Previous C differed in 220 bytes. |
| `fn_801F2F40` | [Pikmin `MCBlockDecMCNest`](https://github.com/projectPiki/pikmin/blob/9a2163626a269ae7c699fc195cf91a5ca791044d/src/hvqm4dec/hvqm4dec.c#L1821) | The first adaptation emitted all 520 bytes with 112 differences. The saved C differs in 44 bytes, all register operands. |
| `fn_801F32F8` | [Pikmin `spread_PB_descMap`](https://github.com/projectPiki/pikmin/blob/9a2163626a269ae7c699fc195cf91a5ca791044d/src/hvqm4dec/hvqm4dec.c#L1984) | 1,480 of 1,480 bytes match. Previous C differed in 155 bytes. |
| `fn_801F5620` | [Mario Kart `__ieee754_fmod`](https://github.com/doldecomp/mkdd/blob/1d2918ca577817ba431baddb78dda24831e0e0bb/libs/PowerPC_EABI_Support/src/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c), [newlib 1.10.0 `e_fmod.c`](https://github.com/mirror/newlib-cygwin/blob/newlib-1_10_0/newlib/libm/math/e_fmod.c) | Both implement the two-word shift-and-subtract algorithm. The Mario Kart body emitted 824 bytes, the newlib adaptation 852, and retail is 908. Follow-up work reduced the retail difference to 332 bytes. [Remainder comparison](sn-scalar-math-pass.md#remainder-normalization-and-borrow) |
| `fn_801F5AD8` | [newlib 1.10.0 `__ieee754_powf`](https://github.com/mirror/newlib-cygwin/blob/newlib-1_10_0/newlib/libm/math/ef_pow.c) | Adapting its sign and overflow tests reduced the difference from 1,191 to 1,041 bytes across 1,840. |
| `fn_801F6518` | [newlib 1.10.0 `__kernel_tanf`](https://github.com/mirror/newlib-cygwin/blob/newlib-1_10_0/newlib/libm/math/kf_tan.c) | The interleaved polynomial and compensated reciprocal agree with the reconstruction. The adapted donor emitted 532 bytes against 548 in retail. The saved C still differs in 165 bytes. |

## Hudson

Pikmin's `PrediAotBlock` takes a packed motion selector. GVJE08 passes horizontal and vertical half-pixel flags separately. Keeping that ABI, the original GVJE08 basis calls and its DC field offsets allowed the centering code to move back into the function. A single sample temporary tracks the extrema as each centered sample is stored. Using the chained bit-refill assignment and multiplying the range-table entry by the scaled DC value in one expression recovered the remaining bytes. Submission `19aefe1624d347ef95a76f82eacc9feb` preserves the exact source.

For `spread_PB_descMap`, the first donor-based compile allocated the outer loop registers correctly but emitted only 1,472 bytes. Retail checks each run stream's pointer for presence, then reloads that pointer if its bit buffer needs a refill. Preserving those two separate reads supplied the missing instructions. During cleanup, replacing the chained refill assignment with the older reader's assignments alone reintroduced register differences. Submission `2429c04f1bd842faba89d023cc671062` preserves the exact source.

Pikmin's `MCBlockDecMCNest` uses one nest orientation. GVJE08 reads the orientation byte at offset `0x6260` and swaps the horizontal and vertical margins. It also derives the two half-pixel flags after applying each plane's subsampling shifts. These differences matter for the chroma planes. The branch, the flag split and the lookup table offsets were preserved in the comparisons. A further 389 variations in declaration order, coordinate expressions and setup order kept the best distance at 52 bytes. The remaining 40 unequal instructions differ only in their register operands. The Pikmin types and helpers were checked against the [GVJE08 decoder evidence](hudson-buffer-and-prediction.md).

### Reproducing Hudson's debug build

The [standalone C reconstruction](../compiler-probes/release-identification/hudson-nest.c) reproduces three complete functions from the June Hudson debug archive. The DWARF local records identify the four raw-block words and the signed coordinates. The instruction comparison fixes the grouping of the horizontal and vertical offsets in the reference-plane address. Each function also reproduces every call relocation, including its instruction offset, type, callee and addend.

| Debug function | Exact instruction bytes | Matching relocations |
| --- | ---: | ---: |
| `MCBlockDecMCNest` | 504 | 5 |
| `OrgBlock` | 116 | 2 |
| `_MotionComp` | 188 | 6 |

To repeat both comparisons, run the following command from the project root in Lima with the Hudson debug archive available. The verifier checks the archive member hash, compiles with GC/1.3 at `-O0 -inline off` for the debug comparison, then compiles the same C with the assigned retail profile and compares relocated bytes to the disc. [Verification script](../compiler-probes/release-identification/verify_nest.py)

```sh
python3 research/compiler-probes/release-identification/verify_nest.py 'scratch/release-identification/HVQM4D~3.A'
```

The standalone source emits 520 retail bytes with 79 differences. Varying local declaration scopes reduced that to 75. The previously saved retail candidate still leads with 52 differences. GC/1.3, GC/1.3.2 and GC/1.3.2r produced the same scores of 79 and 52 on the two sources using the assigned flags. The debug build provides an independent check on the decoder logic while the retail register allocation remains unresolved.

### Nest origin and register allocation

The horizontal margin is subtracted from the half-pixel X coordinate before adding the reference pointer. The vertical margin is subtracted from the half-pixel Y coordinate before multiplying by the stride. GVJE08 exchanges the two margins when the decoder orientation changes. Expressing this order with ordinary pointer arithmetic reduced the difference from 52 to 44 of 520 bytes. Attempt 11, experiment `d4a38e61046c46e7b83c3ad24323573b`, preserves the source and compiled bytes (SHA-256 `52d55a01717ddb6b7ad9d867542b6d98b4dc6579d977e84fce8acafc672fb215`).

All 130 instructions have the retail operation, immediates and branch destinations. A single permutation accounts for the operand differences in 36 instructions. In candidate-to-retail order the cycles are `r18 → r23 → r31 → r22 → r20 → r18` and `r19 → r21 → r19`. A traversal of both paths at every conditional branch found that each of these registers is assigned before its first read on every path. The same register save and restore helpers bracket the body. A further 2,160 compiled variants changed the ordering of inline parameters, the lifetime of the nest pointer, and the source of the inner loop index. The best distance stayed at 44 bytes. The factory still requires the original register choices.

The disc function and the candidate each ran 64 inputs on an emulated PowerPC 750. Both produced the expected destination pixels for 71 raw blocks and 72 interpolated blocks across all four half-pixel modes. The comparison also checked untouched destination bytes, all three raw-stream cursors, and all ten arguments of the 437 calls to a recording predictor stub. Changing the portrait horizontal margin by 16 bytes in a diagnostic copy was detected in the predictor's nest address.

The permuter previously removed the scoped CodeWarrior register-save pragma while preprocessing. That produced 512 bytes and 447 differences for this candidate. Preserving the pragma reproduces the standalone 520-byte candidate and its SHA-256. The same setup reproduced the 1,704 retail bytes of `fn_801F20A8` and the 1,480 retail bytes of `fn_801F32F8`. Eight structured coordinate and parity lifetime variants compiled without errors and tied the starting score of 215.

## Math

Pikmin contains the double-precision power algorithm. The GVJE08 target takes and returns `float`. Historical newlib 1.10.0 supplies the corresponding single-precision implementation. Line 171 even uses `0x0040000` (four shifted left 16), the unusual mantissa adjustment independently verified in retail and in the ProDG archive. The later newlib implementation changed that expression. The historical source also separates positive and negative overflow checks and tests the exponent magnitude in each branch. Submission `9ba679ef5f954203a7b1ddc4241bc97e` preserves the improved C. [Historical implementation](https://github.com/mirror/newlib-cygwin/blob/newlib-1_10_0/newlib/libm/math/ef_pow.c#L171) · [ProDG archive comparison](sn-scalar-math-pass.md#remainder-and-power)

## Verification

Both Hudson replacements passed independent review, source-unit checks and the native full-game comparison. The final DOL containing both replacements equals the disc DOL in all 2,452,928 bytes, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The factory records both functions as integrated. The improved `powf` source and its 1,041-byte mismatch receipt are preserved in attempt 7.
