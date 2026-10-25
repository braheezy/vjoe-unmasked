# Wind Waker SDK comparison — 2026-10-16

## Result

Wind Waker is a useful **additional donor**, especially for GX. It is not a
uniformly better replacement for MKDD.

Compiled 79 unmodified release SDK C translation units with CodeWarrior
**GC/1.2.5n**, using Wind Waker's GZLE01 configuration. Compared 922 function
records against 1,100 original SDK/runtime functions; one further function uses
an unsupported relocation type (11) and was excluded.

| Result | Distinct original locations | Bytes |
| --- | ---: | ---: |
| Fully byte-exact, including handwritten assembly | 125 | 11,004 |
| Exact functions with C definitions | 71 | 7,920 |
| Above, excluding three known inline-assembly wrappers | 68 | 7,580 |
| Additional exact locations beyond the previous MKDD scan | 17 | 1,788 |

Of those **17 additional exact matches, 15 are GX, one CARD, and one PAD**.
Three GX matrix-loading wrappers inline handwritten paired-single helpers;
the other 14 new matches do not have that dependency. Do not count the three
wrappers as newly reconstructed pure C implementations.

There are also **157 C-definition locations with unique matching instruction
patterns but unresolved relocation fields**. Across exact and pattern matches,
Wind Waker supplies **29 new C-definition locations** absent from MKDD's unique
candidate set: the 17 exact locations above plus 12 pattern-only candidates.
These comparisons are donor leads, not accepted replacements or symbol renames.

The serial compile pass took **233.43 seconds**; comparison took **23.72 seconds**
in the current x86 Lima VM. This used no Codex workers. It measures source
discovery, not the later adaptation, review, integration, or full-build cost.

## New exact examples

| Function | Address | Bytes | Notes |
| --- | --- | ---: | --- |
| `__GXSetTmemConfig` | `0x801EC73C` | 576 | C, raw bytes exact |
| `GXInitTexCacheRegion` | `0x801EC330` | 288 | C, raw bytes exact |
| `__PADDisableRecalibration` | `0x801D0E20` | 124 | Calls independently resolved, then every byte equal |
| `GXInitFifoPtrs` | `0x801E7FF0` | 112 | Calls independently resolved, then every byte equal |
| `GXInitFifoBase` | `0x801E7F84` | 108 | Calls independently resolved, then every byte equal |
| `GXInitTlutRegion` | `0x801EC450` | 72 | C, raw bytes exact |
| `__CARDIsPublic` | `0x801E41EC` | 48 | C, raw bytes exact |

The three assembly-helper wrappers are `GXLoadTexMtxImm` (180 bytes),
`GXLoadPosMtxImm` (80), and `GXLoadNrmMtxImm` (80). Their dependencies are recorded
in the receipts. Several other new matches are small setters/getters; byte
equality alone is not enough to establish historical symbol identity.

## Coverage by donor library

Columns count distinct original locations. C definitions exclude functions with
assembly directly in the body; the GX column includes the three wrappers above.
Pattern-only excludes that donor library's exact locations. New columns compare
against the previous MKDD scan, including MKDD assembly matches conservatively.

| Library | Exact C definitions | Pattern-only C | New exact vs MKDD | New unique candidates vs MKDD |
| --- | ---: | ---: | ---: | ---: |
| AI | 9 | 3 | 0 | 0 |
| AR | 2 | 0 | 0 | 0 |
| base | 1 | 0 | 0 | 0 |
| CARD | 8 | 61 | 1 | 6 |
| DB | 0 | 1 | 0 | 0 |
| DSP | 5 | 1 | 0 | 0 |
| DVD | 4 | 12 | 0 | 0 |
| EXI | 1 | 19 | 0 | 0 |
| GX | 15 | 5 | 15 | 20 |
| MTX | 0 | 2 | 0 | 0 |
| OS | 19 | 33 | 0 | 2 |
| PAD | 4 | 1 | 1 | 1 |
| SI | 2 | 16 | 0 | 0 |
| VI | 1 | 3 | 0 | 0 |

Large CARD candidates include `__CARDFormatRegionAsync` (1,624 bytes),
`CARDCheckExAsync` (1,424), and `DoneCallback` in CARDUnlock.c (804).
GX candidates include `GXGetTexBufferSize` (348) and `__GXCleanGPFifo` (256).
Their masked instruction patterns match; calls/data still require independent
resolution before any exact-match claim or promotion.

## Revision and compiler evidence

Pinned [Wind Waker source](https://github.com/zeldaret/tww/tree/8b93b372dc8e841f12ddfb7e0215626f62b05417),
with its [compiler configuration](https://github.com/zeldaret/tww/blob/8b93b372dc8e841f12ddfb7e0215626f62b05417/configure.py).
The upstream repository is CC0-1.0. Source was downloaded into ignored scratch;
no upstream source edits were needed.

Eight release banners are identical to the original DOL: SI, VI, PAD, AI, AR,
ARQ, DSP, and CARD, all September 5, 2002. Differences:

| Library | Viewtiful Joe | Wind Waker |
| --- | --- | --- |
| OS | March 17, 2003 | September 27, 2002 |
| EXI | March 11, 2003 | September 5, 2002 |
| DVD | October 29, 2002 | September 5, 2002 |
| GX | February 7, 2003 | September 5, 2002 |
| AX | March 11, 2003 | No comparable source in this scan |

Banner agreement is a useful selection hint, not byte verification. Wind Waker
has 194 comparable GX function records, but only 20 unique C-definition matches
including patterns. It provides useful code without supplying our entire GX
revision. OS/EXI/DVD show no new exact matches in this pass; keep MKDD available.

Upstream SDK settings are `-O4,p -inline auto -fp hardware -fp_contract off`,
with base flags and `VERSION=2`, `NDEBUG=1`. EXIBios uses `-O3,p`; EXI omits the
final `-fp_contract off` override. GXInit adds `-opt nopeephole`. The compile
script records these settings rather than substituting game ProDG settings.
The missing generated GZLE01 include directory produced a warning; every selected
SDK C file compiled without needing generated game headers. Debug-only VI/GX,
optional GBA/GD/HIO, and C++ files were excluded. This was not a compiler sweep.

## Method and reproducibility

1. Compile complete donor translation units, retaining their headers and inline
   helper context. Retain source/object hashes, commands, timing, and logs.
2. Validate searched original assembly against the actual DOL, SHA-1
   `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
3. Search equal-size functions across all original `dolphin/*` and `runtime/msl`
   units. Mask only known relocation fields for candidate discovery.
4. Accept raw exact matches only with no relocations and one candidate location.
   Resolve REL24 calls only to independently byte-verified donor functions, then
   compare every byte. Data relocations are not accepted by this exact pass.
5. Compare distinct addresses against the checked-in MKDD receipts. Duplicate
   implementations and ambiguous short stubs are not counted as unique matches.

Put the pinned source tree at `/work/scratch/tww-sdk-comparison/upstream` and run
from `/work` inside the VM:

```sh
python3 research/sdk/tww-comparison/compile_probe.py
python3 research/sdk/tww-comparison/compare_probe.py
python3 research/sdk/tww-comparison/summarize.py
```

Use a fresh scratch objects directory when changing the upstream snapshot.
Reruns write scratch outputs; the checked-in receipts describe this run.
`matches.jsonl` retains the 318 records with any candidate, including ambiguous
ones and non-C sources; `summary.json` provides aggregates. Full no-match records,
objects, compiler logs, and upstream source stay in ignored scratch.
`compile-receipts.jsonl` and `provenance.json` record hashes and configuration.

## Next import work

Start with the larger exact C GX functions and the FIFO helpers, then PAD and
CARD. Keep the three paired-single assembly wrappers separate. Preserve the donor
translation-unit context during adaptation: an exact donor object does not imply
that the current standalone-function extractor will emit identical code.

Choose donors per library/function and retain failed-import history rather than
repeatedly spending agent sessions on the same candidates. Resolving the large
CARD candidates' calls/data may yield more than repeatedly changing donors.
No canonical source, manifest, symbols, compiler pins, or factory configuration
was changed by this comparison; no full-game build was run for these probes.

## Follow-up imports and dashboard

See [the reviewed import proposal and combined donor scan](imports.md) for the
14 pure-C imports, publication receipt, and MKDD + Wind Waker dashboard workflow.
