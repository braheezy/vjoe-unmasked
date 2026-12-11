# SDK work through the normal factory

Status: applied. 637 ordinary SDK candidates admitted; 43 hardware/assembly functions excluded. Six saved SDK matches were recovered with reviewed C, symbol names and private/canonical full-DOL checks.

## Finding

Before this change, the queue contained only 57 SDK functions, all already integrated. Imports created
individual snippets, but the remaining functions never received ordinary factory
scaffolds. Normal workers already support the assigned CodeWarrior profiles.
Donor matching should be optional evidence, not the gateway to SDK decompilation.

## Prepared admission

Preview from saved scan `110b1790b27141859ea84d84be027c94`:

| Classified unit | Additional candidates | Hardware/assembly exclusions |
|---|---:|---:|
| dolphin/gx | 213 | 4 |
| dolphin/os_exi | 125 | 38 |
| dolphin/vi_pad_ai_ar_ax_dsp_card | 303 | 1 |
| Total | 641 | 43 |

The initial preview included four functions subsequently recovered before admission.
The applied counts are GX 213, OS/EXI 125, and VI/PAD/AI/AR/AX/DSP/CARD 299.

These are ordinary C matching candidates, not established exact replacements.
Existing source, names, compiler profiles, manifests and history stay intact.
SI/DVD remains unclassified; runtime requires separate compiler/library research.

The prepared `harness.sdk_factory` command previews by default. Its explicit
`--apply` mode adds missing INCLUDE_ASM scaffolds and synchronizes the queue under
canonical integration locks. Saved donor identities and hash-verified reference
C/license files can accompany normal worker snapshots. Workers can try the donor
or reconstruct directly from assembly with ordinary scratch checks and permuter.
Reviews, exact comparisons, merged-source checks and the original full-DOL
checksum remain mandatory. Admission alone adds no source coverage.

## Proposed order

1. Recover four already-reviewed SDK matches stopped by storage exhaustion.
2. Reuse two interrupted saved matches through fresh checks and independent review.
3. Apply the classified SDK admission and validate a small ordinary SDK batch.
4. Run bounded normal SDK batches; diagnose compiler/type/tooling blockers normally.
5. Revisit donors only when new source, compiler evidence or a specific function
   makes another comparison useful. Do not repeat unchanged broad scans.

The user approved application and recovery. Existing user sessions were left
alone; admission queued on the integration lock. The saved preview is
`scratch/sdk-factory-preview.json`; the applied per-function report and donor
hints are `admission.json`.

## Recovery receipts

- `98f8ca9c0e124f91b9d8399731b57dbf`: four approved VI/CARD functions recovered,
  integrated and named; private/canonical full-DOL and unit bytes passed.
- `c4a7923bac3c4da6a11831e433be0f6a`: two interrupted OS getters recovered from saved
  C, fresh exact and combined-unit checks, independent review, naming and both
  full-DOL checks passed. No new scan or adaptation agent.
- Seven failed isolated donor checks remain ordinary candidates. Their fresh
  diagnostics and proven canonical callee mappings are attached to worker hints.
- SDK empty-body templates defer to the ordinary worker: a blr body does not
  establish argument count or types. The GX template review caught unused float
  arguments before integration; the candidate and feedback remain preserved.

## Ordinary factory validation

`827e4b173b674ce8bc97e41d52023f26` completed successfully: Base matched
`dolphin/gx/fn_801EEEC0` with MWCC 1.2.5n, independent review approved the
caller-supported two-argument ABI, canonical promoted-source checks matched,
and the final full DOL build passed. This used the ordinary factory pipeline,
not a donor adaptation agent. One normal function was integrated with zero
review or integration failures in this run.

After six saved recoveries and that ordinary match, the three SDK lanes contain
64 integrated functions and 634 ready functions (GX 212, OS/EXI 123, combined
VI/PAD/AI/AR/AX/DSP/CARD 299). The 43 hardware exclusions remain outside the C lane.
Re-running preparation produces no new scaffolds. Final canonical DOL SHA-1:
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
