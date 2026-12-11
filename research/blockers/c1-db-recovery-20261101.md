# C1/DB singleton recovery — 2026-11-01

Target: `game/actor_controllers_c1_db_front/fn_800BCC98` (800 bytes), the module's
only blocked function at selection. Its canonical state recorded a runner
heartbeat expiry, while `base` retained a completed matched-result claim in job
`8a2e2513f6114a19b5c47d95809d08d4`.

This pass recovers the candidate and compiler experiments into a new reserved
attempt, preserving the historical infrastructure failure. It does not replay
the expired runner lease or accept historical scores as current verification.

## Position interface correction

The recovered `fn_800C513C` definition in `src/game/esp_effects_front.c` takes
`float *position`. The old candidate and four existing callers in this module
declared its position argument as `void *`. The proposal uses the actual
`float *` interface consistently, with explicit data-pointer conversions for
three-float position records and actor position fields. No function-pointer
casts are used.

The affected existing callers are `fn_800BD4C0`, `fn_800BE638`, `fn_800BE84C`,
and `fn_800BE950`. Their arithmetic, call order, argument values, and control
flow remain unchanged. Fresh whole-unit checks must retain their exact bytes.
Independent review explicitly covers this declaration correction alongside the
recovered function.

## Evidence

Build-VM audit directory:
`/work/build/GVJE08/harness/dashboard/runs/manual-c1-recovery-20261101/`.
`runner-result.json` preserves provenance; `baseline/` freezes the current
source; `checks.log` and `syntax-comparison.json` record fresh byte and composed-C
checks; `review.json` records independent review. `verified.json` is written
only after canonical integration and the original full-DOL checksum pass.

Fresh current-tool scratch experiment `09ee8f0a9f20458a903feb6c887f752e`
matches all 800 bytes with the corrected helper interface. All 73 unit
replacements pass, including the four corrected existing callers. Composed
baseline and proposed translation units both have no errors. Independent
read-only review approved the scoped patch with no issues. Canonical integration
applied cleanly, and all 73 replacements passed again against the merged source.
The full manifest validated 3,671 replacements. The complete build and DOL
comparison passed with original SHA1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The compiler cache reused 3,666
objects and compiled five. `verified.json` records successful integration and
checksum verification; the function's canonical reservation is released.
