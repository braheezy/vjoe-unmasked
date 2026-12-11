# Etask singleton recovery — 2026-11-01

Target: `game/etask_stage_control/fn_800D5A94` (676 bytes), the module's only
blocked function at selection. The canonical ledger retained an infrastructure
failure after runner heartbeat expiry, with no checkpoint path.

The completed worker output still exists on `base` in runner job
`7b92798adf4a42f1b75ffafb30f60900`. It reports a matched candidate and contains
the scratch input and ordinary compiler experiments. This pass recovers that
evidence into a new reserved attempt. It does not replay an expired lease,
rewrite the original failure receipt, or accept historical scores as current
verification.

The recovered function spawns and initializes a row of effects. Its existing
`StagePosition5D38` typedef is moved before its new first use, preserving the
neighboring `fn_800D5D38` body. The helper interface remains
`void *fn_800C5228(int, int, float *, int)`, matching its current definition.
The scratch header retains only that needed established declaration; the original
remote context remains in the recovered archive. Compiler pins, instruction
oracles, and relocation checks remain unchanged.

Detailed audit directory in the build VM:
`/work/build/GVJE08/harness/dashboard/runs/manual-etask-recovery-20261101/`.
`runner-result.json` preserves remote provenance, `baseline/` freezes the current
unit, `checks.log` records fresh checks, and `syntax-comparison.json` compares
composed baseline/proposal diagnostics. `verified.json` is written only after
review, canonical integration, and the original full-DOL checksum pass.

Fresh current-tool scratch experiment `656254848d5547fb9f1edde105f40553`
matches all 676 bytes. The current baseline has 32 registered replacements;
the recovered function adds a thirty-third. All 33 pass fresh promoted-source
byte checks, and composed baseline/proposed translation units have no errors.
Independent read-only review approved the patch with no issues. Canonical
integration applied cleanly and preserved a concurrent new unit replacement.
All 34 current canonical unit replacements pass, and the complete manifest
validated 3,655 replacements. The full build and DOL comparison passed with
original SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The compiler cache
reused 3,636 objects and compiled 19. `verified.json` records the successful
integration and checksum; the canonical function reservation is released.

## Other retained runner results

The read-only runner audit also found historical matched-result claims for the
following failed jobs. They were not imported or freshly verified in this pass;
recheck current queue state/reservations before recovering them.

| Function | Unit | Runner job |
| --- | --- | --- |
| `fn_8007675C` | `game/stage_actor_controllers_26_4b` | `c5f212317b1649bdb727910b2bd8eff0` |
| `fn_800BCC98` | `game/actor_controllers_c1_db_front` | `8a2e2513f6114a19b5c47d95809d08d4` |
| `fn_800502A8` | `game/actor_controller_0d_tail` | `1068acb6357148c2b10771850afa6281` |
| `fn_8005B2CC` | `game/actor_common_actions_31_37_support` | `2e7056e32d5d4624b7617ef9c8accd97` |
