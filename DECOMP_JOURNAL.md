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


<!-- finding: 3e115b712f342b01ec829e2cf408e5988233d7d7f3e2c323f7acb1906bf83f89 -->
## 2026-10-11 — A byte-exact forwarding thunk can still have the wrong C ABI

**Applies to:** Wrappers that only call another function and preserve its argument and return registers, including ProDG 3.9.3 -O3.

**Finding:** An argument-transparent thunk can compile to exact bytes despite an incompatible function-pointer cast and a wrong signature. Infer argument register classes and return types from the callee and original callers, then represent them consistently in C.

**Evidence:** fn_800E93E8 previously matched 32 bytes as void(void*) through a cast. Its callee fn_800E9408 and 145 original calls across 121 functions establish float(float,float,float). The reviewed correction retained the exact 32 bytes; all registered replacements and private/canonical original DOL checks passed. See research.md and build/GVJE08/harness/blockers/1ba60000ff7c23f504ce8f3eb4eab8b8/verified.json in the VM.

**Limits:** A scratch byte match alone does not establish source-level ABI correctness. The fn_800EB188 caller still has measured codegen differences and was not promoted; resolving a shared type defect does not imply that its callers are complete.


<!-- finding: 7da5058498e010c116ea3b94451964a4ad45d40f8b939e645ee9ecaede058e64 -->
## 2026-10-11 — Referenced literals can belong to another split object

**Applies to:** Compiler-local ProDG .rodata literals in text-only units whose original constants remain owned by a different split unit.

**Finding:** Follow undefined original relocation symbol names to unique .rodata definitions in the generated split inventory. Read the defining object's symbol size, bytes and data relocations; do not assume the original text object has its own .rodata section or search the entire binary for equal constants.

**Evidence:** fn_80018DA8 has seven original literal references owned by unknown/pre_main_00_1.o. The reviewed mapper correction changed KeyError '.rodata' into a fresh exact 216-byte comparison while retaining all registered matches and the original private/canonical DOL checksum. See research.md and build/GVJE08/harness/blockers/a6cb959d34cf66f4b93112d164f32162/verified.json in the VM.

**Limits:** Only referenced symbols with known addresses, zero addends, unique original owners, supported float/double widths and relocation-free exact contents are admitted. Alignment padding must be validated; missing or ambiguous mappings remain errors. Expected instruction operands are never copied or masked.


<!-- finding: a27b983a6571c6cf0b031a7482743739235abfdd8f091a208ab43b164d7acc63 -->
## 2026-10-11 — MKDD supplies matching CodeWarrior SDK implementations

**Applies to:** Dolphin SDK code, using GC/1.2.5n and the SDK flags recorded in research/sdk/mkdd-comparison/provenance.json; not the ProDG game C lane.

**Finding:** Try the pinned MKDD SDK source before reconstructing standard SDK routines. Unmodified C for SetInterruptMask, UpdateIconOffsets, __CARDCheckSum, and ClampStick reproduces original bytes with -O4,p and the documented SDK settings.

**Evidence:** research/sdk/mkdd-comparison/README.md and functions.jsonl: 67 source files, 115 distinct byte-exact original locations (9,348 bytes), plus 159 relocation-normalized candidates requiring further checks. Raw C examples include 728-byte SetInterruptMask and 432-byte __CARDCheckSum.

**Limits:** MKDD is a later SDK revision; GX files are placeholders. Some matches are upstream handwritten assembly or identical short stubs. Pattern-only results do not prove relocations or symbol identity. Nothing was promoted; SDK integration needs its own compiler/relocation adapter and exact/full-DOL checks. Keep the ProDG game compiler pin.


<!-- finding: 33202d55fde92beaad31578d0dadd7297ff439f9be9d5048c079e0358c85e5af -->
## 2026-10-17 — Wind Waker adds GX donor matches beyond MKDD

**Applies to:** Dolphin SDK donor selection with GC/1.2.5n; use the pinned TWW release settings in research/sdk/tww-comparison/provenance.json.

**Finding:** Choose donors per library. Unmodified Wind Waker SDK source adds 17 exact original locations beyond the MKDD scan (15 GX, one CARD, one PAD), and 12 further unique relocation-pattern candidates. Three of the new GX matches are C wrappers around inline paired-single assembly; preserve and identify those dependencies. The larger pure-C GX texture and FIFO matches are useful import starting points.

**Evidence:** research/sdk/tww-comparison/README.md, matches.jsonl, summary.json and compile-receipts.jsonl: 79 files compiled, 125 total exact locations including assembly, 71 exact C definitions (68 excluding three known assembly-helper wrappers). Original bytes checked against DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Compile plus comparison took 257.15 seconds without Codex workers.

**Limits:** This is donor comparison, not integration. Whole translation-unit matches can change when isolated; retain headers and inline context. Relocation-masked candidates do not qualify as matches. Eight library banners agree, but OS/EXI/DVD/GX revisions differ; TWW is not a full SDK replacement. No canonical code, symbols, or compiler pins changed.


<!-- finding: 56d9d0baeef8d044e44bd9208e7c146818b6c66bbc00f09e6d2cf5d271c49f7f -->
## 2026-10-17 — The difficulty menu directly identifies game context byte +0xF1

**Applies to:** GVJE08 event/spawn interpretation using the context pointer at 0x803381B0; independent of compiler matching.

**Finding:** Treat context byte +0xF1 as the difficulty setting rather than an anonymous mode: the handler that displays SELECT DIFFICULTY stores event selection byte +0x92 plus one into that field on confirmation. The common spawn-condition processor branches on this same byte.

**Evidence:** fn_80186AE0 references SELECT DIFFICULTY at 0x8020CB08 through PCs 0x801871C8/0x801871E0. Confirmation PCs 0x80187314..0x80187320 load selection, add one and stb to context+0xF1. fn_8018D1FC at 0x8018D3A4..0x8018D3D8 groups values 1, 2/3 and 0 with condition masks 0x4000, 0x8000 and 0x2000. Original-DOL-checked instructions, complete call/table map and limits: research/regions/unknown_game_or_lib_1_2_0-49a11a06/report.md (difficulty field relationship); generator identification.py.

**Limits:** This identifies the byte responsibility in GVJE08, not original declarations, signedness or all enum labels. The literal @-RATED glyph placeholders do not establish rendered difficulty names. Existing value 0 bypasses a selection path; its complete semantics remain unresolved. Do not transplant this identity to unrelated +0xF1 layouts or change types/compiler/symbols without separate evidence and review.


<!-- finding: 4e98dc3efdd044114d6883c38d23139e5d41d6773119393f8a74d9610886a158 -->
## 2026-10-17 — Character selection identifies game context +0x160 codes

**Applies to:** GVJE08 game-context pointer 0x803381B0; scene/voice/variant interpretation, independent of compiler matching.

**Finding:** The title character selector establishes context byte +0x160 as a character-selection code: JOE=0, SILVIA=6, ALASTOR=8, BLUE=7. The same branches also write +0x15D. Use this direct UI/store relationship when interpreting the earlier scene helpers that branch on 0/6/7/8; their prior generic variant label can now be refined.

**Evidence:** fn_801A0E98 loads labels at 0x8020DA18/1C/24/2C through PCs 0x801A0F64/0FB8/1004/1054 into menu records +0x12C/168/1A4/1E0. Selection +5 is loaded at 0x801A2034 and compared at 0x801A2048/20E4/217C/2210. Code 0 is stored at 0x801A20DC; constants 6/8/7 at 0x801A2174/2208/22A0 reach the shared +0x160 store at 0x801A22AC. All scoped instructions checked against original DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Durable report and reproducible instruction chain: research/regions/unknown_game_or_lib_1_2_2-32940c5c/report.md and evidence.py (artifacts/character-selection.json).

**Limits:** This recovers four observed menu codes, not a complete enum, original type/name, every transformation/costume value, or the exact role of the parallel +0x15D byte. SUPER has a separate flag path. Keep the literal BLUE spelling; do not infer additional asset/character names or identify an unrelated actor/object +0x160 field by offset alone. This does not authorize canonical renames, type edits, splits or compiler changes.


<!-- finding: d6d33c43dce81d1575d671c5555d030ab66c40ac6b4f1b657e0c3ba47b49d087 -->
## 2026-10-25 — Labeled allocations identify game-context work-pool pointers

**Applies to:** GVJE08 game-context interpretation through the pointer at 0x803381B0; identification evidence independent of compiler matching.

**Finding:** Use fn_800DA094 allocation arguments and returned-pointer stores to anchor pool identities: context +0x00/04/08/0C/10/14/18/1C/20/24/28/2C/30 are labeled MU/EM/OM/SCR/ESP/PRIM/LIGHT/COLLISION/SCE/PARTS/MODEL/MEMORY/ETASK_WORK. +0x9C and +0xA0 share TEXOBJ_SCR. In particular, the 0x120-stride pool at +0x30 is ETASK_WORK, while OM_WORK is +0x08; shared state-byte offsets do not identify a pool.

**Evidence:** Original-DOL-checked fn_800DA094 pairs fourteen strings at 0x80201734..0x802017C8 with fifteen allocations. ETASK label formed at 0x800DA2A4, allocation at 0x800DA2B0, returned pointer stored to context+0x30 at 0x800DA2BC. Stores at 0x800DA120 and 0x800DA164 establish 0x1200 bytes and 16 records, agreeing with fn_800D5FC4 stride 0x120. DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Durable generator/report: research/regions/unknown_pre_main_07-cd8a8618/evidence.py (pool-labels.json) and report.md, named work buffers.

**Limits:** These are recovered allocation tags and pointer fields, not original type declarations, acronym expansions, complete buffer lifetimes, original source-file boundaries or compiler proof for every consumer. Do not infer an unrelated record identity from a shared offset. No source, symbol, split or compiler changes are authorized by this finding.
