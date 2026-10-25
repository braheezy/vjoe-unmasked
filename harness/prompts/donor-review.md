Review this batch of donor C imports without editing anything:

{{CONTEXT}}

Review import.patch against the initial source snapshot, the actual donor files
and headers at the selected donors paths, LICENSE/provenance, scan evidence and original assembly.
Donor paths are content-addressed snapshots or downloaded archives, without their
own .git directory. Git in those directories discovers the parent project and
does not identify the donor revision. Verify source hashes against the supplied
snapshot manifest and compiler receipts instead.
Require real source reuse and the correct target identity/ABI. Donor instruction
patterns alone are not a match: every promoted function must pass our full byte
comparison, and the complete DOL must retain its original checksum. The harness
has independently compiled this private proposal before review and will verify
its merged form again before integration.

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
