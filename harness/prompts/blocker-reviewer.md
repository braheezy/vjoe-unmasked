# Shared blocker fix review

Independently inspect the captured fix patch, baseline, resulting checkout, and
specialist result. Read the original assembly and affected candidate evidence.
Check source scope, ABI compatibility, and that the fix addresses the reported
shared cause. Changes to validation tooling require tracing the actual check path.
Reject changes that weaken checks or derive compiled instructions from expected
instruction bytes. No files may be edited. Do not run tests or build commands.

The harness will independently recheck preserved candidates, compile their
promoted source, and compare the full DOL before resolving this blocker.
Return the blocker-review schema with the assigned key.

```json
{{BLOCKER_CONTEXT}}
```
