# Shared call declarations

Two preserved ProDG 3.9.3 `-O3` candidates were exact in scratch but needed
compatible declarations before integration:

- `game/contact_collision_service/fn_800DD43C`: 136 bytes. The runtime
  `memset_like` body uses destination/fill/length in r3/r4/r5 and preserves r3
  as its return value. Use a fixed pointer-returning prototype here. The
  neighboring `fn_800DD4C4` requires the original `crclr cr1eq`; a compatible
  old-style pointer-returning declaration retains all 48 bytes without asserting
  that the fixed-argument implementation is variadic.
- `game/stage_event_services/fn_8018B180`: 128 bytes. Its first argument is a
  numeric unsigned bit mask, not a pointer. The existing caller `fn_8014D014`
  establishes the unsigned declaration. Correct the declaration and 32-bit field load
  in `redhot/mvpl_sub/fn_800ED9EC` together; its machine code remains unchanged.

The completion-table-volatility blocker for
`game/disc_loader_and_loading_display/fn_8000B844` was stale: the function was
already integrated. It needs a fresh byte check and ledger reconciliation,
not another matching attempt.

Evidence is retained locally under
`build/GVJE08/harness/manual-three-blockers-20261026/`: the exact scoped patch,
baseline snapshots, source-unit comparison logs, independent review, and final
integration receipt. Source updates use the factory's safe coordinator handoff
and source lock. No compiler, relocation, or original-byte checks are relaxed.

## Result

Applied after independent approval and a safe factory handoff on 2026-10-27 UTC.
Both recovered functions are integrated (264 bytes total). All replacements in
the four affected units, plus `fn_8014D014`, passed fresh canonical byte checks.
The full canonical build validated 2,150 replacements and reproduced SHA-1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. All three requested blocker records
and their investigation states are resolved; earlier attempt evidence is retained.
