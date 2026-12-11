# Tangent and logarithms in the GX split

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
