# How GVJE08 is rebuilt

The build starts with the original DOL. The split map gives each range to an
object. The symbol map determines addresses and function extents. The factory
ledger is independent of these build inputs.

1. The configuration script generates a Ninja graph for the selected version.
   The split tool uses dtk to create assembly, objects and linker metadata.
   The build extracts function listings into the ignored `asm/generated/`
   directory. The factory uses those files for discovery and review.
2. The [manifest](../config/GVJE08/functions.json) selects definitions from
   source files. The relinker extracts each function with the declarations and
   marked context it needs. The original listing remains a reference.
3. The selected compiler emits an object. The relinker resolves supported
   relocations at the retail address and writes the compiled function into a
   copy of its split object. Other ranges, including retained functions and
   original data, stay in the split objects.
4. CodeWarrior links the objects. dtk converts the ELF to a DOL and compares
   the linked ELF to the retail configuration. The fresh build additionally
   compares every byte of the two DOL files.

This is a matching reconstruction of the executable. It still needs disc data,
the original section layout and some assembly. The object boundaries and names
are working identifications. A historical source tree cannot be inferred from
the match alone.

## Known Relink Patches

`tools/relink.py` patches copied objects before linking:

- `runtime/init.o`: preserves original startup immediates for `_SDA2_BASE_` and
  the second BSS clear end.
- Objects with unsupported small-data relocation type `109`: removes those
  relocation entries and restores original instruction bytes from
  `build/GVJE08/asm`.
- ProDG replacement functions: materializes supported compiled-object
  relocations, including local branches and SDA21 loads, before patching bytes
  into copied split objects.
- Compiler-local `.rodata`, `.sdata`, and `.sdata2` literals: maps relocation-free 4/8-byte constants
  by exact contents to uniquely addressed constants referenced by the original
  function. Scratch checks, promoted-source checks, and relinking use the same
  mapping. Missing or ambiguous addresses remain errors; instruction comparisons
  are never masked. Existing split data objects retain the original constants.
  For direct `lfs`/`lfd` loads, infer literal width from the compiled instruction,
  not the distance to the next pool entry. Accept only zero-filled alignment
  padding; preserve exact content checks for original symbols that include it.
  Original literals can belong to another split object. Resolve referenced
  undefined symbols through unique literal-section owners in the generated split
  inventory, retaining the owner's exact bytes and relocation checks.
  Addressed `.rodata` tables larger than eight bytes can reuse a referenced
  retail object when its entire extent matches, including padding. Both
  functions must form the table address with a relocated `lis`/`addi` pair
  that preserves the base register between the two instructions.

These patches are part of the current matching asm baseline. Do not remove them
unless replacing them with a better systemic fix and proving that the native
full DOL diff still passes.

## Replacing the patch step

The first private test linked [stage_event_116_front.c](../src/game/stage_event_116_front.c)
as a complete object. Its two functions occupy 116 bytes at `0x8019309C`.
ProDG 3.9.3 with the unit flags and `-Iinclude` produced the expected text
after resolving relocations in a separate comparison buffer.

In a copy of `main.elf.rsp`, the unmodified compiler output replaced only
`replacement-obj/game/stage_event_116_front.o`. The normal linker script
and all other objects stayed in place. The linker resolved the object's
branches, address pair and SDA21 relocation. Both `dtk dol diff` and a
byte comparison passed for the 2,452,928-byte DOL, SHA-1
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

The regular build still uses per-function replacements. This test covers a
text-only unit. Before expanding it, check section ownership, symbol visibility,
ordering and padding for each unit. Mixed compiler profiles and shared data
need separate treatment.
