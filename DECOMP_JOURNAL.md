# Shared decomp journal

Reusable findings for anyone doing decomp work in this project. Read relevant
entries before choosing experiments. This is a small collection of discoveries,
not an attempt log: most sessions should add nothing.

## Reading and contributing

- Record a finding only when it changes how another function could be approached:
  a demonstrated source-shape trick, ABI clue, compiler behavior, or tooling trap.
- Include compiler/flags and the instruction pattern or conditions where it
  applies. Name an example function and concrete measurements or a durable report.
- Distinguish **exact matches**, **measured improvements**, and **hypotheses**.
  Failed experiments belong in per-function scratch notes unless they establish
  a reusable limitation. Journal entries never authorize promotion or replace
  a fresh byte check.
- Read existing entries first. Add only new information; omit routine successes,
  generic advice, repeated findings, and full session transcripts.
- Keep an entry short: finding, applicability, evidence, and limits. Correct a
  stale claim explicitly in a later entry referencing it; do not silently erase
  contrary evidence.

Factory worktrees contain snapshots. For the latest journal and durable additions,
use the helper **from the assigned VM worktree**:

```sh
python3 tools/decomp_journal.py show
python3 tools/decomp_journal.py add --entry-json scratch/<unit>/<function>.journal.json
```

The helper finds the primary checkout without Git commands and appends there
under a file lock. It skips identical entries. Do not edit a worktree's journal
copy: source-only integration does not carry those edits back. Interactive
coordinators can also edit this canonical file directly. Keep the detailed
experiment receipts and notes in their usual locations.

Entry file format (write a real finding, not this template):

```json
{
  "title": "Short, specific finding",
  "applies_to": "Compiler/flags and the relevant assembly or source pattern",
  "finding": "The change to try and why the evidence supports it",
  "evidence": "Function, before/after byte counts, and source/report/receipt path",
  "limits": "What is unproved, when it fails, or what still needs a fresh check"
}
```

## 2026-10-10 — A typed table and short induction variable can recover loop codegen

**Applies to:** ProDG 3.9.3 `-O3`; pointer-table loops whose induction step
contains `extsh` and whose table is embedded at a fixed offset.

**Finding:** Represent the table layout with a struct and use a signed `short`
index when the assembly truncates and sign-extends each increment. This can
recover register allocation and scheduling that direct pointer arithmetic misses.

**Evidence:** `redhot/movie.fn_800E77E0`, 88 bytes, matched exactly with
`EntryTable`, its entries at offset `0x660`, and a signed-short loop index.
See [the integrated source](src/redhot/movie.c) and
[recovery evidence](research.md#legacy-movie-candidate-recovery).

**Limits:** This is a source-shape clue, not permission to invent array bounds or
field types. Infer offsets, comparison signedness, and loop behavior from this
function's assembly; the same spelling may allocate registers differently elsewhere.

## 2026-10-10 — An ignored callee argument still matters to caller codegen

**Applies to:** ProDG 3.9.3 `-O3`; a caller sets an argument register before a
call, while the recovered callee body does not read that register.

**Finding:** A callee's unused argument must still be represented in its
signature and the caller's prototype/call. Recover ABI from both sides of the
call. Removing the parameter because the body ignores it can remove required
caller argument setup.

**Evidence:** Original `fn_800ED9EC` sets `r3` from its actor before calling
`fn_800EDDDC`. Adding an unused `void*` callee parameter retained the callee's
184-byte exact match; correcting the caller declaration and argument yielded
the exact 1,008-byte caller. See
[the ABI finding](research.md#shared-padding-and-actor-abi-findings--2026-10-10)
and [integrated source](src/redhot/mvpl_sub.c).

**Limits:** Preserve argument order and register classes, including mixed
integer/float signatures. Check existing callees and callers; a guessed prototype
that happens to improve one scratch score is insufficient.

## 2026-10-10 — Literal-pool alignment is not a double-width literal

**Applies to:** ProDG 3.9.3 `-O3`; compiler-local `.rodata` with a float followed
by four zero padding bytes, especially next to doubles or an eight-aligned end.

**Finding:** The next pool offset does not establish literal width. Direct
compiled `lfs`/`lfd` loads establish four/eight-byte access widths. The current
mapper validates zero alignment padding separately and retains exact content
checks for original symbols that include the padding.

**Evidence:** The fix allowed upgrade-shop candidates to reach ordinary byte
comparisons while preserving `redhot/movie.fn_800E73B0`'s padded-symbol match.
All 353 then-registered replacements and the native DOL passed. See
[the mapper finding](research.md#shared-padding-and-actor-abi-findings--2026-10-10)
and `tools/relink.py:map_local_rodata`.

**Limits:** Only supported, relocation-free literal contents with a unique
original referenced address are eligible. Missing/ambiguous mappings remain
errors. Do not mask differing operands or substitute expected instruction bytes.

## 2026-10-10 — Permute independent reset stores before spending more reasoning time

**Applies to:** ProDG 3.9.3 `-O3`; a mostly correct candidate whose remaining
differences involve registers, load/store ordering, or temporary lifetimes.

**Finding:** Form a narrow ordering hypothesis and use bounded
`PERM_LINESWAP` searches over stores proven independent. Transfer an improvement
back into ordinary C and recheck it with the normal byte oracle.

**Evidence — measured improvement, not a completed match:** A three-minute,
single-job search over seven upgrade-shop reset stores ran 49 permutations with
no compiler errors. `game/upgrade_shop.fn_8011F584` improved from eight to four
differing bytes at the original 632-byte size, confirmed by an ordinary `try`.
See [the preserved finding](research.md#shared-padding-and-actor-abi-findings--2026-10-10)
and `build/GVJE08/harness/manual-resolutions/padding-actor/` in the VM.

**Limits:** Establish independence first: aliasing, volatile accesses, calls,
and ordering dependencies can make permutations change behavior. A permuter
score is search feedback; four differing bytes still means DIFF. Fix tooling,
type, and ABI errors before source permutation.

## 2026-10-10 — Scratch type context must remain compatible after promotion

**Applies to:** Any function promoted into a unit with existing declarations,
particularly concurrent function work using different partial struct definitions.

**Finding:** A scratch match does not prove that its declarations compose with
the source unit. Reuse compatible shared types and complete layouts. Verify the
promoted input, existing affected replacements, and the merged game build.

**Evidence:** Two independently matching `audio/aux_effects_front` replacements
introduced duplicate `AuxEffectState` definitions and incompatible
`debug_printf` declarations. Keeping the complete `0x6A8`-byte layout and one
compatible variadic prototype retained both exact matches (380 and 196 bytes)
and restored the full DOL match. See
[the declaration finding](research.md#shared-padding-and-actor-abi-findings--2026-10-10).

**Limits:** Struct size can matter through array stride even when one function
uses only leading fields. Matching register assignments do not make incompatible
C types interchangeable. Shared corrections must follow the normal scoped
review and verification workflow.
