# Stage actor 26–4B singleton recovery — 2026-11-01

Target: `game/stage_actor_controllers_26_4b/fn_8007675C` (800 bytes), the module's
only blocked function at selection. The canonical ledger records a runner
heartbeat expiry; `base` retains a completed candidate and compiler experiments
in job `c5f212317b1649bdb727910b2bd8eff0`.

This recovery reserves a new attempt and preserves the original infrastructure
failure and remote result. It does not replay the expired lease or accept old
scores as fresh byte evidence.

The recovered controller retains its initial-state fallthrough and scoped float
velocity temporary. The helper declarations agree with current recovered
definitions, including `fn_8019D610`, `fn_800E93E8`, `fn_800FE8C0`, and the
`fn_800FE970` interface with the float argument before flags and count. The unused forward
declaration in the scratch header is removed; the function body and neighboring
source bodies are preserved.

Build-VM evidence directory:
`/work/build/GVJE08/harness/dashboard/runs/manual-stage26-recovery-20261101/`.
`runner-result.json` preserves provenance; `baseline/` freezes the unit;
`checks.log` and `syntax-comparison.json` record current compiler and composed-C
checks. `verified.json` is written only after independent review, canonical
integration, and the original full-DOL checksum pass.

Fresh scratch experiment `010f795c0b154513a2d89fe1ba88f456` matches all 800
bytes under the pinned ProDG 3.9.3 `-O3` profile. All 182 unit replacements
pass fresh byte checks. Composed baseline and proposed translation units both
have no errors. Independent read-only review approved the patch with no issues.
Canonical integration applied cleanly and the target passed its fresh 800-byte
check. A concurrent new replacement is preserved: the canonical unit now has
183 registered functions. The complete manifest validated 3,690 replacements.
The full build and DOL comparison passed with original SHA1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The compiler cache reused 3,689
objects and compiled one. `verified.json` records successful integration and
checksum verification; the canonical function reservation is released.
