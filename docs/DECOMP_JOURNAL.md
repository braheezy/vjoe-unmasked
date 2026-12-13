# Shared decomp journal

Reusable findings for anyone doing decomp work in this project. Read relevant
entries before choosing experiments. This is a small collection of discoveries,
not an attempt log: most sessions should add nothing.

## Topics

- [Calling conventions and register contracts](#calling-conventions-and-register-contracts)
- [ProDG control flow and scheduling](#prodg-control-flow-and-scheduling)
- [Floating point and numerical routines](#floating-point-and-numerical-routines)
- [CodeWarrior and SDK donors](#codewarrior-and-sdk-donors)
- [Relocations and storage](#relocations-and-storage)
- [Game structures](#game-structures)
- [Tooling and promotion](#tooling-and-promotion)

Earlier measurements reflect their date. Check [current results](research.md) before retrying an experiment.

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

## Calling conventions and register contracts

### 2026-10-10 — An ignored callee argument still matters to caller codegen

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
and [integrated source](../src/redhot/mvpl_sub.c).

**Limits:** Preserve argument order and register classes, including mixed
integer/float signatures. Check existing callees and callers; a guessed prototype
that happens to improve one scratch score is insufficient.

<!-- finding: 3e115b712f342b01ec829e2cf408e5988233d7d7f3e2c323f7acb1906bf83f89 -->
### 2026-10-11 — A byte-exact forwarding thunk can still have the wrong C ABI

**Applies to:** Wrappers that only call another function and preserve its argument and return registers, including ProDG 3.9.3 -O3.

**Finding:** An argument-transparent thunk can compile to exact bytes despite an incompatible function-pointer cast and a wrong signature. Infer argument register classes and return types from the callee and original callers, then represent them consistently in C.

**Evidence:** fn_800E93E8 previously matched 32 bytes as void(void*) through a cast. Its callee fn_800E9408 and 145 original calls across 121 functions establish float(float,float,float). The reviewed correction retained the exact 32 bytes; all registered replacements and private/canonical original DOL checks passed. See research.md and build/GVJE08/harness/blockers/1ba60000ff7c23f504ce8f3eb4eab8b8/verified.json in the VM.

**Limits:** A scratch byte match alone does not establish source-level ABI correctness. The fn_800EB188 caller still has measured codegen differences and was not promoted; resolving a shared type defect does not imply that its callers are complete.

### 2026-10-26 — Old-style declarations can preserve ProDG call-site CR setup

**Applies to:** ProDG 3.9.3 `-O3`, fixed integer/pointer callees where some
original call sites emit `crclr cr1eq` and others do not.

**Finding:** Do not automatically declare the implementation variadic merely
because a caller clears the CR bit. A compatible non-prototype declaration
(`extern void *memset_like();`) preserves that instruction in `fn_800DD4C4`,
while a fixed prototype in `fn_800DD43C` omits it. Both declarations agree with
the runtime implementation's pointer return and three integer/pointer inputs.

**Evidence:** Fresh composed-source checks matched all 48 and 136 bytes,
respectively. See [the shared-call report](../research/blockers/shared-call-declarations-2026-10-26.md).

**Limits:** This is historical C call behavior, not permission to hide ABI
conflicts. Check the actual callee, default argument promotions, return type,
and every affected caller. Float, narrow integer, and variadic interfaces need
separate evidence. Exact source and full DOL checks still govern integration.

<!-- finding: f28ca5edccdd9a7fc23cee693a28a31cfc184149bd7f9f96dac9952704bc4136 -->
### 2026-11-01 — Mixed float/integer source argument order affects ProDG callee entry saves

**Applies to:** ProDG 3.9.3 -O3, a plausible mixed integer/float ABI with isolated callee prologue differences.

**Finding:** Even when GPR/FPR argument registers remain the same, moving a float parameter before trailing integer flags/count can change callee entry save scheduling. Correct every C declaration and call together; inspect actual callers rather than choosing a prototype only by callee score.

**Evidence:** game/player_actions_front.fn_800FE970: float-last source retained 11 differing bytes; float-before-flags/count matched all 300 bytes. All 20 current C callers in 12 units remained byte-exact after coordinated argument reordering. Independent review, affected-unit checks, isolated and canonical full DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. See research/blockers/singleton-pass-20261031.md.

**Limits:** One measured signature/profile; register classes do not justify arbitrary reordering. New callers must be audited and byte checked. Preserve argument evaluation semantics; no function-pointer casts or unprototyped calls to hide mismatches.

<!-- finding: 496184b41e678db942ad3af883dd76a3ba76a5ec6d6afbb78ce96e2e9b9add28 -->
### 2026-11-06 — Bound parameter copies can recover ProDG entry saves while preserving a mixed-argument ABI

**Applies to:** ProDG 3.9.3 -O3 game C; mixed integer/float parameters with isolated callee entry-save scheduling differences and an established caller signature.

**Finding:** Try ordinary parameter names feeding local register-bound integer copies in the observed callee-save registers. In fn_8018F740, keeping the existing (void*,int,int,int,float,float,float) signature and binding copies to r27/r23/r21 recovered the entry saves previously obtained only by a conflicting float-first signature. A normal block-local copy of the bound flag at its final use then restored the scratch register used by the low-bit mask.

**Evidence:** game/scripted_actor_sequence_tail.fn_8018F740 dedicated pass1/attempt2: compatible baseline f4ae61d4a82848b4b31b1188b8bd8767 was3920 bytes/27 differences; bound integer copies 69a118f11ee3435a9451bf9c10823df3 reduced this to2 differences at+0xEF5/+0xF06 (r27 versus r8 in clrlwi/srw). Case200-local int flag_copy=flag yielded MATCH1df05b7ceca349b8bc2d596a55bb1912. Clean ordinary f7739a1559d0426b84854e0b2565f66e and private promoted-source/unit checks match3920, SHA256e3f467e58848bd98e284407d259bfb0180a652ae62c4b4c785abbf4625f53583; existing fn_801908C8 also remains exact. Caller fn_8018F640 was unchanged. Sources,27 focused probes,receipts and logs are in this attempt scratch archive.

**Limits:** One function/profile only. Register bindings are compiler-specific matching hints, not proof of original source spelling; ordinary register storage annotations had not helped. Bound variables can constrain later expressions, so check the whole function and use measured lifetimes. This offers a source-shape alternative to a coordinated ABI correction; it does not authorize signature changes or establish that every mixed-argument mismatch has this cause. Scratch and private promoted checks passed; independent review, canonical integration and full DOL verification remain with the harness.

<!-- finding: fc2d21e21e53ff834ae6976b3dc15dbe0f9f4c63a9c3b2e427823a0aaf7ec127 -->
### 2026-11-08 — A byte-exact no-op does not establish a no-argument ABI

**Applies to:** Empty SDK leaf functions and mechanical templates; demonstrated with MWCC GC/1.2.5n.

**Finding:** A blr-only body can have unused integer or floating-point parameters. Infer the declaration from callers, existing prototypes and reliable donor identity; do not invent void(void) from the callee instruction list. Ordinary exact byte equality cannot distinguish these signatures.

**Evidence:** dolphin/gx/fn_801EEEAC attempt 1 matched all four bytes using an empty void(void) body, but independent review rejected it because its caller prepares two floating-point arguments. Receipt: build/GVJE08/harness/artifacts/dolphin/gx/fn_801EEEAC/attempt-1.review.json. The candidate was not integrated; SDK empty-body templates now defer to the ordinary worker.

**Limits:** This establishes a limitation of body-only inference, not the original SDK function name or exact argument types. Preserve review feedback and inspect actual call sites; retain fresh byte checks and independent review.

<!-- finding: e9b79279b159268c4b82a8bfe3ca1650c48707974ef55c1a00a975fb31527afa -->
### 2026-11-08 — Monitor trap veneers cannot be admitted by filtering individual instructions

**Applies to:** SN monitor/runtime region admission and tiny no-op function matching.

**Finding:** Research identifies 0x801B26A0..0x801B2700 as runtime-patched command words plus companion returns, and 0x801B3124..0x801B3284 as a compiler ABI-support island. A branch or blr alone has no privileged opcode for the hardware filter to catch. Preserve these original assembly entries and exclude them from ordinary C dispatch/integration; a four-byte match and plausible void(void) declaration do not establish their ABI. Runtime empty-body templates must defer to explicit ABI investigation.

**Evidence:** Batch 1b140faf80634502be6bfa119da46b88 spent 12 attempts on these entries. Four placeholder replacements (one preceding and three in that batch) were restored to original assembly. research/runtime/factory/assembly-retirement/result.json records 34 retired entries and 121 remaining C candidates. Fresh native verification retained SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Runtime policy guards now cover admission, rediscovery and integration.

**Limits:** This policy applies to the researched monitor ranges, not all small functions. Ordinary C elsewhere still requires real caller/type evidence, exact checks and independent review. Preserve retired task histories for a future assembly/ABI adapter.

<!-- finding: 278dcfd6b56e941b56d40014b9f04ac5deef72634a664905763848b8d0eec9fb -->
### 2026-11-18 — Resolve compiler helper names to the original ABI-compatible veneer

**Applies to:** CodeWarrior CARD candidates calling __shr2i in GVJE08.

**Finding:** Original calls target fn_801B317C, a veneer to the signed 64-bit shift implementation func_801BC164. The existing helper has r3:r4 value/result and r5 count, matching the emitted __shr2i interface. A compatibility alias to the veneer preserves exact original branch destinations without renaming the original runtime implementation or importing donor helper bytes.

**Evidence:** research/recovery/sdk-signed-shift-alias-2026-11-17.md documents original helper instructions, call setup and donor ABI comparison. fn_801E20D8 (644 bytes) and fn_801E3A4C (1,624 bytes) passed fresh exact checks, independent reviews and full-DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d.

**Limits:** Never infer helper identity solely from a similar name or masked branch comparison. Confirm value/result/count registers, signedness, clobbers and actual original call target. This mapping does not prove the original helper came from CodeWarrior. Other unresolved helpers need separate evidence.

### Check inherited scheduling pragmas when a saved EXI match stops matching

In `dolphin/os_exi`, the inline helper `CompleteTCTransfer` contains `#pragma push` and `#pragma scheduling off`. Its balancing `#pragma pop` follows the closing brace. When checking a later function in isolation, inspect the generated C file: the extractor can include the helper body but omit that trailing pop. Fifteen approved replacements matched in the same module when placed before this helper after all fifteen had failed at the end of the file. Recheck the whole unit after moving a replacement, since declaration order also affects other functions.

<!-- finding: 61c278dff825d95cb189fbb16a949e5302d473bbbd7145fc96faec7eb25e0dd6 -->
### 2026-11-22 — Recognize SN monitor assembly through the G4BE08 libsn reference objects

**Applies to:** GVJE08 runtime/debug_monitor_support and investigations of related GameCube SN host transports.

**Finding:** The G4BE08 proview.o, ppcdown.o and fileserver.o reconstructions identify the EXI helpers, local monitor entries and fallback that repeatedly differ under pinned ProDG C. Compare original code with the reference at each game’s own link addresses and check individual differing words against reference relocations. SNSync and four r4-LR helpers, seven four-register-frame SNDVD helpers, SNQueryData, and two local ppcdown labels reproduce the entire original GVJE08 function bytes. The local labels explain the observed CR0/r4 and r12 contracts.

**Evidence:** 24 private exact C rechecks, zero C matches. Independent GNU assembly of G4BE08 reference at revision 9b76ff003081d6ece8b838453fb8310743a972c7 gave 15 byte-identical original spans, 8 same-length spans differing only at native-address relocation sites, and one variant of SNDebugInit with a 20-byte extra g_hDVD test. Per-function scratch reference.json files contain both byte strings, source links, hashes and all differing words. The poll checkpoint includes provenance/assemble-reference.py and comparison.tsv. Reference: https://github.com/adonis-singh/re4/tree/9b76ff003081d6ece8b838453fb8310743a972c7/src/lib

**Limits:** G4BE08 source is a reconstruction. These correspondences support assembly-specific review and naming research. They do not establish the vendor release or original source for every matching instruction, or extend to neighboring C units. Reference equality is not a C replacement. No retention or naming decisions were applied.

<!-- finding: 6537c7548b63f4b26b7e6c87101bebb884f99c7a1a1c3191989157babfa06c94 -->
### 2026-11-22 — The ProDG 3.9.3 distribution contains the exact GVJE08 SN monitor objects

**Applies to:** GVJE08 0x801B0340..0x801B3124, specifically ppcdown.o, fileserver.o and proview.o from libsn.a.

**Finding:** The original archive resolves the provenance question left by the G4BE08 reconstruction. After an ordinary reference link, all three entire .text sections (11,748 bytes) and .data sections (688 bytes) equal the input DOL byte for byte. This includes the 592-byte SNDebugInit without the G4BE08-only guard, the anonymous CR0/r4 and r12 entries, the file-server fallback and the EXI frame templates. The three ELF members use temporary STT_FILE names and zero-size STT_NOTYPE text entries. In the same library dummy.o, inituser.o, cvtll.o, FSasync.o and sndvd.o instead have .c FILE names and sized FUNC entries. Combine this distinction with the actual register contracts when reviewing assembly admission.

**Evidence:** Pinned [distribution index and cabinets](https://github.com/natebag/Sims2DECOMP/tree/72278b244e431de11a88e658fb81df8e5057a3aa/compiler/ProDGforNGCv393/Disk1). data1.hdr indexes libsn.a as member 146 in data2.cab: byte range 4345102..4365957 inclusive, expanded 52096 bytes, MD5 7821d3a157d9bc0390245825d440f94d, SHA256 4386418ca66c39d38e3149f425482a9fc6ecc5337b01ca7301a157951a67c4a3. GNU gold 1.16 links unmodified archive members with GVJE08 section and external addresses. .text hashes at 801B0340,801B23B0,801B2700 are respectively d4ab205de6219384719f51544bf4be921a1d4f4890fb3e2e1ee21facd7e00c3b, b33e1bb6cd716ddfc1d82fd43d28b07e785c02bf0de5e506a40eb73badb76247, 8e24da9b7228e37ea772fe9645de4bae5ff1b6c2b6ff46f8bf34b4b5a0ba1845. func_801B2D28 attempt 6 checkpoint notes embed the range extractor, address-binding script, linker script and section hashes. Each assigned target has a separate pinned C receipt.

**Limits:** The archive establishes the shipped object implementation and symbol identities. It does not supply original source, prove which compiler built an adjacent function, constitute a C match, or establish a retained-assembly decision. No comparison masks, pin changes, new replacements or full-game rebuilds.

<!-- finding: e6eea2f142a4f7924330aadeb0c1484b545382b467d38ae66445b5a00c526425 -->
### 2026-12-12 — Keep SDK calls in C inside a ProDG monitor entry with a hand-built frame

**Applies to:** ProDG 3.9.3 -O3 PowerPC entries with verified manual stack linkage and ordinary C calls.

**Finding:** An extern declaration with `__attribute__((naked))` suppresses both frame setup and return code. In `func_801B2854`, inline assembly saves LR before updating r1 and restores both on exit. ProDG still generates the four SDK calls and their arguments. An `"i"` operand for the handler with `%1@h` and `%1@l` preserves the monitor’s `lis`/`ori` address calculation.

**Evidence:** The [November interrupt audit](../research/recovery/sn-interrupt-closeout-2026-11-25.md) recorded 21 differing bytes. The [SNInitInterrupts replacement](../src/runtime/debug_monitor_support.c) matches all 72 bytes after relocation. Its object has four REL24 calls and an ADDR16_HI/ADDR16_LO pair for `func_801B2C80`. Six PPC750 runs with stubbed SDK calls checked the arguments, back chain, return address and restored stack.

**Limits:** Check every instruction for spills, register saves and stack arguments before relying on a manual frame. This entry has no stack arguments or spills. Use the unadjusted high half only with a matching low-half operation such as `ori`. The compiler behavior is specific to this toolchain.

## ProDG control flow and scheduling

### 2026-10-10 — A typed table and short induction variable can recover loop codegen

**Applies to:** ProDG 3.9.3 `-O3`; pointer-table loops whose induction step
contains `extsh` and whose table is embedded at a fixed offset.

**Finding:** Represent the table layout with a struct and use a signed `short`
index when the assembly truncates and sign-extends each increment. This can
recover register allocation and scheduling that direct pointer arithmetic misses.

**Evidence:** `redhot/movie.fn_800E77E0`, 88 bytes, matched exactly with
`EntryTable`, its entries at offset `0x660`, and a signed-short loop index.
See [the integrated source](../src/redhot/movie.c) and
[recovery evidence](research.md#legacy-movie-candidate-recovery).

**Limits:** This is a source-shape clue, not permission to invent array bounds or
field types. Infer offsets, comparison signedness, and loop behavior from this
function's assembly; the same spelling may allocate registers differently elsewhere.

### 2026-10-10 — Permute independent reset stores before spending more reasoning time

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

<!-- finding: 7ddb2ca9fab30902d309c4ac4be657d09d745487dc49351291cb137382f76413 -->
### 2026-10-26 — An explicit backward goto can retain in-loop address and zero setup

**Applies to:** ProDG 3.9.3 -O3; small reset loops where a do/while candidate hoists an invariant table address and zero register unlike the original.

**Finding:** Try an explicit label and conditional backward goto for the same loop. In fn_800F93F8, replacing only the do/while spelling kept the table-base addi and zero li inside the loop and recovered the original register allocation. This is a measured source-shape effect; it does not establish the compiler internals responsible.

**Evidence:** game/player_actions_front.fn_800F93F8: typed-entry do/while experiment bd6019d6025c4ddcb8a9aae90c9ccfa9 had 58 differing bytes at 132 bytes; equivalent backward-goto experiment 26ed58e3a06440c284eb21c931f966e5 had six, all reset-store offsets. Reordering independent reset assignments then produced exact 132-byte scratch MATCH in 249a5a65e4334f80978adeca7ae44dcd, followed by fresh promoted-source MATCH. See scratch/game/player_actions_front/fn_800F93F8.notes.md and its experiments archive.

**Limits:** One function and pinned compiler profile only. Preserve the guards, exit behavior, aliases and store independence. Goto is ordinary C source, not inline assembly. A similar loop still requires fresh exact comparison; neither matching size nor reduced mismatch count permits promotion.

<!-- finding: 4232f5dbb50e5cba542cb93dcb7bbc6be7cf0f4a9ba544c53638f623f8c650b7 -->
### 2026-10-31 — A do/while(0) block can recover ProDG call-argument scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; adjacent helper calls with correct values/registers but differing independent argument-setup order.

**Finding:** Try grouping the adjacent calls in a single do { first_call(...); second_call(...); } while (0). For fn_80135028 this changed only the remaining argument-setup ordering and recovered exact bytes. Merely bracing the calls or wrapping only the second call did not match. This is a measured source-shape effect, not an established explanation of compiler internals.

**Evidence:** game/stage_scene_events_001_026.fn_80135028 attempt 2: restored ordinary native_try receipt 3fdb5f57a6d44a04a5e8d9bccd8bcc44 was 340 bytes / 9 differences at offsets A8..B3 (mr r3,r29 after li r4,0; li r5,0 rather than before). Wrapping only the second call gave 340 / 14 (755633e5b50c474a9ded327d254010f9). Grouping both calls gave MATCH (2676eaa13e184effa2efb187d395d06c); formatted scratch recheck e0191fa9a666451f98b93f53f223bc70 and promoted-check.json also matched 340 bytes, SHA256 166e43442d38075e9d3424aeef626389d41263f4e640181962cb23b3958adbde. See scratch/game/stage_scene_events_001_026/fn_80135028.notes.md and preserved attempt experiments.

**Limits:** One function/profile only; do/while(0) is a hypothesis for other scheduling mismatches. Keep call order, arguments and established prototypes unchanged; do not introduce a block around break/continue whose target would change. The NgcAs long-output-path issue was handled by a scratch-only relative-path compiler wrapper without changing flags, relocation materialization or byte comparison. Scratch and promoted-input checks succeeded; factory integration and full DOL validation remain separate.

<!-- finding: 4f3de0a8d4a0b32948a9acadd4b391f65f8af776d2c8ecd5e3a8992f78622f75 -->
### 2026-11-04 — An explicit case sharing default can change ProDG switch decision-tree shape

**Applies to:** ProDG 3.9.3 -O3 game C; a small switch with correct handlers but a different pivot comparison and one extra unconditional branch.

**Finding:** Try an explicit ordinary case label sharing the default handler when original branches suggest that low-valued case was represented in the source. In fn_800CC1F0, adding case 0 before default to the signed-byte switch with cases 28, 29 and 49 changed the first comparison from 29 to 28 and removed an extra branch. The added label does not change behavior because value 0 already reached default.

**Evidence:** game/esp_effects_front.fn_800CC1F0 attempt 2: reconstructed receipt 20a5c11a6b044ceabd00a8ce361854e3 emitted 812 versus 808 bytes, first 380 bytes exact. Only adding case 0 before default produced ordinary receipt 2267cb70988143aca653c223183dc77e MATCH for all 808 bytes, SHA256 90633ab3d761fa7a8c9914ad0d03e3a4eed1bbc9538a9ce16819ba884083d208. Local promotion and tools/check_replacement_bytes.py --unit game/esp_effects_front --function fn_800CC1F0 also MATCH. Sources, notes, narrow patch and promoted-check.log retained in assigned scratch.

**Limits:** Measured on one switch/profile; this does not establish the original symbolic meaning of case 0 or justify changing any handler, signedness or observable path. Keep compiler settings and exact relocation/byte checking unchanged. Scratch and private promoted checks passed; independent review, integration and full DOL verification remain with the harness.

<!-- finding: 57c331bc2b8d0cad22eea8fcbc04abd8508a0cc8db2e69d817292c1324ffbc23 -->
### 2026-11-06 — An unused register-bound zero initializer can recover ProDG call setup order

**Applies to:** ProDG 3.9.3 -O3 game C with an isolated swap of integer-zero and floating-point argument setup before a call.

**Finding:** Try a block-local register int hint asm("r4") = 0 immediately before the affected call, leaving the initializer unused. In fn_801A0520 this changed only fmr f1,f31; li r4,0 into the original li r4,0; fmr f1,f31. Reading the variable as the call argument did not reproduce the effect. This is a measured source-shape hint, not an account of compiler internals or recovered source identity.

**Evidence:** game/title_menu_control.fn_801A0520 attempt2 baseline2563f75c138740678d75e940070175d5 was1944bytes/8differences at+0x2CC..2D3. Unused-r4 initializer2c296c0dd5204485ae613010db96bae1 matched; using it as the argument2b2bb587c5e54543af3f52b3c9931d58 retained8differences. Final cleaned ordinary receipt6743a84c0ee3471bb6ae97ea2605e1ed and private promoted-source check both MATCH1944, SHA2563540b2b5170c53462944bf338da2665b0ab1310ef54bd2dd24864986d569bdb4. Scratch preserves sources,52initializer probes and all receipts.

**Limits:** One measured register/zero/call sequence/profile. The successful block spans two scale and two color calls after a position call; narrower scopes were not established. Keep the initializer unused, preserve helper signatures and arguments, and require exact relocation and byte checks. Scratch and private promoted checks passed; independent review, coordinator integration and full DOL validation remain separate.

<!-- finding: ee52f7cf26b8cecd24890a4390c59eafd4572d5ac088d220f7ba1cc320b96ef6 -->
### 2026-11-07 — Nested do/while(0) depth can affect ProDG store scheduling and register allocation

**Applies to:** ProDG 3.9.3 -O3 game C; a correct byte-store loop with callee-save register and final-store scheduling differences.

**Finding:** Refining the 2026-10-31 do/while(0) call-scheduling finding, test more than one wrapper depth around the affected statement. In fn_800F6B54 one wrapper moved the final store before the loop increment and recovered the object register; three nested wrappers also recovered the remaining row-offset/division-magic registers. Empty-loop nesting is a measured matching hint, not recovered source identity or an explanation of compiler internals.

**Evidence:** game/om_objects.fn_800F6B54 attempt2: restored1484651dd9834459994eed56ec0c074d=252bytes/20differences. Broad permuter run20261107T013749-7ee87e found single wrapper; ordinaryfa73b26329ab41e7a155b61dccb68edf=252/5. Structured probe10 depth1/2=5differences, depth3ad5ad88a58ad4bbea28388c0117b9d90=MATCH, depth4=6differences. Formatted ordinary6da3ad7c308d470998ea7ea298364fb6 and private promoted-source check MATCH252, SHA2562a817dba2c52a5482762420122df582e027aec14b3e109c36f889b9d780dfbc8. Assigned scratch notes, probe10-results.json and permuter-evidence preserve sources and receipts.

**Limits:** One function/profile and one statement only. Keep expression operand order, call ABI, observable accesses and loop behavior; a wrapper around break/continue can change their target. Do not extrapolate a monotonic relationship between depth and score or replace fresh exact checks. Scratch and private promoted checks passed; coordinator review, manifest integration and full DOL verification remain separate.

<!-- finding: 5fe9eb4281539e4f67fcb9afc57288f985d438dd77d5a7c3ef44a853b1f61e7d -->
### 2026-11-08 — A call-local pointer constraint can restore ProDG r3 argument setup

**Applies to:** ProDG 3.9.3 -O3 game C; an otherwise matching int-return call with the saved-player mr r3 instruction scheduled after integer argument loads.

**Finding:** Try a call-local unsigned char *argument = player followed by nonvolatile asm("" : "+r"(argument)), then use argument in the existing call. Remove prior unused integer-register initializer hints when the pointer move is recovered: keeping the old r7 hint left a six-byte argument-load rotation in both measured functions. fn_801715E8 uses an r3-bound local; fn_801643C4 uses an ordinary local. This is a zero-instruction source lifetime constraint, not recovered source identity or a compiler-internals claim.

**Evidence:** game/stage_scene_events_91_f7 dedicated follow-up pass: fn_801715E8 improved 8->6->MATCH1624; cleaned ordinary receipt b1ebcf24c10f4fada11b5d901befb55e. fn_801643C4 improved 8->6->MATCH1592; cleaned receipt1390451b81ca436789a23143ac89d2f1. Both private promotions and tools/check_replacement_bytes.py function checks MATCH. Assigned scratch p4-arg-constraint-grid.jsonl, p4-constraint-hints-grid.jsonl, p4-cleaned-try.log and p4-promoted-check.log retain sources and exact evidence.

**Limits:** Preserve the established int-return callee ABI; initialize and consume the pointer in a call-free region, and never rely on a call-clobbered fixed register across a helper call. Other call sites in the group worsened or stayed unchanged. No generated instructions, oracle masking, compiler changes or canonical source edits were used. Independent review, coordinator integration and full DOL verification remain required.

<!-- finding: 39ce04182f566e0a366431a1d43cf351ba16fcfd3fd341fa3887e5e2a2ce2868 -->
### 2026-11-08 — Bound input operands refine call-local pointer scheduling constraints

**Applies to:** ProDG 3.9.3 -O3 game C; int-return calls with a saved-pointer move interleaved among constant integer argument loads.

**Finding:** Refining the 2026-11-08 call-local pointer finding, pass the constants that must precede the pointer move as bound-register input operands to the nonvolatile empty asm with a +r pointer output. Keep the established callee signature and call values. The pointer-only constraint can move r3 too early; explicit inputs can recover its required intermediate position.

**Evidence:** game/stage_scene_events_001_026 dedicated group pass1: fn_8012E5C4 baseline10 differing bytes, pointer-only9, r6 input8, r6/r7 zero inputs MATCH1928. Clean ordinary receipt3f873895d90142f18b99258113ca52c0 and private promoted-source check MATCH. fn_8012F444 baseline16 differences; r6=0/r7=20 inputs at both calls and r5=0 at action45 recover MATCH3876 after removing the obsolete action46 hint. Clean receiptb6c6d23709a6422ea532cde99f50c07f and private promoted-source check MATCH. Each workspace scratch retains source, exact receipts and focused result; pointer-grid-results.jsonl and call-constraints-results.jsonl record probes.

**Limits:** Two functions/profile; this is a compiler-specific lifetime constraint, not recovered original source or a compiler-internals explanation. Asm text is empty and emits no instructions. Initialize and consume all bound call-clobbered inputs in a call-free region; never carry them across another helper call. The same approach did not directly solve fn_80131090 with interleaved stores. Keep exact relocation/byte checks and ABI consistency. Independent harness review, integration and full DOL verification remain required.

<!-- finding: ea18f3674e7c6cf0bbd561eb219c39452666eb52c9e56ba5eeaafc262a92243a -->
### 2026-11-08 — A narrow read/write memory operand can restore ProDG state-reset scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; an isolated state-byte load versus timer-zero setup swap in a compiler-shared increment tail.

**Finding:** Try an empty asm("" : "+m"(p[0x90])) immediately before the independent short timer reset, retaining the ordinary following state increment. In fn_8015BFFC this recovered lbz r9,state; li r0,0 without breaking shared-tail branches. Explicit state temporaries and register constraints had changed branch layout. The memory operand emits no instruction and does not change the field qualifier or runtime value; this is a compiler-specific scheduling constraint, not recovered original source.

**Evidence:** game/stage_actor_environment_events.fn_8015BFFC dedicated group pass1/attempt4: restored84767f4b8be14fd3b12e036eea959db9=1372bytes/14differences. Existing journal call-local constraints reduced to6 at e6fde51980d44ead84d8399a320f41c7. Adding only the state-byte memory operand yielded MATCH1c2efbf029bb406fac9a14c149aa5985. Cleaned ordinary da53629643574bfab507d5945b26dfcb and private promoted-source check MATCH1372, target SHA25635811f6a44014e6f3965501ed7bbfe1835943a9101d17629a7e6e99e4f7f2388. Per-function scratch preserves memory4.py, pass4-probes.jsonl, source patch and receipts.

**Limits:** One exact function/profile; similar operands only improved another group function and are not a general memory-barrier recipe. Preserve the evidenced lvalue address, width, qualifiers, independent-store semantics and call ABI. The asm text must remain empty; no instruction rewriting or oracle masking. Scratch/private promoted checks passed; independent review, canonical integration and full DOL verification remain with the harness.

<!-- finding: fe7d2d0568dbad75bcb039d1727d1cd8e5f4dcc73337c958dc476ce944b9e1a8 -->
### 2026-11-08 — An exit-local pointer copy can retain ProDG loop-invariant register allocation

**Applies to:** ProDG 3.9.3 -O3 game C; loop-local table-base setup fixes ordering but splits a shared pointer lifetime across switch arms.

**Finding:** Try a short-lived pointer copy at the loop exit, consumed by an empty input-only asm, instead of directly naming the shared pointer in the operand. In fn_8019AF30, moving actors=e+0xD8 into case0 loop fixed setup scheduling but exchanged r26/r27; { unsigned char **saved_actors=actors; asm("" : : "r"(saved_actors)); } after the loop recovered all case0 bytes. A separate case1-local r27 table pointer then restored that arm. This is a compiler-specific lifetime constraint, not recovered original source.

**Evidence:** game/stage_scene_events_116_11c.fn_8019AF30 dedicated pass2/attempt5: baseline7d43eb39e28e4578b7227a0054e054a2=1628bytes/8diff; recovered loop-basec63dd75085074840a35107e3744c3cb0=20diff. Direct exit operand1d6413717e314f879414f4ef4fa20abc adds4bytes; scoped pointer copy8460f116de7643b38feff4e33d4f6d85=1628/15diff, all in case1. Separate case1 r27 pointer54a7c954ca614b678b11ad145361bf57 and cleanedab9ff461c918443f91b9c197ed93595d MATCH1628, SHA256422494a2110ac0c866866e309290b2b3a3de37c1413e1f2e1118a2840e9fb633. Private promoted-source and all50 registered unit checks MATCH; scratch notes preserve the allocator comparison and sources/receipts.

**Limits:** One function/profile; pointer is initialized on all loop paths (six fixed iterations), and the r27-bound pointer is initialized and consumed in a call-free case1 region. No machine instructions are in the asm string. Similar copies did not improve fn_80194320 or fn_8019B58C. Preserve real callee ABI, runtime accesses and array bounds; independent review, coordinator integration and full-DOL verification remain required.

<!-- finding: 16750c26d8062c4db9b923d8f9a8b32a8e51f4960d4a6162ee086a25d7ae69d8 -->
### 2026-11-08 — A late raw-byte constraint can retain ProDG signed-byte comparison codegen

**Applies to:** ProDG 3.9.3 -O3 game C; an otherwise exact function omits extsb before comparing a reused signed-byte load against a positive constant.

**Finding:** A late int copy initialized from the unsigned byte, bound to its existing raw-byte register, and consumed by nonvolatile empty asm with a +r operand can prevent elimination of the final signed extension. A separate register-bound int initialized with (signed char)raw selects the required comparison register. In fn_80126EA4 these are r11 and r0. This is a compiler-specific range/lifetime constraint, not recovered original source.

**Evidence:** audio/sound_debugger_body.fn_80126EA4 dedicated group pass1/attempt3: restoredf18232953b3141ba9272ebba60d8f15e=388/392bytes, first312exact. Unbound operandcd5b075468974108b261262ed591f6ed=396(extra mr); r11-bound3835c5afc19e4f8f9a9339e67d81cc32=392/2operand bytes. Separate r0 signed temporary522e146aaa934ba79ee18cbd0e12b4c4 and cleaned9991165319624fa1a06cbaf4773e66bd MATCH392, SHA256cc4bca509c1f790662dd4f282a79485535a075179285542c42c4c136f1eaba62. Private promoted-source and all27registered unit replacements MATCH; assigned scratch preserves notes/source.patch/unit-check.log.

**Limits:** One function/profile. Preserve the actual field width and signedness, initialize and consume bound caller-saved locals in a call-free region, and retain exact byte checks. The asm string is empty and does not implement the missing instruction; the ordinary C signed conversion does. A plain copy still had2operand differences. Independent review, canonical integration and full DOL verification remain with the harness.

<!-- finding: 93ffd85579a9404aecffa4be3374be05d3f104cf0689bd45e10142f58129361d -->
### 2026-11-09 — Explicit call and increment destinations can recover ProDG tail sharing

**Applies to:** ProDG 3.9.3 -O3 game C; correct nested-switch handlers whose common call and increment tails are shared at different locations.

**Finding:** Distinguish sharing the call from sharing only the following increment. In fn_80028AD4, explicit destinations for action1 setup, the common call, and normal increment recovered the original control flow. Branch-local r3/r4-bound argument temporaries and one empty asm after the first action2 setup retained duplicate argument setup paths. The action ID can remain an ordinary int. This is a measured source-shape constraint, not recovered original source or a proven optimizer explanation.

**Evidence:** game/actor_controller_04_b5.fn_80028AD4 attempt4: restored5c68aff0aa2740c38e9e7663d5b2fc1f=1020/1008bytes,652diff,score613. Explicit call source improved to551; two corrected branch destinations yielded7442b69b56044351a7771d3ce1dfcc73 MATCH1008. Removing all barriers gives992/631diff; one barrier and no r5 binding remains exact. Clean45dd352e371243928c524a61692b3d5a, promoted-source and all38registered unit replacements MATCH. Assigned scratch pass4 preserves scripts,source.patch,probes.jsonl,summary and validation logs.

**Limits:** One function/profile. Every bound argument is initialized and consumed in a call-free region; preserve real callee ABI, state access widths and side-effect order. The asm string is empty and emits no instructions. Explicitly redirecting all helper branches to the increment over-merged their calls and failed. Exact scratch/private checks passed; independent harness review, integration and full-DOL checks remain pending.

<!-- finding: 82cd99c58fc7cc4d4f9c44748ca22048e057e8394b85c7d2ea05fe6f1e8f2831 -->
### 2026-11-11 — A branch-local empty constraint can recover ProDG state-selection call-tail sharing

**Applies to:** ProDG 3.9.3 -O3 game C; channel-dependent 0/2 state selection whose only remaining difference is the destination of a branch to duplicate transition-call tails, or inverted initial constant selection.

**Finding:** Use an ordinary local int next; if(channel==0) next=0; else { next=2; asm(""); } followed by the established transition(next,0) call. In four save_card_service functions this preserves li0/beq/li2 and selects the original first shared call tail. The constraint must be in the nonzero assignment leg: empty asm before/after the final state8 call did not solve the mismatch. No register binding is needed. This is a measured source-shape constraint, not recovered original source or a proven compiler-pass explanation.

**Evidence:** game/save_card_service dedicated group pass1: fresh baselines fn_80008B30=264/1, fn_80008980=300/1, fn_800086F0=304/1, fn_80008820=352/3. Clean ordinary receipts f76a0e01ac414f3aa9b342c7ec1f9bc6, 5335d305f8cb47ff8dcc8d808bdd8bac, 89395e3c22a44633b0e9bb923b1f5ff0 and e569c2abd0094fa5a43dfed467cb1ff7 respectively MATCH264/300/304/352. Each private promoted-source check and all29 registered unit replacements MATCH. fn_800086F0 also remains exact after removing the obsolete unused r9 initializer. Per-function pass1 sources, matrices, source.patch, validation.json and unit-check.log preserve evidence.

**Limits:** Four neighboring handlers sharing one integer helper ABI, not a general rule for control flow. Preserve state access widths, qualifiers, helper signatures and side-effect order. asm text is empty and emits no instructions. The next local is assigned on every path and used before any intervening call. Original bytes and compiler pin remain unchanged. Independent harness review, canonical integration and full-DOL verification remain pending.

<!-- finding: c637c369fe2c4acf0e4812d29d61777e6afff13381e40a63c134be43a524e27e -->
### 2026-11-12 — Keeping an existing pointer live can select a ProDG bit-test scratch register

**Applies to:** ProDG 3.9.3 -O3 game C with an otherwise exact mask test whose unused AND destination alone differs.

**Finding:** Inspect diagnostic RTL before binding a C mask temporary: combine can replace that temporary with a bit-test pattern and an anonymous scratch clobber. In fn_800416D0, introducing a scoped context=lbl_803381B0 pointer for the call-free decision and consuming it with asm("" : : "r"(context)) at the successful branch, immediately before the helper call, changed the scratch destination from r11 to the required r0. No register binding or executable assembly was needed.

**Evidence:** game/actor_controller_09.fn_800416D0 attempt4: fresh ordinary21ab016f9f4c43c1a2e01752cb364823=1144bytes/one difference at+0x2C5; complete Actor/Work/Hit types gave identical bytes. Pinned diagnostic -da object independently materializes to the same baseline; pass4/rtl shows *extzvsi_internal1 with clobber(scratch:SI), assigned r11 at global reload. pass4/ctx-auto-success.c matches1144; cleaned ordinary243be03d606341fb9164837ef627968b and private promoted-source/all22unit checks MATCH, SHA25601d02fe995aca4a9b00ba1cee196c36cc6411c288f21d5d2ce5ac182c67312d4. Source-only patch, RTL, probes, permuter calibration and validation preserved in assigned scratch pass4/.

**Limits:** One function/profile; a measured lifetime constraint, not recovered original spelling or a general reload rule. Cache the pointer only within the original call-free segment; consume it before calls and preserve subsequent global reloads. Empty asm emits no instructions. Diagnostic output alone does not establish a match: ordinary exact scratch/promoted checks passed, while independent harness review, canonical integration and full-DOL validation remain pending.

<!-- finding: a9ca138f68e9f426736c3bb89c0e6f738188e8407b2292fc78d820f9e80266ac -->
### 2026-11-15 — Split unsigned comparison from negation to retain a ProDG borrow mask

**Applies to:** ProDG3.9.3 -c -O3; unsigned zero-mask formation in a branchless integer selection.

**Finding:** Keep unsigned mask=(mask==0); mask=-mask as separate C statements. In func_801B7C10 this produces the required subic/subfe pair; the single expression mask=-(mask==0U) instead expands to branches. An r0-bound magnitude/mask and r9-bound inverse with existing empty constraints retain the original operands. This is a measured source-shape constraint, not recovered original spelling or a proved general compiler rule.

**Evidence:** runtime/scalar_math.func_801B7C10 attempt2/pass2: restored45fe89bec1df4c97a9b72ff5bf0b126a=216bytes/2differences (srawi instead of subfe). Direct-negation20a485b13c6841cca9f2c1482ea6794b=228bytes; split-auto ceba89c0081543d8950da6d6e28f5d38=216/3operand differences; split-r0 df719a32751542e9bb142262cb0eae8b MATCH216. Clean9a7f5da7cb6443e080556c554364d791 and private promoted-source MATCH216, SHA25666d79a4c75b5dc0530760452d4739f1024587b3ba1f38ddf36555058d9a07ada. All5existing private unit replacements MATCH. Candidate pairs, ordinary receipts, initial/combine RTL, source-only patch and validation are preserved in assigned scratch.

**Limits:** One function/profile. Unsigned negation must form0 or0xffffffff; preserve signed-zero/exceptional float behavior and established ABI. Constraints emit no instructions; all bound caller-saved locals are initialized and consumed within the call-free region. Direct if/ternary and64-bit borrow alternatives did not match. No flag/oracle/relocation change; independent review, canonical integration and full-DOL checks remain factory-owned.

<!-- finding: 676d1416b094b5bed6d1031e568d14655f290a4937ab069f888cb51c2ce370d2 -->
### 2026-11-21 — Unsigned magnitude normalization selects the ProDG positive nonzero carry sequence

**Applies to:** ProDG3.9.3 -c -O3; an arbitrary32-bit low word must normalize to0/1 before a bitwise conjunction.

**Finding:** For unsigned int flag, use flag=(int)low<0 ? -low:low; flag=-flag; flag>>=31. This unsigned modular magnitude/negation form selects addic scratch,low,-1; subfe flag,scratch,low. Direct !=0 variants in this function expanded into branches; split zero-comparison/negative-mask forms selected subfe self,self,self plus andc. Unsigned arithmetic preserves low0x80000000 without signed-abs overflow. The pinned cc1.exe contains the exact template; upstream historical GCC rs6000.md describes its RTL as logical right shift of neg(abs(x)). This is a measured source-shape clue, not evidence of original spelling or historical compiler release.

**Evidence:** runtime/scalar_math.func_801B503C attempt3/pass3: restoreddf1b5cafa2514df9b54b3597c99348dd=576/23; equality-r9 plus coefficient cr0 scheduling constraint6afd5b7ff3be4dffae7d5f2108cca1a3=576/6; unsigned magnitudea0e2edc193324fce99984bf6e58cccfe and cleaned a6371f6256ca46b9bae66270245c19bc MATCH576 SHA256eed48606f420b5aa0137f2e103e02c221db3f9fa7f4c8ec88e4c25339986ab0d. Private promoted-source check and all21 unit replacements MATCH. Scratch pass3/validation.json, abs.py, source.patch preserve source and receipts. Upstream pattern: https://gnu.googlesource.com/gcc/%2Bshow/14bc1c0e15633ea781d76d0ae4274b2e27d51db5/gcc/config/rs6000/rs6000.md .

**Limits:** One function/profile; assumes evidenced32-bit two-complement conversion to int for sign testing, while both negations remain unsigned. Do not replace with signed abs/negation at INT_MIN. Existing empty register and scheduling constraints still determine operands; no instruction assembly, flags, oracle edits or byte masks. A bounded permuter best candidate was rejected for uninitialized/wrong-predicate semantics. Independent review, canonical integration and full-DOL checks remain factory-owned.

<!-- finding: ced3e8ab00dc8df2f2ea3d094f04210aafbd83fee5298914d6c90528c29eda48 -->
### 2026-11-21 — End-relative slot addressing can preserve a separate ProDG loop pointer

**Applies to:** ProDG 3.9.3 -O3 game C loops that index several pointer arrays with the same bounded row.

**Finding:** When the original increments a dedicated slot pointer and also increments an offset used by other arrays, try computing the slot address from the end of its array. For seven slots and i from 0 through 6, end = entries + 7 and remaining = 7 - i give *(end - remaining) as the same in-bounds lvalue as entries[i]. This spelling let ProDG keep the slot cursor separate from the shared four-byte offset and use a single row counter for the Y arithmetic.

**Evidence:** game/upgrade_shop attempt 6. In fn_8011EF08 the direct entries[i] cleanup compiled to 1020 bytes and omitted an update. end-7-ptr.c and final ordinary 7c072db10943414cb4a7658eff5a20fd match all 1024. Applying the same expression to the selected slot store in fn_8011E47C allowed removal of the temporary register constraint and both register hints. Final ordinary 54ce682801584f27a4dfc45ef0d1ac85 matches all 1356. Both promoted-source checks and all 16 registered replacements in each private checkout pass. Each function’s pass6/probes.jsonl records the alternatives.

**Limits:** The cursor and subtracted count must stay within the same array or its one-past position. These functions use seven entries and a bounded unsigned i. In E47C, changing the icon store instead grew the function to 1364 bytes. Mode-initializer placement and the surrounding control flow still affect allocation. Independent review, integration and full-DOL verification remain with the harness.

## Floating point and numerical routines

<!-- finding: a857f45e80dc039a1b67a6caf32c4478acdf3c15fb024cadb406c9b74344163c -->
### 2026-10-31 — Source float literals can change ProDG FPR allocation without changing instruction order

**Applies to:** ProDG 3.9.3 -O3 game C; same-size candidates whose only differences are floating-point register operands and whose named loads refer to verified immutable rodata constants.

**Finding:** Try source float literals with the original exact values in place of named extern constant accesses. In fn_80110BF0, replacing six such accesses recovered the expected FPR allocation while retaining the instruction sequence and schedule. Explicit temporary-lifetime changes had not improved the candidate.

**Evidence:** game/stage_progression_support.fn_80110BF0 attempt 2: c6af30b98fc34a4f8ef0b00542582fb7 and 1e65eb4cc95147bf91cfd4c1565945cb measured 444 bytes / 15 differing bytes, all FPR operands. Nine structured permuter alternatives retained best score 70, zero compiler errors. Original rodata owner unknown/game_systems_1.s establishes 0.08726646f, 3.1415927f, 6.2831855f, -3.1415927f, 0.5235988f, and 10.0f. Literal candidate e75095b34ae649eababfa36eab8f10f3 and fresh promoted-source check both matched all 444 bytes, SHA256 6f49388828fd1769660da53722c9c7aa36d7cc65aafdcfbbd747d565bbee0e3c. Detailed notes and permuter setup/results are preserved in the assigned scratch archive.

**Limits:** One function/profile only; the six replacements were tested together, so individual contributions are not isolated. This does not justify substituting literals for mutable or volatile data. Verify original constant bytes and let the normal relocation mapper resolve their addresses; no byte masking. Harness review, integration and full DOL verification remain separate.

<!-- finding: ce2e90f53ed798d044e8d342629d9de75c20f5574875423a0482ef16fa7ddb4a -->
### 2026-11-01 — A double temporary for a saved float can recover ProDG post-call scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; a float field saved across a double-returning math call and then used in a double multiply-add before float storage.

**Finding:** Try declaring the saved field temporary double when its use already promotes it to double. In fn_8009E680, changing only saved y from float to double recovered the ordering of an independent integer x load, double literal load, and three destination-address setups after the sine call. The field load remained lfs and the same FMA/conversion/store sequence remained; this is a measured source-shape effect, not an explanation of scheduler internals.

**Evidence:** game/actor_controllers_91_tail_9f.fn_8009E680 attempt 2: readable inline-initial candidate f32835f64a6b4f70bbc2b9d3d77bbc56 was 612 bytes / 20 differences, all at +0x130..+0x147. Double-y probe 1a9c207a3aac4edc96aa2b812a7304d9 matched; clean candidate 07a6aa1e8bc641aa9fdfa01ab8fe0f64 and fresh promoted-source promoted-check.json both matched all 612 bytes, SHA256 f508ca65a3df63ca7161bcb4bb2326e4a4d2da60d78cfb7165312b2215579e85. Six double-y expression variants matched; corresponding float-y variants retained 20 differences. See scratch/game/actor_controllers_91_tail_9f/fn_8009E680.notes.md, height-results.json, and preserved experiments.

**Limits:** One function and pinned profile only. Verify arithmetic precision, rounding points, exceptional-value behavior, and actual field type before adopting a wider local; do not change helper ABI or remove required float stores. This result also depends on the separately checked initial linked-pointer inlining. Scratch/promoted exact checks passed; coordinator review, manifest integration and full DOL verification remain separate.

<!-- finding: 0d94b974e1c2d3beea844b29e9c7d67cb8ca992d87fbad345d746a71e962093e -->
### 2026-11-01 — A separate float product can change an earlier clamp comparison register

**Applies to:** ProDG 3.9.3 -O3 game C; a clamped float multiplied before an integer/byte call argument, with an isolated fcmpu register difference.

**Finding:** Try an explicit if/else assigning the clamped value, followed by a separate float product assignment before the integer conversion. In fn_800B0E1C, this recovered fcmpu cr0,f0,f1 after fmr f12,f0; initialize-then-if with an inline product instead compared f12. The downstream product lifetime matters together with the clamp source shape.

**Evidence:** game/actor_controller_a9_front.fn_800B0E1C attempt 3: baseline d4a90f66b9b143f28d754cb7cbceb1db had one differing byte of 436 at +0x91. A 21-iteration structured search reached score 0; cleaned ordinary try ae039867c7034c8c96f9b44a62d1e737 and fresh promoted-source check matched all 436 bytes, SHA256 9fa3e13ad6ede6646c3df381efb2fd79a9d5f0f8e95dc872ba61b043cbc2d3f4. Durable permuter session: build/GVJE08/permuter/game/actor_controller_a9_front/fn_800B0E1C/argument-clamp-pass2-2f4fa501.

**Limits:** Measured on one function/profile; no claim about compiler internals or general optimal source shape. Preserve comparison direction and NaN behavior, single-precision multiplication, and call ABI. Scratch and private promoted-source checks passed; harness review, integration and full DOL verification remain separate.

<!-- finding: 4d315067f9038c631f0cdb00d71c503e8e13211f898e2401b798e3cd764fd0af -->
### 2026-11-05 — A register-bound bias initializer can recover implicit conversion FPR allocation

**Applies to:** ProDG 3.9.3 -O3 game C; signed-short-to-float conversion with only the double-bias load/subtract FPR operands differing.

**Finding:** Try a block-local register double conversion_bias asm("fr12") initialized to the original evidenced 4503601774854144.0 bias immediately before the integer assignment and ordinary implicit conversion. In fn_80070698 the otherwise-unused initializer changed lfd/fsub bias operands from f13 to f12 without adding instructions. This is a measured source-shape hint; constant CSE is a hypothesis, not an established explanation of compiler internals.

**Evidence:** game/stage_actor_controllers_26_4b.fn_80070698 attempt3: restored ebc05af1e55a4ef382c0a143015fe4b5 was1212 bytes/2 differences at+0x2E5/+0x302. Bias probe9eb66768ff84440f8519b1a4fbd4e38a, fresh3be55064ecf54b24b9fb6439f0cb16cc, cleaned3b7175371a9340d7bda9a9125bba784b and promoted-check.json all MATCH1212 bytes; SHA25666f195ef860fec0dd1210ccc39f6cdb15cfd03dcf43bca26b763345403f7b85f. lbl_801FC4A0 proves the original double value. Assigned scratch preserves candidates, ordinary receipts and the narrow promotion patch.

**Limits:** One function/register pair under the pinned profile. The declaration is a compiler-specific register hint, not recovered source identity. Preserve the ordinary signed conversion and prove the original bias value; no claim for unsigned conversions or other compilers. Scratch and promoted-source exact checks passed; independent review, coordinator integration and full-DOL verification remain separate.

<!-- finding: 551712dc1d314560721497c30188d8e76a5284c6efa35231853ae552c0c8f438 -->
### 2026-11-08 — Separate FPR constraints at their stores can preserve ProDG scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; isolated float literal/register allocation differences in a call-free scalar initialization block.

**Finding:** Try short-lived register-bound float temporaries with separate nonvolatile empty +f constraints immediately before their stores. In fn_8012AF20, binding angle to fr12 and speed to fr0 with a separate ordinary height temporary recovered literal loads; a joint constraint still reordered three adjacent store/call-setup pairs, while separate constraints recovered every byte. This is a measured lifetime hint, not recovered original source.

**Evidence:** game/stage_scene_events_001_026.fn_8012AF20 attempt5: after case9 scheduling repairs, firstcall-shape0 receipt9197839c00d4486ca9ed909bc0bb2742=4224bytes/6differences. float-split2 receipt21a6ee886f2a4cbca5d995a37fb315bf=4224/24 with exact loads but three ordering gaps. float-separate0 receipt2c95cd5988eb49f1ab6238d9d106bf7b and cleaned c5ceea872b904479894bc8b219aa246f MATCH4224. Private promoted-source and all147registered unit replacements MATCH; source.patch, float-constraint-position.py, pass3-probes.jsonl and unit-check.log retained in assigned scratch.

**Limits:** One function/profile and a call-free region. Keep the original constants, arithmetic, helper ABI and struct-tag identity. Initialize and consume bound caller-saved FPRs before any helper call. Input-only constraints after all stores and memory/clobber constraints worsened codegen here; do not assume every constraint placement is equivalent. No generated instructions or oracle masking; independent harness review, integration and full DOL verification remain pending.

<!-- finding: cf2adcb4a2563b4b1016040f5a388d6aa05373c5549f48a307ea2501366de5ff -->
### 2026-11-08 — Shortening a repeated float literal lifetime can change which ProDG loop pass hoists it

**Applies to:** ProDG 3.9.3 -O3 game C; otherwise matching loop with a rotation of pre-loop constant loads.

**Finding:** Inspect diagnostic -da .loop output before treating a constant-load rotation as final scheduling. In fn_8004AA7C, 1.7f moved on the first loop pass, while20/17 moved on the second. Computing scaled_z=velocity[2]*1.7f immediately before storing1.7f, then storing scaled_z, shortened the literal RTL lifetime from19 to2. The literal then moved on the second pass after20/17, restoring invariant order. Reordering two independent later stores completed the match.

**Evidence:** game/actor_controller_0b.fn_8004AA7C attempt5: restored581591c5e8fd452aa33ad875808552d6=1224/8; lifetime probe scale-shortest-2-3 restored all invariant loads with9 remaining body bytes. Swap effect+70/+88 stores:0ec004bb69e84294bf1e1215f141cf0c MATCH1224. Clean fae9fa1d4f6a4932b897b7cc2bd75080, promoted-source and all42 private unit replacements MATCH. Baseline and final diagnostic objects independently materialize to their ordinary-check bytes. Assigned scratch pass5 contains sources, before/after RTL, diagnostic-check.json and unit-check.log.

**Limits:** One function/profile; preserve float precision and prove the moved stores independent. The existing scoped unused register-bound15 initializer is still necessary. This does not establish a universal hoisting threshold or original source spelling. Diagnostic output is explanatory; ordinary pinned exact checks remain authoritative. Independent harness review, canonical integration and full DOL verification remain pending.

<!-- finding: 08d8592f60beb507c80c909e4d50b768713998d69fac96ff84eaac0c6a69f19f -->
### 2026-11-08 — Pairing a live FPR result with a FIFO memory input can restore ProDG scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; call-free FIFO emission with an isolated arithmetic/store or FMA/state-load swap.

**Finding:** In an already FPR-correct region, try an empty asm with a read/write floating result and an input-only operand naming the existing FIFO lvalue immediately before its store. In fn_801AABAC, a fr13 final-V temporary plus asm("" : "+f"(mid) : "m"(*(volatile float *)(fifo - 0x2000))) retained FMA before the independent state-pointer load. A union-typed U store was separately needed for the preceding subtraction/store order. The empty asm is a compiler scheduling constraint and emits no instruction or runtime FIFO read.

**Evidence:** game/screen_effects_tail.fn_801AABAC dedicated group pass1/attempt4: baseline ab1bb1f8c02e4f2597246018031ff3b5=1976/8; restored union alternative exchanges the gap for an FMA/load swap. Combined5194d781802448bc8d69440ea2c157a6 and cleaned5894050dd9534972bed3c9678fcd7056 MATCH1976. Private promoted-source and all25 registered unit replacements MATCH. Assigned scratch pass4/fma.py, probes.jsonl, source.patch and unit-check.log retain source/evidence.

**Limits:** One function/profile and a call-free live result only. Do not insert executable asm or actual MMIO reads, change access width/qualifiers, reorder volatile writes, or carry caller-saved registers across a call. Applying the same operand to fn_801ACA14 increased its all-FPR alternate13 differences to21; not a universal barrier. Ordinary bytes remain the oracle; harness review, canonical integration and full-DOL verification are pending.

<!-- finding: 08a66fa56aa419efa0856809c9f58f3b49c7503d9f5975dce7a28ec100318038 -->
### 2026-11-09 — A call-local FPR chain can retain repeated-argument copy scheduling

**Applies to:** ProDG3.9.3 -O3 game C; repeated equal float call arguments with an otherwise exact final fmr/li swap.

**Finding:** Use call-local register float a asm("fr1")=255.0f, c asm("fr3")=a, an empty nonvolatile asm("" : "+f"(c)), then d asm("fr4")=c and the established call with float arguments(a,128.0f,c,d). Keeping the intermediate value distinct retained fmr f3,f1 then fmr f4,f3 and restored the latter before li r6,0. A constraint on fr4 alone flattened the copy chain and did not match. This is a measured compiler lifetime constraint, not recovered source.

**Evidence:** game/stage_progression_support dedicated pass1: fn_80110920 restored d6654d86e8ac4062923654a2c6df6aec=604/8; chain65b88730db224dbdbec61ca980294ad1 and cleaned4eda70e3fe604fa8a60ff215efd3f15d MATCH604, private promoted-source MATCH. Sharing the chain with fn_80110668 removed the same8differences; ordinary block-local pointers for its flag updates then yielded cleaned794b68240c8e40babb1eaf6979c39e7e MATCH696 and private promoted-source MATCH. Per-function pass1/ scripts, sources, receipts, patches and checkpoints retain evidence.

**Limits:** Two neighboring functions call the same helper; no broader compiler claim. Preserve the established integer/float argument order and literal values. All bound caller-saved FPR locals are initialized and consumed in one call-free region. The asm string is empty and emits no instructions. No compiler/oracle changes; independent review, canonical integration and full DOL verification remain harness-owned.

<!-- finding: 7cf65c0bd78ad80088b0695f710883d6be4e5662d02aee00b89b0654e02821ce -->
### 2026-12-04 — ProDG -msafe-sda reproduces the SN argument reducers’ signed conversion bias loads

**Applies to:** ProDG 3.9.3 scalar math C where an ordinary signed-int-to-float or double conversion emits a local 0x4330000080000000 constant.

**Finding:** When retail loads the bias through r13, compare the same cast at -O3 with and without -msafe-sda. In both argument reducers this switch places the compiler-generated eight-byte bias in .sdata and emits R_PPC_EMB_SDA21. The existing literal resolver then succeeds.

**Evidence:** The disc and both corresponding ProDG libm archive members use two SDA21 bias loads per function. The default compile of each cast uses an absolute .rodata address. Function-specific profiles and offsets are recorded in research/recovery/sn-argument-reducer-small-data.md.

**Limits:** The flag reproduces the addressing mode. Both complete functions still have instruction differences. Other units and compiler profiles need their own evidence.

<!-- finding: e714b16e8ff034cc821e03bbb551560dce8bd29230353b0374983643bc2dbe93 -->
### 2026-12-11 — Verify the source register of an IEEE word transfer

**Applies to:** ProDG 3.9.3 at -O3 -msafe-sda, when a candidate binds integer locals to hardware registers and transfers bits into a float through a stack slot.

**Finding:** Inspect the source register of the store as well as the destination stack offset. The previous fn_801F5AD8 candidate emitted stw r1,8(r1) while the normalized mantissa was in r31. The compiler's -S output already contained the bad store. Removing the fixed binding for the mantissa and transferring it directly through the union produced working C.

**Evidence:** Changing only the stored register from r1 to r31 in a diagnostic copy corrected 2,333 result words and 540 floating-point status words across 8,420 PPC750 comparisons with the original DOL. The repaired C passed the same cases. See research/recovery/sn-scalar-math-pass.md, section Square roots and powers against newlib 1.8.2.

**Limits:** This observation concerns one compiled candidate. An r1 store can be legitimate elsewhere. Check the original data flow and compare execution before changing a register binding.

<!-- finding: 85c2e5ebddcf09be324574182725631fe455b9f9dcffde79f624c9c82ccf4a49 -->
### 2026-12-11 — Group the digit scale and signed conversion constants in ProDG loops

**Applies to:** ProDG 3.9.3 -O3 -msafe-sda when a loop extracts an integer digit from a float or double, converts it back, and scales the fractional part.

**Finding:** Immediately before the ordinary C cast, use asm("" : "=f"(factor) : "0"(scale), "f"(4503601774854144.0), "b"(0x43300000)) and multiply the remainder by factor. The tied input passes scale through unchanged. The compiler hoisted the scale, the signed int-to-double bias and its high word in the required order and reused the constants for the cast. No instruction is emitted by this constraint.

**Evidence:** In runtime/scalar_math.c, func_801B65E4 uses 256.0f and func_801B60EC uses 16777216.0. Both functions matched all 848 and 868 bytes respectively in fresh scratch and promoted checks. In the float loop, also keeping the base pointer live at the top of the loop resolved the remaining base and cursor register swap.

**Limits:** Check the actual conversion and constants in the target first. Unsigned conversions can use a different bias. This is a compiler-specific scheduling technique and does not identify historical source.

## CodeWarrior and SDK donors

<!-- finding: a27b983a6571c6cf0b031a7482743739235abfdd8f091a208ab43b164d7acc63 -->
### 2026-10-11 — MKDD supplies matching CodeWarrior SDK implementations

**Applies to:** Dolphin SDK code, using GC/1.2.5n and the SDK flags recorded in research/sdk/mkdd-comparison/provenance.json; not the ProDG game C lane.

**Finding:** Try the pinned MKDD SDK source before reconstructing standard SDK routines. Unmodified C for SetInterruptMask, UpdateIconOffsets, __CARDCheckSum, and ClampStick reproduces original bytes with -O4,p and the documented SDK settings.

**Evidence:** research/sdk/mkdd-comparison/README.md and functions.jsonl: 67 source files, 115 distinct byte-exact original locations (9,348 bytes), plus 159 relocation-normalized candidates requiring further checks. Raw C examples include 728-byte SetInterruptMask and 432-byte __CARDCheckSum.

**Limits:** MKDD is a later SDK revision; GX files are placeholders. Some matches are upstream handwritten assembly or identical short stubs. Pattern-only results do not prove relocations or symbol identity. Nothing was promoted; SDK integration needs its own compiler/relocation adapter and exact/full-DOL checks. Keep the ProDG game compiler pin.

<!-- finding: 33202d55fde92beaad31578d0dadd7297ff439f9be9d5048c079e0358c85e5af -->
### 2026-10-17 — Wind Waker adds GX donor matches beyond MKDD

**Applies to:** Dolphin SDK donor selection with GC/1.2.5n; use the pinned TWW release settings in research/sdk/tww-comparison/provenance.json.

**Finding:** Choose donors per library. Unmodified Wind Waker SDK source adds 17 exact original locations beyond the MKDD scan (15 GX, one CARD, one PAD), and 12 further unique relocation-pattern candidates. Three of the new GX matches are C wrappers around inline paired-single assembly; preserve and identify those dependencies. The larger pure-C GX texture and FIFO matches are useful import starting points.

**Evidence:** research/sdk/tww-comparison/README.md, matches.jsonl, summary.json and compile-receipts.jsonl: 79 files compiled, 125 total exact locations including assembly, 71 exact C definitions (68 excluding three known assembly-helper wrappers). Original bytes checked against DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Compile plus comparison took 257.15 seconds without Codex workers.

**Limits:** This is donor comparison, not integration. Whole translation-unit matches can change when isolated; retain headers and inline context. Relocation-masked candidates do not qualify as matches. Eight library banners agree, but OS/EXI/DVD/GX revisions differ; TWW is not a full SDK replacement. No canonical code, symbols, or compiler pins changed.

<!-- finding: af9b892feea5ad58c63860066ab2e203ea0d00bdb47fe7e4d93fe303067edab4 -->
### 2026-11-08 — A preceding MWCC assembly definition can change later C getter codegen

**Applies to:** MWCC GC/1.2.5n, unchanged dolphin-sdk -O4,p flags; isolated extraction of C functions from SDK translation units containing earlier assembly definitions.

**Finding:** Inspect original translation-unit context before treating a persistent mask/shift mismatch as a compiler-version issue. In a controlled probe, placing a separate asm void function containing blr before the unchanged u8-index table getter changes its C output from a merged rlwinm to separate clrlwi and slwi. A preceding C helper, asm declaration alone, or empty inline asm does not; an assembly definition after the getter also does not. Intervening C helper code does not remove the measured effect. Isolated replacement compilation drops that context.

**Evidence:** dolphin/os_exi.func_801BE07C attempt2: scratch/dolphin/os_exi/func_801BE07C/attempt2-context-confirm.jsonl saves paired ordinary-check receipts, and attempt2-context-symbol-check.json plus attempt2-verify-context.py preserve ELF symbol offsets, raw bytes, every relocation, compiler hash and complete byte equality. Three controls with a preceding assembly function reproduced the original 20-byte getter, SHA-256 36079f541fac7ae020b50e501d0381b7a9fffd748eebb5e3b20f97514ca4d375. Standalone direct getter final receipt060a9870135c4dfbab93e86f93956220 is 16 bytes/DIFF. Saved MKDD donor getter raw SHA256 c6923f2f8fae31e06783269f38ede3a2dcf6f6f27a8425d1e2076a039be9d4fc independently identifies the same five-instruction shape before SDA21 relocation.

**Limits:** One measured getter/compiler/profile; the internal compiler state responsible is not identified. Diagnostic helpers emit their own instructions: ordinary scratch comparisons correctly remain DIFF for these multi-function probes. Symbol-specific equality is research evidence, not promotion; do not append dummy helper instructions, mask differences, modify the oracle, or alter compiler settings to claim success. Shared compilation/extraction changes need separate review and fresh ordinary scratch/promoted/full-DOL checks. Candidate remains unpromoted with dependency tooling/mwcc-translation-unit-context.

<!-- finding: eb790a827af70611f121ab8a026d3f8fa7d319ad1bf6fa9e942cfada255ca6fc -->
### 2026-11-09 — MWCC absolute-address FIFO declarations preserve GX setup scheduling

**Applies to:** MWCC GC/1.2.5n with the unchanged dolphin-sdk -O4,p profile; volatile MMIO union accesses currently represented by integer-to-pointer casts.

**Finding:** Use the SDK declaration extern volatile PPCWGPipe GXFIFO : 0xCC008000 and ordinary GXFIFO.u8/u32 member stores. For three GX helpers this recovered the command-first setup, single gx load, and original state/FIFO registers. Keep the existing gx type and volatile FIFO widths. Better object/alias information is a hypothesis for the compiler effect, not established internals.

**Evidence:** dolphin/gx dedicated group pass1: __GXFlushTextureState and fn_801EA33C restored36/13diff; fn_801EAA40 restored36/12diff. Clean ordinary receipts c2591f277e63453e804c0708c1d93087, a1eda8b601864af4aed1c6f364fb91ed and ab7dea2e99f9498a93a1308e06b0e15c each MATCH36. Private promoted-source checks and all36 registered private unit replacements passed in each workspace. Per-function pass1/source.patch, unit-check.log and notes preserve evidence. Donor TWW GX.h:67-68 and dolphin/types.h:39 show the absolute-object spelling. ELF inspection found only36 text bytes and one gx SDA21 relocation, no FIFO storage or extra helper code.

**Limits:** Three same-shape leaves with word offsets0x124/0x1DC/0x204; no claim for arbitrary MMIO accesses, other compilers or compiler versions. Cached gx variants still differ4..6bytes. Do not add executable assembly, change gx qualifiers, mask relocations or hardcode arbitrary original addresses. Absolute MMIO address is evidenced by the original instructions and donor declaration. Scratch/private checks passed; independent review, canonical integration and full-DOL verification remain harness-owned.

<!-- finding: 0c7b6acca78303d773dbed9b03be0ea87ed2315e4ee29ac2d42917d1ee1428ee -->
### 2026-11-11 — MWCC source read order can change registers while emitted VI load order stays fixed

**Applies to:** MWCC GC/1.2.5n, unchanged dolphin-sdk -O4,p profile; absolute volatile 16-bit VI counter reads in a stable-sample loop.

**Finding:** For fn_801CEF1C, moving hcount=__VIRegs[23]&0x7ff before old-count copy and new __VIRegs[22] sampling in C recovered the original r4 base, r0 raw vertical and r3 horizontal registers. Both C orderings emitted vertical-then-horizontal loads at +0x14/+0x1c; the statement move changed register allocation without changing those emitted MMIO operations. Inspect actual generated load order when assessing a statement-order hypothesis rather than assuming the text fixes it.

**Evidence:** dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801CEF1C attempt2: restored7439604db01c41d5af4612c6ead28b55=104bytes/6operand-byte differences. Single-job permuter run20261111T040853-586d79 found statement move after5iterations; ordinary selectedeca22fbc4f3d443591aab1bb29d7bb1b and cleanedff501859832c45bc8a68a7036aa379ff MATCH104, SHA2569b5d7ba5c20ec30fadc5f36db4bbe00db70854170ad1b08ac83721673ce5645b. Promoted extraction and all99 registered private unit replacements MATCH. Assigned scratch preserves attempt2-source.patch, original/selected C, objects, disassembly inputs, run and byte receipts.

**Limits:** One function/compiler/profile, not a general rule that swapping volatile C statements preserves abstract semantics or hardware behavior. Verify exact addresses, 16-bit widths, emitted access order and every instruction against the oracle under the pinned flags. No executable asm, compiler changes, comparison masking or shared tooling edits. Factory review, canonical integration and full-DOL verification remain pending.

<!-- finding: 6bc8d9b71ce39b595468bab31c88b43c442ab650e7c58e92358ae12b1a6ab332 -->
### 2026-11-11 — Inspect donor per-source flags before interpreting MWCC assembly-prefix matches

**Applies to:** MWCC GC/1.2.5n under the unchanged dolphin-sdk profile; a separate preceding asm definition changes later C bytes but authentic translation-unit context has not been checked.

**Finding:** Assembly-prefix equality demonstrates compiler state sensitivity, not necessarily missing original source context. For fn_801E6B48, genuine TWW GXInit.c prefix and SDK headers under the assigned pin retain the same 3-byte early-blr/shared-return difference. The pinned donor configure.py explicitly adds -opt nopeephole for GXInit.c, giving a concrete separate profile hypothesis. Revisit context-tooling diagnoses before implementing an extractor workaround.

**Evidence:** dolphin/vi_pad_ai_ar_ax_dsp_card.fn_801E6B48 dedicated attempt2 pass1: restored ordinary f57f95bfc2b84870b7b21e93d2531849=36/3; const-correct typed getter 8a10f89181634f949fc39d4aa6eab709=36/3. pass1/authentic-prefix.py and authentic-prefix-check.json freshly compile the real donor prefix with unchanged optimization flags and show36/3. pass1/donor-profile-evidence.json verifies saved GXInit.o SHA256 1d435f896c62e871f4ae71167350b60fcaebd6312bc3926b8cdd1f9aa2dab52a against the historical receipt; its 36-byte getter has the original b at+0xC. Donor revision8b93b372dc8e841f12ddfb7e0215626f62b05417 configure.py:1274 records the extra per-file option.

**Limits:** Refines the 2026-11-08 preceding-assembly journal entry; its measured compiler effect remains valid. No compiler flag was changed or alternate-flag experiment run, and the historical donor command differs in other options too. This is not proof that nopeephole alone solves this game function, nor evidence for AXFX wrappers or an entire SDK unit. A separately authorized controlled profile investigation, fresh ordinary checks and review are required. No helper or modified compiler setting may be promoted as a workaround.

<!-- finding: 4e9f9f7c9d4c2e31ad8cb55c1a6a8edbf514e9756d8e94df64a1d03d0c4f07d1 -->
### 2026-11-11 — Authentic AXFX prefixes confirm the MWCC translation-unit context dependency

**Applies to:** MWCC GC/1.2.5n under the unchanged dolphin-sdk -O4,p profile; AXFX reverb-high, reverb-standard and chorus shutdown wrappers.

**Finding:** The preceding-assembly diagnostic now has authentic-source confirmation for three AXFX wrappers. Unmodified Melee donor files and prefixes through shutdown produce exact C-symbol bytes; isolating those same C bodies with the same headers, or moving only the genuine assembly definitions after the C bodies, restores the original differences. This distinguishes the AXFX context dependency from the separately recorded GXInit per-source-profile hypothesis.

**Evidence:** dolphin/vi_pad_ai_ar_ax_dsp_card dedicated pass2/attempt3: fn_801D7338 ordinary b4634db46e4a461c8060e51a96ca3cf7=76/14; fn_801D800C e4c5df7e7dfc4ff4ab169ee1f4f34d4c=76/14; fn_801D867C04302bd8a1ef447c98d63a7d14734d92=80/18. Melee revision2f8eab8ebd7a2d25541e125abfa246defe1bacec libs/dolphin/src/dolphin/axfx/reverb_hi.c,reverb_std.c,chorus.c with original headers and the assigned pin yields exact target symbols76,76,80 at offsets4356,3140,1412. Full/prefix/isolated/asm-after receipts and source hashes/reproducer are embedded in each checkpointed fn.notes.md; pass2 retains snapshots. Both reverb cleanup callees separately match252 bytes, validating canonical local-call mapping.

**Limits:** Research symbol comparisons resolve every target relocation to evidenced canonical addresses; no byte masks or ELF edits. Ordinary isolated checks remain DIFF, no source was promoted, and no compiler setting changed. An independently reviewed context-preserving compiler/extractor must handle internal calls relocated to canonical callees before ordinary scratch/promoted/full-DOL gates can accept this. Do not insert dummy helpers or generalize to GXInit or all SDK C. The compiler internal mechanism is still unknown.

<!-- finding: 082f884bcb237a5f189944b4e67e0a5c27a13219572579e26b14c41c13e38ad1 -->
### 2026-11-11 — MWCC static command-table storage changes address hoisting in isolated C

**Applies to:** GC/1.2.5n with unchanged dolphin-sdk -O4,p profile; an isolated DVD queue alarm callback whose table has become an extern declaration.

**Finding:** For fn_801CCB6C, preserve the distinction between the original static CommandList[3] definition and an extern table declaration when investigating a 132-to-128-byte mismatch. Fresh authentic full/prefix/isolated donor C and header-free minimal C with static table reproduce the original 132 bytes; changing only the table to extern produces 128 bytes with an early shared entry address. Making only the volatile index extern retains the exact result. This identifies static-data context, rather than an arbitrary source prefix or a compiler-version mismatch; the optimizer mechanism is unproved.

**Evidence:** dolphin/si_dvd.fn_801CCB6C attempt1: scratch/dolphin/si_dvd/fn_801CCB6C.context-probe.py and fn_801CCB6C/context/results.json preserve eight fresh cases, commands, sources, hashes and every resolved relocation. Minimal-static MATCH132 SHA256 7ca47e4298fd3bfffca10efe56fc318bb750a300e95ace5e985dc9b663ce3a59; minimal-extern DIFF128/60. Ordinary static-context try c0d1eae101844135aac658539cd7159b fails Unmapped relocation target ...bss.0. Final valid ordinary candidate e8fce2331c5d4430ae3cc88735b49ea2 remains DIFF128/132. MKDD dvdlow.c revision 1d2918ca577817ba431baddb78dda24831e0e0bb and license are preserved with the controlled probe.

**Limits:** One function/profile. Research comparisons map evidenced queue/index/read/seek symbols and compare every byte; they do not establish an ordinary promotable replacement. Do not introduce duplicate live static queue storage, insert dummy helpers, change compiler flags, or copy expected relocation bytes. A separately reviewed static-BSS context/extraction adapter would need to retain original storage ownership and pass ordinary scratch/promoted/unit and factory full-DOL gates. Dependency: tooling/relocations/mwcc-static-bss-context. No source or tooling change was promoted.

<!-- finding: 9b13003fb979b97b7a618eaa24a0f066a0168130647438bb952537e24e2695cf -->
### 2026-11-16 — Source-scoped peephole pragmas reproduce MWCC assembly-prefix codegen

**Applies to:** GC/1.2.5n with the unchanged dolphin-sdk -O4,p command/profile; C functions whose original compares, moves, address setup or redundant branches only matched after preceding SDK assembly.

**Finding:** Refines the earlier translation-unit-context finding af9b892feea5ad58c63860066ab2e203ea0d00bdb47fe7e4d93fe303067edab4: a context-preserving extraction adapter is not required for the 16 os_exi candidates measured here. Preserved TWW __ppc_eabi_init.cpp explicitly surrounds its constructor loop with #pragma peephole off/reset. A source-local #pragma push and #pragma peephole off inside the assigned C body, with #pragma pop immediately after its closing brace, reproduces the previously exact assembly-prefix instruction shapes while passing ordinary extraction. Resetting before the closing brace loses the effect. Keep global compiler configuration and command flags fixed; do not add dummy helper bodies.

**Evidence:** dolphin/os_exi dedicated group pass2, session bbad442096204c18a2ea6d944a0825b9: fn_801C46E4 clean f0a8a4a651684a148f214c29877ecb6b MATCH84 (baseline76/67diff); func_801BE07C clean26d98372bc384b17bbd807cb163e58bb MATCH20 (baseline16/19diff); fn_801C4044 clean470ce9c7b9c243638c3c0f1e8262f0c4 MATCH412 (baseline384/305diff). All16 ordinary and private promoted checks pass; first8 private unit checks each pass64registered replacements. fn_801C1B90 clean3826f112895644b1a20ea460593bdf68 also MATCH72 with its absolute volatile MMIO declaration, avoiding unresolved __VIRegs. Per-target dedicated-pass2/ contains sources, exact receipts, source.patch and unit logs. fn_801C46E4 donor-provenance.json retains TWW source hash a30c5aaa203e9c34245790eeb43d417534bd9bd3f8b58960496fe04f22fa2c3b and placement controls; reset-before-close114aa62da1304423a68a71ed9aeca25c stays DIFF76.

**Limits:** Measured source adaptation, not proof that every original file explicitly contained this pragma or that compiler internal state has been identified. The explicit donor pragma is evidence for the constructor loop; other cases reproduce their separately evidenced authentic assembly-prefix outputs. Balance push/pop in unit source and recheck declarations, scratch, promoted source and existing replacements. This does not solve the remaining .data string-pool or static-BSS ownership mappings and does not admit handwritten assembly contracts. No compiler pin, tools, oracle, relocation masks or canonical source changed. Independent review, canonical integration and full-DOL verification remain harness-owned.

<!-- finding: 139c8d82b97cd0556360b7415c16963fcaea014f7cad6582b2dbb4dfe08df6da -->
### 2026-11-18 — Unused MWCC locals can explain an otherwise uniform stack-frame mismatch

**Applies to:** GC/1.2.5n Dolphin profile; measured GXInitTexObj candidate fn_801EBC08.

**Finding:** Removing unused u32 c,d declarations eliminated an eight-byte frame inflation and ten differing stack-related bytes. Inspect unused donor declarations when instruction count agrees but every stack offset shifts together. The final byte difference was real address extraction: original extrwi r0,r27,25,2 requires masking the top two pointer bits before shifting right five.

**Evidence:** research/recovery/gx-texture-init-2026-11-17.md: 11 differing bytes -> 1 -> MATCH628; independent review, GX unit checks and full original-DOL equality passed. A preceding 69-trial permuter search did not improve the candidate.

**Limits:** Measured compiler/source behavior, not a universal optimizer rule. Preserve ABI and semantics; derive address masks from original instructions. No compiler flags or comparison rules changed.

<!-- finding: 77fb4c1a3289f609f134e3f12b33e177bf7ef492d49d81e8f7a25484a7596e8f -->
### 2026-11-18 — SDK peephole context must survive scratch promotion

**Applies to:** CodeWarrior GC/1.2.5n dolphin-sdk functions; scratch-to-canonical C promotion.

**Finding:** A source-local #pragma push / #pragma peephole off / #pragma pop recovered 13 preserved SDK candidates without changing global flags. A pop immediately after the closing function brace is part of the compiler scope and must survive extraction; reject unbalanced scopes. Exact scratch checks do not prove canonical compatibility: inline helpers must survive promotion, and distinct struct layout views need distinct tags while retaining canonical callee/global declarations.

**Evidence:** research/recovery/sdk51-audit-2026-11-17.md: all 51 blocked functions audited; 14 recovered functions totaling 7,212 bytes independently reviewed and integrated (13 pragma-sensitive, one baseline exact). Canonical byte checks and full original-DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d passed. Two pragma extraction and two declaration regression tests passed.

**Limits:** Do not disable peephole globally or assume this setting fits the entire unit. Most remaining candidates did not improve. Keep literal/relocation/ABI checks strict; independently review helper and type-view changes, and verify the combined unit and full game before counting an integration.

<!-- finding: c1b0636a82c944bda8ac2eacb0ab7bcbd80b593ac665faf7151a599713c11f07 -->
### 2026-11-20 — SDK volatile interrupt-history declarations can determine variadic-call scheduling

**Applies to:** MWCC GC/1.2.5n dolphin-sdk -O4,p; SDK diagnostic calls that load asynchronously updated interrupt-history globals.

**Finding:** Compare saved extern qualifiers with the donor definitions before treating a lone crclr/load swap as a temporary-lifetime problem. In fn_801C0028, restoring volatile consistently on the interrupt number, SRR0 and timestamp globals moved crclr before the SRR0 load and recovered exact bytes. The qualifier belongs to the objects and all declarations, not a function-specific volatile cast.

**Evidence:** dolphin/os_exi fn_801C0028 dedicated attempt3/pass2: baseline6c6b820d91a243dcb953708417e074ec DIFF744/8; ordinaryaa9bda30a70d4e299d0bc39154a718df MATCH744, private promoted-source MATCH744, all120 private unit replacements MATCH including the interrupt dispatcher. Pinned MKDD OSInterrupt.c snapshot2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f lines294-296 declares all three objects volatile; SHA256c76e5a43181da61b1dd2f11bc866e97f8a135ee142379689ffd54c3c00e735af. Assigned pass2/volatile-evidence.json, source.patch and unit-check.log retain evidence.

**Limits:** One measured function/profile; the donor and asynchronous writer establish the qualifiers. Do not add volatile merely to move instructions or assume that every crclr scheduling mismatch has this cause. Other callee/global types and the fixed compiler flags remain unchanged. Independent review, canonical integration and full-DOL verification remain harness-owned.

### 2026-11-22 — Reusing donor GX bitfield writes

For GXSetCopyClear (0x801EAE6C), the cached Wind Waker object already had the original register fields in all 26 instructions. When a donor opcode sequence aligns perfectly, compare the actual operand bits before permuting the current C. Compile the donor expression with its macro expansion and argument types intact. Here the donor reused one accumulator for all three BP writes, including the depth command. Porting that source and using the project's existing CodeWarrior profile reproduced all 104 relocated bytes. The previous separately computed depth temporary missed four register fields. See [the donor comparison](../research/recovery/gx-donor-and-compiler-pass.md).

### MWCC matrix functions can depend on preceding assembly

In the SI/DVD split, PSMTXRotRad, C_MTXLookAt, and C_MTXLightPerspective all matched with the retained PSMTXInverse compiled before them. Compiling PSMTXIdentity first still produced the isolated mismatches. A separate MWCC code section for the predecessor preserves the compiler context while leaving only the target in `.text` for ordinary relocation and byte checks. Keep the matrix declarations together: unrelated earlier declarations from the combined SI/DVD source also changed the rotation wrapper. Compare each target through the canonical replacement path before concluding that the historical translation unit is reproduced.

<!-- finding: bd9e14f012803cb954f1a602251364e3664e4f992ccebf3569a918b16dace63c -->
### 2026-12-01 — Hudson picture decoders use out-of-line register saves

**Applies to:** GC/1.3 movie-decoder C in the coarse dolphin/gx split when the original has matched calls to _savegpr_N and _restgpr_N.

**Finding:** Place #pragma push and #pragma use_lmw_stmw off inside the C function and #pragma pop immediately after its closing brace. With the existing movie-decoder profile this reproduced the save/restore calls and their scheduling in three adjacent or related decoders. Recheck the complete relocated body after the prologue matches.

**Evidence:** IpicLineDec (fn_801F1714), IpicPlaneDec (fn_801F17F0) and HVQM4DecodeBpic (fn_801F4CA0) matched all 220, 244 and 1,160 bytes. Removing only the pragma yielded 212, 236 and 1,152 bytes respectively. All four archive and C comparisons, including the separate MakeNest control, are described in research/recovery/gx-donor-and-compiler-pass.md under Image padding and picture decoding.

**Limits:** This applies to functions with actual retail helper calls. Nine further saved decoder candidates with those calls still had other instruction differences. MakeNest matches the existing decoder profile without the pragma.

<!-- finding: 6de373a2991591804a6bb40071364b992e72789e50adc763bed8213b972ee83b -->
### 2026-12-12 — Match MWCC loop counter types to the callee before permuting registers

**Applies to:** CodeWarrior GC/1.3 -O4,p with nested inlined loops and several pointers live across calls.

**Finding:** Use the project’s actual callee prototype in the search. Try matching the induction variable to its parameter type even when `int` and `s32` have the same width. If a large inline helper stays out of line, a locally scoped `#pragma inline_max_size(1000)` can expose its local variables to the caller’s register allocator.

**Evidence:** In `src/dolphin/gx.c`, `fn_801F2F40` passes `channel` to `fn_801F20A8` as `s32`. Changing only `channel` from `s32` to `int` kept the 520-byte length but changed 75 bytes. Removing only the inline size pragma produced 548 bytes of text. The `s32` version with the pragma and four inline input instructions matched all 520 bytes.

**Limits:** These measurements use the extracted source and the movie decoder profile. The size limit is sufficient for this helper. Other limits and source shapes can change inlining and allocation.

## Relocations and storage

### 2026-10-10 — Literal-pool alignment is not a double-width literal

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

<!-- finding: 7da5058498e010c116ea3b94451964a4ad45d40f8b939e645ee9ecaede058e64 -->
### 2026-10-11 — Referenced literals can belong to another split object

**Applies to:** Compiler-local ProDG .rodata literals in text-only units whose original constants remain owned by a different split unit.

**Finding:** Follow undefined original relocation symbol names to unique .rodata definitions in the generated split inventory. Read the defining object's symbol size, bytes and data relocations; do not assume the original text object has its own .rodata section or search the entire binary for equal constants.

**Evidence:** fn_80018DA8 has seven original literal references owned by unknown/pre_main_00_1.o. The reviewed mapper correction changed KeyError '.rodata' into a fresh exact 216-byte comparison while retaining all registered matches and the original private/canonical DOL checksum. See research.md and build/GVJE08/harness/blockers/a6cb959d34cf66f4b93112d164f32162/verified.json in the VM.

**Limits:** Only referenced symbols with known addresses, zero addends, unique original owners, supported float/double widths and relocation-free exact contents are admitted. Alignment padding must be validated; missing or ambiguous mappings remain errors. Expected instruction operands are never copied or masked.

<!-- finding: 25ba47823d3d625c7ab19d49ded80626c3ab07fb3a9d67d2a9190df6c485fe9c -->
### 2026-11-01 — A grouped original rodata symbol can still provide a proven scalar literal prefix

**Applies to:** ProDG local literal relocation mapping when the original direct float load addresses the start of a symbol containing several constants.

**Finding:** A symbol larger than eight bytes does not make its first scalar unavailable: original and compiled direct lfs/lfd loads can prove an equal 4/8-byte access width. The mapper now supports the zero-addend prefix only, retaining exact literal content, bounds, relocation freedom and unique-address checks. Literal call arguments may also schedule differently from a shared local float temporary.

**Evidence:** game/debug_text_format_queue.fn_800C3194: direct 1.0f call arguments and the proven four-byte prefix at lbl_80200788 recovered all 256 bytes. Seven regression checks preserve rejection of pointer/mixed-width accesses, relocated prefixes, ambiguous values and interior addends. Independently reviewed and verified against the full original DOL; research/blockers/singleton-pass-20261031.md.

**Limits:** Only an evidenced directly referenced symbol prefix is supported. No interior pool scans, inferred mutable values, expected operand copying, mismatch masks or relaxed ambiguous matches. Ordinary exact byte and full DOL checks remain mandatory.

<!-- finding: b895810b446261938ac30a3210bf9abb8510640c55472e02bbf9d1839a2b1bcf -->
### 2026-11-02 — An aligned named aggregate can recover ProDG initializer-copy scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; local aggregate initialization with an early first-word stack store and verified immutable original tables.

**Finding:** Try a named original const table and an eight-byte-aligned local struct initializer when an equivalent builtin_memcpy delays the first stack store. In fn_80090270 the named Pair initializer reproduced the original copy without requiring compiler-local aggregate literal mapping.

**Evidence:** game/stage_actor_controllers_77_7d.fn_80090270 attempt 2: fresh named-table builtin_memcpy 0de2fbd18e9d42f1a2ca9c6771cfdf5c was 488 bytes / 16 differences, with stw r10,8(r1) delayed from +0x28 to +0x50. Structured permuter session named-table-schedule-b1186b5e found an aligned aggregate assignment; cleaned direct struct initializer 31aa158c8796484c80c5350e6682eb2a and promoted-source check matched all 488 bytes, SHA256 cc8d4d2b729fbf8e4d5ac03208c52cd98b6471192fce5cbe1fb6deb1854884ed. Evidence and source retained in scratch notes/experiments and the permuter session.

**Limits:** Measured on one function/profile. Eight-aligning the array while retaining builtin_memcpy still gave 16 differences (723a98d850b7469bb6d22a524165d601). Verify original table bytes, immutable storage and compatible tags/qualifiers; do not generalize alignment or alter mutable-table semantics. This avoids this function's aggregate-mapper dependency without fixing the mapper. Scratch and local promoted-source checks passed; harness review, integration and full DOL verification remain separate.

<!-- finding: 8ba4eb2eff3dd769519dc6413608630479c7efebe395cc890eef59d85f9c2481 -->
### 2026-11-02 — Consistent base-plus-offset accesses can recover codegen across split data aliases

**Applies to:** ProDG 3.9.3 -O3 game C; independently named split symbols proven to address fields of one original base record, with a stubborn folded address instruction.

**Finding:** Try expressing proven field aliases through the same base object across the whole function, together with the original action-selection control flow. In fn_80101988, a nested action ladder and replacing held-input lbl_8026E954[0] accesses with lbl_8026E940[5] retained the initial lis/addi/lwz sequence. The separate pressed-input alias remained unchanged. Pointer-scope changes alone had not recovered it.

**Evidence:** game/player_actions_front.fn_80101988 dedicated pass 3: baseline 4ff5587a18eb4d2b838ac11d8d832319 was 676/680 bytes with initial addi folded away. Structured search nested-selection-pass3-352bcfcf/run 20261102T032836-94c94e reached score zero after three candidates. Clean ordinary receipt f64c0898dbc34707933ef52d8f22c48e and fresh promoted-source check matched all 680 bytes, SHA256 a75260d71806c35f2f5ba6ac98c3355224d6a7f7aae643670e8e4f9245582022. symbols.txt and original load offsets establish 0x8026E940+20=0x8026E954. Generator, sources, run records and exact receipt are preserved under scratch/game/player_actions_front/fn_80101988/permuter-pass3/ and the attempt archive.

**Limits:** One function/profile; the final alias and control-flow changes were tested together, so their individual necessity is not established. Prove actual addresses, widths and compatible declarations before sharing a base; symbol proximity alone is insufficient. This does not authorize symbol-layout edits, instruction masks or compiler changes. Scratch and local promoted checks passed; harness review, integration and full DOL verification remain separate.

<!-- finding: 3fdf37dcb5f32d7952e0bb96c7adfed1a85403ff12bc69e72a78995b1b3b57ec -->
### 2026-11-05 — Typed external struct arrays can recover aggregate initializer scheduling

**Applies to:** ProDG 3.9.3 -O3 game C; local struct copies from verified immutable original tables, with only aggregate-load/store scheduling differences.

**Finding:** Try declaring each original table as an extern const struct T symbol[] and initializing the local with symbol[0], instead of casting an extern unsigned-char table to const struct T*. In two stage-event functions this changed copy scheduling to the original without extra local alignment, compiler-local aggregate literals, or relocation changes. This refines the earlier aligned-named-aggregate finding: the declared source aggregate type itself can matter.

**Evidence:** game/stage_actor_environment_events dedicated pass1: fn_801556C4 cast-from-byte-table recheck a96bd7cfd76041678022e563cfc21e2e had24 differences at684 bytes; eight-byte local alignment retained24 and six-byte local literals still failed the mapper. Typed ShortTable arrays produced exact receipt44f56185edd644df9040b4f835e77b68. fn_8015D9C4 cast initializer edb864e869224be8a86ce50b9cee4536 had20 differences at432 bytes; local alignment retained20, and typed Position arrays produced exact receipt dbf75eea348b48b3b78b23da52d7d9be. Both ordinary scratch and private promoted-source checks MATCH. Sources and notes are in the per-function scratch archives.

**Limits:** Measured for relocation-free six-byte short tables and twelve-byte float-vector tables only. Verify original symbol payloads, array extent, alignment and immutable storage, and preserve compatible tags and qualifiers. This avoids these candidates' local-literal mapping dependency; it does not extend mapper support or authorize alternate data addresses. Independent review, integration and full DOL verification remain with the harness.

<!-- finding: 526241712d3f7d4cf299adfed592c65899d1d498d563e8ed699acf00f79ec800 -->
### 2026-11-07 — Use supported zero-length trailing members for evidenced variable storage with old ProDG

**Applies to:** ProDG 3.9.3 -O3 game C; reconstructed record prefixes ending in indexed storage whose extent is supplied by the original backing allocation.

**Finding:** A one-element array is not an accurate bound for a mask indexed past its first word. For a final member only, ProDG accepts the GNU zero-length form member[0] and preserves the original offset/codegen; the C99 flexible member[] syntax is rejected by this compiler. Preserve the evidenced prefix and use the extension only for storage that actually continues beyond it.

**Evidence:** Saved-work recovery 2026-11-07 repaired rejected fn_801A6D74 (288 bytes), whose linked-instance mask indexes words at actor+0x17C, and fn_8018B024 (348 bytes), whose condition mask indexes words at context+0xAF0. Changing only the final one-element member to a zero-length member retained exact bytes. Fresh private and canonical replacement checks and the combined native DOL verified SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. See research/recovery/2026-11-07-saved-matches.json, scratch/recovery-2026-11-07/review-repairs-checks.json and combined-review.json.

**Limits:** Two measured records/profile only. This GNU extension does not allocate backing memory or prove an arbitrary index is valid. Establish the original offset, backing storage and runtime bounds separately. Keep it last; do not use this to justify undersized standalone objects, change sizeof-dependent allocations, or silence a real out-of-bounds access. Compiler pins, exact relocation/byte checks and independent review remain required.

<!-- finding: 4ca6351b41784aa56fd26780f9daea27ccb67c0caf2f1dd1f0ff1f21a6ae3683 -->
### 2026-11-07 — A C alias can bind ProDG-synthesized memset without changing the symbol map

**Applies to:** ProDG 3.9.3 -O3 C aggregate zero initializers that emit standard memset libcalls while the audited original implementation has the canonical name memset_like.

**Finding:** Keep the ordinary zero initializer when explicit fill calls change prologue/pointer lifetimes. The declaration extern void *memset(void *, int, unsigned int) __attribute__((alias("memset_like"))); binds the synthesized calls to the existing symbol without emitting instructions. An asm-name declaration alone did not rename these synthesized calls in this compiler. This is a source-level symbol binding, not an oracle or canonical alias-map change.

**Evidence:** game/scripted_entity_layout.fn_801AF594: two float[3]={0} locals reproduce the original prologue. The initial implicit-call experiment 5c16355d28ec40c2876dc3a70f2e4ee7 failed on unresolved memset despite an asm-name declaration. Final ordinary experiment 50ef25b675ee455196ad401f0ad5c689 matches all 3352 linked bytes, SHA256 31577f1e0c9714608009b30f66ff341a2f18977562ac01545c088aa05b078575. Relocations at +0x40/+0x58 name memset_like, independently inspected at 0x801B8A6C. Durable C/header, compact relocation/byte receipt and callee evidence: research/regions/game_scripted_entity_layout-e90d3e14/report.md, probes/ and proof.json.

**Limits:** Measured with this ProDG C compiler, not other GCC/CodeWarrior releases or arbitrary libcalls. Establish the actual callee semantics and ABI before binding a standard name; name similarity is insufficient. The alias alone did not solve the whole function: typed table copies and statement-scope scheduling also mattered. Every caller still requires exact relocated-byte checks; this research did not promote C or perform a full DOL build.

<!-- finding: 673d9ec65ef2fe0964da87d7b6e8c7acb9bee26552867237a65ef98a87ccd9f4 -->
### 2026-11-17 — Ordinary checks now validate local SDK jump tables exactly

**Applies to:** MWCC dolphin-sdk profile; compiler-local .data arrays of ADDR32 relocations into the assigned function.

**Finding:** The checker now resolves a local table by comparing its complete relocated target sequence against uniquely addressed original tables referenced by the function. Recheck preserved jump-table candidates before spending more matching effort. Original table storage is reused; no expected instruction bytes are copied or masked.

**Evidence:** research/recovery/sdk-jump-tables-2026-11-16.md: nine of seventeen preserved candidates pass fresh ordinary checks, including fn_801EE4AC (2120 bytes and 59 table entries). Full DOL build/diff passed with 4949 existing replacements; 14 relocation tests passed.

**Limits:** Same-object original tables only, identical function extent, one ADDR32 relocation per table slot, all targets within the function, and unique exact mapping. Different-size candidates, external ownership, static BSS and small-data pools remain separate problems. Fresh promoted checks, independent review and final DOL validation are still required for integration.

<!-- finding: e050b683d3a3199fab125e991ecc700315837943b8c5d7d655ef02ac644fa993 -->
### 2026-11-17 — Compiler-local small-data constants can reuse evidenced original literal addresses

**Applies to:** GVJE08 replacement checks, especially CodeWarrior GC/1.2.5n Dolphin SDK candidates with local @N constants in .sdata or .sdata2.

**Finding:** The ordinary relocation mapper now treats .rodata, .sdata and .sdata2 as eligible constant pools, including uniquely owned original literals in other split objects. SDAREL16/SDA21 direct lfs/lfd loads establish widths. Recheck preserved candidates before changing their source. Section and offset form the mapping key; original references must also evidence the compiled addressing mode, so absolute and SDA accesses do not introduce false ambiguity between equal constants. This game uses r13 for the measured .sdata2 references: fn_801EDFE4 loads lbl_80339BD8 with c82da578 relative to SDA_BASE 0x8033F660; section name alone does not justify changing to r2.

**Evidence:** research/recovery/sdk-small-data-2026-11-16.md records 16 saved candidate rechecks, seven byte-exact recoveries (4356 bytes), independent reviews, canonical checks and a full DOL matching SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Twenty regression tests cover relocation offsets, cross-section ownership, ambiguity, data relocations and grouped literal widths.

**Limits:** Only relocation-free 4/8-byte constants with exact contents and one evidenced original address are mapped. Padding remains checked; there is no instruction masking or expected-operand substitution. Nine checked candidates still differ in actual code generation and remain unpromoted. String pools, mutable static storage, other games and alternate SDA-base ABIs require separate evidence.

<!-- finding: 7e9dcc7679b30b52dcefd6c5b93e0f7561c2d75c958f26283b4f3e538e419502 -->
### 2026-11-20 — Recheck MWCC relocation-free data string pools with current tools

**Applies to:** GC/1.2.5n dolphin-sdk candidates with synthetic ...data.0 relocations and an identical function extent.

**Finding:** The current map_local_jump_tables fallback also admits a complete relocation-free .data pool when its bytes occur exactly once in the original same-object .data and the function references the owning original symbol at that pool start. Old string-pool failures can therefore be stale. This supplements the 2026-11-17 jump-table entry; it is not a general string remapper.

**Evidence:** dolphin/os_exi.debug_panic dedicated attempt4: recovered donor-literal candidate 66692df9ae5745ba9fbbec18212fae20 passes ordinary MATCH300 and private promoted-source MATCH300; all118 private unit replacements pass. current-pool-evidence.json verifies92 local bytes, zero data relocations, one exact occurrence at original .data+4720. Earlier restored extern-block candidate was304/300 and differed; the recovered literal C was necessary.

**Limits:** Same-object, complete-pool, unique-start and equal-function-size checks remain mandatory. Pools containing relocations, interior references, ambiguous contents and mutable BSS are not covered. No mapper, compiler, canonical source or expected instruction bytes changed in this pass. Independent review, integration and full-DOL verification remain harness-owned.

## Game structures

<!-- finding: 56d9d0baeef8d044e44bd9208e7c146818b6c66bbc00f09e6d2cf5d271c49f7f -->
### 2026-10-17 — The difficulty menu directly identifies game context byte +0xF1

**Applies to:** GVJE08 event/spawn interpretation using the context pointer at 0x803381B0; independent of compiler matching.

**Finding:** Treat context byte +0xF1 as the difficulty setting rather than an anonymous mode: the handler that displays SELECT DIFFICULTY stores event selection byte +0x92 plus one into that field on confirmation. The common spawn-condition processor branches on this same byte.

**Evidence:** fn_80186AE0 references SELECT DIFFICULTY at 0x8020CB08 through PCs 0x801871C8/0x801871E0. Confirmation PCs 0x80187314..0x80187320 load selection, add one and stb to context+0xF1. fn_8018D1FC at 0x8018D3A4..0x8018D3D8 groups values 1, 2/3 and 0 with condition masks 0x4000, 0x8000 and 0x2000. Original-DOL-checked instructions, complete call/table map and limits: research/regions/unknown_game_or_lib_1_2_0-49a11a06/report.md (difficulty field relationship); generator identification.py.

**Limits:** This identifies the byte responsibility in GVJE08, not original declarations, signedness or all enum labels. The literal @-RATED glyph placeholders do not establish rendered difficulty names. Existing value 0 bypasses a selection path; its complete semantics remain unresolved. Do not transplant this identity to unrelated +0xF1 layouts or change types/compiler/symbols without separate evidence and review.

<!-- finding: 4e98dc3efdd044114d6883c38d23139e5d41d6773119393f8a74d9610886a158 -->
### 2026-10-17 — Character selection identifies game context +0x160 codes

**Applies to:** GVJE08 game-context pointer 0x803381B0; scene/voice/variant interpretation, independent of compiler matching.

**Finding:** The title character selector establishes context byte +0x160 as a character-selection code: JOE=0, SILVIA=6, ALASTOR=8, BLUE=7. The same branches also write +0x15D. Use this direct UI/store relationship when interpreting the earlier scene helpers that branch on 0/6/7/8; their prior generic variant label can now be refined.

**Evidence:** fn_801A0E98 loads labels at 0x8020DA18/1C/24/2C through PCs 0x801A0F64/0FB8/1004/1054 into menu records +0x12C/168/1A4/1E0. Selection +5 is loaded at 0x801A2034 and compared at 0x801A2048/20E4/217C/2210. Code 0 is stored at 0x801A20DC; constants 6/8/7 at 0x801A2174/2208/22A0 reach the shared +0x160 store at 0x801A22AC. All scoped instructions checked against original DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Durable report and reproducible instruction chain: research/regions/unknown_game_or_lib_1_2_2-32940c5c/report.md and evidence.py (artifacts/character-selection.json).

**Limits:** This recovers four observed menu codes, not a complete enum, original type/name, every transformation/costume value, or the exact role of the parallel +0x15D byte. SUPER has a separate flag path. Keep the literal BLUE spelling; do not infer additional asset/character names or identify an unrelated actor/object +0x160 field by offset alone. This does not authorize canonical renames, type edits, splits or compiler changes.

<!-- finding: d6d33c43dce81d1575d671c5555d030ab66c40ac6b4f1b657e0c3ba47b49d087 -->
### 2026-10-25 — Labeled allocations identify game-context work-pool pointers

**Applies to:** GVJE08 game-context interpretation through the pointer at 0x803381B0; identification evidence independent of compiler matching.

**Finding:** Use fn_800DA094 allocation arguments and returned-pointer stores to anchor pool identities: context +0x00/04/08/0C/10/14/18/1C/20/24/28/2C/30 are labeled MU/EM/OM/SCR/ESP/PRIM/LIGHT/COLLISION/SCE/PARTS/MODEL/MEMORY/ETASK_WORK. +0x9C and +0xA0 share TEXOBJ_SCR. In particular, the 0x120-stride pool at +0x30 is ETASK_WORK, while OM_WORK is +0x08; shared state-byte offsets do not identify a pool.

**Evidence:** Original-DOL-checked fn_800DA094 pairs fourteen strings at 0x80201734..0x802017C8 with fifteen allocations. ETASK label formed at 0x800DA2A4, allocation at 0x800DA2B0, returned pointer stored to context+0x30 at 0x800DA2BC. Stores at 0x800DA120 and 0x800DA164 establish 0x1200 bytes and 16 records, agreeing with fn_800D5FC4 stride 0x120. DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Durable generator/report: research/regions/unknown_pre_main_07-cd8a8618/evidence.py (pool-labels.json) and report.md, named work buffers.

**Limits:** These are recovered allocation tags and pointer fields, not original type declarations, acronym expansions, complete buffer lifetimes, original source-file boundaries or compiler proof for every consumer. Do not infer an unrelated record identity from a shared offset. No source, symbol, split or compiler changes are authorized by this finding.

## Tooling and promotion

### 2026-10-10 — Scratch type context must remain compatible after promotion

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

<!-- finding: c335438a87ce55c015bb315e7f7187755aab3defb6366ce7722de6c8af6a0ae1 -->
### 2026-10-29 — Keep ProDG assembler installations at short physical paths

**Applies to:** ProDG 3.9.3 -O3 under wibo 1.0.0 on the native Fedora x86-64 runner

**Finding:** NgcAs.exe can segfault before assembly when its physical executable path is long. ngccc may still exit zero, leaving no object. The same binary runs at a short physical path; changing only the working directory does not repair it. Give each job a private short compiler directory and link it into the workspace, rather than sharing mutable compiler configuration.

**Evidence:** Identical NgcAs SHA-256 83978d5025899b39a6d532a6e54cb79fcb80838fab756130f8529b29e6048679 crashed under the deep job installation but ran under /state/cache. Ordinary fn_8014419C and fn_8006667C checks then matched 260 and 268 bytes. See research/runners/desktop-runtime-2026-10-29.md.

**Limits:** This is a runtime path failure, not evidence for changing compiler version, optimization, relocation rules, or C codegen. A valid object and fresh full-byte comparisons are still required. Other preserved candidates compiled but remained DIFF. The shared cache stays immutable; compiler configs remain private per job.

<!-- finding: 55dbe6b1508259ed696b3fb0cc15100d1eac0bda50a3b8efcb39d6ba138ef35e -->
### 2026-11-08 — MWCC SDA21 relocations address the low halfword; shorten Wibo output paths

**Applies to:** MWCC GC/1.2.5n SDK compilation and the shared replacement relocation materializer.

**Finding:** GNU SDA21 offsets can name the instruction start, while MWCC emits instruction+2. Normalize only these two supported alignments before reading and patching the containing instruction, validate signed SDA displacement, and preserve the following instruction. Long absolute MWCC output paths can abort Wibo in FormatMessageA; compile into a unique short relative build filename and move the completed object. Keep input paths and flags unchanged.

**Evidence:** Batch 9aa7612b649a4bada5ec9cdd2a6a1132 integrated 11 functions. All 18 remaining tooling-affected preserved candidates freshly MATCH after these fixes; receipts in scratch/sdk-batch-30-rechecks.json. Native full build reproduces DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. Regression tests cover both offset conventions, instruction preservation, invalid offsets/displacements, and temporary-output cleanup.

**Limits:** A fresh scratch match is not integration. Preserved candidates still require promoted-source checking, independent ABI/source review, coordinator integration, and final DOL verification. Assembly-only exception stubs remain outside ordinary C matching.

## New findings
