# Stage-event array initializers

Two blocked stage handlers now compile and relocate with their table values in C.
Both reproduce the byte distances of their previous named-symbol candidates with
ProDG 3.9.3 at `-O3`.

| Function | C initializer | Original object | Factory check |
| --- | --- | --- | --- |
| `fn_801799C4` | Five actor IDs and ten effect IDs | `lbl_8020C0C0` (10 bytes) and `lbl_8020C0CA` (22 bytes) | 10 differing bytes out of 856, attempt 10 |
| `fn_8019B58C` | Four float offsets, −100, −170, 100 and 170 | `lbl_8020D6AC` (16 bytes) | 6 differing bytes out of 2,416, attempt 8 |

The actor ID table occupies bytes 0–9 in the compiled pool. The effect ID table
starts at byte 10 and includes two trailing zero bytes. The original function
references both objects in another split. Initializing just one table in C
produced a different extent and failed the content check. The four-float table
in the second handler also resolves through its original split owner.

The relinker previously rejected all three extents. For tables larger than
eight bytes it now requires a relocated `lis`/`addi` address calculation in both
functions, a relocation-free compiled pool, and exactly one referenced retail
`.rodata` object with the full size and contents. The address check follows
the register through the straight-line copy setup. An overwritten base,
an intervening branch, or an ambiguous address fails the check.

## Remaining instruction differences

- In `fn_801799C4`, the difference is the assignment of r30 and r31 to the initial zero, event state, and first actor-loop counter. A 120-second structured permuter run evaluated 38 variants with no compiler errors and tied the baseline score of 50. Factory submission `598e8826b0f84d2f829e2548fbef1476` preserves the two C arrays and the byte comparison.
- In `fn_8019B58C`, the instruction loading call argument 2 into r3 exchanges places with the store of the third table word at offsets `+0x5c` and `+0x60`. Every other instruction matches. Factory submission `b681ed578d524b149ff8b457ef6b340d` preserves the six-byte candidate. A version without the three integer copy hints differs in 18 bytes.
- In `fn_80133ACC`, explicitly building the integer-to-float conversion enlarged the stack frame. The previous 1,264-byte candidate still differs in eight bytes, where the conversion-bias and direction setup instructions trade places.

All 14 literal-mapping tests passed. The native build validated 5,425 C
replacements, and all 2,452,928 bytes of the rebuilt DOL matched the disc
executable, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
