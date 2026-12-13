Import existing Dolphin SDK C from MKDD and Wind Waker into the isolated workspace using this context:

{{CONTEXT}}

This session shares one time budget across the shortlist. Do the cheap wins first.
Inspect any previous_sessions result relevant to these targets and reuse its
preserved scratch/type findings. Avoid repeating experiments already ruled out.
The compiler-only scan has freshly compiled this exact local source snapshot.
`exact` describes the compiled donor function before adapting it to our standalone
replacement path. Other candidates have equal instruction shapes but UNVERIFIED
relocations; neither class is permission to promote without the ordinary check.

Each candidate names its donor and donor_root. Try its exact preferred source first;
its alternatives describe the same target from the other project. Inspect both
when the preferred form loses its match during extraction. Keep each import tied
to the donor/source/name actually used. Do not combine conflicting identities.
Snapshots have no donor .git directory; use their manifest hashes for provenance,
not the parent repository discovered by git commands inside the snapshot.
Known wrappers around handwritten assembly helpers are excluded by discovery;
inspect transitive inline helpers too. Preserve pure-C inline helper behavior when
isolating a function; losing that context is not evidence of a different SDK.

1. Read AGENTS.md and docs/DECOMP_JOURNAL.md. Inspect donor source, its declarations and
   headers, LICENSE, and each candidate's original assembly. Only actual C bodies
   qualify. Do not import handwritten asm, byte arrays, instruction encodings or
   generic stubs on byte equality alone. Record the upstream function and file
   accurately; a generic matching instruction sequence alone does not establish
   identity. Keep original task names in your patch. After review, the coordinator
   applies supported SDK names to the symbol map, sources and task records together.
2. Work only on shortlisted targets. Their INCLUDE_ASM stubs and original snippets
   have already been prepared in this PRIVATE workspace. Initialize scratch using
   tools/decomp_function.py init UNIT FUNCTION. Bring in the existing donor C,
   necessary types/declarations and provenance comments. Use the assigned compiler
   settings. Remove donor `static` on the standalone replacement definition so
   the compiler emits it, and retain its original SDK name in a provenance comment.
   Our standalone extractor carries C declarations, not arbitrary SDK includes or
   preprocessor macros. Expand needed constants from the donor headers and use
   minimal declarations in scratch context; check the promoted unit as well.
   Adapt original symbol references using evidence from the scan and
   existing symbols; preserve the function's actual ABI. Do not infer a global
   address just by copying a differing relocation immediate out of the target.
3. Run `python3 tools/decomp_function.py try UNIT FUNCTION`. On exact equality,
   run `python3 tools/decomp_function.py promote UNIT FUNCTION`. Share correct
   declarations across the group. Recheck the affected whole unit with
   `python3 tools/check_replacement_bytes.py --unit UNIT` after promotions.
4. Stop spending time on a function when it requires substantial codegen search,
   unknown globals/types, compiler changes, or relocation-tool changes. Record it
   in `deferred`. Do not start a permuter or reconstruct unrelated assembly.
5. Only allowed_sources and config/GVJE08/functions.json may change outside
   scratch. The manifest may ADD only successful shortlisted replacements.
   Existing replacements and their bodies stay intact. Do not edit snippets,
   symbols, aliases, splits, compiler config, tools, harness or the donor snapshot.
   Canonical integration, concurrency, rollback and queue updates belong to the
   harness. Do not write Git or run another batch.
6. Write the structured result at the supplied result path incrementally after
   each verified promotion, then return it. Include only promoted exact functions
   in imports. Each needs donor (mkdd or tww), unit, function, source (donor-relative path), donor_name
   and a short adaptation explanation. Preserve notes/failed experiments in
   scratch so a later session can inspect them. The harness repeats byte checks,
   requests an independent batch review and verifies the full original DOL.
