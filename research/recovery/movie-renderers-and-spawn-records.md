# Movie renderers and spawn records

> [Final outcomes](index.md) cover the completed build. Intermediate distances below refer to earlier candidates.


Three blocked functions have fresh factory checkpoints under ProDG 3.9.3 at `-O3`. Each count compares the complete relocated function against retail. All three candidates have the original function size.

| Function | Bytes | Differing bytes, previous → current | Factory attempt | Experiment |
| --- | ---: | ---: | ---: | --- |
| `redhot/main_sub/fn_800E58E8` | 992 | 165 → 147 | 9 | `316fdfd8f4ed4d24bd58f2e7136931a6` |
| `redhot/mvpl_sub/fn_800ED1D0` | 2,076 | 75 → 69 | 8 | `0bdc13f4e1e5463c9617f6740706ebbe` |
| `redhot/main_sub/fn_800E518C` | 1,884 | 25 → 25 | 9 | `4d28c1e5906949e0a79b02730edc2aa0` |

In `fn_800E58E8`, assigning frame height to r16, the input-row accumulator to r15 and the repeat flag to r8 brought the row setup closer. The 312 bytes from `+0x204` through `+0x33b` match exactly. The remaining differences include stack placement for the stride and row values.

In `fn_800ED1D0`, the second box reads the actor ID after the clear and materializes the spawn kind `0x24` separately. A zero-instruction constraint on the kind preserves its lifetime. All fields of this box now use ordinary stores. The strongest candidate still differs in the spawn-buffer setup and in both camera-address sequences.

In `fn_800E518C`, one C macro expresses all eight unrolled YUV pair conversions. The fourth component has an unusual clamp. When Cr falls below 16, retail sets Cb to 16 and packs the computed Cr. The 112-line candidate reproduces every compiled byte of the previous 175-line candidate. Its nine differing instructions fall between `+0x11c` and `+0x178`, before the pixel loop.

## Calling convention of fn_800E7168

The current callers pass two integer dimensions followed by two floating-point coordinates. The closest initializer candidate takes the coordinates first. A private source-unit probe changed every affected declaration and call together. All 22 calls are in nine registered functions. Each entire caller reproduced its retail bytes for all six orderings that preserve the relative order within each parameter type.

| Parameters after the movie pointer | Differing initializer bytes out of 584 | Exact callers |
| --- | ---: | ---: |
| a, b, x, y | 49 | 9/9 |
| a, x, b, y | 39 | 9/9 |
| a, x, y, b | 37 | 9/9 |
| x, a, b, y | 40 | 9/9 |
| x, a, y, b | 38 | 9/9 |
| x, y, a, b | 27 | 9/9 |

The float-first order can therefore be used in a future coordinated source change. Caller bytes alone cannot identify the historical declaration. The 27-byte discrepancy is in the initializer after the buffer clear, in address-register selection and instruction order. The probe used private source copies.

`task vm-build` validated all 5,427 registered replacements. A separate comparison matched all 2,452,928 bytes of the rebuilt DOL with the disc executable, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

## Second spawn-record pointers

Factory attempt 9 for `fn_800ED1D0` reduced the difference from 69 to 67 of 2,076 bytes. The C takes pointers to the second object and second wing before the first clear. The object pointer serves both its clear and the later spawn calls. Experiment `de5529fc292042e6931658fdf0656f19` preserves the candidate. Its retail comparison target also matched the corresponding 2,076 bytes extracted directly from the disc DOL.

### December 11 follow-up

The 2,076-byte candidate now differs in 42 bytes. Keeping the camera calculation from attempt 10 and taking the second object and wing addresses directly at their uses recovered the first three pointer calculations. ProDG still places the fourth address calculation after the second clear. The other differences are two pairs of stores at `+0x25c/+0x264` and `+0x2ac/+0x2b4`.

The candidate agreed with retail on 72 emulated cases using substitute child and camera helpers. Submission `3920d026317645c9babf303cbd30fb3e` preserves the source, context and scratch comparison. Checkout creation failed after the comparison, so use the submission files to resume. The local copies are `scratch/dec11/fn_800ED1D0.e03.c` and `scratch/dec11/fn_800ED1D0.clean.h`.

## Framebuffer and GX FIFO comparisons

The two movie renderers were executed on an emulated PowerPC 750 at their original code addresses. Each test ran the extracted disc instructions, the relocated C candidate, and an independent scalar YUV calculation. The guest supplied the movie entry and planar image, stubbed the frame and dimension accessors, and recorded the address and length of each cache flush. Comparison covered the entire destination, including untouched bytes before and after the image. Removing one pixel store changed the framebuffer while preserving the return value and flush trace.

Each renderer passed 483 cases, including missing movies and frames, zero and odd heights, separate horizontal and vertical centering, four gain settings, and five vertical scale factors from 0.75 to 2.0. Each candidate agreed with retail on 2,576 cache-flush calls. The gain-adjusted renderer’s scalar comparison includes the observed Cr-underflow behavior that sets Cb to 16. The direct renderer copies the unadjusted luma and chroma bytes.

In the screen effect `fn_801AE72C`, the two four-vertex strips use vertex indices `0, 1, 4, 3` and `3, 2, 4, 0`. Each vertex emits three halfwords and a color word. The center vertex uses the particle color ORed with the current alpha. A PowerPC trace ran the instructions for both strips with the FIFO base redirected to RAM. It checked the width, order and value of all 1,024 writes across 32 sets of fractional, negative and off-screen coordinates. Substituting the first X register for the first Y register was detected. This test covers the strips; particle generation and projection are outside the tested interval.

For `fn_800E58E8`, delaying the V-plane pointer calculation until after scaled height and stride are available brought the distance from 147 to 129 of 992 bytes. The change also works with a typed movie entry for the pointer and two signed position fields. The decomp-permuter scored the original setup at 2,910 and the reordered setup at 2,840. A separate complete relocated-byte comparison established the 129-byte result. The gain-adjusted renderer `fn_800E518C` stayed 25 bytes away across 1,884 bytes.

For `fn_801AE72C`, converting each projected coordinate to a signed integer before narrowing to the FIFO halfword gives defined truncation for the tested negative and off-screen inputs. Giving the GX register a field at offset `0x8000` in the `0xCC000000` MMIO page preserves its address. The red color component is converted to unsigned before shifting it left by 24. Together these source changes reproduce every compiled byte of the previous 2,508-byte checkpoint, which differs from retail in 173 bytes in the two strip sequences.

| Saved candidate | Factory attempt | Experiment | Relocated text SHA-256 |
| --- | ---: | --- | --- |
| `redhot/main_sub/fn_800E58E8` | 10 | `23c450deba264decb52a7dcee6b31b73` | `334cf9ae126a6ef217594b4d2e3cbde3c6b874f7b7a79a706ea6c7589fcf9d72` |
| `game/screen_effects_tail/fn_801AE72C` | 8 | `45fe81dd1d0943fb86be7018b9fe73de` | `9d12ca3885ad4e00cb766b016e99a37ee8253686c1c3b01417ce8cf971c6d76c` |

Both archives contain the tested C, header and machine code. The full build validated 5,427 registered C replacements, and the complete rebuilt DOL matched the disc. Cross-checking sized function symbols with the factory ledger found 25 remaining C targets and 200 entries retained in assembly.
