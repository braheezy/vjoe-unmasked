# GX donor and compiler pass

The November 21 ledger contained 54 blocked functions in dolphin/gx. None of
their current names appeared as an original candidate in the pinned MKDD or
Wind Waker comparison JSONL. A separate comparison aligned PowerPC opcode
sequences against the Wind Waker object cache, allowing different lengths and
ignoring register allocation for ranking. Five targets had leads at 0.65 or
higher. Only fn_801EAE6C scored at least 0.90. Its 104-byte sequence aligns
with GXSetCopyClear in dolphin/gx/GXFrameBuf.c at 1.00. This is a source lead;
it does not establish byte equality.

GXInit passed the ordinary scratch check for all 2,192 bytes with the static
gxData and FifoObj candidate from attempt 4. Experiment
049c4fbfef5e47cab23338b5bafdd427. The original split object independently
references gxData_80335E80. The compiler places gxData at 0 and FifoObj at
0x4F8 in a 0x578-byte BSS pool. The relocation adapter reuses original storage.

## Runtime-like functions inside the coarse GX unit

Compiled saved C under ProDG -O3 after removing the unrelated CodeWarrior
absolute-address syntax from private copies of the headers. Applied ordinary
relocations to the object text and compared against the complete function.
All three installed versions (3.5, 3.7, 3.9.3) gave the same measurements.

| Function | Compiled bytes | Differing bytes including size differences |
| --- | ---: | ---: |
| fn_801F673C | 28 | 2 |
| fn_801F6758 | 52 | 0 |
| fn_801F678C | 152 | 61 |
| fn_801F681C | 236 | 0 |
| fn_801F6908 | 216 | 67 |
| fn_801F69E8 | 144 | 139 |

The exact candidates and private headers are in
build/GVJE08/gx-tail-probe/standalone on the VM. The byte evidence supports a
separate runtime compiler assignment for the two verified functions. It does
not distinguish the three ProDG versions or prove a boundary for the others.
The existing whole-unit MWCC profile must not be changed for these two.

## SI/DVD archive cross-check

Recompiled the preserved C and header in each receipt with the configured MWCC 1.2.5n profile. Applied the current relocation checker against the split object and compared the full function. All seven reproduced exact bytes. These are archived-source results, separate from canonical registration.

| Function | Bytes | Experiment |
| --- | ---: | --- |
| fn_801CA824 | 48 | 733f2815b0334342be27d039741e6de9 |
| fn_801C91C0 | 56 | 22be80ab562347a58f4e335d231b767e |
| fn_801CA3E8 | 56 | ae27b77b84a049d9a893b53d7450ae51 |
| fn_801C7A14 | 140 | 9372f3e2362b4feea1c3d46916f845f0 |
| fn_801CD148 | 164 | 0ae790895633406fa4b5a606f868b196 |
| fn_801C9970 | 204 | 9fd9d9904ca74651879edde22a11aa69 |
| fn_801CD68C | 560 | ed21828247d04854909bd81c26eb0ff3 |

On November 22, fn_801F673C also reproduced all 28 bytes under ProDG 3.9.3
-O3. The previous two differing bytes swapped the base and index register fields
of lbzx. The ordinary C subscript c[lbl_8020E38D] on the const unsigned char
table reproduced the original order. The checked source and object are under
build/GVJE08/gx-tail-probe/ctype/candidate-3-0 in the VM (.c and .o).
This is an isolated linked-text match pending compiler assignment and integration.

## GXSetCopyClear at 0x801EAE6C

The Wind Waker GXFrameBuf.o donor has the exact instruction operands for both the tagged depth and the final zero store, including the four register fields that differed in the archived scratch candidate. In the source from revision 8b93b372dc8e841f12ddfb7e0215626f62b05417, GXSetCopyClear resets a single u32 accumulator before each command, including depth. GX_BITFIELD_SET shifts a signed int value into a masked field. Preserving the donor's macro and by-value GXColor parameter produced an exact 104-byte relocated function under the existing GC/1.2.5n profile. The cached donor object served only to identify the source. The replacement is compiled from C.

## Bounded string and memory functions at the end of the GX split

The existing SI/DVD and CARD callers identify three runtime entry points. CARD
compares fixed-length game and company IDs and copies a filename with a
32-byte bound. SI/DVD compares both raw memory and bounded disc-ID strings.
The following checks compiled the same reconstructed C under both profiles
and applied all object relocations, including local branches, before comparing
with the original instructions. Distances include any difference in length.

| Function | Operation | Original bytes | ProDG 3.9.3 -O3 distance | SDK MWCC 1.2.5n distance |
| --- | --- | ---: | ---: | ---: |
| fn_801F678C | Compare memory, returning the unsigned-byte difference | 144 | 0 | 123 |
| fn_801F6908 | Compare bounded strings, stopping at a zero byte | 224 | 0 | 173 |
| fn_801F69E8 | Copy a bounded string and pad the remaining destination bytes with zero | 204 | 0 | 188 |

In the copy routine, advancing the byte destination by four after each aligned
word store lets ProDG use the same destination register through the trailing
copy and padding loops. In the string comparison, the post-decrement test
`count-- > 0` reproduces the original byte loop. The per-function compiler
assignments cover these three addresses. The movie decoder earlier in the same
split still has open compiler questions.

## Movie decoder functions

Changing only the CodeWarrior executable recovered six decoder functions with
the existing SDK flags. GC/1.3, GC/1.3.2 and GC/2.6 each reproduced all relocated
instruction bytes for the six prepared sources below. The per-function
`movie-decoder-c` profile selects GC/1.3, the earliest supported release tested
that reproduced all six. These samples leave the historical release ambiguous.

| Address | Recovered behavior | Bytes | GC/1.2.5n differing bytes, including length |
| --- | --- | ---: | ---: |
| 801EFF7C | Read eight bits from the existing word-buffered bit reader | 96 | 11 |
| 801F001C | Initialize the decode tree and conditionally read its root | 112 | 98 |
| 801F0DB0 | Accumulate 16 weighted samples across blocks and return the mean | 632 | 82 |
| 801F2DB4 | Scale 16 decoded samples and return the mean | 396 | 74 |
| 801F40FC | Compute workspace size from padded luma and chroma dimensions | 104 | 82 |
| 801F4C7C | Forward four arguments, reusing the output as the fifth argument | 36 | 24 |

The bit reader shares the state layout of the adjacent single-bit reader. Its
caller at 801EF968 sign-extends the returned halfword before using it as a
tree index. The tree initializer stores the signed halfword returned by that
caller into its root field. In the sample scaler, the fourth argument to the
nested decoder is a byte pointer: 801F29C8 adds offsets to it and reads samples
with byte loads. The forwarding wrapper's caller at 800E7F68 selects it for
movie type 0x20 and discards its return.

The 36-byte strided copy at 801F18E4 also has an exact ordinary C
implementation. ProDG 3.9.3 `-O3` reproduced all nine instructions when the
four unrolled word copies reused a single unsigned row temporary. Direct
word assignments differed in eight register-operand bytes. Caller 801F20A8
provides a stack destination, a four-byte destination stride, a source pointer
and a separate source stride. This address selects the existing ProDG profile.

The same compiler survey left open candidates in this region. The preserved
801F15D0 source differed by eight bytes and 801F4828 by fourteen under GC/1.3.
Comparisons and source hashes can be reproduced from the VM's
`build/GVJE08/nov24-decoder-survey/` and `nov24-decoder-archives/` receipts.

The [release investigation](../compiler-probes/release-identification/README.md#hvqm4-decoder)
later identified 0x801F18E4 as Hudson's `_MotionComp_00`. The 36-byte ProDG
replacement is exact. The same routine appears instruction for instruction
in Hudson's release and debug CodeWarrior objects, alongside three other
register-written motion kernels. The ProDG replacement pin records how to
reproduce the checked-in C.

## Hudson I-frame and audio decoding

Five more C implementations reproduce the complete retail functions with
the existing GC/1.3 movie decoder profile.

| Retail address | Hudson symbol | Bytes | Detail that resolved the saved mismatch |
| --- | --- | ---: | --- |
| `0x801F08C0` | `MakeNestMinMax` | 280 | The horizontal and vertical passes share their cursors. Using unsigned byte samples and indexing the same cursor two rows ahead gives the original loads and register allocation. |
| `0x801F0B88` | `IntraAotBlock` | 552 | The debug library retains the separate `OrgBlock` helper. Inlining its four word loads and strided stores through the indexed stream structure reproduced the raw-block path. The basis count arrives as an unsigned byte and is widened before comparison. |
| `0x801F15D0` | `IpicBlockDec` | 324 | Saving the preceding block's byte before selecting the next neighbor reproduced the two adjacent instructions that the compiler had scheduled in reverse order. |
| `0x801F4828` | `HVQM4DecodeIpic` | 1,108 | The final loop walks three component records with a separate byte cursor and component counter. Initializing the counter first recovered the retail register allocation. |
| `0x801F5128` | `HVQM4ADPCMDecode` | 1,068 | Hudson's debug records identify the input code as an unsigned byte shared across the two channel modes. Both sample accumulators, both step indices, and the decoded magnitude are signed integers. Declaring them in the recorded order resolved all 25 differing bytes. |

For the audio routine, both the standard and looping Hudson sound libraries
contain the same `HVQM4Audio.o` function in their release and debug variants.
Resolving its high-adjusted and low address relocations for `stepDiffTable`
at `0x80256EA0` and `nextIndxTable` at `0x802579C0` reproduces all 1,068
retail code bytes (SHA-256
`056f55f0d86cb290dd63cef7e2d05f2f905d294621dffd1f79719c493c3302c8`).
The two tables also reproduce all 3,560 retail data bytes (SHA-256
`3543122a547d9e5706bf91ebce1b9ae155ba6f48f285e928bb73e28f187e84ed`).

## Image padding and picture decoding

Hudson's optimized `HVQM4DEC.A` contains four further functions that reproduce the complete retail instructions. The archive comparison resolved all 18 relative branches to their retail callees, including the register-save and restore helpers. The reconstructed C was checked separately against the disc instructions under both compiler profiles. The distances below include any difference in length.

| Function | Hudson symbol | Retail bytes | SDK GC/1.2.5n differing bytes | Decoder GC/1.3 differing bytes | Exact scratch receipt |
| --- | --- | ---: | ---: | ---: | --- |
| `fn_801F0520` | `MakeNest` | 928 | 786 | 0 | `6491acdffc5e498bad8e9881ada50ffb` |
| `fn_801F1714` | `IpicLineDec` | 220 | 95 | 0 | `01f9215b7cab4a3b8bc5393ea362fae3` |
| `fn_801F17F0` | `IpicPlaneDec` | 244 | 200 | 0 | `eb760d2f16464ac6bf081891b2dfc0dd` |
| `fn_801F4CA0` | `HVQM4DecodeBpic` | 1,160 | 122 | 0 | `2ebca33db0e24005947aa68e2d973da7` |

`MakeNest` copies a rectangle of samples, mirrors the available edge samples, then fills the remaining padding with zero. The debug object's declarations identified separate forward, reverse and blank counts for each dimension and one cursor for walking backward through the rows. Using those lifetimes and reversing the zero assignments in the clipped cases recovered the original register operands.

The other three originals call `_savegpr_N` and `_restgpr_N`. A function-scoped `use_lmw_stmw off` makes GC/1.3 emit those helpers. In `IpicLineDec`, advancing the current pointer before loading its halfword eliminated a redundant reload. In `IpicPlaneDec`, the byte distance to the next output row must remain live alongside the image stride passed to the line decoder. The debug object independently records both locals. In `HVQM4DecodeBpic`, comparing the stream count as it is assigned allows the compiler to reuse the loaded word across each of the 17 reader initializations.

Removing only the save/restore pragma from those three exact candidates produced 212, 236 and 1,152 bytes, respectively. Nine other blocked decoder functions had the same retail helper calls. Their saved C still differed under this setting. In particular, the plane routine called by the B-picture decoder at `0x801F38C0` reached the original 1,524-byte length and improved from 1,289 differing bytes to 397. These cross-checks are preserved under `build/GVJE08/decoder-dec02/` in the VM.

All four replacements passed independent review and the combined check of all 203 registered functions in `dolphin/gx`. The full native build matched the 2,452,928-byte disc executable byte for byte (SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The ledger moved from 58 to 54 blocked, with 5,398 functions integrated as C.

## B-picture plane and block decoding

Four further functions in the coarse GX unit reproduce the retail instructions with the established Hudson GC/1.3 profile. The comparison counts every differing byte after relocation, including any length difference.

| Retail function | Hudson symbol | Retail bytes | Differing bytes with GC/1.2.5n | Differing bytes with GC/1.3 |
| --- | --- | ---: | ---: | ---: |
| `fn_801F09D8` | `WeightImBlock` | 432 | 288 | 0 |
| `fn_801F1CB4` | `decode_PB_cc` | 1,012 | 919 | 0 |
| `fn_801F3148` | `MCBlockDecDCNest` | 432 | 353 | 0 |
| `fn_801F38C0` | `BpicPlaneDec` | 1,524 | 1,307 | 0 |

For the first three functions, the optimized Hudson object `HVQM4DEC.A.o` also reproduces the complete retail function after rebasing its references. `WeightImBlock` uses the original 512-byte `clipTable` at `lbl_80336928`; its lookup starts 128 bytes into the table. The two save-helper functions reference `_savegpr_N` and `_restgpr_N`. The P/B block-mode decoder has no relocations. The archived `BpicPlaneDec` is shorter than retail. Its identity comes from the previously verified `HVQM4DecodeBpic` call and Hudson’s debug line records. Its byte match comes from the reconstructed C.

The debug object preserves calls that the retail compiler inlined. Restoring the four-row `dcBlock` helper recovered the exact register allocation in `MCBlockDecDCNest`. In `decode_PB_cc`, keeping the two-dimensional Huffman tree and signed 16-bit label reproduced both the luma and chroma loops that write the per-block mode bytes and consume run lengths. Those same table dimensions and the motion-vector helpers recovered the bit-reading loops in `BpicPlaneDec`. Its last 18 differing bytes disappeared when the reference pixel was expressed as `&ref[x + y * stride]`. Compiler comparisons, including the intermediate 18-byte difference, are in `build/GVJE08/decoder-dec03/` in the VM.

The dashboard scratch receipts, in table order, are `5f9aaabe7c60457c8dd97f7dceb7dd49`, `dc19ac0139ae45f48ec8129441e62d83`, `300afaf6ecf04708af7d6d9c547b753a` and `c43452644a0a48dda62150e90fe55cda`.

All four replacements passed independent review. All 207 registered functions in the combined GX source unit passed their byte checks. The final 2,452,928-byte DOL matched the disc byte for byte (SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The ledger moved from 54 to 50 blocked, with 5,402 integrated C functions and 200 retained assembly functions.

## I-picture and motion-compensated basis decoding

Four more blocked Hudson decoder functions reproduce the retail instructions with the per-function `movie-decoder-c` profile (GC/1.3). Each control used the same C with the coarse GX unit’s GC/1.2.5n profile. The difference count includes any length difference.

| Retail function | Hudson symbol | Retail bytes | GC/1.2.5n differing bytes | GC/1.3 differing bytes | Exact scratch receipt |
| --- | --- | ---: | ---: | ---: | --- |
| `fn_801F1028` | `GetAotBasis` | 672 | 646 | 0 | `c0c561d803cb4aaeb217a08e1d28426d` |
| `fn_801F12C8` | `GetAot1` | 776 | 731 | 0 | `e302378e6f58402c8b53fe50ed21c22c` |
| `fn_801F2750` | `GetMCAotSum` | 632 | 99 | 0 | `3f4f1eca0a58471783894c5341001878` |
| `fn_801F29C8` | `GetMCAotBasis` | 1,004 | 950 | 0 | `d9a1d434bbaa4654b3963c4303b0b53b` |

For both basis readers, rebasing the two references to `divTable` in Hudson’s optimized decoder object reproduced the entire retail function independently. Hudson’s debug object identifies the other two routines and preserves calls inlined by the retail compiler. In `GetAot1`, each of the 16 signed coefficients is scaled before it enters the sum. In `GetMCAotBasis`, the code stream and scale stream occupy different offsets, and storing the nibble to an unsigned byte before clamping it reproduces the original instructions. The I-picture functions share the bit and scale readers in the C source.

One further candidate remains open. Hudson’s optimized `MCBlockDecMCNest` matches all 520 retail bytes after rebasing seven calls. The reconstructed C for `fn_801F2F40` improved from 368 differing bytes to 85. A 100-second permuter search tried 46 variations. Its highest-ranked variation differed in 86 bytes on exact comparison, so the 85-byte candidate remains the starting point. The first difference is the saved decoder pointer at +0x18 (retail r22, candidate r30). At +0x40 the original keeps the horizontal sum in r5 and only assigns the finished nest pointer to r30 at +0x48. The candidate assigns the sum to r24 at +0x40. The 85-byte source and both instruction streams are in `fn_801F2F40/q002/` under the batch directory.

## Decoder lookup table initialization

`fn_801F3EB4` (`init_global_constants`) initializes a 512-byte clipping table, 16 signed division factors, and 512 signed motion-compensation division factors. In the retail executable, all three arrays have a unique definition in `main_data.o`. They start at `lbl_80336928`, `lbl_80336B28`, and `lbl_80336B68`, at relative offsets 0, 0x200 and 0x240. Hudson’s debug object confirms the loop bounds and arithmetic. Its optimized object is eight bytes shorter than the 548-byte retail function.

Expressing clipping and short division-table initialization as separate inline helpers reproduced the retail register choices. With the same source and flags, the private compiler control produced 864 bytes with GC/1.2.5n and 540 bytes with GC/1.3, differing from retail in 746 and 257 bytes respectively. GC/1.3.2 (CodeWarrior 2.4.2 build 81), GC/1.3.2r, GC/2.0 and GC/2.6 each reproduced all 548 bytes. The per-function profile uses GC/1.3.2, the earliest tested match in Hudson’s documented 2.4.2 compiler line. The bytes do not distinguish among those matching releases.

The combined source references the three existing split symbols. The replacement compiler recreates the three private arrays in its disposable input using the existing MWCC BSS array convention. The resolver checks both original relocation sites and their addends, all three emitted names, sizes and offsets, the section size and its type, and each original storage owner and address before binding the section base. Compiler controls, sources and exact comparisons for this batch are under `build/GVJE08/decoder-dec04/` in the VM.

The ordinary scratch receipt for the initializer is `3c208606e5e646349dfc36f4d669288c`. The promoted-source check reproduced all 548 bytes. A separate check using the actual original and compiled objects confirmed that shifting the third table address or the low relocation site, supplying a nonzero addend, or selecting a neighboring function each causes the layout resolver to reject the mapping.

All five replacements passed independent review, covering 3,632 bytes of retail code. All 212 registered replacements in the combined GX unit passed their byte checks. The native build validated all 5,407 replacements, and the rebuilt 2,452,928-byte DOL matched the disc byte for byte (SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The verified ledger moved from 50 to 45 blocked, with 5,407 integrated C functions and 200 retained assembly functions.

## Huffman tree construction and I-picture coefficients

Three more Hudson functions match retail with the existing per-function GC/1.3 decoder profile. Each scratch control used identical C and decoder flags with the coarse GX unit’s GC/1.2.5n compiler. Distances count every differing byte after relocation and include differences in length.

| Retail function | Hudson name | Retail bytes | GC/1.2.5n differing bytes | GC/1.3 differing bytes | Exact scratch receipt |
| --- | --- | ---: | ---: | ---: | --- |
| `fn_801EF968` | `_readTree` | 1,556 | 1,412 | 0 | `a32f5e816e644c2c9daf1f199e5d7f12` |
| `fn_801F008C` | `Ipic_BasisNumDec` | 700 | 620 | 0 | `f29056c2366746358fd3dba9e666858c` |
| `fn_801F0348` | `IpicDcvDec` | 472 | 451 | 0 | `580cc5bf00ba4dd19a25d9020cf51b20` |

Hudson’s debug records give `getBit` an `int` return type and `getByte` a `short` return type. Their implementations return 0–1 and 0–255 respectively. Both existing reader replacements still match after correcting the declarations. Supplying their real definitions to the tree builder lets CodeWarrior inline two recursion levels and emit calls to the readers in the deeper branches. The shared source context puts the outlined reader bodies in a separate executable section of the comparison object. The normal checker resolves the calls to the existing retail symbols and compares the complete tree builder. The comparison object contains four calls to each reader and eight recursive calls. Both outlined bodies also reproduce all 96 and 64 bytes of their own retail functions. No manual expansion of the recursion is needed. The final C shifts the leaf value as unsigned, which preserves the retail instructions for negative leaf values. The optimized archive’s tree builder uses small-data accesses and is 1,496 bytes long.

For `Ipic_BasisNumDec`, the decoded label is a signed short and the zero-run counter is an independent integer. Declaring the counter after the label recovered the last 16 differing bytes. The luma and chroma loops reuse the Huffman symbol reader already present in the unit. For `IpicDcvDec`, Hudson’s debug calls establish the nested overflow and bit readers. Keeping the bit lookup inside the tree subscript and matching the evaluation order of the rounded neighbor prediction recovered the original register allocation. The retail instructions also agree with Hudson’s optimized archive across both entire functions.

The fourth target, `fn_801F32F8` (`spread_PB_descMap`), has a complete 1,480-byte match in Hudson’s optimized archive after resolving its references. The six 32-bit entries of its transition table also match the disc data at `0x8020E374`. Its reconstructed C is still a near match. At `fn_801F32F8/ps1000/`, a consistent substitution of nine nonvolatile registers explains all differences across the 370 disassembled instructions, including both calls to `fn_801F1CB4`. The ordinary relocated comparison still reports 155 differing bytes. The source, compiled object and original and candidate instruction bytes are preserved under `build/GVJE08/decoder-dec05/` in the VM.

All three replacements passed independent review, including a supplemental review of unsigned leaf scaling in the final tree builder. All 215 replacements in the combined GX unit passed their byte checks. The native build validated 5,410 replacements, and its 2,452,928-byte DOL matched the disc byte for byte (SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The batch recovered 2,728 bytes of C and moved the ledger from 45 to 42 blocked, with 200 functions retained as assembly.
