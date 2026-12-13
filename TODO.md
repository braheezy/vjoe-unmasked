# Maintenance backlog

All sized functions in GVJE08 revision 0 have a compiled replacement or an
explicit retained assembly decision. Run `task coverage` to check the inventory
and `task vm-check` to verify the inputs and build. The
[original checklist](docs/archive/early-progress.md) records an earlier milestone.

## Remaining engineering work

- [ ] Extend the [direct linking pilot](docs/architecture.md#replacing-the-patch-step)
  to a unit with data. Check ownership and the complete linked DOL.
- [ ] Investigate whether linker metadata can express the two startup fixes and
  the remaining small-data relocations. Preserve the current fixes until then.
- [ ] Improve names and types where callers, debug strings or library objects
  establish identities. Update aliases and all dependent records together.
- [ ] Reduce inline PowerPC where ordinary C can reproduce the same bytes and
  ABI. Recheck the complete unit after any shared declaration changes.

Use [the research index](research.md) for existing evidence. Bring the factory
back into the workflow only for changes that need its queue or review machinery.
