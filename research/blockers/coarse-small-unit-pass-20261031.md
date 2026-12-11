# Coarse pass over small blocked groups — 2026-10-31

Scope: snapshot modules with one or two blocked functions, excluding active
dedicated reservations. The snapshot contained **59 functions in 39 modules**.
This is a bounded recovery pass, not a claim that all remaining codegen problems
were exhaustively investigated.

## Queue recovery

Returned **45 functions in 32 modules** to normal factory eligibility:
44 worker infrastructure failures, mostly expired runner heartbeats, and one
workspace-creation failure (`game/save_card_service/fn_80008820`).
Attempt counts, historical receipts, and checkpoints are retained. These functions
are eligible for new attempts; requeueing does not establish a C match.
Current reservations and open shared dependencies were checked before release.

## Exact candidates recovered

| Unit / function | Cause and correction |
| --- | --- |
| `audio/sound_debugger_body/fn_80126C5C` | Scratch C matches 144 bytes. Replace its stale `void *entry` callee prototype with the established `SoundDebugNumericField *` prototype before promotion. |
| `game/entity_pool_and_core_utilities/fn_8019D2C8` | Scratch C matches 176 bytes. Reconcile the unit's ignored `memset_like` return declarations with the pointer return used by the exact candidate, preserving its variadic call convention. Full existing unit replacement checks passed. |
| `game/stage_event_services/fn_8018A220` | Archived C matches 292 bytes on a fresh check. The old review rejection was not reproduced: the float-stores-then-flag spelling compiles to the required flag-store-then-float-stores ordering. Moving the source flag store earlier actually introduces a 10-byte difference. Recheck the submitted source itself rather than judging scheduled instruction order from C order. |
| `game/actor_controllers_db_fa_tail/fn_800C1A0C` | A 4-byte empty C function matches `blr`; regenerate the missing patch from the preserved candidate. |

All four candidates passed independent review, canonical integration, and the
original full-DOL checksum gate. Final SHA1:
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
The shared blocker `types/runtime/memset-like-declaration` was resolved with the
verified entity-initializer repair. No compiler profiles or byte oracles changed.

Fresh complete-unit checks covered 45 replacements for the entity initializer,
65 for stage events, and 41 for the empty stub. All passed before independent
review. The sound helper's first promotion check reproduced its stale-prototype
failure; the header was corrected to match the canonical typed declaration and
its scratch bytes rechecked before retrying promotion. The corrected sound unit
passed all 19 replacement checks, review, and full-game verification.

## Remaining substantive work

| Function | Coarse disposition |
| --- | --- |
| `audio/sound_debugger_body/fn_80126EA4` | Saved 388/392-byte candidate lacks one late `extsb`. Earlier notes already document many casts and bounded permutation probes; this needs a new switch/index lifetime hypothesis. |
| `game/actor_controller_0d_front/fn_8004EEA4` | Fresh check: 480 bytes, 26 differing bytes. Reclassified the old timeout as a preserved codegen problem. |
| `game/debug_text_format_queue/fn_800C3194` | Fresh current-tool check compiles and relocates: 256 bytes, 18 differing bytes. Remaining differences are instruction order/register choices; the checked candidate is not blocked on a relocation exception. |
| `game/player_actions_front/fn_800FE970` | Fresh established-signature check: 300 bytes, 11 differing bytes in entry saves. Float-first alternative requires coordinated caller ABI reconciliation, not isolated promotion. |
| `game/save_card_service/fn_80008980` | Fresh check retains the one-byte branch-to-equivalent-tail difference. Four bounded return/label/block probes did not improve it; restored the saved candidate. |
| `redhot/main_sub/fn_800E58E8` | Earlier measured 992-byte candidate has 165 differing bytes; already has 70 structured probes. Deeper codegen work. |
| `redhot/main_sub/fn_800E518C` | Earlier 1884-byte candidate has 25 differing bytes; already has 221 structured probes. Deeper codegen work. |
| `redhot/movie/fn_800E7168` | Earlier 584-byte candidate has 27 differing bytes in initialization scheduling/register allocation. |
| `redhot/mvpl_sub/fn_800EB7D8` | Earlier 468-byte candidate has 18 differences in two call setups. |
| `redhot/mvpl_sub/fn_800ED1D0` | Earlier 2076-byte candidate has 75 differences. |

## Evidence

VM-local audit: `/work/build/GVJE08/harness/coarse-blocked-pass/`.
`before.json` freezes the selection, `requeued.json` lists exact queue releases,
`recoveries.json` records source-recovery outcomes, `final-verification.json`
records the final checksum and task states, and `evidence/` preserves new
experiments without modifying historical checkpoints. Rechecked blocked tasks'
next-experiment fields link to these measurements. The disposable isolated
checkout used for this pass was removed after preserving the evidence.
