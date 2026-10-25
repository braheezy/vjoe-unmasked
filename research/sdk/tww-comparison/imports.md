# Wind Waker SDK imports — 2026-10-16

## Reviewed proposal

14 pure-C functions (1,448 bytes) passed independent review, exact per-function
checks, and private full-DOL verification. Publication is queued behind the active
factory batch; the coordinator must be idle before renaming symbols and regenerating
split inputs. The dashboard run is `670e6101f081add5907d4e571172187b`.

The finalizer rebases unrelated batch changes, checks the named proposal privately,
and uses the normal transactional import path. Canonical publication is confirmed
only when the [final receipt](../imports/670e6101f081add5907d4e571172187b.json)
exists. That receipt records the review, source hashes, names and original DOL
checksum after canonical verification and queue synchronization.

| SDK function | Address | Bytes |
| --- | --- | ---: |
| `__CARDIsPublic` | `0x801e41ec` | 48 |
| `GXInvalidateVtxCache` | `0x801e9bd0` | 16 |
| `GXInitFifoLimits` | `0x801e8060` | 12 |
| `GXInitFifoBase` | `0x801e7f84` | 108 |
| `GXInitFifoPtrs` | `0x801e7ff0` | 112 |
| `GXInitLightAttn` | `0x801eb428` | 28 |
| `GXInitLightPos` | `0x801eb5d4` | 16 |
| `GXInitLightDir` | `0x801eb5e4` | 28 |
| `GXInitLightColor` | `0x801eb600` | 12 |
| `GXGetTexObjFmt` | `0x801ec058` | 8 |
| `GXInitTexCacheRegion` | `0x801ec330` | 288 |
| `GXInitTlutRegion` | `0x801ec450` | 72 |
| `__GXSetTmemConfig` | `0x801ec73c` | 576 |
| `__PADDisableRecalibration` | `0x801d0e20` | 124 |

Three other exact donor matches, `GXLoadPosMtxImm`, `GXLoadNrmMtxImm` and
`GXLoadTexMtxImm`, inline handwritten assembly helpers and remain assembly.

## Adaptation and verification

The GX container uses the existing GC/1.2.5n `dolphin-sdk` profile. Macro constants
and required donor types are retained locally for standalone extraction.
`GXInitFifoBase` retains its out-of-line helper call: expanding it changed the
instruction sequence. Interrupt-helper calls use independently verified original
symbols. No instruction masking or oracle changes were used.

Generic imported symbols receive SDK names through the standard naming helper,
preserving aliases and queue history. Already descriptive names are retained.
Expected original and rebuilt DOL SHA-1:
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

Donor: zeldaret/tww, pinned archive
`8b93b372dc8e841f12ddfb7e0215626f62b05417`, CC0-1.0.
Source/compiler comparison receipts remain beside this report.

## Dashboard workflow

The SDK action scans both available projects using their release settings,
deduplicates targets, retains donor alternatives, and uses the assigned target
compiler for promotion. The dialog reports actual host paths. The complete pinned
Wind Waker archive is preferred when `../tww` is absent or lacks SDK libraries;
headers from different revisions are never combined.

A real combined scan compiled 146 translation units without failures and found
184 distinct unintegrated targets, including 48 exact donor matches, before these
14 imports. 150 targets had candidates from both donors. These are discovery
results, not promises of successful standalone adaptation. See
[combined scan receipt](dashboard-scan.json).
