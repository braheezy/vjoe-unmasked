# Stage lifecycle singleton recovery — 2026-11-01

Target: `game/stage_lifecycle_support/fn_800D8D60`, the module's one blocked
function at selection. The saved candidate matched 740 bytes but declared
`fn_8009F984(int)` against an existing `fn_8009F984(void)` definition.

## ABI evidence and correction

The original split assembly contains two callers:

- `fn_800D8D60`: `extsb r3,r31` at `0x800D8EF4`, then the call at `0x800D8EF8`.
- `fn_80138644`: `li r3,0` at `0x80138838`, then the call at `0x8013883C`.

The recovered callee does not consume its incoming argument. The proposal adds
an unused `int mode` parameter to its definition in
`src/game/actor_lifecycle_combat_support.c`, preserving the caller's explicit
signed-char conversion and the callee body. The second caller remains assembly.
No function-pointer casts, compiler changes, or comparison masks are used.

The independent review covers both source files together: the recovered lifecycle
function and its declarations, plus the one-line callee signature correction.
Existing source integrations remain part of the baseline rather than part of
this proposal.

## Verification

Detailed evidence is preserved in the build VM at
`/work/build/GVJE08/harness/dashboard/runs/manual-lifecycle-unblock-20261101/`.
`baseline/` freezes both source files; `proposal.patch` records the coordinated
change. `checks.log`, `syntax-comparison.json`, and `original-references.json`
record fresh compiler checks, composed baseline/proposal diagnostics, and the
complete original reference audit. `review.json` records independent review.
`verified.json` is written only after canonical integration, both affected units'
replacement checks, and the original full-DOL checksum pass.

Fresh scratch experiment `e703ea9ccae04b55801afbed835b548b` matches all 740
bytes. All 28 lifecycle replacements and 73 actor-lifecycle replacements pass,
including the corrected callee's original 420 bytes. The composed lifecycle
translation unit has no errors. The actor-lifecycle baseline and proposal both
report the same existing four `fn_800C513C` declaration conflicts; no additional
diagnostic is introduced. Source-reference auditing confirms no other current
C caller needs updating, and canonical integration repeats this audit to catch
new callers arriving from concurrent batches.

Independent read-only review approved the coordinated proposal with no issues.
Canonical source integration applied cleanly. All 101 affected replacements
passed again against the merged source, and the complete manifest validated
3,644 replacements. The complete DOL comparison passed and reproduced original
SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The compiler cache reused
3,642 objects and compiled two. `verified.json` records successful integration
and checksum verification. The shared blocker
`types/game/actor_lifecycle_combat_support/fn_8009F984` is resolved, and the
function's canonical reservation is released.
