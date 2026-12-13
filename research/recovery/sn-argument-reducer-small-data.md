# Small-data conversions in the SN argument reducers

> [Final outcomes](index.md) cover the completed build. Intermediate distances below refer to earlier candidates.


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

### December 12 kernel checkpoints

Both candidates still compile to 2,188 bytes with ProDG 3.9.3 `-O3 -msafe-sda`. Using the exact reciprocal of the digit base as a C constant and delaying the integer conversion with empty floating-point constraints reproduced the counter update in the digit extraction loop. The float candidate also uses one inline `addi` for the exponent adjustment. The double candidate keeps the precision in r19, the scaled digit in f12 and the multiple of eight in f1.

| Kernel | Differing bytes | Differing instructions | Direct calls | Wrapper calls | Scratch experiment |
| --- | ---: | ---: | ---: | ---: | --- |
| `func_801B698C` | 296 → 212 | 96 → 63 | 2,468 | 6,528 | `d24ecf0870904c72a6c925914e375c3c` |
| `func_801B7384` | 299 → 204 | 91 → 68 | 2,363 | 1,080 | `784095cda92443c7af59e4539184eff9` |

The local experiments under `scratch/runtime/scalar_math/<function>/experiments/<id>/` contain the C, header, raw comparisons and compiler receipts. The PPC750 check in `scratch/dec11/kppc.py` ran each candidate at its retail address. The quotient and all 24 output bytes agreed with the disc on every call. Direct cases used one to three limbs and every precision supported by each table. Wrapper inputs included both signs and all nonnegative finite binary exponents.

All branches and calls match at their original offsets. In the float candidate, r22 and r23 exchange the base of `q` and the scaled index. At the second digit split, f10 and f12 exchange roles for float and f11 and f12 for double. In the final convolution at `+0x638..+0x68c`, the output base and limit swap r11 with r6 for float or r7 for double. Accounting for those swaps in the disassembly leaves instruction ordering differences in 19 float and 20 double blocks, counting calls as boundaries. The table uses unmodified byte comparisons.

The next shared target is the convolution at `+0x65c`. Both originals increment the index before the first load and compare it before advancing either pointer. The current compiler advances the pointers first. Moving the increment into the loop body and indexing with the previous value produced only 2,180- or 2,184-byte variants in both kernels. Keep the original induction expression for further scheduling tests. The float variant in `scratch/dec11/k24f.0.c` preserves the original r22/r23 assignment and differs in 205 bytes across 59 instructions. Both kernels remain blocked.

### Follow-up on digit conversion and convolution

Both saved candidates still emit 2,188 bytes with ProDG 3.9.3 `-O3 -msafe-sda`. Every branch and call matches. Neither candidate is byte-exact.

| Kernel | Differing bytes | Differing instructions | Direct calls | Wrapper calls | Scratch experiment |
| --- | ---: | ---: | ---: | ---: | --- |
| `func_801B698C` | 212 → 180 | 63 → 54 | 9,872 | 26,112 | `2ce512b465bd4eafa8f4f6174fbdb3e8` |
| `func_801B7384` | 204 → 197 | 68 → 65 | 9,452 | 4,320 | `e23a663372754b40b71f602d2ad73faf` |

In the double kernel, retaining the fractional part in f0 and using one inline `addi` for the 24-bit exponent update put both index calculations around the first conversion in retail order. The next difference in that block is the f11/f12 exchange at `+0x578`. In both kernels, computing the digit, updating the weight and then storing the digit matches the conversion loop. The double version uses a compiler memory barrier before the store. A floating-point constraint on the digit works better for float.

Binding `jz - i` only at the output store restores r11 as the base of `fq` and leaves the term index in r7 for double or r6 for float. In both builds the first remaining convolution difference is now at `+0x644`. The compiler copies the bound into r5 before comparing it. From `+0x644` through the return, the same 20 instruction offsets differ in both functions.

The local `scratch/dec11/rxaudit.py` harness ran both archived binaries at their original addresses in QEMU PPC750. It repeated each direct and wrapper input in all four rounding modes, resetting the floating-point status before each call. The quotient, all 24 output bytes and the floating-point status register agreed with the disc for every case.

### Expansion summation and output signs

Both 2,188-byte kernels now match the disc from `+0x690` through the return, a 508-byte suffix. Every branch and call also matches at its original offset. The earlier code still differs, so both replacements remain in scratch.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 180 → 142 | 54 → 44 | `b46bede128f14c708fab60ffb4adfb26` |
| `func_801B7384` | 197 → 159 | 65 → 55 | `867ce7d1bb5a47979c8ae4cffc9e76f9` |

The precision-zero loop uses C with an inline load of zero. Each candidate uses two inline PowerPC loops to sum the expansion in reverse order, one for precisions 1 and 2 and one for the residual in case 3. A load of the leading term into f13 before the residual loop and a constraint on the three negated terms keep the sign handling in C. In the shorter double variant (`scratch/dec11/z160.0.c`), using the precision-zero loop again for precisions 1 and 2 reverses `mr.` and `lfd` at `+0x6fc` and `+0x700`. Those are the only two instructions that differ in that suffix.

The archived candidates passed the same 49,756 PPC750 comparisons described above, including FPSCR in all four rounding modes. Direct tests cover precisions 0–3 for double and 0–2 for float. The float precision table at `0x80339110` has only three entries, so the float case 3 path was checked by byte comparison alone.

The last ten differing instruction offsets are shared. At `+0x644` the copy to r5 precedes the comparison. At `+0x65c` the first load precedes the increment, and at `+0x668` both pointer advances precede the comparison. At `+0x684` the compiler scales the term index in place before the loop test. The original tests first and shifts into r0 for the indexed store.

### Convolution and condition-register preservation

The ten shared differences in the convolution are resolved in both scratch candidates. The new versions use an inline PowerPC block for the nested convolution in addition to the two summation loops. The preceding experiments retain the C convolution. All branches and calls still match at their original offsets under ProDG 3.9.3 `-O3 -msafe-sda`. Both functions remain 2,188 bytes long and blocked.

| Kernel | Differing bytes | Differing instructions | Contiguous match before `+0x880` | Scratch experiment |
| --- | ---: | ---: | ---: | --- |
| `func_801B698C` | 142 → 113 | 44 → 35 | 724 bytes from `+0x5ac` | `16711d838f7c41dd85a5fac321cd7a56` |
| `func_801B7384` | 159 → 122 | 55 → 41 | 668 bytes from `+0x5e4` | `7d4221c8834f420f80d2f5c50868c299` |

The double version keeps the initial bounds test in C and uses r25 for the array of terms. The float version includes the test in the block and binds the array to r22, which also corrects the earlier r22/r23 exchange. Both implementations use symbolic operands for the coefficient table, zero constant and output array. A shorter variant with only the inner product in assembly changed the outer loop registers and branch offsets.

The new case-zero constraint on CR2–CR4 forces ProDG to save the sign comparison in a general register again. It also adds CR2 to the restore mask at `+0x880`, changing `mtcrf 24,r12` to `mtcrf 56,r12`. That one byte is the only difference from `+0x5e4` through the return in either kernel. It is counted in both totals.

The local `scratch/dec11/cvaudit.py` PPC750 harness varied the incoming CR2–CR4 fields across all 4,096 combinations and checked them after each call. The disc and candidates preserved the incoming fields on all 49,756 calls. The quotient, 24 output bytes and FPSCR also matched in all four rounding modes. The next shared differences to investigate are the zero comparison at `+0x390` and the loop that checks the digits for recomputation at `+0x39c`.

### Zero comparison and recomputation scan

Both scratch candidates now match all 152 bytes in `[+0x38c, +0x424)`. Every branch and call remains exact. ProDG 3.9.3 `-O3 -msafe-sda` still emits 2,188 bytes for each kernel. Neither is ready to promote.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 113 → 85 | 35 → 27 | `51d2f0ce38864ce1a109ce777cbad9c0` |
| `func_801B7384` | 122 → 98 | 41 → 35 | `8721cabc6d934fb4bbeed297a74954bd` |

The C comparison uses zero loaded into f0. An inline `fmr` preserves it in f13 for the later trimming test. The inline PowerPC scan accumulates the bitwise OR of the extra digits in CTR. Using `jp` as its lower bound avoids a separate register copy of `jk`. Both variables hold the same initial precision count throughout this function. The shorter C scan with two inline `mfctr` operations left 99 and 108 differing bytes respectively.

The float version now uses r0 instead of r10 for the loop count at `+0x490` and `+0x498`. Both new differences are included in the table. The restore mask at `+0x880` still differs in both kernels. The next shared mismatch after the scan is at `+0x424`, where the compiler copies the extension limit before comparing it.

The 49,756 standard PPC750 comparisons passed. A separate local test in `scratch/dec11/qscoverage.py` supplied synthetic coefficient tables with leading zeros to both the original and compiled kernels. It varied the leading zero count from one through the precision limit in all four rounding modes. Breakpoints at `+0x3b8` confirmed the expected digit index and lower bound on every iteration. The 60 double calls exercised 160 iterations and the 80 float calls exercised 332, for both the disc and compiled code. Quotient, all 24 output bytes, FPSCR and preservation of CR2–CR4 agreed throughout.

### Extension loop bounds and indexed store

Both 2,188-byte scratch candidates now match the 208 bytes in `[+0x38c, +0x45c)`. Comparing the new binaries against the preceding experiments found no newly differing bytes. Every branch and call still matches at the original offset. Both functions remain blocked.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 85 → 79 | 27 → 25 | `9c765f353a5d43ea9a14ff04849cf4f3` |
| `func_801B7384` | 98 → 84 | 35 → 27 | `400e6ec110ef4fb7828d23b0ff1ecbfd` |

Separating the initial comparison from the loop bound puts `cmpw` before `mr` at `+0x424`. The extension uses three inline register moves and an indexed store with an explicit `out[i]` memory operand. The digit conversion and dot product remain in C. Keeping the float table offset live in r0 through the dot product restores r10 at `+0x490` and `+0x498`. The float setup also recovers the original r25 and r31 assignments. The four remaining instruction differences within each extension loop are at `+0x45c`, `+0x460`, `+0x464` and `+0x46c`. ProDG schedules the comparison against zero after the index shift, increment and floating-point move.

All 49,756 standard PPC750 comparisons passed. The local `scratch/dec11/extcoverage.py` test used synthetic coefficient tables, one to three input digits and all four rounding modes. It excluded extensions that would exceed the 20-element work array. Breakpoints at `+0x44c` confirmed the expected index, upper bound and input length for each iteration. On both the disc and compiled code, the 180 double cases exercised 480 iterations in total and the 236 float cases exercised 960. Quotient, all 24 output bytes, FPSCR and preservation of CR2–CR4 agreed. The earlier 140 scan cases also passed separately.

### Entry to reverse digit extraction

Both kernels still compile to 2,188 bytes under ProDG 3.9.3 with `-O3 -msafe-sda`. Only the ordering of the instructions between `+0x164` and `+0x174` changed. All branch and call encodings match the disc. Both candidates remain in scratch.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 79 → 73 | 25 → 23 | `c31bedc543f4493d94161b60ed8bce58` |
| `func_801B7384` | 84 → 80 | 27 → 26 | `183dcccdcc3743d7bbb41885260c6ff6` |

Moving `j = jz` and `z = q[jz]` out of the loop initializer allowed an empty `asm volatile("" : : "r"(jz) : "memory")` between them. The shift and indexed load now match in both kernels. The compiler emits the same bytes with the load written in C as with an explicit indexed load. It still schedules `mtctr` before `cmpwi`. The float version also needs the copy to r23 before `mtctr`. The extension dot product at `+0x45c` remains unchanged.

All 49,756 standard PPC750 comparisons, 416 forced extensions and the separate 140-case scan check passed. The local `scratch/dec11/initcoverage.py` test stopped at `+0x174` on both passes of each forced extension. It checked r31, the scaled byte offset (r9 for double and r0 for float) and r29 against the expected digit count, offset and input length minus one. The original and compiled code each passed all 360 double and 472 float visits.

### Float digit conversion loop setup

Scratch experiment `12384c4887a74b2abcdf2691aa416375` for `func_801B7384` reduced the difference from 80 to 72 bytes and from 26 to 24 instructions. A guarded `do` loop copies the output base with a single inline `mr` before converting the integer digits. ProDG now emits `mr r10,r22` at `+0x5dc` before `lis r6,0x4330` at `+0x5e0`. Those two instructions are the only changes in the 2,188-byte candidate. The double kernel remains at 73 differing bytes.

Both kernels passed all 49,756 PPC750 comparisons, 416 forced extensions and 140 scan cases. The float subset included 4,320 wrapper calls and 9,452 direct calls. In 236 forced extensions, `scratch/dec11/qkcoverage.py` stopped at `+0x5e4` and compared the conversion high word, input and output bases and starting index in r6, r7, r10 and r8. Every visit agreed with the disc. The candidate remains in scratch.

### Initial dot-product accumulator

Both kernels now test the input count before copying zero into the accumulator. A guarded loop loads the zero constant once into f12. An empty constraint on that register takes the input index bound in the double kernel and the term index in the float kernel. The following inline `fmr` initializes f1. The dot product remains in C.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 73 → 65 | 23 → 21 | `42d0ff8f57704f8cb3c3a5738a3f59f3` |
| `func_801B7384` | 72 → 64 | 24 → 22 | `f96ea3cf232741d09fd97aabdc3b0078` |

The only changes from the previous archives are the adjacent `cmpwi` and `fmr` at `+0x10c` in the double kernel and `+0x108` in the float kernel. Both 2,188-byte candidates passed 49,756 PPC750 comparisons in total, including quotient, output, FPSCR and preservation of CR2–CR4. At the instruction after each corrected pair, the term index and input bound matched the disc in 960 double and 1,952 float visits. All 416 forced extensions and 140 scan cases passed. Repeating the accumulator change during extension displaced the zero load at `+0x438`, so that variant was discarded. Neither kernel has been promoted.

### Digit splitting and condition-register restore

Fresh ProDG 3.9.3 `-O3 -msafe-sda` comparisons now differ only in instruction order. Both kernels remain 2,188 bytes long.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 65 → 52 | 21 → 14 | `72e6b9e84f8044ff90370e33be521993` |
| `func_801B7384` | 64 → 55 | 22 → 15 | `7735b986ea6c4bfeafed1ba95a2b9de7` |

Both split paths constrain the low digit with `asm("" : "+r"(low) : : "fr12")` before casting the high digit. The float path also reserves f11 and f12 at the first scaled-value constraint and delays the exponent update one more step. This puts the bias in f10 and the increment of r31 before the increment of r28.

The double single-digit path uses inline `fctiwz`, `stfd` and `lwz` to schedule the index shift between conversion and store. It depends on ProDG's conversion temporary at 568–575 in the 640-byte stack frame. The other casts use the same slot, the low word is at 572 and the saved CR starts at 576. Recheck the frame before reusing this code. The digit changes alone produced experiments `5bd77eff08394725924289b9bc2b6096` and `e6114b7099184fda9ac08cbf1810c8d6`.

Removing the CR2–CR4 clobber from precision case zero initially kept the sign test in CR2. The register allocation dumps showed that the extension loop also uses the desired saved register for a table pointer. An empty clobber of r24 (double) or r25 (float) immediately before scaling the quotient lets ProDG reuse that register for the saved sign test. The four `mtcrf 128` instructions remain intact. The only byte changed from each digit experiment is in the restore mask at `+0x880`, which now restores just CR3 and CR4.

The intervals below exclude the end address. Within each interval the complete instruction words agree up to permutation, including multiplicity. All bytes outside the intervals match in place. The normal comparison still counts every difference.

| Operation | Double offsets | Float offsets | Double / float visits at interval end |
| --- | --- | --- | ---: |
| Advance coefficient pointers and count | `0xd8–0xec` | `0xd4–0xe8` | 736 / 784 |
| Start reverse digit extraction | `0x168–0x174` | `0x164–0x174` | 224 / 160 |
| Initialize carry | `0x2c4–0x2d4` | `0x2d0–0x2e0` | 32 / 24 |
| Advance the carry loop | `0x320–0x328` | `0x320–0x328` | 120 / 160 |
| Start the extension dot product | `0x45c–0x470` | `0x45c–0x470` | 216 / 196 |

The PPC750 runs passed all 49,756 standard comparisons, 416 forced extensions and 140 scan cases. The local `rdcoverage.py` probes also checked 48 double and 36 float two-digit stores plus 336 double and 192 float single-digit conversions across all four rounding modes. In 220 additional calls, `rdstates.py` compared the emulator's 152-byte core register packet, f1 and FPSCR after each interval. All 2,652 visits agreed with the disc. These checks cover the tested inputs. Both candidates still require exact ordering before promotion.

### Carry and coefficient loop updates

Both countdown loops now put `addic.` before the pointer increments. In each function the two changes reorder five instructions in place and leave every other byte unchanged. The remaining differences are at the start of reverse digit extraction, the carry guard and the extension dot product. All three involve the position of a `cmpwi` against zero.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 52 → 44 → 32 | 14 → 12 → 9 | `681e5733f87d494caba5ff6fb6a5c264` |
| `func_801B7384` | 55 → 47 → 35 | 15 → 13 → 10 | `04cee46a927746ed863b034ebc74a776` |

The double permuter session `carry-end-13e4b014` tried 19 loop variants without improving the score of 620. The compiler's scheduling dumps showed the decrement and branch still combined before register allocation. A separate byte offset with a tied register constraint before its increment let the compiler schedule the decrement first. A short inline `li` and `mr` initialize the offset and count inside the guard. The float kernel saves the original byte offset for appending a digit after the carry loop. The carry-only experiments are `8a6473c8fafa4bd68147bd6c32e7ea45` and `9fc76ad5ccac4ea0ad5995b723b55f80`.

The coefficient loop keeps its signed index in CTR and advances the input address separately. The C conditional reads only nonnegative indices. The initial offset uses unsigned 32-bit arithmetic so negative indices can advance through the zero-fill portion without dereferencing an out-of-range pointer. Two inline `mfctr` reads and an `mtctr` update keep the signed test and the next index in separate registers. Delaying the address addition and the destination `la` also restored the original constant load order.

Both final 2,188-byte archives passed the 49,756 standard PPC750 comparisons, 416 forced extensions, 140 scan cases and the digit conversion probes. The 2,652 register checks at the original five interval ends still agree. The local `recarry.py` probe exercised every possible number of initial zero digits for each supported precision in all four rounding modes. At `+0x328` the countdown, offset, carry and stored digit agreed with both the disc and the expected complement on all 984 iterations. The `retable.py` probe checked 2,352 coefficient stores, including 112 zero fills, against independently calculated indices, addresses and values. Neither candidate is an exact match yet.

### Reverse digit extraction

Both reducers now match the disc through the entire reverse digit loop. The double kernel changed only at `+0x168..+0x173` and the float kernel only at `+0x164..+0x173`. Each still occupies 2,188 bytes.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 32 → 24 | 9 → 7 | `59887fa1184f41df840210855aea2828` |
| `func_801B7384` | 35 → 24 | 10 → 7 | `a76627f9f9584d919cff8d5a9289dcf7` |

The C guard tests the signed length `jz`. A short inline PowerPC sequence forms the byte offset, initializes CTR from the same length and loads `q[jz]`. The float version also saves that offset for the later digit store. A separate inline `add` preserves the operand order when forming the address of the preceding term. The C loop decrements an unsigned address so that its final update never forms a pointer before the array. The load declares a memory clobber because the index varies on each pass.

Fresh single-function builds reproduced both archives. Both passed the 49,756 PPC750 comparisons and all 2,652 register checks. In 336 additional calls, the local `rgreverse.py` probe independently computed the convolution and extracted its digits with integer arithmetic. The digit, countdown, read and write addresses and running sum agreed at all 1,680 iterations in the original and compiled code. The 416 forced extensions also produced the expected count and offset at all 832 reverse-loop entries.

Both remaining differences are instruction permutations. The carry guard starts at `+0x2c4` in double and `+0x2d0` in float. Removing the constraint on `jz` in double reuses CR3 from the reverse guard and loses a comparison. At `+0x45c` in both kernels, the input-count comparison comes four instructions late. In the double kernel's ProDG scheduler dump the comparison is ready in cycle one and issues in cycle five. Forcing the accumulator move changed the two literal loads at `+0x434` and `+0x438`. Neither archive has been promoted.

### Carry guard and digit initialization

The carry code now matches in both reducers. These builds differ from the previous pair only within the 16-byte guard at `+0x2c4` in double and `+0x2d0` in float.

| Kernel | Differing bytes | Differing instructions | Scratch experiment |
| --- | ---: | ---: | --- |
| `func_801B698C` | 24 → 16 | 7 → 4 | `3402c04b7df34a23b85cab8a2e17dbc0` |
| `func_801B7384` | 24 → 16 | 7 → 4 | `0e6697be571148f7ad8b5e80542dff7b` |

ProDG's double-precision GCSE dump places the length comparison before the half-way test. Its first scheduling pass reverses them, with the latter test consuming the last use of `ih`. Keeping `ih` live into the carry-loop setup restores the comparison order. The constraint on `jz` now shares the earlier sign-register clobber. Binding a temporary to r23 or r24 just for the quotient increment avoids changing the register used for the preceding conversion. An inline `li` clears carry after that increment. The double kernel pairs `lis` and `ori` to finish the radix and mask in the original order. Both digit-complement loops remain in C.

The only remaining difference in each 2,188-byte function is the order of four instructions within `+0x45c..+0x46f`. The `xoris` at `+0x468` already matches. Both kernels need `cmpwi r29,0` before the shift of the coefficient index, the increment of the output index and the accumulator reset. Both ordinary scratch builds and independent recompilations reproduced those bytes.

The 49,756 PPC750 comparisons, 2,652 register checks and all 984 carry iterations passed. A separate check at the instruction following the extension store read the new coefficient and dot product from the stack and compared them to the input table and an independent integer sum. All 480 double and 960 float stores agreed for the disc and candidate builds across 416 forced extensions. Both functions remain outside the replacement manifest.

### Exact kernel matches, December 13

Both kernels now match all 547 instructions under ProDG 3.9.3 `-O3 -msafe-sda`. Each compiled function also compared equal to the 2,188 bytes read directly from the original DOL at the file offset below.

| Kernel | Precision | DOL offset | Exact scratch experiment |
| --- | --- | --- | --- |
| `func_801B698C` | double | `0x1b398c` | `4008ccdbc9f748beb9f612bf818a58b7` |
| `func_801B7384` | float | `0x1b4384` | `b4063a5bc1064603b94aa2332730ba9c` |

Cancellation can leave too few digits to decide how to round. The extension loop loads another coefficient of 2/π, converts it to floating point, forms a further dot product and returns to digit extraction. The inline PowerPC loop keeps the signed input-length test at `+0x45c` ahead of the index shift and accumulator reset. It uses the compiler's existing eight-byte conversion slot at stack offset 568 in double and 336 in float. Those offsets depend on the pinned compiler and frame layout.

Keeping separate pointers to the product and digit arrays let ProDG carry their addresses across recomputation. The initial dot product still accumulates in C. In the float kernel the final scheduling fix was to make the product base depend on the starting table index and pair the exponent subtraction with the digit-base calculation. This puts the transfer to CTR at `+0x6c` and the subtraction at `+0x74`.

The exact builds passed 30,432 wrapper calls and 19,324 direct kernel calls on the PPC750 emulator. Quotients, output buffers, FPSCR and CR fields 2–4 agreed. The 2,652 register comparisons, 984 carry iterations and 1,440 coefficient and dot-product stores across 416 forced extensions also passed.

Both submissions passed independent review, unit checks and the full DOL comparison. The double submission was `0c6c3f7d94d44ddfa2cc0b4aae325c48` and the float submission was `4534c7f939ff4f40b457c74c0154600f`. The combined `task vm-build` validated 5,452 replacements. A separate `cmp` confirmed that all 2,452,928 bytes of the rebuilt DOL match the extracted original, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

The replacement manifest and the 200 existing retained assembly decisions cover all 5,652 sized functions without overlap. All 200 listing hashes still match. The [unsized terminal label at 0x801BC720](../regions/runtime_msl-2b04b425/report.md) remains part of the original assembly gap.
