# Compiler helper compatibility: signed 64-bit right shift

The two preserved CARD candidates `fn_801E20D8` and `fn_801E3A4C` emit
CodeWarrior's `__shr2i` helper. Their original instructions call the four-byte
veneer `fn_801B317C`, which branches to `func_801BC164` at 0x801BC164.

The original helper takes a signed 64-bit value in r3:r4 and a shift count in
r5, returning r3:r4. For count 0 it returns unchanged. For counts 1–31 it
combines logical right-shifted low bits with high bits shifted left by 32-count,
and arithmetic-shifts the high word. For counts 32–63 it sign-extends the high
result and arithmetic-shifts the original high word into the low result. It
uses volatile r0/r11/r12 and preserves nonvolatile registers. No memory or
stack side effects occur. These are the signed-shift ABI and semantics needed
by both candidates. Their original call setup uses shift count 16.

Local MKDD `libs/PowerPC_EABI_Support/src/Runtime/runtime.c` and Wind Waker
`src/PowerPC_EABI_Support/Runtime/Src/runtime.c` define `__shr2i` with the same
r3:r4/r5 interface and signed result, but a different implementation. This is
a compiler compatibility alias to the existing veneer, not a claim that the
original runtime helper was compiled by CodeWarrior or matches donor bytes.
The actual original runtime function and master symbol names remain unchanged.

`scratch/sdk51-shift-diagnostic.py` applies an in-memory symbol mapping to the
saved compiled objects using the normal strict relocation implementation.
With `__shr2i -> fn_801B317C`, the baseline candidates match all 644 and 1,624
bytes respectively. Their peephole-off variants instead grow to 712 and 1,736
bytes; they are rejected. No comparison masking or original-byte patching is
used. Diagnostic receipts: `scratch/sdk51-shift-diagnostic.json`.

Register the compatibility alias in `config/GVJE08/symbol_aliases.json`, then
require fresh ordinary scratch/promoted checks, independent review, combined
source compatibility, and full-DOL verification before counting either C
function as integrated. The alias preserves the veneer address rather than
substituting the implementation address, so original branch bytes are checked.

## Verification outcome

Both candidates integrated after fresh scratch/promoted and combined-unit checks, independent reviews, and full original-DOL verification. SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The compiler alias is installed; canonical names and original helper code are unchanged.
