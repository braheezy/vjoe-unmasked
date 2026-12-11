# Calendar conversion and stage-event recovery

## SDK tick conversion

`fn_801C41E0` is the SDK's `OSTicksToCalendarTime`. The restored C uses signed 64-bit remainder to split a tick count into whole seconds and fractional ticks. It adjusts a negative fraction into the preceding second and handles dates before the SDK epoch. The source derives from the preserved MKDD `OSTime.c` snapshot. [Donor source](../sdk/factory/references/mkdd/2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f/libs/dolphin/os/OSTime.c)

CodeWarrior GC/1.2.5n emits four `__mod2i` branch relocations, at offsets `0x34`, `0xc0`, `0xf8`, and `0x164`. Each corresponding branch in the disc executable targets `fn_801B3178`. That four-byte veneer branches to `func_801BC768`, which takes the absolute values of its two operands, obtains the remainder from unsigned division, and restores the dividend's sign. The symbol alias now lets the ordinary replacement checker resolve the compiler's name. Binding the same four relocations to the adjacent signed division veneer in a scratch control produced four differing bytes. Explicit remainder function calls in an earlier C candidate had differed by 28 bytes.

With the remainder operator and the scoped peephole setting used by the neighboring SDK time functions, all 516 bytes match. The relocated function's SHA-256 is `7574866c95aa6305870323c57f0fc3264c31fdb71f50c9f4d23a01b514c02a27`. Scratch experiment `a0d4b9626c4c42e0b827ae74cf31a2f4` and submission `2f340c9a0b5a40c2bfed8f404d3f5bf0` record the match and independent review. The factory closed `tooling/relocations/mwcc-signed64-helper-aliases` after the native DOL passed the disc comparison. The calendar conversion was the only task attached to this blocker.

## Stage-event handler

The saved `fn_8016C734` candidate differed in two adjacent instructions in case 0. Retail loads the animation mode into `r4` immediately before it loads the floating-point zero used to reset a player field. Binding the player argument to `r3` and preparing mode with the other argument registers reproduced that order. The same C covers the later camera moves, actor updates and state transitions through case 110.

The cleaned source compiled with ProDG 3.9.3 at `-O3` matches all 10,776 bytes. Its SHA-256 is `217fcbeea8f8ae1355015a6894be9cc725b1608d9bc1e67d74b8c23a5181ace8`. The scratch experiment is `f75c86e400834923af2fc9dfa5c62b61` in submission `491b63c8761f4ba195e6ae6b6a18dd10`. Independent review approved attempt 9.

## Other candidates

| Function | Original bytes | Differing bytes | Result |
| --- | ---: | ---: | --- |
| `fn_801799C4` | 856 | 10 | Preparing the final effect-call arguments fixed the instruction order and reduced the distance from 18 bytes. Only `r30` and `r31` differ, from entry through the first entity loop. Submission `b0a492f8c6654b3fa51559cad2198e2a` preserves this candidate. |
| `fn_800194B0` | 536 | 6 | Branch variants left the comparison of actor kind and the store of actor flags in opposite order. |
| `fn_801DD16C` | 680 | 9 | The sustain loop still initializes the row address, loop index and null-note value differently. Deriving the null value from the index changed register allocation in the loop body. |
| `fn_800E518C` | 1,884 | 25 | The scaled movie copy differs during row and plane address setup. Binding the source-plane size and destination offset to registers also changed the surrounding arithmetic. |
| `fn_800E7168` | 584 | 27 | The movie initializer differs during constant loading and buffer-address setup. Reordering the float temporaries preserved the earlier best distance. |

## Final verification

All 131 replacements in the OS/EXI unit and all 164 in the scene-event unit passed their unit checks. The final native build validated 5,416 replacements and passed the full-game comparison. A separate byte comparison confirmed that the rebuilt DOL and the extracted disc executable have identical contents across all 2,452,928 bytes, with SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The batch recovered 11,292 bytes of C and reduced the blocked count from 38 to 36. The factory records 200 retained assembly functions.
