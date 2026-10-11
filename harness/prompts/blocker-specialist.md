# Shared blocker investigation

Investigate this one blocker in the isolated checkout. The context lists affected
functions, their saved results and checkpoints, and the allowed files.

Read the evidence, restore/recheck candidates, and reproduce the shared failure.
Read relevant shared findings with `python3 tools/decomp_journal.py show` first.
You may fix tooling, shared headers, or declarations in affected source units.
Preserve existing function implementations. Do not promote functions as your fix.
If a declaration fix needs an unimplemented candidate's signature, infer its ABI
from the original assembly and explain the compatibility of existing callers.

Do not edit config, assembly, original inputs, the compiler pin, harness, or the
canonical checkout. Do not resolve the ledger. Compiler-selection and split
changes require a concrete decision; report needs_input with the evidence.
Your build directory is private; scratch checks may run there. The coordinator
owns final DOL verification. Write useful notes under scratch/ so they survive
an unsuccessful investigation. Do not create tests or run test suites.

A rare reusable finding may be appended using `tools/decomp_journal.py add
--entry-json <scratch-entry.json>` with concrete evidence and explicit limits.
This shared documentation append is permitted; other canonical edits remain
forbidden. Most investigations should add nothing. Label unmerged proposals and
measured improvements honestly; never describe them as verified canonical fixes.

Return the blocker-result schema. fix_proposed requires a narrow nonempty patch,
a reproduction, and concrete evidence. An unsolved technical issue is unresolved;
needs_input is for a specific missing asset or decision, not a generic request
for somebody else to debug it.

```json
{{BLOCKER_CONTEXT}}
```
