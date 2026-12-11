# Hudson movie buffer initialization and block prediction

## Buffer initialization

`fn_801F4164` initializes three plane descriptors, wires tables into the caller's work buffer, and fills the borders around each plane. The existing movie playback caller supplies the decoder and the buffer. All 1,732 bytes of the recovered C match the retail function with the project's GC/1.3 movie-decoder profile.

The Hudson debug object (SHA-256 `48593a64958364cdfe07f4854a6d54472612aebfe1a85469f4e5189ba91a8068`) records three calls to `setHVQPlaneDesc` on source lines 3583–3585 of `HVQM4SetBuffer`. The second argument is the plane index. The last two arguments are byte-sized sampling factors, both 1 for luma and taken from the decoder for chroma. Within the helper, lines 476 and 479 each compute three related offsets in one expression. Restoring the shared helper, its byte-valued conditionals, and the grouped assignments reproduced the remaining instructions. The archived release's own `HVQM4SetBuffer` is 1,128 bytes. The retail match comes from recompiling the recovered C. [Hudson archive provenance and controls](synth-reverb-and-hudson.md#hudson-movie-decoder)

| Compiler profile or release | Compiled bytes | Differing bytes from retail |
| --- | ---: | ---: |
| Previous Dolphin SDK profile, GC/1.2.5n | 1,796 | 1,475 |
| Movie decoder, GC/1.3 | 1,732 | 0 |
| Same decoder flags, GC/1.3.2 | 1,732 | 0 |
| Same decoder flags, GC/2.6 | 1,732 | 0 |

All four rows use the source submitted for independent review. The function's instructions support the existing decoder profile. Multiple releases reproduce them exactly.

## Block prediction

The motion-compensation decoder calls `fn_801F20A8` in the same position as the vendor's `PrediAotBlock`. In the debug archive, lines 3063–3078 each center one of the sixteen predicted pixel values and track the extrema. Lines 3087–3093 advance a shared pixel index within a four-row output loop. The debug symbols also distinguish the integer extrema and shift from the long accumulator and scale.

The earlier, partially reconstructed source compiled to 1,624 bytes under the coarse Dolphin SDK profile, against 1,704 retail bytes. Restoring the per-pixel operations and the inline signed Huffman reader reproduced the 208-byte stack frame, register save, calls to both basis routines, and all four interpolation branches under GC/1.3. The first 236 bytes (59 complete instructions) matched in that experiment. GC/1.2.5n emitted 1,852 bytes for that same source, differing in 1,613 bytes. Counting differences includes any trailing size difference. The function now selects the existing movie-decoder profile.

With the recovered scalar types, a shared centering helper, and the original order of the scale multiplication, the predictor now emits 426 instructions. All operations, immediates, branch destinations, and memory displacements agree in disassembly. General-purpose register operands account for the remaining 344 differing bytes. The first 59 complete instructions are byte-exact. The register substitutions vary over the function. Submission `29145155d21c4ce99983d0f96ffc9c1f` preserves the candidate and its byte comparison.

| Compiler profile or release | Compiled predictor bytes | Differing bytes from retail |
| --- | ---: | ---: |
| Previous Dolphin SDK profile, GC/1.2.5n | 1,832 | 1,575 |
| Movie decoder, GC/1.3 | 1,704 | 344 |
| Same decoder flags, GC/1.3.2 | 1,804 | 1,460 |
| Same decoder flags, GC/2.6 | 1,808 | 1,618 |

## Neighboring functions

Factoring the per-channel loop out of `fn_801F2F40` (`MCBlockDecMCNest`) reduced the differing bytes from 85 to 78 in its 520-byte body. All 130 instructions have the retail operation, immediates and branch destinations. Register choices still differ. The saved submission is `e8e3e466897445dbae92646056e0976a`.

The best C for `fn_801F32F8` (`spread_PB_descMap`) remains 155 bytes away across 1,480 bytes. Reordering its inline definitions and factoring its row and block loops produced no closer match. Its previous checkpoint remains available.

## Verification

The buffer initializer passed scratch experiment `7275902c366846febfbf1047e2d35f3c`, its promoted-source check, independent review on attempt 8, and all 219 registered GX-unit checks. Integration run `0883c0e97b354fa5a68233c3fb5c25e0` passed the native DOL comparison. A separate comparison confirmed that all 2,452,928 bytes equal the disc DOL, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The ledger ended at 5,425 integrated C functions, 27 blocked functions and 200 retained assembly decisions.

## Follow-up on predictor registers

| Function | Source change | Differing bytes before → after | Factory submission |
| --- | --- | ---: | --- |
| `fn_801F20A8` (`PrediAotBlock`) | Capture samples 15 through 2 before computing the mean, then reuse each captured value during centering. | 344 → 301 of 1,704 | `41bc52a95e3248a5a4cac1de8122cea8` |
| `fn_801F2F40` (`MCBlockDecMCNest`) | Put the reference-block origin calculation in an inline helper, with separate horizontal pointer and vertical row offset. | 78 → 71 of 520 | `3387f38feb4f4425b331693c78ab7647` |

After relocation, register operands account for all remaining differences in both functions. The predictor differs in 215 of 426 instructions, with the first 59 instructions exact. The channel loop differs in 57 of 130 instructions. A separate 120-second permuter search on the starting channel loop explored 49 iterations and kept its starting score of 405. The inline origin helper produced the improvement in the table.

A later predictor search tested whether to load the Huffman bounds into locals. The permuter's best score fell from 1,730 to 1,303 in 69 iterations, but that variant emitted 1,700 bytes and differed from retail in 729. Loading the upper bound immediately before the second DC decode kept all 426 retail instructions in order. Moving that local to the start of the scalar declarations brought the full comparison from 301 to **220 differing bytes**. Only register operands differ across the 167 unequal instructions. Dashboard submission `a9a44ca5a47a4b26bf18b6d188c01b4e` preserves this source.

For `MCBlockDecMCNest`, declaring the inner counter before the count, offsets, indices, reference pointer and half-pixel flags brought the full comparison from 71 to **52 differing bytes**. All 130 opcodes and branch targets agree. Register operands differ in 40 instructions. Dashboard submission `9e3b9188e6fa4595909666ef5e8c958b` preserves the candidate.

The [Pikmin source comparison](gx-named-c-references.md) subsequently recovered exact C for both `PrediAotBlock` and `spread_PB_descMap`.
