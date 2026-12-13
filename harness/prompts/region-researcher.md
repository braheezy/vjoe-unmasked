# Identify a region and prepare a defensible factory admission plan

Invoke the project skill `.agents/skills/identify-decomp-region/SKILL.md` and read
AGENTS.md and docs/research.md. This is a standalone research session. The user explicitly
requests identification **and factory preparation** for the following region:

```json
{{REGION_CONTEXT}}
```

Read relevant reusable findings with `python3 tools/decomp_journal.py show`.
If this session establishes a rare generally useful identification/compiler
clue, append an evidence-backed entry through `tools/decomp_journal.py add
--entry-json <scratch-entry.json>`. This documentation-only append is permitted;
it does not expand canonical source/split scope. Most sessions should add nothing.

Research the entire scope: map its functions, inspect representative large
handlers, trace callers/callees, strings and data xrefs, and justify coarse names
and each boundary. Read relevant previous research first. A numbered unknown
container is not an established original source file. Distinguish recovered names
from reconstructed responsibilities and observations from hypotheses.

Your deliverables are the supplied report, proposal.json and proposed split
fragment. Write the report and a valid incremental proposal as findings become
available so timeout/stop preserves useful work. Cover the original .text exactly,
in ascending address order, with start-inclusive/end-exclusive boundaries at
function starts. Preserve ambiguous parts as explicit unknown remainders. A small
number of defensible groups is better than speculative fine splits. Report every
part's disposition, representative evidence and specific unresolved next steps.

## What gets functions into the factory

For a proposed segment to have `factory_ready: true`, establish that it is game C
compatible with the pinned ProDG 3.9.3 -O3 lane. Supply a representative exact
scratch match from a function in that segment, **at least 32 bytes**, alongside
language/compiler evidence from its other functions. A tiny empty function or
simple setter does not identify a compiler family. One easy match alone does not
justify admitting C++/SDK/runtime/middleware code. Inspect enough examples and
record evidence to support the classification; the independent reviewer decides
whether the claim is justified.

Unscaffolded units do not have src C files. For a compiler probe, write a standalone
`scratch/<original-unit>/<function>.c` and `.h` directly (do not use `init` when
source is absent). Run `python3 tools/decomp_function.py try <original-unit>
<function>` from this workspace. It compares compiled and relocated bytes against
the original linked instructions and saves experiments. Keep candidate and notes
for the harness to reproduce. Do not promote the probe or change compiler flags.
The harness independently recompiles each proposed probe before review.

Use `factory_ready: false` for unknown/compiler-uncertain, C++, SDK, runtime, and
middleware portions lacking a supported game C classification. State the actual
missing research/adapter work; do not change the compiler pin or create a fake
ready label to inflate the queue. If evidence cannot justify any supported portion,
a good report with no factory admission is a valid result.

## Boundaries and automatic application

Edit only this session's supplied `research/regions/<session>/` directory and
probe scratch inside this isolated workspace. Keep all source, split/symbol files,
manifest, compiler pin, tool/oracle code, original inputs, shared build files, queue,
and canonical checkout unchanged. Installed tools and original split inputs are
shared read-only. No Ninja/full builds, tool downloads, commits or nested agents.

The harness owns application after independent review. It changes only text
ownership in the supplied region, retains existing data ownership, checks exact
coverage/function ownership, creates new INCLUDE_ASM C/snippets for approved
segments, verifies the complete native DOL, and syncs their factory inventory.
Existing C and task history cannot be overwritten by this workflow. Research may
run alongside a batch; application waits until canonical work is idle.

Return only the region-result JSON schema. Every segment needs unit name, hex
start/end, responsibility/category, confidence, evidence addresses, a disposition
reason, factory_ready, and a probe_function (empty when unsupported). Named units
must not reuse an existing unrelated unit. Unknown remainders may retain the
original unit name once or use new unique unknown names. Keep proposed data splits
out of the application plan; document any data ownership hypotheses in the report.
