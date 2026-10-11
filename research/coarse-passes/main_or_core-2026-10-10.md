# Coarse pass: blocked `redhot/main_or_core` functions

Date: 2026-10-10. Scope: the eight blocked functions present at the start.
Compiler: unchanged ProDG 3.9.3, `-O3`.

## Matching result

Seven of eight functions reached exact equality with the current, unmasked byte
checker in one grouped pass. No dedicated matching agent sessions were launched.
The pass used 18 bounded scratch compiler experiments. The ordinary factory
reviewer and serial integrator handle the resulting source patches.

| Function | Original bytes | Result | Source change needed |
| --- | ---: | --- | --- |
| `fn_800E0C1C` | 36 | MATCH | Ordered volatile global reads/writes, including the byte flag; consistent qualifiers in the unit |
| `fn_800E1664` | 64 | MATCH | Reconstruct the three-call wrapper from original assembly |
| `fn_800E0D70` | 72 | MATCH | Reconstruct the state write and file-load call; original size argument is `0x600000` |
| `fn_800E06F8` | 76 | MATCH | Literal float arguments; compatible global `CoreEntry` tag and existing mixed float/int ABI |
| `fn_800E0744` | 80 | MATCH | Natural field/constant order in the 44-byte item layout |
| `title_data_load` | 84 | MATCH | Array-based data-symbol load and original state/file-load sequence |
| `fn_800E1384` | 92 | MATCH | Preserve the zero-valued state across calls; ordered volatile state stores |
| `fn_800E0E2C` | 80 | DIFF, 26 differing bytes | Named state layout improves the candidate; context register allocation and load/immediate/store scheduling remain |

The seven replacements cover 504 bytes. All 32 registered replacements in the
private `main_or_core` source snapshot passed exact checks, including the 25
existing replacements. A private full native relink and DOL comparison passed
with the seven added replacements. Promotion to the canonical checkout still
requires the normal per-function review and integration checks.

## Why this worked

The eight failures originated in legacy August attempts. Most attributed
nonmatches to a checker that relocated compiled instructions but compared them
with unresolved object instructions. The current checker reads the original
linked instruction bytes, and local literal relocation support already exists.
Those explanations were stale; no new compiler or checker fix was needed.
The old attempt records survived, but their C candidates/checkpoints did not.
Candidates were reconstructed from assembly and the saved experiment summaries.

Four reconstructions matched on the first check. Three more matched with small
ordering changes. `fn_800E0E2C` is a genuine source-shape problem and remains
blocked with modern evidence; another generic relocation investigation would
not help it.

This result supports a cheap grouped recheck/triage before dedicated sessions
for stale blocks. It does not establish the same success rate for newer blocks
that already have current checker receipts.

## Evidence and integration

The local VM workspace is recorded in
`build/GVJE08/harness/manual-passes/core-coarse-latest.txt`. It contains scratch
sources, all compiler experiments, `summary.json`, `stage.json`, and the passing
`private-build.log`. New attempt 4 checkpoints and results were archived for all
eight functions without deleting their earlier attempt histories.

The global declaration consistency fix travels with `fn_800E0C1C` first.
The remaining six exact source patches follow that integration. At publication, `fn_800E0C1C` passed independent review and integrated; the
other six matches were submitted to the running batch for normal review and
integration. Only `fn_800E0E2C` remains blocked. Source patches are reviewed and
integrated through the existing factory pipeline; no batch was stopped or replaced. The unmatched function's improved source and next experiment
are preserved for later focused work.
