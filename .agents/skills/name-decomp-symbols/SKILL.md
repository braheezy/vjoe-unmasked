---
name: name-decomp-symbols
description: Infer readable names for GVJE08 functions, globals, types, fields and locals from existing code and callers. Use for naming proposals and verified renames of matched code.
---

# Name decompiled code

Read AGENTS.md and docs/research.md. Start with a small family of related functions.
Keep research separate from publication so independent investigations can proceed
against the same source snapshot. Follow the repository's delegation rules.

## Build a proposal

- Read the whole definition, including extracted context, then trace inputs and
  outputs at callers. Check who writes a field and who consumes it. Look for
  different uses that would contradict the proposed name.
- Search the exact identifier in src, include, config and handwritten assembly.
  Check generated listings for branch and address references, including macro
  callers absent from a text search. Inspect tables for indirect uses.
- Prefer the narrowest natural name that explains all observed uses. Follow local
  conventions. For unnamed game C code use verbs like findActiveEntityById,
  singular types like EntityLookupRecord and locals like entity_id. Distinguish
  a nullable search from a guaranteed result. Keep meaningful existing names.
  Leave uncertain fields and bits alone. An offset alone cannot identify a type.
- Report the unit, address or enclosing scope, old and proposed names, evidence
  from the definition and uses, uncertainties and affected files/functions.
  Label inferred names as descriptive. Record original spellings only with
  direct evidence. In proposal mode stop here.

## Accumulate proposals before building

For compiled address-named C functions, write one JSON array per family under
`research/naming/proposals/`. Each row needs `old`, `name` and `evidence`.
See `research/naming/proposals/draw-order.json` for an example. Independent
research can produce separate files against the same baseline. Preview them
together from the checkout root with current generated listings.

```sh
python3 -m harness.naming research/naming/proposals/*.json
```

The preview is read-only. Review the evidence, affected files and deduplicated
checks. Resolve conflicts before publishing. Keep local, type and data edits
scoped separately. This command only handles linked function names.
When integrating, pass the reviewed files together in a single invocation.
Use explicit paths if other proposals are still under review.

```sh
task vm-exec -- python3 -m harness.naming --apply research/naming/proposals/*.json
```

The VM replans under both locks, checks reservations and runs the vm-build
implementation once. It compares the entire DOL and checks relocated bytes
for renamed functions and direct consumers. The transaction migrates task
history and records evidence in `research/naming/verified/`. After success
move completed proposal files out of the pending glob. On verification failure
the transaction restores tracked inputs. Run `task vm-build` to regenerate
baseline outputs before another batch. Never edit generated listings by hand.

## Other naming edits

For locals, fields and types, edit only the proven scopes and matching
declarations. Preserve layout, linkage, qualifiers, expressions and compiler
settings. Check for macro capture and shadowing. For globals verify data
ownership and relocations. Follow docs/building.md and docs/factory/operations.md
for locks, exact checks and full DOL verification. Never put data or locals in
the function manifest.

See research/naming/entity-lookup.md for a worked example.
