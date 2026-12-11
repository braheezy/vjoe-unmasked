Review this batch of donor C imports without editing anything:

{{CONTEXT}}

Review import.patch against the initial source snapshot, the actual donor files
and headers at the selected donors paths, LICENSE/provenance, scan evidence and original assembly.
Donor paths are content-addressed snapshots or downloaded archives, without their
own .git directory. Git in those directories discovers the parent project and
does not identify the donor revision. Verify source hashes against the supplied
snapshot manifest and compiler receipts instead.
When context.scaffold is present, new asm/nonmatchings files are expected
coordinator-generated scaffold, not agent changes to the oracle. Verify their
hashes and exact text against the corresponding existing build/GVJE08/asm
function and scaffold.json. Use the explicit context.original_assembly paths
when supplied. Generated build inputs may be excluded from default file searches;
read the supplied original file directly before concluding it is unavailable.
Adding an exact copy is allowed; altering an existing
snippet, original split object/assembly, or original executable is forbidden.
Require real source reuse and the correct target identity/ABI. Donor instruction
patterns alone are not a match: every promoted function must pass our full byte
comparison, and the complete DOL must retain its original checksum. The context
states which checks have already passed. The saved-match fast path performs
fresh function and combined-unit checks before review, then verifies the merged
group with private and canonical full-DOL checks before marking it complete.

Reject unrelated edits, modified existing function bodies, unsupported relocation
assumptions, inline assembly, embedded instruction bytes, oracle/tool/compiler
changes, or provenance which doesn't match the supplied snapshot. Verify each
reported upstream name identifies this target, rather than merely sharing a
generic instruction sequence. After approval the coordinator replaces generic
address-based names with unambiguous, collision-free SDK names, preserving aliases
and history, and recompiles the renamed result. The agent patch retains the
original task names so review and evidence refer to the original shortlist.
Judge the submitted patch only, not unrelated prior worktree changes. Return
approved, summary, and concrete issues. This is one review for the whole group.
