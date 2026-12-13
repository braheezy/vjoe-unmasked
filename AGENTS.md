# GVJE08 maintenance

This checkout reconstructs the GameCube release of Viewtiful Joe. All 5,652
sized functions are accounted for. The build uses 5,452 compiled replacements
and 200 [retained assembly decisions](docs/retained-assembly.md). The compiled
set includes C++, inline PowerPC and compiler-specific constraints.

## Before changing code

- Read [the research index](docs/research.md) before making compiler assumptions and
  [the shared journal](docs/DECOMP_JOURNAL.md) before matching or region work.
  Keep the profile selected in config/GVJE08/compiler.json for each function.
  Compiler changes need concrete evidence. Preserve exact comparison rules.
- Use [build verification](docs/building.md) and the [relink constraints](docs/architecture.md).
  Keep changes narrow. Check affected replacement bytes and run `task vm-build`.
  Preserve the original ISO, extracted files and assembly listings.
- Keep generated outputs, archives, private runner state and scratch files out
  of Git. Preserve research generators, reports, split proposals, sources and
  compact verification receipts. Run `task vm-build` before factory discovery.
  It regenerates the ignored `asm/generated/` listings from the local split
  and checks retained assembly hashes. Never commit generated disassembly,
  table dumps or donor sources containing DSP programs.
- Retain assembly only for established contracts. Do not convert a failed
  match into an assembly decision or change a recorded decision automatically.
- Use [matching procedures](docs/matching.md) for the journal and region
  workflow. Use the project decomp-permuter skill for stubborn game candidates
  and identify-decomp-region for standalone region identification. Record new
  compiler evidence in docs/research.md. Use decomp.dev for quick probes when useful.

## Symbol names

`config/GVJE08/symbols.txt` is the authoritative address-to-name map. Rename
functions only with concrete identity evidence, updating source declarations and
callers, replacement manifest entries, assembly snippets and factory task keys
together. Serialize canonical integration and split regeneration with the coordinator/source
locks; unrelated agents continue against their private workspaces. Block only
overlapping function reservations; require exact replacement checks and a full
DOL comparison. Preserve attempt history when migrating task keys.

`config/GVJE08/symbol_aliases.json` maps historical names to current canonical
names for compiled-candidate relocation resolution. This keeps saved candidates
usable without duplicate definitions in the master map. Keep historical receipts
unchanged and record verified renames separately.

## Factory and Git

- Follow [factory operations](docs/factory/operations.md) for all worker,
  review, donor, region, runner and integration work. The harness owns
  concurrency, reservations, budgets, the coordinator lock and source lock.
  Use host task commands or the coordinator inside the project VM. Never start
  an independent queue on a runner. Factory sessions must not delegate.
  Interactive sessions may delegate only when the user requests it.
- Workers restore and recheck saved candidates, preserve attempt history and
  return source-only patches. Keep compiler pins fixed. Independent review,
  promoted-source and unit checks, and full DOL verification precede acceptance.
  Do not alter canonical source, manifest or retention decisions from a worker.
  The documented locked journal append is permitted.
- Follow [commit planning](docs/factory/commits.md) when asked to organize
  commits. Do not stage, commit or execute plans without explicit authorization.
  The optional runner committer is confined to its own independent clone.
  Never run the user's factory export import script.
- Manage worktrees only in the VM. Host Git cannot see guest paths. See
  [cleanup and restore](docs/cleanup.md) before retiring generated work.
