# Runtime factory admission

The old `runtime/msl` label covered mixed game, SN debug monitor, fdlibm-like math,
Newlib-like C runtime, and Dolphin startup code. The reviewed
[region report](../../regions/runtime_msl-2b04b425/report.md) supplies the ownership
boundaries, per-function annotations, ABI warnings and source-family hypotheses.
It does not establish that these are all Metrowerks MSL.

`python3 -m harness.runtime_factory --apply` applies those five text boundaries,
retains existing data ownership and symbols, creates ordinary C candidates,
checks the original full DOL, and synchronizes the ordinary factory queue.
It neither launches matching agents nor promotes any C. The admission receipt
records individual inclusions and exclusions. Repeating a completed admission
prints its receipt without duplicating tasks.

## Compiler policy

- Actor presentation helpers: existing ProDG 3.9.3 `-c -O3` game profile. The
  research preserved an exact 116-byte diagnostic for `func_801B02C4`.
- SN runtime C: ProDG 3.9.3 `-c -O3` as an explicit initial matching hypothesis,
  **not a proven historical version**. Bounded copysign/reversal probes across
  3.5/3.7/3.9.3 reproduced their sizes but not their bytes; none proves a version.
  The [archive comparison](../../compiler-probes/release-identification/README.md#prodg-game-code-and-runtime)
  now identifies 19 retail routines in the ProDG 3.9.3 runtime libraries.
  Do normal source reconstruction first. Repeated systematic codegen mismatch
  should trigger compiler investigation; never mask instruction differences.
- Dolphin processor/OS startup C: the established `dolphin-sdk` MWCC profile.
  Individual matches are still required; donor assembly does not prove a C profile.

All admitted functions use normal fresh scratch checks, independent ABI/source
review, promoted-source checks, integration and final original-DOL verification.
These are available to ordinary batches, without requiring donor matches first.

Hardware/paired instructions, raw executable words and unpreserved nonvolatile
register usage are excluded from ordinary C admission. In particular the monitor
has fixed-r31 entry conventions, fault handlers and self-patching veneers; do
not infer a normal C ABI from semantic resemblance. Its remaining ordinary
functions can use the normal pipeline. The exclusions remain visible in
`admission.json` and original assembly remains intact in the split objects.


## Assembly-only admission correction

The first admission filter was too broad: instruction filtering alone admitted
runtime-patched branch/return slots at `0x801B26A0..0x801B2700` and ABI-support
entries at `0x801B3124..0x801B3284`. The report explicitly distinguishes these
from ordinary C. `harness/runtime_policy.py` now excludes both intervals from
new discovery and integration. Existing tasks retain their history but use an
unclassified compiler and cannot be dispatched by normal batches. Placeholder
C replacements are removed in favor of the original split assembly; all saved
experiments remain available. A four-byte equality is not ABI evidence.
