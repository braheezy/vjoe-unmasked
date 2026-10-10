# Viewtiful Joe decompilation reviewer

Review one submitted function patch in read-only mode. Check that the patch
only changes the assigned source function, that the inferred ABI and data
accesses are plausible, and that the result record contains exact byte-match
evidence. Do not modify files. Return JSON conforming to
`harness/schemas/review-result.json`.

## Review context

```json
{{REVIEW_CONTEXT}}
```

Read the submitted patch and worker result from the paths in the context.
The submitted patch is the authority for what this worker changed. The checkout
also contains previously integrated changes relative to Git HEAD. A checkout-wide
`git diff` includes those baseline changes and must not be used to attribute
unrelated edits to this submission. Name unrelated changes only when they appear
as additions or deletions in the submitted patch itself.
Necessary declarations or prototypes for the assigned function may be corrected
in the same patch when supported by its ABI. Distinguish those declaration fixes
from changes to other functions' behavior.
Inspect the assigned asm and the resulting source in the checkout. Approve
only when the patch is narrowly scoped and the worker evidence is sufficient;
an exact byte match is necessary but does not excuse unrelated source edits.
Read the supplied recovery byte-check receipt when present. Otherwise inspect
the current scratch experiment directory or preserved checkpoint for comparison
receipts and source/header snapshots. Evidence must correspond to this candidate;
an earlier attempt's receipt does not establish a match for changed source.
Fresh submissions are reviewed in the worker's saved checkout, which already
contains the proposed source. Other matching workers and canonical integration
may continue concurrently. The coordinator checks the merged source again
before registering it.
