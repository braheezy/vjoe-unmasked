# SI/DVD factory admission

Scope: existing `dolphin/si_dvd`, text 0x801C6B10..0x801CD8BC, 141 functions.
The [reviewed region report](../../regions/dolphin_si_dvd-3ce0b366/report.md)
identifies SI, DB, matrix/quaternion, DVD and VI responsibilities across this
coarse owner. Keep this owner and all data/symbol addresses unchanged during
admission; splitting it is not required to compile individual functions.

Use the saved completed mechanical scan
`110b1790b27141859ea84d84be027c94`, pinned MKDD and Wind Waker snapshots. It has
five unambiguous exact C candidates, thirty relocation-pattern candidates and
two ambiguous identities. Do not repeat the broad compiler/donor matrix.

The existing `dolphin-sdk` MWCC GC/1.2.5n profile is a supported C matching recipe:
the report independently rechecked all 76 bytes of DVDGetCommandBlockStatus and
96 bytes of __DVDDequeueWaitingQueue from cached donor objects, including
anchored call relocations. This does not prove one historical compiler for all
141 functions. Fresh standalone and combined C checks are mandatory for imports;
independent review and private/canonical full-DOL checks precede promotion.

Import only candidates passing those checks; ambiguous names remain deferred.
The existing donor importer renames reviewed exact functions and updates the
master symbols/aliases. Remaining ordinary C enters the normal factory with
saved donor references. A normal bounded matching attempt may adapt promising
patterns; matching relocation masks is never enough for promotion. Hardware,
paired-single and known assembly-only entry contracts stay outside normal C.

## Saved import group

Run `6c0dd3f5c5cf4cba84b47979da61d1eb` freshly checks and independently reviews:

| Address | Name | Bytes |
| --- | --- | ---: |
| 0x801C76E4 | SISetCommand | 20 |
| 0x801C76F8 | SITransferCommands | 16 |
| 0x801CB9A8 | DVDGetCommandBlockStatus | 76 |
| 0x801CBF38 | DVDGetCurrentDiskID | 8 |
| 0x801CC2EC | __DVDDequeueWaitingQueue | 96 |

Resolved donor calls bind only to already anchored addresses and current canonical
function symbols. Unanchored or conflicting identities are rejected. Review
retries reuse the preserved proposal only after checking its baseline, patch,
workspace contents, provenance and fresh byte comparisons.

`progress.json` records the live admission stage. The importer receipt records
successful private and canonical DOL verification; pending publication is not
completion. `harness.admit_si_dvd` resumes the same run, then admits residual C
without overwriting existing source or attempt history.

## Verified outcome

Both private and canonical full-DOL checks passed with the original SHA1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. All five imports (216 bytes)
were integrated and renamed. Residual admission added 117 ordinary C functions,
with saved donor hints for 32; 19 hardware/paired-single routines remain excluded.
The active factory immediately claimed one newly admitted function. Admission
preserves the combined owner, original data addresses and existing history.
