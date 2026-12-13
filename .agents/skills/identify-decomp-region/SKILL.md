---
name: identify-decomp-region
description: Investigate a Viewtiful Joe binary region in depth, determine an evidenced coarse division into named code units, and preserve the reasoning and split proposal. Use for identifying anonymous regions or refining existing units.
---

# Identify a decomp region

Conduct a sustained research session on the requested portion of `unmasked-gc`.
Finish with a defensible coarse division, useful names, and enough evidence for
another agent to understand and apply the decision. This is an independent
research skill; it does not schedule factory jobs or perform bulk asm-to-C work.

## Establish the scope

Find the project root using `AGENTS.md` and `config/GVJE08/config.yml`. Read the
current splits, symbol map, relevant `docs/research.md` findings, and any prior report
for the portion. Resolve a supplied unit or address range to exact section
bounds. If no portion was supplied, ask for it while inspecting the project.

The numbered `unknown/*` units are coarse containers whose boundaries often
only reflect convenient function starts. Their boundaries and `.rodata`
assignments do not establish original source files. Existing `redhot/*` names
have support from embedded source-path strings; consult the recorded evidence
before refining them.

## Investigate deeply enough to decide

Use available disassembly and analysis tools to develop and challenge a
decomposition of the whole requested portion. Choose the sequence of work based
on the evidence, rather than a fixed number of samples.

- Map all functions and their extents before proposing boundaries. Look beyond
  a few easy leaf functions: inspect representative large handlers and the
  functions on both sides of every proposed boundary.
- Trace source paths, assertions, debug strings, SDK banners, and distinctive
  strings back to the code that references them. Record the actual referencing
  addresses; adjacency in a string table is weak evidence.
- Follow callers, callees, shared globals, tables, callbacks, and common data
  layouts. Check whether candidate groups have a coherent responsibility and
  whether cross-boundary relationships undermine the proposed division.
- Distinguish gameplay, engine services, runtime/library routines, SDK code,
  middleware, and handwritten support routines when evidence permits. For
  library identifications, compare candidate source or signatures and record
  the provenance and differences.
- Treat compiler fingerprints as supporting evidence. The selected game C
  baseline is in `config/GVJE08/compiler.json`; a region label alone does not
  establish its compiler or language. Separate measured results from hypotheses.

If Ghidra is available, verify the selected program and memory addresses belong
to this GameCube build before relying on its names, xrefs, or decompiler output.
Do not assume the host's Ghidra connection exists inside the VM. Available local
inputs include `build/GVJE08/asm/<unit>.s`, split ELF objects under
`build/GVJE08/obj/`, the original DOL at `out/P-GVJE/sys/main.dol`, and the
checked-in symbol map. Generated `asm/nonmatchings/` snippets cover only units
already prepared for the factory.

Continue until every part of the requested region has an explicit disposition
and the proposed division is supported by representative inspection. If a
portion remains ambiguous, preserve it as an anonymous coarse remainder and
explain the competing hypotheses and decisive next investigation. Do not force
fine boundaries or original filenames that the evidence cannot establish.

## Names and boundaries

Prefer a few coherent units over many speculative files. Name reconstructed
units by their observed responsibility. Claim an original filename only when
direct evidence supports it. Explain whether each name is recovered or newly
assigned, and give a confidence level with the reasons behind it.

Use start-inclusive, end-exclusive ranges at actual function boundaries; never
bisect a function. The resulting text ranges must exactly cover the requested
text portion without gaps or overlaps. Assign `.rodata` and other data sections
only when references justify ownership; shared constants can remain in a shared
anonymous data unit. A text split need not imply an identical data split.

## Finish with a durable decision

Write `research/regions/<portion>.md` and a proposed split fragment beside it.
Include:

- Original scope and the chosen coarse division: names, section bounds,
  responsibility, function counts, and confidence.
- Supporting function/string/data addresses, inspected examples, source
  provenance where relevant, and links to saved analysis artifacts.
- The reasoning behind each boundary and plausible alternatives considered.
- Unresolved portions, compiler/language hypotheses, and specific next steps.
- Whether the splits were proposed or applied, and any build verification result.

Update the relevant research index or `docs/research.md` with a short link to the
decision. End the session by explaining the chosen division and remaining
uncertainty, not by offering only a list of possible future research tasks.

## Applying the division when requested

For an identification request, the report and concrete split proposal are the
deliverable. If the user asks to apply the division, carry it through: preserve
existing replacements and source edits, remap function history and dependencies
when unit names change, and update only the affected split/symbol/source files.
Do not regenerate an existing source unit over decompiled C.

Coordinate canonical edits with `harness.decompctl.coordinator_lock` and check
for an active factory before changing unit ownership. Splits affect generated
objects and relocation behavior, so run the native build in the VM and require
the full DOL comparison to pass before calling applied splits complete. If the
proposed split cannot relink correctly, restore the affected canonical files
and keep the supported proposal and failure evidence in the research report.
