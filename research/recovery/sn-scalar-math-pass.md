# Tangent and logarithms in the GX split

> [Final outcomes](index.md) cover the completed build. Intermediate distances below refer to earlier candidates.


Three math routines in the coarse `dolphin/gx` split compile byte-for-byte from C with ProDG 3.9.3 at `-O3`. Each has a function-specific `sn-runtime-c` assignment. Their definitions sit with the other SN routines above the CodeWarrior SDK declarations in `src/dolphin/gx.c`. This matters because the project extracts preceding declarations when it compiles each replacement.

| Retail function | C behavior | Bytes |
| --- | --- | ---: |
| `fn_801F6208` | Single-precision tangent. The small-input path calls the kernel directly. For larger finite inputs, the argument reducer returns two parts and the quadrant selects the kernel's reciprocal mode. | 128 |
| `fn_801F59AC` | Double-precision base-10 logarithm. It scales positive subnormals by 2⁵⁴, normalizes the mantissa, calls the natural logarithm, and combines the result with the high and low parts of log₁₀(2). | 300 |
| `fn_801F6288` | Double-precision natural logarithm. It uses a short expansion near one, evaluates interleaved polynomials for the general case, and combines the reduced result with the exponent contribution. | 656 |

The tangent reuses the floating-point argument and two-part reduction conventions of `func_801B5D1C` in `runtime/scalar_math`. The logarithms use two distinct eight-byte stack slots, one for IEEE word transfers and one for signed-exponent conversion. For the natural logarithm, disassembly separated the signed interval test from the subsequent exponent load. The final match also reproduces the original order of the near-one comparison and floating-point subtraction. Empty compiler constraints preserve the original register transfers and floating-point operation order.

## Historical library comparison

The local ProDG 3.9.3 `libm.a` has SHA-256 `78f2e381836156de441e4a63a5445d4fd4e088f5a3e8dd35b82a38eb0b1f9da3`. For each equal-sized member below, the comparison resolved local branches and external calls, and mapped each small-data relocation to a unique referenced address by comparing its constant or table against bytes in the disc DOL. The counts compare the complete relocated instruction streams. [Archive provenance](../compiler-probes/release-identification/README.md)

| Archive member | Retail function | Bytes | Differing bytes |
| --- | --- | ---: | ---: |
| `sf_tan.o` | `fn_801F6208` | 128 | 0 |
| `e_log10.o` | `fn_801F59AC` | 300 | 61 |
| `e_log.o` | `fn_801F6288` | 656 | 123 |
| `e_rem_pio2.o` | `func_801B60EC` | 868 | 101 |
| `ef_rem_pio2.o` | `func_801B65E4` | 848 | 112 |

The library's square roots also differ in size. The single-precision object is 248 bytes against 268 in retail. The double-precision object is 532 bytes against 612 in retail. Both retail implementations remain candidates for C.

A fresh scratch comparison reproduced the double square root at 612 bytes with 21 differing bytes, down from 29. The last rounding block now matches. The remaining differences are in exponent extraction and subnormal normalization. Factory submission `13d7dfd26ada40e09ce8a4278ed3cce1` preserves the candidate. A bounded permuter pass tested 53 variants without improving it. The single square root remains at 20 differing bytes out of 268.

## Verification

Each C replacement passed its scratch comparison, promoted-source check, independent review, unit compatibility check, and native full-game build.

| Function | Scratch experiment | Approved attempt |
| --- | --- | ---: |
| `fn_801F6208` | `c6db778b7db64a4883087fdb39ea0dd8` | 8 |
| `fn_801F59AC` | `0c3dac6f08f245c083420ff618310503` | 7 |
| `fn_801F6288` | `7724cdc6b1e04f88a11612363fa77a6e` | 7 |

The final 2,452,928-byte DOL equals the disc executable byte-for-byte. SHA-1 is `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The factory recorded 5,413 integrated C functions, 200 retained in assembly, and 39 blocked.

## Remainder and power

The same ProDG archive exports `fmod` from `e_fmod.o` and `powf` from `ef_pow.o`. Both members are shorter than their retail counterparts. The function-specific profiles below are supported by the calling conventions, instruction sequences and data relocations. The precise historical library revision remains open.

| Retail function | Archive / retail bytes | Profile used for C | Differing bytes, previous → saved | Submission |
| --- | ---: | --- | ---: | --- |
| `fn_801F5620` (`fmod`) | 856 / 908 | `sn-runtime-c` | 684 → 497 | `27db35fc6fbf477dbda1b538510e43e5` |
| `fn_801F5AD8` (`powf`) | 1,780 / 1,840 | `sn-runtime-small-data` | 1,567 → 1,191 | `861730be2a214425bf5fcab2fb267365` |

In `fmod`, the sign of the numerator selects one of two stored doubles when the remainder is zero. The archive's SDA21 reference at `+0x318` and retail's at `+0x34c` both address the 16 bytes `00000000000000008000000000000000`. Declaring the existing table at `lbl_80339BF8` in its original section reproduces the reference at `+0x34c`. The C emits 908 bytes. Subnormal normalization and the borrow in the two-word subtraction still differ.

In `powf`, both implementations call the single-precision absolute value, square root and power-of-two scaling routines. The exponent-to-float conversion uses an SDA21 load of `4330000080000000` at archive `+0x47c` and retail `+0x498`. The ordinary C cast compiled with `-msafe-sda` resolves to the same retail constant at `lbl_80337FF0`. Comparing the mantissa reduction exposed a separate error in the saved C. The retail and archive instruction `addis r9,r9,4` adds `0x00040000` to the high-word expression. The previous candidate added `0x00400000`. The corrected C emits 1,840 bytes. Floating-point register allocation and scheduling still differ through the polynomial.

The SHA-256 hashes of the extracted members are `b9ce20d5d8d9f3ca9bc823e97ae39f115b94a9e9b1435693555d9a5d6297e8ea` for `e_fmod.o` and `2c084b5972b1780ba34149c09e808c3efba4dc3ddba8b2d8e801f59e47afd124` for `ef_pow.o`. Both source submissions preserve the C and the full relocated comparison as blocked checkpoints.

### Remainder normalization and borrow

Factory attempt 8 for `fn_801F5620` reduced the difference from 497 to 375 of 908 bytes. Experiment `e6b19b0f02214827af588e46dbac04ed` preserves the C and relocated binary. The candidate keeps the raw high words separate from the sign-cleared mantissas, tests the dividend's low word before scanning its leading bits, and uses a mask from the unsigned low-word comparison to select the adjusted high word. Instruction scheduling and register allocation still differ in the normalization and subtraction loops.

The archived candidate and the 908 bytes extracted from the disc ran in separate QEMU PowerPC 750 instances. All 4,996 input pairs produced identical 64-bit return values. The inputs comprised the cross product of 30 signed edge values and 4,096 reproducible pairs of arbitrary bit patterns. They include signed zero, subnormals, infinities and NaNs. All 4,716 finite pairs with a nonzero divisor also agreed bit-for-bit with the host `fmod`. This comparison covers return values with the emulator's default floating-point environment. Candidate SHA-256 is `d2e1609fe8b052a2ca09f8b9395797979bcf1e026f7e6cd02176f33a6b6ca140`.

Factory attempt 9 reduced the difference to **332 of 908 bytes**. Experiment `a4fe413e2cb44d5392ed5c2b9e0d85c7` preserves the formatted C and its relocated instructions. The first 64 bytes now match retail, including both transfers from floating-point registers to integer word pairs. Keeping the sign extraction ahead of the finite-exponent threshold and adjusting the subnormal scan improved the result. The first remaining difference exchanges the divisor's sign-clear instruction and the dividend's exponent comparison at offsets `0x40` and `0x44`. The two-word subtraction also still differs.

The exact candidate archived by the factory (SHA-256 `6a33887cc6c5948b14f2bb67f45af516c717b291fef44339d0f908d87439ada0`) and the disc code returned identical 64-bit values in separate emulated PowerPC 750 instances for 9,092 input pairs, including 8,132 distinct pairs. The additional 4,096 cases exercise adjacent mantissas, crossings of the low-word boundary, subnormal values and exponent gaps near 20, 31, 32 and 52. All 8,757 finite cases with a nonzero divisor also agreed with the host math library. The candidate remains open for retail matching.

## Square roots and powers against newlib 1.8.2

ProDG 3.9.3 rebuilds three complete math objects from newlib 1.8.2. The comparison checks all emitted text and data bytes and every text relocation. For the powers, the three lookup tables use the vendor's `.sdata2` placement, absolute value and square root use external calls, and the compiler uses `-O3 -msafe-sda`.

| Source | Archive text bytes | Matching text relocations | Difference from archive |
| --- | ---: | ---: | --- |
| `e_sqrt.c` | 532 | 26 | Exact |
| `ef_sqrt.c` | 248 | 13 | Exact |
| `e_pow.c` | 2,000 | 128 | Exact |
| `ef_pow.c` | 1,780 | 113 | Three indexed float loads have their two nonzero address registers exchanged. All data bytes match. |

For double `pow`, the conversion from signed exponent to double loads the bias `4330000080000000` via r13 at archive offset `+0x534` and retail offset `+0x554` (`lbl_803379F8`). The same C cast with plain `-O3` emits absolute address relocations. The new function-specific assignment uses the existing `sn-runtime-small-data` profile. The archive comparison and the retail operands can be reproduced inside the VM. [Verifier](../compiler-probes/release-identification/verify_scalar_math.py)

```sh
python3 research/compiler-probes/release-identification/verify_scalar_math.py \
    scratch/release-identification/4262796-libm.a scratch/named-runtime-pass/newlib-1.8.2.tgz
```

The saved single-precision `powf` candidate wrote the stack pointer with `stw r1,8(r1)` at `+0x350` while converting the normalized mantissa back to float. Retail writes the mantissa with `stw r31,8(r1)`. For example, with input words `00000001` and `3dcccccd` and round-to-nearest set, retail returns `38092fde` and the old candidate returned `37b708ce`. Changing only that store in a diagnostic copy removed all 2,333 result differences and all 540 floating-point status differences across 8,420 cases. The saved C repair removes the fixed register for the mantissa and uses the union transfer directly. It also follows the signed overflow and underflow branch order in retail and newlib 1.8.2. The compiler listing already contains the bad store before assembly and relocation. A scan of the 25 strongest blocked checkpoints available at the start of the pass found this extra stack-pointer store only in the old float-power candidate.

| Retail function | Previous differing bytes | Saved differing bytes | Candidate / retail bytes | PPC750 cases |
| --- | ---: | ---: | ---: | ---: |
| `fn_801F5AD8`, float power | 1,041 | 800 | 1,840 / 1,840 | 8,420 |
| `func_801B45C0`, double power | 1,311 | 1,300 | 2,052 / 2,072 | 11,698 |
| `func_801B5900`, float square root | 20 | 20 | 268 / 268 | 10,032 |
| `func_801B4DD8`, double square root | 21 | 26 | 612 / 612 | 11,264 |

Both square roots now shift unsigned exponent bits before packing the result. The older double candidate can right-shift a 32-bit word by 32 when a subnormal's leading bit lands directly in position 20. Moving 20 bits per normalization step keeps the subsequent shift count in range. The earlier 21-byte checkpoint remains in the function history.

All four saved candidates reproduced the result bits and floating-point status register from the disc code on every listed case. The inputs include signed zeros, infinities, NaNs, subnormals, boundary exponents, random finite arguments, and all four rounding modes. All four functions still have instruction differences against retail.

The factory archived the verified C and compared bytes in the following experiments.

| Function | Attempt | Experiment |
| --- | ---: | --- |
| `fn_801F5AD8` | 8 | `6395cf0efa3b4404b45d4d2ad1ff3b4f` |
| `func_801B45C0` | 6 | `8075fb2e70044926b2bcf10b98ef4100` |
| `func_801B5900` | 8 | `59d5a6ecce7d4e5685ec39809c6938a7` |
| `func_801B4DD8` | 7 | `400c4ef3e94847e1b47d5e9f3c27ecdf` |

### December 12 power checkpoints

Both power functions now compile to their retail lengths with ProDG 3.9.3 `-O3 -msafe-sda`. Both remain blocked. The scratch experiments below contain the source, header and relocated bytes.

| Function | Size | Differing bytes, previous → current | Differing instructions | PPC750 calls | Scratch experiment |
| --- | ---: | ---: | ---: | ---: | --- |
| `fn_801F5AD8` (float) | 1,840 | 800 → 568 | 217 | 31,808 | `90ac6c6b037d4a9db31b238c960f79a5` |
| `func_801B45C0` (double) | 2,072 | 1,300 → 469 | 160 | 43,408 | `de1e3eaf6d354851832db5cda4483ac3` |

In both routines, initializing the return value to zero and then selecting the signed result reproduces the branches for infinite exponents. The float code uses a separate union for the first input so the second can use r29 without an extra copy. The normalized mantissa store at `+0x350` still uses r31. The double code uses one inline `clrlwi` to clear the sign bit after extracting both inputs. It keeps the infinity threshold in r11 across both NaN checks and shares the final multiplication for overflow and underflow. Through `+0x2f7` the only double differences are the swapped `cmpwi` and `li` at `+0xc0` and `+0xc4`.

The local `scratch/dec11/paudit.py` harness ran each experiment's `actual.bin` at the original function address in QEMU and compared it with the disc code. Every input pair ran in all four rounding modes. The expanded cases include the 21 encodings around positive one and signed exponents at and adjacent to powers of two near the large-exponent cutoffs. All return bits and floating-point status registers agreed. The polynomial loads, arithmetic scheduling and register assignments still differ. For float, also examine the second load from the transfer slot at `+0x3b0` and the later reloads in the exponent split together, since the current instruction counts compensate for each other.

### Double power sign and exponent split

For `func_801B45C0`, scratch experiment `c67ade883bd74a51a975b3a7a8834b28` reduces the difference from 469 to 342 bytes and from 160 to 126 instructions. ProDG 3.9.3 `-O3 -msafe-sda` still emits 2,072 bytes. All branches and calls match. The function remains blocked.

The candidate keeps the low logarithm term in f1 and splits the exponent directly into f0. Clobbering r10 before clearing the low word of the logarithm prevents reuse of the earlier zero. Three additional inline instructions control scheduling. An `lfd` loads the negative sign after the integer comparison. An `fsub` and an `fmul` compute `y - y1` and `y * t2` in that order. The sign selection, split product, overflow and underflow checks match throughout the 248 bytes from `+0x59c` up to `+0x694`. Evaluating the final polynomial one term at a time in C and delaying the exponent shift until after the result word transfer also restore the original sequence from `+0x79c` through the return.

The local PPC750 harness `scratch/dec11/paudit.py` compared 43,408 calls with the disc code. An additional `dpbounds.py` run compared 7,976 calls around binary exponents 1024, −1022, −1074 and −1075, including signed bases and all four rounding modes. Return bits and FPSCR agreed in both runs. For 60 calls, breakpoints also confirmed identical paths through the split product and range checks. Eight reached the precise overflow test at `+0x62c`, 40 reached the shared limit return and 20 continued with a finite exponent.

The largest remaining group is the logarithm calculation from `+0x418` through `+0x598`. Keeping the quotient in f30 throughout this block disturbed register allocation earlier in the function. A narrower experiment can test the two high-word transfers into f9 and f5 independently.

### Double power logarithm and exponential polynomials

Experiment `116e6483eef44f4dace76b903e1fc63a` improves `func_801B45C0` from 342 to 219 differing bytes and from 126 to 75 differing instructions. ProDG 3.9.3 `-O3 -msafe-sda` emits 2,072 bytes. All previously matching instructions still match, including all branches and calls. The candidate stays in scratch.

For the near-one logarithm, two inline assembly blocks load five constants through memory operands. The polynomial arithmetic remains in C. Keeping the local copy of 1.0 in f7 until the low term is complete restores the move into f4 at `+0x35c`. All instructions from `+0xc8` through `+0x3a0` now match. In the final exponential polynomial, empty constraints interleave the rounding correction with the multiply-adds. The P2 coefficient must enter f7 only after the subtraction that uses the high product in that register. Only the multiply at `+0x74c` and multiply-add at `+0x758` remain exchanged from `+0x710` through the return.

The largest remaining group contains 62 differing instructions in the main logarithm from `+0x418` through `+0x598`. The other 13 are four pairs in different order and five instructions for applying the exponent sign and subtracting the integral part.

The archived bytes passed 43,408 standard PPC750 comparisons, 7,976 boundary comparisons and 9,408 additional comparisons around the logarithm selection thresholds, 1.0 and the smallest normal double. Result bits and FPSCR agreed in all four rounding modes. The local `scratch/dec11/logtest.py` test also compared 80 breakpoint traces. Both versions entered the near-one path 16 times, the main logarithm 40 times, subnormal scaling eight times and the final polynomial 52 times. The 60 earlier range-check traces also agreed.

### Main logarithm and signed exponent

Scratch experiment `3782084ac916429799f0d183f6d35dac` reduces the difference in `func_801B45C0` from 219 to 187 bytes and from 75 to 63 instructions. At 2,072 bytes, the candidate retains every previously matching instruction and all original branch and call encodings. It remains blocked. Of the remaining instructions, 55 are between `+0x418` and `+0x56c`. The other eight form four pairs in different order at `+0xc0/+0xc4`, `+0x3a4/+0x3ac`, `+0x694/+0x69c` and `+0x74c/+0x758`.

The best of 16 structured permutations used f3 for the squared ratio and f13 for the polynomial accumulator. Its empty constraint after the L3 term keeps the low product available during evaluation. This brought the difference to 208 bytes. Keeping the low product in f12 and separating the table correction from the scaled product recovered seven instructions across the logarithm in total. The exponent calculation recovered five more at `+0x6fc` through `+0x70c`. Computing the negated magnitude and the masked positive magnitude separately lets ProDG schedule the floating-point subtraction between the integer operations. This removes the earlier empty constraint on the sign mask. No new assembly instructions were added to the C source.

All 60,792 existing PPC750 comparisons and 140 earlier traces passed. The local `scratch/dec11/mltest.py` harness compared 236 additional traces in all four rounding modes. The 232 calls through the main logarithm agreed on the signed exponent in r3 at `+0x710`. Of those calls, 216 executed the sign calculation. The four calls for `pow(2, 0.5)` took the square root shortcut at `+0x1e8`. Both implementations agreed on the paths, returned bits and FPSCR.

### Logarithm coefficients and table loads

Scratch experiment `4daf33d61c03467cbce829c99296cbd3` for `func_801B45C0` recovered 16 instructions without losing any earlier matches. The 2,072-byte candidate still differs by 148 bytes across 47 instructions, down from 187 bytes across 63. All branches and calls match. The 39 remaining differences in the main logarithm fall in three groups at `+0x418..+0x444`, `+0x480..+0x504` and `+0x540..+0x56c`. The four pairs elsewhere remain in reverse order. The function remains in scratch.

Keeping the reciprocal and subsequent low product in f2 lets ProDG reuse f31 for the high product. Holding 3.0 in f10 preserves it across the split. Four short inline assembly blocks issue eight loads and address calculations for the polynomial coefficients, scale factors and table entries. They use the original symbols and indexed memory operands. The polynomial arithmetic and the integer conversion remain in C. The entire range from `+0x508` through `+0x53c` now matches.

The archived candidate passed all 60,792 result and FPSCR comparisons and 376 existing breakpoint traces on PPC750. Another 256 traces in `scratch/dec11/tltest.py` checked the table selection at `+0x534` and `+0x53c` across all four rounding modes. Each table index occurred 128 times. Both table base addresses, the byte offset in r8 and the biased exponent in r0 agreed with the disc.

### Ratio split and logarithm polynomial

Experiment `aa0dfb97c15347fca9c307bfced2fa0c` for `func_801B45C0` reduced the difference from 148 to 60 bytes and from 47 to 18 instructions. The 2,072-byte candidate preserves every earlier match, including all branches and calls. The entire range `+0x3b0` through `+0x53c` now matches. Ten instructions still differ around the integer conversion at `+0x540..+0x56c`. The remaining eight form the same four reversed pairs elsewhere. The candidate remains in scratch.

Keeping the full ratio in f30 and copying it through f13 into a two-word union lets ProDG clear the low word in r10 without allocating an extra stack slot. The polynomial now interleaves the ratio correction with coefficient evaluation. Five short inline assembly blocks add five constant loads, one multiply and one addition. An empty constraint on the low product preserves its rounding before the following multiply-add. Moving the exponent conversion earlier in C and keeping the high table load after the high product recovered two more instructions at `+0x548` and `+0x560`.

The same archived bytes passed all 60,792 result and FPSCR comparisons and 892 breakpoint traces on PPC750. Of these, 260 new traces in `scratch/dec11/bitest.py` compared the high parts of the ratio, polynomial sum, product and logarithm across all four rounding modes. The samples included subnormals, both table thresholds, neighbors of 1.0 and the largest finite double. All four intermediate values matched the disc bit for bit.

### Double power exact match

Experiment `58b05cd4661647f7bc509fdf9825af06` eliminated the last 60 differing bytes across 18 instructions in `func_801B45C0`. With the pinned `sn-runtime-small-data` profile (ProDG 3.9.3 `-O3 -msafe-sda`), all 518 instructions match after relocation. The 2,072 bytes have SHA-256 `ab95fa3897340dd86faa6bfde30007f9ca69a093c1976be1e40552f67c2d66d8`. The C definition preserves the two-double ABI and the SunPro notice. It uses register bindings, empty constraints and 24 short inline assembly blocks containing 38 instructions, including 24 floating-point loads.

The conversion at `+0x540..+0x56c` depends on a later table load. Leaving `t = (double)n` in C and adding a `"b"(0x43300000)` input to the upper table load makes ProDG keep the conversion high word in r11 instead of r0. The compiler reuses the existing constant. An explicit union conversion shrank the stack frame from 128 to 120 bytes. Constraining the low product after the lower table load, pairing the scale multiply with the high coefficient load and keeping `t` live through the upper table load put the conversion bias in f0.

Four instruction pairs also needed reordering. At `+0xc0/+0xc4`, initializing the exponent classification together with a constraint on `iy` fixed the first pair. At `+0x3a4/+0x3ac`, exponent extraction precedes the bias subtraction and mantissa construction follows it. At `+0x694/+0x69c`, the signed shift and zero initialization share a block after the magnitude comparison. Scheduling the coefficient loads put the high product at `+0x74c` before the fused low product at `+0x758`, with both expressions in C.

The archived code passed 60,792 PPC750 return-bit and FPSCR comparisons across all four rounding modes and 1,368 breakpoint traces. The 476 new traces checked execution and register values after the reordered instructions at `+0xc8`, `+0x3b8`, `+0x6a0` and `+0x760`. Independent review approved attempt 7 and all 27 replacements in the unit passed the source compatibility check.

The full build validated 5,449 replacements, compiled the new function and reused 5,448 cached objects. The linked DOL compared byte for byte with the disc DOL. Both had SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

### Single-precision power polynomial and range checks

Experiment `8bee716479dc4beba66e85459cdbd8db` reduced the difference in `dolphin/gx/fn_801F5AD8` from 568 bytes in 217 instructions to 57 bytes in 16 instructions. The baseline was `90ac6c6b037d4a9db31b238c960f79a5`. Both used ProDG 3.9.3 with `-O3 -msafe-sda`. The new 1,840-byte candidate matches all branches and calls after relocation. Its SHA-256 is `f94e76d83b2e85190ceab23c2086d4fc09a754b382b57f685574a19f3f49f324`. It remains in scratch.

The C candidate preserves the SunPro notice and uses register bindings, empty constraints and short PowerPC assembly blocks. Both logarithm paths now preserve 1.0 for the exponential. The general path reuses one byte offset for the pivot and both logarithm tables. The normalized word store at `+0x350` uses r31 and the repeated load at `+0x3b0` matches. Interleaving the polynomial with the ratio correction preserves the rounding of the intermediate products before the fused operations. In the range reduction, binding the half-unit threshold and subsequent shift count to r9 recovered the comparison and shift sequence at `+0x5bc..+0x5dc`.

Six of the remaining instructions involve scheduling the exponent conversion around the table loads at `+0x47c..+0x4a4`. Four pairs are reversed at `+0x1ac`, `+0x314`, `+0x528` and `+0x614`. The final word transfer and addition at `+0x6d0` and `+0x6d8` use r29 in place of r9.

On PPC750 the archived candidate matched the disc return bits and FPSCR in 31,808 general comparisons and 7,976 additional comparisons around exponents 128, −126, −149 and −150. All four rounding modes were exercised. Another 60 breakpoint traces agreed across six sites, including the overflow and underflow decisions. These tests cover the sampled inputs only. Promotion still requires exact bytes.

### Single-precision power exact match

Experiment `3d9c5d467a3641b4b653d5d728871b5c` matches all 460 instructions of `fn_801F5AD8` after relocation. The 1,840 bytes have SHA-256 `35a269235014768cb46ad8f5e4b733e28106d2e9843c10b97e1f6e7aeeeed021`. The function keeps its two-float ABI, the SunPro and Cygnus notices, and the pinned ProDG 3.9.3 `-O3 -msafe-sda` profile. Its 40 nonempty inline assembly blocks account for 68 instructions. The rest come from C with register bindings and scheduling constraints.

The last conversion mismatch required two distinct stack slots. A shared volatile union handles the float and integer transfers at `8(r1)`. A second union holds the double at `16(r1)`. Both halves of the signed conversion use compiler-selected memory operands. The low word flips the sign bit of the integer, the high word is `0x43300000`, and subtracting the split-owned bias at `lbl_80337FF0` recovers the signed value. This placement lets the two table accesses and the product correction interleave with the conversion at `+0x478..+0x4ac`. The original word macro scopes also matter. Flattening every single-iteration block changed 305 bytes under the same compiler.

Keeping the shifted exponent live as an input on the normal-result path changed the last byte at `+0x6dc` from an r11 destination to r0. The final archive passed 39,784 PPC750 result and FPSCR comparisons and 60 breakpoint traces. Locating the definition with the other ProDG math functions before `fn_801F59AC` avoids later MWCC declarations and leaves all 224 previous GX replacement inputs unchanged.

Independent review approved attempt 11. All 225 GX replacements passed the unit check. The full native build validated 5,450 replacements, reused 5,449 cached objects and compiled the new function. The DOL diff and a separate `cmp` against the disc passed. Both files have SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
