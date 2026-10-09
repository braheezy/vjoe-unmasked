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
Inspect the assigned asm and the resulting source in the checkout. Approve
only when the patch is narrowly scoped and the worker evidence is sufficient;
an exact byte match is necessary but does not excuse unrelated source edits.
Fresh submissions are reviewed in the worker's saved checkout, which already
contains the proposed source. Other matching workers and canonical integration
may continue concurrently. The coordinator checks the merged source again
before registering it.
