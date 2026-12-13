# Matching and source maintenance

Use the [compiler evidence](../research.md) and the [journal](../DECOMP_JOURNAL.md)
before changing source. The original assembly and the pinned compiler settings
remain authoritative. For local changes, work from the current source and
compare one named replacement before checking its unit.

~~~sh
task replacement-bytes UNIT=runtime/scalar_math FUNC=func_801B698C
task replacement-bytes UNIT=runtime/scalar_math
task vm-build
~~~

Factory attempts use the private scratch and review paths described in
[factory operations](factory/operations.md). Snapshot an existing candidate
before changing it. Keep the caller ABI, license notices and symbol identities.
A source improvement must pass the same comparisons as a new match.

## Shared Decomp Journal

Read [DECOMP_JOURNAL.md](../DECOMP_JOURNAL.md) for reusable codegen tricks, ABI
findings, and tooling traps before planning matching, dedicated, blocker, or
region work. The compiler pin and original assembly remain authoritative.
From a VM worktree, `python3 tools/decomp_journal.py show` reads the latest
canonical journal rather than its potentially stale checkout snapshot.

Add only rare, reusable findings with concrete evidence, applicability and
limits. Most sessions should add nothing. Follow the journal's entry format;
keep detailed attempt logs in scratch. Append using
`python3 tools/decomp_journal.py add --entry-json scratch/<unit>/<function>.journal.json`.
The helper writes directly to the primary journal under a lock, so discoveries
survive source-only integration and worktree cleanup. This documentation-only
append is explicitly permitted alongside an assigned function's normal scope;
it does not permit other canonical edits or changing a match/review decision.

## Region Identification

Use the project skill `$identify-decomp-region` at
`.agents/skills/identify-decomp-region/SKILL.md` for a deep standalone session
that determines an evidenced coarse division and useful names for a specified
portion. It writes a durable report and split proposal under `research/regions/`.
This research runs independently of the function-matching factory. Applying
splits when requested includes preserving existing function history and a
passing full native DOL comparison.
