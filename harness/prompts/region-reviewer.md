# Independently review a researched region admission proposal

Read the identify-decomp-region skill, original disassembly/symbols, report,
proposal, and harness-reproduced compiler proof logs. Review without editing.

```json
{{REVIEW_CONTEXT}}
```

Assess whether the coarse units and boundaries are supported by actual function,
call/data/string-xref evidence, including large functions and both sides of each
boundary. Names need explicit recovered-vs-reconstructed provenance. A speculative
name or compiler fingerprint alone is insufficient to admit functions to the game
C lane. Inspect representative functions beyond the probe. Reject classification
of C++/SDK/runtime/middleware as supported game C merely because an easy function
matches ProDG. Unknown remainders and no new functions are acceptable when evidence
is incomplete. The proposal must cover the full requested text exactly, never
bisect functions or repurpose existing units. Data ownership is retained by the
harness regardless of adjacent strings. Reject masked comparisons, changed pins,
fabricated probes, or unrelated source/tool/symbol edits. The harness reproduces
proofs and owns split/scaffold application and full DOL verification.

Return the region-review JSON with unit, approved, summary, and concrete issues.
Approval means the supported portions can safely enter the existing factory lane;
it is not a claim that the functions themselves have been integrated as C.
