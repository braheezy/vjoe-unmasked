# GX register writes and game initialization, November 30

This follow-up began with 61 blocked functions. The candidates had the original instruction counts and localized differences under their assigned compilers.

| Function | Size | Initial byte differences |
| --- | ---: | ---: |
| `dolphin/gx.fn_801ECEDC` | 204 | 6 |
| `dolphin/gx.fn_801ED654` | 540 | 7 |
| `game/actor_controller_01_b3.fn_800194B0` | 536 | 6 |
| `game/stage_scene_events_91_f7.fn_801768A0` | 3,456 | 6 |
| `game/stage_actor_environment_events.fn_8015A8AC` | 1,044 | 6 |

## GX replacements

The indirect-texture mask update needs both the address and the old value of the cached BP mask. Advancing the GX state pointer to offset `0x124` before reading the word gives CodeWarrior the original address in `r4` and word in `r3`. The explicit pointer cast matters under GC/1.2.5n. A typed slot temporary and a compound pointer increment both produced 200 bytes. The final source uses the existing volatile FIFO declaration and matches all 204 bytes. Scratch receipt `5bed37e0466e444f8df08bdfad4ff872` and mask attempt 9 preserve the comparison and review.

For fog setup, moving the declarations for the B magnitude, exponent and color components after the two coefficient unions fixed the register assignments in the perspective calculations, color packing and FIFO stores. Two bytes still differed where the orthographic defaults were initialized. Writing `reg_exp = reg_b = 0` fixed the destinations of both initial zero loads. Review of the first exact version flagged a new file-scope packing helper. The accepted version packs the C coefficient inside the function, using a local copy of the bits, a fraction temporary and two nested rotate-and-insert operations. Scratch receipt `94e1b715c4034b99b9505f8078c671ae` records all 540 original bytes matching on attempt 8.

## Stage actor environment event

In `fn_8015A8AC`, the order of the flag update and the two blend stores controlled how ProDG scheduled the timer reset. Setting bit `0x08000000` at context offset `0xa78` first, then writing `0.2f` to consecutive floats at `0x1bfc` and `0x1c00`, produced the original instructions with a plain zero for the timer. The rest of the 1,044-byte state machine still matched. Scratch receipt `68e090e185cb4bd3a9480f2fcd590de4` and attempt 9 preserve the exact comparison and review.

## Remaining instruction-order differences

- In `fn_800194B0`, only the compare against actor kind `0xb3` and the store of the actor flags at offset `0x8c` exchange places, at function offsets `0x48` and `0x4c`. Changing the timer branch, using a temporary flags/kind pair, moving the stores through an inline helper and running a bounded permuter search all left the best result at six differing bytes out of 536.
- In case 101 of `fn_801768A0`, the original loads `1` into `r4` at function offset `0xccc` before storing the pitch to `0x6c(r24)` at `0xcd0`. The candidate reverses those instructions. Reordering the four stores, changing the lifetime of the call argument and testing register dependencies still left six differing bytes out of 3,456. Both functions remain ordinary C targets.

## Verification

Each of the three replacements passed independent review, its source-unit byte checks and a full native build. The mask submission checked 198 GX replacements, the stage event checked 122 replacements in its unit, and the fog submission checked all 199 GX replacements present after integration.

The final `build/GVJE08/main.dol` matched the extracted disc executable byte for byte (2,452,928 bytes, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The ledger ended at 5,394 integrated C functions, 58 blocked and 200 retained as assembly.
