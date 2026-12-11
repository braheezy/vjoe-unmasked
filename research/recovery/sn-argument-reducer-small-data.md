# Small-data conversions in the SN argument reducers

The single- and double-precision reducers in `runtime/scalar_math` convert signed integers to floating point by flipping the sign bit, constructing a double and subtracting the bias with bit pattern `4330000080000000`. Both functions load that eight-byte constant relative to r13. Two independent instances appear in each function, in the medium-argument path and the chunking loop for large arguments.

| Function | Retail bias | SDA21 relocation offsets in retail | ProDG 3.9.3 libm member | Bias relocation offsets in member |
| --- | --- | --- | --- | --- |
| `func_801B65E4` | `lbl_80337C90` | `+0x120`, `+0x278` | `ef_rem_pio2.o` | `+0x120`, `+0x27c` |
| `func_801B60EC` | `lbl_80337C10` | `+0x120`, `+0x294` | `e_rem_pio2.o` | `+0x120`, `+0x298` |

In both recovered sources, ordinary C casts compiled with ProDG 3.9.3 at `-O3` produce absolute high/low relocations to a local read-only literal. The existing matcher rejects that addressing mode. Adding `-msafe-sda` to the same compile produces two `R_PPC_EMB_SDA21` relocations to the same eight bytes in `.sdata`. The existing relocation resolver then selects the original symbol for each function. In the single-precision control, `-G8`, `-G16`, and the EABI and SysV small-data options with `-G8` all retained absolute addressing.

The function-specific `sn-runtime-small-data` profile records the reproducible compiler setting. The evidence establishes how to reproduce these conversions and leaves the historical build command open. The earlier archive comparison records the library provenance and the whole-function differences. [Archive comparison](sn-scalar-math-pass.md#historical-library-comparison)

## Retail matches, December 11

All three functions now reproduce retail with the existing ProDG 3.9.3 `-O3 -msafe-sda` profile. Each passed independent review, promoted-source and unit checks. The combined build validated 5,440 replacements. All 2,452,928 bytes matched the original DOL, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

| Function | Matched bytes | PowerPC 750 cases | Verified submission |
| --- | ---: | ---: | --- |
| [`func_801B65E4`](../../src/runtime/scalar_math.c) | 848 | 2,286 | `3783603e94a4482e9b952b19fa1a6e22` |
| [`func_801B60EC`](../../src/runtime/scalar_math.c) | 868 | 4,278 | `6b05b715a9f94f3d86ca5327704b4700` |
| [`fn_801F6518`](../../src/dolphin/gx.c) | 548 | 6,496 direct and 5,376 through `fn_801F6208` | `9d1c40bdb5954721a3924d55cd42c9ad` |

Both reducers use a tied register constraint before the signed cast to keep the digit scale, conversion bias and exponent word together. ProDG then hoists the constants in retail order. The float version also keeps the initial digit pointer live across the loop. The double version addresses the low word through `%L` on the same memory operand as the high word. Tests compared the quotient and both remainder components.

The tangent kernel evaluates the odd and even polynomial chains in C. Inline PowerPC schedules coefficient loads and reproduces the integer conversions. The reciprocal path needs the copy of the reciprocal stored before the residue takes over its register. Tests compared the result and floating-point status in all four rounding modes. The definition sits with the other SN math functions so that its isolated compiler input excludes the later CodeWarrior SDK declarations.

## Earlier source checkpoints

| Function | Starting candidate | New candidate | Retail size | Factory submission |
| --- | --- | --- | ---: | --- |
| `func_801B65E4` | 484 differing bytes, 840 bytes emitted | 55 differing bytes, 848 bytes emitted | 848 | `3c291d56f0044204914141f87eb20d42` |
| `func_801B60EC` | 414 differing bytes, 868 bytes emitted | 155 differing bytes, 868 bytes emitted | 868 | `2f3d33c3b9a74ebda2f6a71b38dd999b` |

The single-precision source uses ordinary casts in both conversion paths. Distinguishing the stored remainder from its stack copy also reproduces the store order during cancellation. Remaining instruction differences include the comparison against the near-π/2 bit pattern and scheduling of the large-argument chunking loop. For the double-precision source, transferring the input as a two-word value preserves the low mantissa word while replacing the exponent. That recovers the retail function size. The dashboard submissions preserve both candidate sources and their complete byte comparisons.

## Other blocked functions

Fresh compilations of all 28 blocked candidates reproduced differences under their starting profiles. The sound debugger `fn_801283A4` stayed two bytes away across 1,440 bytes. The stage menu `fn_801832C0` stayed four bytes away across 1,024 bytes. Its best variants matched either the early address loads or the final floating-point argument loads. None of the 120 inline parameter orderings matched both. The actor initializer `fn_800194B0` stayed six bytes away across 536 bytes, including a bounded 47-iteration permuter run. These three remain C targets.

The same switch allowed ordinary casts in the two general reduction kernels (`func_801B698C` and `func_801B7384`), but those candidates differed in 1,809 and 1,830 bytes respectively. Their existing checkpoints were closer at 873 and 1,197. In the tangent kernel `fn_801F6518`, the experimental ProDG compile with the switch emitted 532 bytes against 548 in retail, with 444 differences. These measurements cover the recovered sources used in this pass.

## Verification

Both factory byte-check receipts recorded ProDG 3.9.3 with `-O3 -msafe-sda`, and both sources were saved as attempt 6 checkpoints. The full native build validated all 5,424 replacements and passed its diff. The relinked 2,452,928-byte DOL matched the extracted disc executable byte for byte, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The ledger recorded 28 blocked functions and 200 retained in assembly.

## Float tangent kernel

The tangent wrapper `fn_801F6208` calls `fn_801F6518` with the high and low parts of the reduced angle and an integer selecting tangent or negative reciprocal. Its ProDG 3.9.3 library counterpart, `kf_tan.o` (`__kernel_tanf`, SHA-256 `91b183b68c11958125079c456c7e6cd30df190b25d4425b7b67b02b679aa0cb9`), has 532 bytes of text. The retail kernel occupies 548 bytes. Both load the signed-conversion bias `4330000080000000` through an SDA21 relocation, at `+0x150` in the archive and `+0x158` in retail. [Library provenance and wrapper comparison](sn-scalar-math-pass.md#historical-library-comparison)

The reconstructed C uses ordinary casts for the reciprocal mode and sign. ProDG 3.9.3 with `-O3 -msafe-sda` places the bias load at `+0x158` and resolves it to the retail constant `lbl_803380D8`. Without the small-data switch, the same C produces an absolute read-only literal whose addressing mode fails the relocation check. The kernel now selects the existing `sn-runtime-small-data` profile.

The previous factory C produced 596 bytes under the coarse GX unit's CodeWarrior settings, with 538 differing bytes. Preserving the entry argument transfers and testing the load order of the two interleaved polynomials brought the C to **165 differing bytes out of 548**. The first 44 instructions match exactly. The first difference is a floating-point destination register at `+0xb0`. Later differences include coefficient-load scheduling. Factory submission `036960b782c3468b91f51bfb9abeb684` preserves the source and full comparison.

A later reconstruction reduced the difference from **165 to 107 bytes out of 548**. It evaluates the odd and even polynomial terms in parallel, then splits the computed sum and its reciprocal before applying the low-part correction. All 13 coefficients matched the floating-point words in the disc image starting at `0x80339D1C`. The new scheduling matches the first 204 bytes. Its conversion-bias load uses the correct constant and destination register at `+0x16C`. Retail issues that load at `+0x158`.

On an emulated PowerPC 750, the candidate and retail returned identical float bits and floating-point status words in 6,496 direct kernel calls and 5,376 calls through the retail tangent wrapper. Cases include all four rounding modes, both reciprocal modes, signed zero, subnormals, the angle-folding threshold and floats adjacent to tangent poles. Replacing the kernel with an immediate return changed 3,667 wrapper results in the same test. The factory archived the improved C and header in attempt 8, experiment `5784d4f13d234223bc8052cc00402c70`. Its standalone relocated bytes have SHA-256 `e254c3643e315d35bef3fc843b596764854ed9e410a2d6b6de02b6155503d341`. The function remains open for byte matching.

Attempt 9 expresses all 13 polynomial coefficients and the angle and arithmetic constants in C. The absolute-value function is the sole external declaration. Giving the first coefficient its binary32 representation (`0x3eaaaaab`) in a local constant union preserves the operand order in the multiply-add at `+0x140`. The resulting code is byte-identical to attempt 8 and passed the same 11,872 PowerPC comparisons, including floating-point status. Factory submission `569b111cae3f4f3380a878d03b76881b`, experiment `82cc369cf94a483fa4a117a68411e720`, preserves the C and its one-line header. A separate search tested all 8,192 choices of literal or external storage for the 13 coefficients in the attempt 8 source. The best independently recompiled candidate still differed in 107 bytes.

## Rebuilding the ProDG library from historical newlib C

Newlib 1.10.0 reproduces both ProDG 3.9.3 argument-reducer archive members under the assigned `-O3 -msafe-sda` settings. The comparison compiled the upstream C with its word-access macros, resolved calls and data references, and compared every instruction with the independently relocated archive member. The float comparison preserves the source's zero literal. Giving that zero an external symbol instead changes two bytes. [Double reducer](https://github.com/mirror/newlib-cygwin/blob/newlib-1_10_0/newlib/libm/math/e_rem_pio2.c) · [Float reducer](https://github.com/mirror/newlib-cygwin/blob/newlib-1_10_0/newlib/libm/math/ef_rem_pio2.c)

| Function | Size | Differing bytes from archive | Differing bytes from retail | SHA-256 of relocated archive text |
| --- | ---: | ---: | ---: | --- |
| `func_801B60EC` | 868 | 0 | 101 | `205dce644239cafe3b5817c5ec1767d5511432e9689ee48042c16fa178fac2e1` |
| `func_801B65E4` | 848 | 0 | 112 | `42222024bb284e29b348b692d1d6a8329b8da165868051f932a5193b35a6da64` |

For the double reducer, preserving the magnitude and quotient register lifetimes and changing when the near-π/2 path loads its leading coefficient brought the donor to 74 differing bytes. That diagnostic inherits a flaw in the historical double-word setter. It reads the uninitialized local `z` before writing its low word, then overwrites the high word. The saved candidate initializes `z` from the input and replaces its high word using unsigned exponent arithmetic. It differs in 126 bytes across 51 instructions, improving the previous 155-byte checkpoint. Its first difference is the relative order of the comparison and the floating-point subtraction at `+0x70`. Submission `e8bb5bf1d57846f7bf7176a7d052a3a7` preserves it as attempt 7. The float reducer's earlier 55-byte checkpoint remains closer.

Mario Kart: Double Dash's double reducer and square root, newlib's two square roots, both general reduction kernels, and double power were also compared. Newlib 1.8.2's float square root has the same nested zero/negative checks as retail and reduced the unmodified algorithm's byte distance from 201 to 146 compared with 1.10.0. The saved float square root is still closer at 20 bytes. The game-side actor initializer, sound debugger and stage-menu placement stayed at 6, 2 and 4 differing bytes respectively. [Mario Kart math sources](https://github.com/doldecomp/mkdd/tree/1d2918ca577817ba431baddb78dda24831e0e0bb/libs/PowerPC_EABI_Support/src/MSL_C/MSL_Common_Embedded/Math/Double_precision) · [Newlib 1.8.2 source release](https://sourceware.org/pub/newlib/newlib-1.8.2.tar.gz)

No retail replacement was promoted in this pass. The native build validated all 5,427 registered replacements and the final DOL matched all 2,452,928 disc bytes, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

## General reduction kernels

Newlib 1.10.0 also reproduces the two general reduction kernels in the ProDG 3.9.3 library. The rebuild places the two constant arrays `init_jk` and `PIo2` in the archive's `.sdata2` section and otherwise preserves the upstream function bodies. Both objects reproduce the complete `.text`, `.sdata`, and `.sdata2` sections and every text relocation, including symbol, target offset and addend. Removing `-msafe-sda` changes both the text and the relocations. Run the verifier from the VM checkout after the split objects are available. [Reproduction script](../compiler-probes/release-identification/verify_reduction_kernels.py)

```sh
python3 research/compiler-probes/release-identification/verify_reduction_kernels.py /path/to/libm.a /path/to/newlib-1.10.0/newlib/libm/math
```

| Retail function | ProDG libm member | Archive text | Text relocations | Retail offsets of the six signed-conversion bias loads |
| --- | --- | ---: | ---: | --- |
| `func_801B698C` | `k_rem_pio2.o` | 2,184 bytes | 110 | `0x8c`, `0x188`, `0x22c`, `0x434`, `0x540`, `0x5d0` |
| `func_801B7384` | `kf_rem_pio2.o` | 2,180 bytes | 111 | `0x88`, `0x188`, `0x22c`, `0x434`, `0x544`, `0x5d0` |

Each retail kernel occupies 2,188 bytes. All six loads in each are `lfd` instructions relative to r13 and reference the same eight-byte bias as the archive. Both kernels now use the existing function-specific small-data profile. The recovered C uses native integer casts for all six conversions. Keeping the first input-table index (`jv`) in r22 for the double kernel and r21 for the float kernel also reproduces more of the retail register allocation.

| Function | Previous differing bytes | Saved differing bytes | Factory submission |
| --- | ---: | ---: | --- |
| `func_801B698C` | 873 | 318 | `2738fd4369314a988878412b261d8e75` |
| `func_801B7384` | 1,197 | 368 | `82fc3abbee8f42d6b425f2579828f496` |

Both attempt 6 checkpoints have the retail size. PowerPC 750 emulation compared each candidate against the disc code, checking the returned quotient and the entire remainder buffer. The double kernel agreed on 420 direct calls and 384 calls through its retail wrapper. The float kernel agreed on 315 direct calls and 312 wrapper calls. Direct inputs covered one to three limbs and every precision supported by each kernel’s table. Replacing the kernel with a fixed-return stub changed every direct test and 500 of the 696 wrapper tests. Instruction differences remain in register choices and scheduling, including the order of comparisons and counter updates during the convolution.

With each saved source held fixed, explicitly tuning for the 750 and 7400 reproduced the original byte distances. Tuning for the 601, 603, 604, 604e, common PowerPC, or disabling either instruction-scheduling pass individually increased the distances for both kernels.

The double-precision power function also uses this profile. Its single signed conversion has the same eight-byte bias in the rebuilt newlib object and in retail at `func_801B45C0+0x554`. [Archive and retail verification](sn-scalar-math-pass.md#square-roots-and-powers-against-newlib-182)

### December 11 kernel checkpoints

Separating the initial quotient from its nonnegative mask and advancing the input index first in the table setup loop improved both 2,188-byte candidates. The quotient uses r11 for double and r9 for float. Both masks use r0. The candidates repeated the direct and wrapper tests above with zero differences in the quotient or output buffer.

| Kernel | Differing bytes | Submission containing the tested source |
| --- | ---: | --- |
| `func_801B698C` | 296 | `88a7b4da0819488191da3e061f5bb146` |
| `func_801B7384` | 299 | `25a883c1d1af41219855c49abca3da40` |

The scratch comparisons completed before checkout creation failed. Resume from `submission.c` and `context.h` in the corresponding VM run directory or the local `scratch/dec11/<function>.k04.c` and `.k04.h` pair. Both kernels remain blocked.
