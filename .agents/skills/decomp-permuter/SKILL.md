---
name: decomp-permuter
description: Run bounded local decomp-permuter searches on a stubborn Viewtiful Joe C candidate, set up its pinned compiler and original target, formulate structured source variations, and interpret saved scores and exact byte comparisons.
---

# Permute a stubborn function

Use the upstream C permuter as a tool during a focused decompilation session.
Choose source hypotheses, let local compilation explore their combinations,
then inspect improvements and refine the experiment. It is especially useful
when the candidate has the right behavior and most instructions but differs
in registers, temporary lifetimes, or source shape. Compiler, type, relocation,
or missing-information errors need investigation before spending search time.

Read project `AGENTS.md`, relevant `docs/research.md`, the original assembly, and
the preserved candidate/experiment notes. Use the compiler pinned in
the unit's profile in `config/GVJE08/compiler.json`. The helper supports both
ProDG game C and explicitly assigned CodeWarrior SDK C. No factory scheduling, shared blocker mutation,
compiler switching, or canonical promotion is part of this skill.

## Prepare a session

Execute in the assigned worker's VM worktree so its restored scratch, helper
declarations, and compiler configuration are used. On the host, dispatch with
`python3 tools/vm.py exec -- ...`; source paths printed by the helper are guest
paths. A canonical invocation is appropriate for a separate investigation.

```sh
python3 tools/permute_function.py setup redhot/movie fn_800E7168
# Or supply a single-function candidate / the canonical unit's C file:
python3 tools/permute_function.py setup redhot/movie fn_800E7168 --source scratch/redhot/movie/fn_800E7168.c --label arg-saves
```

Use the session directory returned by setup as `SESSION` in the commands below.
Setup installs upstream decomp-permuter and isolated Python dependencies once
under guest-local `build/tools/`, retaining its Git revision. Missing `cpp` and
PowerPC objdump packages are installed with the VM's passwordless sudo. It
preprocesses the candidate into `base.c`, snapshots `original-base.c`, copies
the original split object, and creates `target.o`, `compile.sh`, `settings.toml`,
and metadata. Inputs and permutation output live on the VM build disk.

`--source` defaults to restored scratch C. If no candidate exists, recover or
develop one first. Do not initialize over saved scratch. The helper extracts a
single function from `src/<unit>.c`; other supplied files should contain just the
assigned function and needed context. Do not include other function bodies.

## Establish the baseline, then search

```sh
python3 tools/permute_function.py check "$SESSION"
python3 tools/permute_function.py run "$SESSION" --debug --seconds 30 --hypothesis 'baseline scorer calibration'
```

`check` compiles without PERM macros and compares all materialized instruction
bytes with the original assembly. DIFF exits 1 and reports sizes, mismatched
bytes, hashes, and the first differing offsets. Run debug before adding macros
to see whether the scorer and compiler work. An already exact candidate needs
ordinary review/promotion, not more permutation search.

Edit **session `base.c`**, preserving the original candidate. Record a concrete
hypothesis and predicted instruction effect. Useful upstream macros:

```c
PERM_GENERAL(value = x;, value = (unsigned int)x;)
PERM_LINESWAP(
    a = first;
    b = second;
)
PERM_RANDOMIZE(
    /* Limit mutations to the troublesome setup block. */
    a = first;
    b = second;
)
```

- `PERM_GENERAL` enumerates source alternatives; combine several to explore
  interacting choices such as signedness and temporary lifetimes.
- `PERM_LINESWAP` enumerates statement order. Only permute statements whose
  semantics permit reordering; aliasing and volatile accesses matter.
- Multi-choice macros disable automatic randomization unless a region uses
  `PERM_RANDOMIZE`. With no macros, upstream randomizes the function.
- `PERM_IGNORE` can protect necessary compiler extensions from the C parser.
- Tune `[weight_overrides]` in `settings.toml` to emphasize useful mutations.
  Setup uses GCC mutation weights for ProDG's GCC lineage and `mwcc` weights
  for CodeWarrior. These are starting hypotheses, not evidence that a mutation
  will help.

```sh
python3 tools/permute_function.py run "$SESSION" --seconds 60 --jobs 1 --hypothesis 'unsigned bytecount with shorter temporary lifetime'
python3 tools/permute_function.py report "$SESSION"
```

Each run snapshots the edited base and settings, hypothesis, revision, seed
when provided, log, duration, and outputs. Use `--seed` for upstream replay of a
particular candidate; it is not a general whole-run deterministic seed.
One search per session is allowed. Default to one compiler process during a
factory batch; increase `--jobs` only within the VM's available CPU allowance.
The helper bounds elapsed time and terminates the entire search process group
on timeout/interruption, saving completed results.

## Interpret and iterate

`report` returns the best saved sources and instruction diffs plus the last five
run records. Read the selected `diff.txt`, `source.c`, and `run.log`; use timings
and iteration/error counts to distinguish slow compilation, invalid mutations,
and actual stagnation. Lower upstream scores are better. Scores from edited
targets/settings are not interchangeable. The scorer includes stack and branch
differences here, but a zero score still does not establish exact bytes.

```sh
python3 tools/permute_function.py check "$SESSION" --source /absolute/path/to/output-N-M/source.c
```

This saves `last-check.json` with exact-byte evidence. It rejects unresolved or
ambiguous relocations instead of masking them. Both search compilation and
exact checking use project relocation materialization, including local rodata;
the permuter scores one-function ELF objects containing those resolved bytes.

Inspect whether an improvement is sensible C. An incidental score reduction can
identify a useful source region even when the generated code should be discarded.
For another round, copy a chosen emitted source into `base.c`, or revise the
original hypothesis; previous runs remain intact. Bound the number of rounds
by measured progress and the assigned session budget. If repeated searches
stall, preserve the best candidate and state the next specific investigation.

## Return to ordinary decompilation

Transfer a chosen candidate and necessary declarations into the assigned scratch
C/header, preserving compiler metadata and experiment notes. Re-run
`tools/decomp_function.py try` in that workspace before reporting MATCH or
promoting. Save the session path, useful run/receipt paths, hypothesis, source
changes, and measured result in scratch notes/resume metadata so another agent
can continue. The existing reviewer and coordinator retain final approval,
canonical byte checking, and full DOL verification.

Upstream details for advanced experiments:
[macros and scoring](https://github.com/simonlindholm/decomp-permuter#usage),
[mutation passes](https://github.com/simonlindholm/decomp-permuter/blob/main/default_weights.toml).
