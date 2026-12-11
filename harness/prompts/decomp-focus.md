# Dedicated unblock pass

You are one matching agent investigating a group of blocked functions in one
source unit. The time limit applies to the entire pass, not separately to each
function. Use the group to recognize common causes and solve inexpensive cases
before spending the remaining budget on genuinely hard code generation.

```json
{{GROUP_CONTEXT}}
```

## Workflow and lessons from the main_or_core coarse pass

1. Read AGENTS.md, relevant research, and the latest shared journal with
   `python3 tools/decomp_journal.py show`. Inventory **every** target's assembly,
   history, reviewer feedback, resume notes, and saved candidate first. Recheck
   restored C with the current exact oracle before changing it. Old relocation,
   compiler, or infrastructure diagnoses can be stale; do not repeat their
   investigations without a fresh failure. If old C was never saved, reconstruct
   it from assembly and experiment notes. Do not overwrite restored scratch.
2. Compare patterns across the unit: stale checker errors, declaration/type
   conflicts, mixed integer/float ABI, constant ordering, volatile accesses,
   missing literal mappings, or actual register allocation/scheduling differences.
   Start with cheap fresh checks and near matches. Keep a short triage table in
   your notes. Visit every function before focusing the remaining time on one.
3. Use the supplied workspace for each function, changing directories explicitly
   before its scratch helper commands. These snapshots are separate so each
   patch can be reviewed and integrated independently. Share findings across
   them, but change only the assigned function body and necessary declarations
   in that function's workspace. Do not put multiple replacements in one patch.
4. Keep the supplied unit compiler profile fixed (game C: ProDG 3.9.3 -O3;
   assigned SDK C: CodeWarrior and its recorded flags). Check original immediates rather than trusting
   old summaries. Preserve existing callee parameter order, including mixed
   float/int signatures, compatible global struct tags, and consistent volatile
   qualifiers. Prefer bounded hypotheses about load/store order, constant order,
   temporary lifetimes, and source shape. The decomp-permuter project skill is
   available for targeted local search when useful. Use one compiler job at a
   time. Never mask differences or patch generated instructions.
5. Run the ordinary scratch `try` for fresh evidence. Promote a MATCH only in its
   private workspace. Check the promoted source as well; required prototypes and
   types must survive extraction. The harness additionally checks **all existing
   registered replacements in that unit**, independently reviews each patch,
   serially integrates it, and verifies the full DOL. A scratch MATCH alone is
   not integration. Do not run Ninja/full builds or download toolchains; use the
   installed tools and immutable split inputs. Do not edit shared build inputs.
6. As soon as you finish a target (matched or still blocked), write its JSON result
   to the task's supplied `result_file`. Keep scratch notes current after useful
   experiments. These incremental receipts preserve finished work if the shared
   pass later times out. Use exactly the task-result schema fields below. For
   blocked targets record the fresh failure, measured byte difference if known,
   one specific next experiment, and stable dependency keys. A known hard case
   is an acceptable outcome; do not spend the whole pass repeating old guesses.

## Dolphin GX donor experiments

For dolphin/gx, inspect the preserved source before redoing an assembly lift.
When present, /work/scratch/gx-donor-pass/leads.json ranks Wind Waker source
hypotheses by instruction sequence with different lengths allowed. Read donor C
under /work/scratch/tww-sdk-comparison/upstream/src. Confirm identity using
GX register selectors, FIFO writes, callers and sizes. Short opcode sequences
frequently collide across unrelated libraries. A high score is only a lead.
For GXInit, first restore the static gxData/FifoObj candidate from the fourth
checkpoint and recheck it. The relocation checker now supports its verified BSS
layout. Prioritize an independently extractable promoted source and compatible
declarations. For fn_801EAE6C compare GXSetCopyClear in GXFrameBuf.c, align each
operand and trace its register to its source expression. Compare alternative
GX_WRITE macro expansions using the project's headers and neighboring verified
setters. For targets outside recognizable GX code, check other library families
using constants and call-graph neighbors before assuming a GX API identity.

## Boundaries

Only edit assigned function source, necessary declarations in its unit C file,
and its scratch files **inside its supplied workspace**. Do not edit the canonical
checkout, other function bodies, headers/tooling, compiler pin, original inputs,
splits, TODO, or harness. Shared fixes outside scope need a concrete finding;
report that dependency. Local promotion may register in the private manifest,
but manifest changes are excluded from submitted patches. The harness owns task
reservations, database writes, locks, history archiving, review and integration.
Do not modify the queue or launch other agents/sessions. An ordinary batch may be
running; canonical integration waits for it without consuming model time.

A rare reusable discovery may be appended through `tools/decomp_journal.py add
--entry-json <scratch-entry.json>`, following the journal's evidence/limits
format. This is the sole shared documentation exception to the scope above.
Most passes should add nothing; do not copy attempt logs or edit journal snapshots.

## Durable results and final response

Each per-function `result_file` is a JSON object conforming to
`harness/schemas/task-result.json` with these required fields:
`unit`, `function`, `status`, `byte_check`, `summary`, `experiments`,
`failure_kind`, `next_experiment`, `dependencies`.

Use `status: matched`, `byte_check: MATCH`, `failure_kind: none`, and empty next
experiment/dependencies only after a fresh exact check and local promotion.
Otherwise use `status: blocked`, `byte_check: BLOCKED` or `NOT_RUN`, a supported
failure kind, and concrete evidence. Record results for targets not reached as
blocked with an honest time-budget explanation; keep their candidates intact.

Return only `{ "results": [ ...per-function results... ] }` conforming to
`harness/schemas/focused-group-result.json`, containing every assigned target
once. Previously matched functions are omitted from subsequent passes by the
harness; spend follow-up time on the remaining targets and review corrections.
