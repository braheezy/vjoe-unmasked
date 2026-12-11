# Singleton blocked-function pass, 2026-10-31

Scope: the nine supported source units that each had exactly one blocked function
and no dedicated reservation when this pass began. The normal factory batch and
the separately launched dedicated group were left running.

## Three exact recoveries

| Unit | Function | Bytes | Correction |
| --- | --- | ---: | --- |
| `game/actor_common_actions_tail` | `fn_80014BD4` | 508 | Move the existing `CommonActionTarget` definition to file scope so both functions' extern declarations name the same C type. |
| `game/debug_text_format_queue` | `fn_800C3194` | 256 | Use literal call arguments and support a directly loaded float at the beginning of a larger original rodata symbol. |
| `game/player_actions_front` | `fn_800FE970` | 300 | Put the float argument before flags/count in the source signature, and reorder all existing C declarations and calls together. |

All three passed fresh scratch and promoted-source checks. Existing replacements
in all three target units also passed. The shared struct correction passed a
composed C syntax check, in addition to the per-function compiler checks.

The ABI correction covers 20 currently decompiled callers across 12 units.
Every caller retained its original exact instruction bytes. Floating-point and
integer arguments use separate register classes here; the source argument order
still affects the callee's entry save scheduling. Integration rejects newly
arrived or changed call sites until they receive equivalent verification.

An additional composed-C check of the player unit reports an existing
`fn_800F9D48(void *)` versus `fn_800F9D48(unsigned char *)` declaration conflict.
The unchanged baseline reproduces the same diagnostic. This pass does not alter
that unrelated declaration; its validation of the changed player function and
callers uses the project's actual isolated ProDG extraction path. Both composed
contexts and their diagnostics are retained with the refreshed proposal.

The rodata change permits only a directly referenced symbol prefix with zero
addend. Original and compiled direct `lfs`/`lfd` loads must establish the same
width; literal bytes, bounds, relocation freedom and a unique linked address
must still agree. Interior searches, ambiguous addresses and mixed load widths
remain rejected. Seven regression checks exercise these boundaries, including
the existing zero-padding path. No instruction differences are masked and no
expected instruction operands are copied into compiled output.

Independent read-only review approved the complete coordinated proposal with
no issues. Full-build verification and integration receipts are recorded below
when complete; an exact scratch result alone is not an integration claim.

## Six code-generation cases retained

| Unit | Function | Fresh candidate / original bytes | Differing bytes | This pass |
| --- | --- | ---: | ---: | --- |
| `audio/sound_debugger_body` | `fn_80126EA4` | 388 / 392 | 72 | Float-guard and nested-inline selection probes did not restore the late sign extension; size difference shifts the suffix. |
| `game/actor_controller_01_b3` | `fn_800194B0` | 536 / 536 | 14 | Six nested-inline opening helpers worsened the result. Preserve the exact suffix and investigate the opening flag/kind setup. |
| `game/actor_controller_0d_front` | `fn_8004EEA4` | 480 / 480 | 26 | A protected permuter region around conversion/XY stores plateaued; preserve RNG/call order. |
| `game/save_card_service` | `fn_80008980` | 300 / 300 | 1 | Enclosing once-loop/guard-break forms changed size and were rejected. The remaining byte selects an equivalent shared call tail. |
| `game/stage_scene_events_054_05e` | `fn_8015202C` | 500 / 500 | 11 | Five placements of independent stores inside argument expressions retained the call-setup differences. |
| `redhot/movie` | `fn_800E7168` | 584 / 584 | 27 | A protected permuter region around independent state initialization plateaued. |

Each permuter session used one compiler job and a bounded 90-second search after
setup and scorer calibration. These searches did not find an improved candidate;
they are evidence about the tested regions, not proof that permutation cannot
help. Prior attempt histories already contained substantial structured probes.
The saved best candidates were retained rather than replacing them with worse
experiments or relabeling code-generation differences as infrastructure errors.

Every function received one recorded dedicated coarse-pass attempt, with source,
header, notes, comparison receipts and concrete next hypotheses preserved in its
ordinary factory checkpoint/history. The six remaining cases were released back
to blocked status without automatically spending another normal batch attempt.

## Local audit records

The VM keeps detailed receipts at:

`/work/build/GVJE08/harness/singleton-pass-20261031/`

- `before.json`: scope and prior task state.
- `probes.jsonl`, `best.json`, `font-literal-best.json`, `sound-best.json`: actual compiler experiments.
- `proposal-refresh-2/abi-callers.json`: all 20 exact caller checks.
- `permuter-sessions.json`: reusable session locations and retained diagnostics.
- `proposal-refresh-2/fix.patch`, `baseline/`, `proposed/`, `review.json`: independently reviewed proposal.
- `finish-checks.log`: scratch, unit, caller, syntax and full-build checks.
- `namespace-build.log`: successful complete private build with all 3,305 snapshot replacements.
- `remaining-final-checks.json`: fresh comparisons of the six retained candidates against the final mapper.
- `queue.sqlite3`: private ledger, published into the canonical function histories.

Verification complete: independent review approved; isolated full DOL and canonical full DOL both reproduce original SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. All three recovered functions are integrated; the six code-generation cases remain blocked with their new history/checkpoints. Canonical verification used the current complete replacement manifest, preserving ongoing factory integrations. See `private-build-verified.json`, `canonical-verified.json`, and `after.json` in the local audit directory.
