# MKDD Dolphin SDK comparison — 2026-10-10

Follow-up: [five C functions are now integrated using per-unit compiler profiles](imports.md).
The measurements below describe the original donor comparison before integration.

## Result

MKDD is a useful source donor for substantial parts of Viewtiful Joe's SDK.
Using unmodified upstream source and CodeWarrior **GC/1.2.5n**, 67 nonempty SDK
C translation units compiled successfully and produced 772 function records.

- **115 distinct original function locations reproduced exactly** (9,348 bytes).
  These correspond to 117 upstream function records: 97 have identical raw bytes
  with no relocations, and 20 match after independently resolving every REL24 call.
- **159 additional distinct locations** have a unique equal-size instruction
  pattern after excluding ELF relocation fields. They are candidates, not verified
  replacements. These correspond to 163 upstream records.
- 52 upstream functions have multiple candidate locations; short stubs and getters
  are often indistinguishable. 440 have no equal-size pattern match in this search.

These are source-function comparisons, not whole-object or full-game matches.
Some upstream functions have the same implementation and map to the same address;
byte equality alone does not establish their historical names. No canonical source,
manifest, symbols, splits, or selected game compiler was changed.

## Exact examples

| Upstream function | Original address | Bytes | Check |
| --- | --- | ---: | --- |
| `SetInterruptMask` | `0x801c0e2c` | 728 | Raw bytes exact |
| `UpdateIconOffsets` | `0x801e5154` | 504 | Raw bytes exact |
| `__CARDCheckSum` | `0x801e1f28` | 432 | Raw bytes exact |
| `__DSP_exec_task` | `0x801e017c` | 416 | Resolved calls, then exact |
| `ClampStick` | `0x801cf168` | 304 | Raw bytes exact |
| `PSMTXInverse` | `0x801c84e0` | 248 | Raw bytes exact |
| `OSInitMessageQueue` | `0x801c15c0` | 96 | Resolved calls, then exact |

`SetInterruptMask`, `UpdateIconOffsets`, `__CARDCheckSum`, `__DSP_exec_task`, and
`ClampStick` are C source. `PSMTXInverse` is handwritten assembly upstream, so that
particular match does not establish C compiler code generation.

## Coverage by upstream component

Counts below are upstream function records, including identical aliases, rather
than distinct original addresses. “Pattern only” excludes the exact column.

| Component | Compiled | Exact | Pattern only, one location | Multiple locations |
| --- | ---: | ---: | ---: | ---: |
| ai | 23 | 9 | 4 | 0 |
| ar | 23 | 2 | 0 | 1 |
| base | 44 | 22 | 0 | 9 |
| card | 103 | 7 | 60 | 2 |
| db | 5 | 0 | 2 | 1 |
| dsp | 17 | 5 | 1 | 1 |
| dvd | 128 | 6 | 15 | 5 |
| exi | 34 | 1 | 21 | 0 |
| mtx | 52 | 8 | 4 | 16 |
| os | 214 | 51 | 36 | 13 |
| pad | 35 | 3 | 1 | 0 |
| si | 32 | 2 | 16 | 0 |
| thp | 22 | 0 | 0 | 0 |
| vi | 40 | 1 | 3 | 4 |

Examples of larger pattern-only candidates: `__CARDFormatRegionAsync` (1,624 bytes),
`CARDCheckExAsync` (1,424), `VerifyID` (644), `EXIImm` (604), and `EXISync` (588).
Their call/data addresses still need proper symbol and data ownership mapping.
No-match records may be absent from this game, differ by SDK revision, or need
other flags/source changes; this pass does not distinguish those possibilities.

## Source and compiler provenance

Pinned [MKDD source](https://github.com/doldecomp/mkdd/tree/1d2918ca577817ba431baddb78dda24831e0e0bb)
and [compiler configuration](https://github.com/doldecomp/mkdd/blob/1d2918ca577817ba431baddb78dda24831e0e0bb/configure.py).
The user's local clone was not located; an upstream snapshot was fetched into
ignored scratch instead. Source files were not edited.

The upstream Dolphin compiler is `GC/1.2.5n`. Important settings used here:
`-O4,p -inline auto -fp fmadd -fp_contract off -char signed -str reuse -common off`,
plus the base options recorded in `provenance.json`. `_DEBUG` was undefined.
The probe defines `BUILD_VERSION=1`, `VERSION_Release_eu`, and `MATCHING=1`, but
omits the upstream EU game/region macros and generated game include directory.
The region macros only affect OS video-mode aliases in the SDK headers; the
compiled SDK sources do not use those aliases. This is a SDK probe, not a complete
MKDD release build. No compiler-version sweep was performed; the successful
configuration is supported, not proven uniquely historical.

The SDK revisions are not identical. Original DOL banners versus MKDD source:

| Component | Viewtiful Joe release banner | MKDD release banner |
| --- | --- | --- |
| OS | Mar 17 2003 | Jul 23 2003 |
| EXI | Mar 11 2003 | Apr 17 2003 |
| DVD | Oct 29 2002 | Jul 23 2003 |
| PAD | Sep 5 2002 | Aug 6 2003 |
| CARD | Sep 5 2002 | Apr 17 2003 |

These banner dates do not identify one precise SDK release number. MKDD's GX
files in this snapshot are empty placeholders, and it supplies no comparable AX
source in this pass. Do not treat this as a complete SDK drop-in.

## Method and evidence

1. Compile nonempty `libs/dolphin/*/*.c` files with the pinned settings in the VM.
   Network/debug support excluded by the probe; startup's nested directory is not
   included. THP is included and yielded no match in the searched units.
2. Extract compiled `.text` function symbols and ELF relocations. Search 1,100
   functions in original `dolphin/*` and `runtime/msl` split assembly.
3. Check every searched assembly byte against the original DOL itself, SHA-1
   `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
4. Record raw equality separately. For discovery only, exclude the fields covered
   by each compiled relocation: address halves, branch displacements, or SDA fields.
   All other bytes and the function size must be equal. No fuzzy score is used.
5. Seed a symbol map with unique relocation-free exact functions. Iteratively
   resolve REL24 calls only to those independently verified functions. Compare
   every resulting byte with the original. This exact pass does not copy original
   relocation bytes into compiled code and does not resolve data references.

`functions.jsonl` contains all comparisons, original addresses, byte hashes,
ambiguous alternatives, and exact-call evidence. `provenance.json` contains compiler
arguments and hashes of all compiled source files and objects. Raw objects/logs and
full source snapshot remain ignored under `scratch/mkdd-sdk-comparison/`.

To repeat inside the VM, put the pinned MKDD tree at
`/work/scratch/mkdd-sdk-comparison/upstream`, then from `/work`:

```sh
python3 research/sdk/mkdd-comparison/compile_probe.py
python3 research/sdk/mkdd-comparison/compare_probe.py
```

Use a fresh `scratch/mkdd-sdk-comparison/objects` directory for a different source
snapshot; the comparison scans all objects in that directory. The checked-in
receipts capture this run; reruns write new receipts only into scratch.

## Recommended follow-up

Start SDK import work with the exact C examples and CARD/OS/EXI candidates.
Add an explicit CodeWarrior SDK compile/replacement path, retain unmodified donor
source provenance, and resolve original functions/globals/constants by evidence.
Then require ordinary full-byte and full-DOL checks before integration. Keep the
ProDG 3.9.3 `-O3` game C lane unchanged. Missing GX/AX source and revision differences
need separate reference work; they should not be sent blindly through that lane.
