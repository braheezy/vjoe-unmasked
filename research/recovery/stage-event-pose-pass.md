# Stage-event handler and six near matches

`fn_801768A0` in `game/stage_scene_events_91_f7` now matches all 3,456 original bytes with ProDG 3.9.3 at `-O3`. The saved candidate differed by six bytes in case 101. The disassembly showed that the game sets up the movement call's mode argument between writing the player's Z scale and resetting pitch. The C prepares the target, mode and position arguments around those stores and preserves the order of the final pitch and X/Y scale writes. The call receives mode 1 and position (0, 3500, 0).

Scratch experiment `07bc497376504d81be22e9a9cf5cb16f` reproduced the match after source cleanup. Submission `08c2544541834e849a1975fc984b9f1c` passed independent review on attempt 9 and the compatibility check for all 163 replacements in the unit.

The native full-game build passed. A separate byte comparison confirmed that all 2,452,928 bytes of the rebuilt DOL equal the disc executable, with SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The factory recorded 5,414 integrated C functions, 38 blocked, and 200 retained in assembly.

## Remaining candidates

Each count compares the complete relocated function against the original. The six routines remain open for C matching.

| Function | Size | Differing bytes | Remaining difference |
| --- | ---: | ---: | --- |
| `fn_80026184` | 1,948 | 2 | Two loads of constant address halves exchange registers in the actor controller. |
| `fn_8011A468` | 448 | 4 | The address register for two save-count stores differs. Constraining it also changed the set of registers saved on entry. |
| `fn_801283A4` | 1,440 | 2 | The sound debugger builds the voice-table address in a different register. The bounded permuter run also reproduced this distance. |
| `fn_80133ACC` | 1,264 | 8 | The compiler schedules three setup instructions differently before the second effect loop. |
| `fn_801832C0` | 1,024 | 4 | The best menu candidate swaps two address loads. An alternate reproduces those loads and swaps two float arguments' loads near the final actor setup. |
| `fn_8019B58C` | 2,416 | 6 | The transition-mode argument and a store in the four-word table copy exchange instruction slots. |

For `fn_801832C0`, the pinned compiler still exchanges the `lis` destinations at offsets `0x94` and `0x9c` around the first actor configuration call. All 21 interleavings of the two integer and five floating-point parameters preserved their order within each register class and reproduced the four differing bytes. Inline wrappers kept the original callee declaration. Grouping positions into local structs or arrays also failed to close the gap. The existing four-byte candidate remains the starting point.

For the two-byte sound debugger checkpoint, ProDG's register-allocation dump (`-da`) shows why forcing the table pointer to r11 alone does not fix the code. The temporary holding the high half of `lbl_80205B94` remains live after the complete pointer has been formed. The empty compiler constraint also references `table[0]` as a memory input, which the compiler represents as the high half plus the symbol's low displacement. It assigns the high half to r10 and the complete pointer to r11. Retail uses r11 for both at `+0x2c8` and `+0x2d4`. A base-register memory constraint (`Q`) changed the position of the row-coordinate addition and still used r10 for the high half. Across 290 compiled variants of these constraints and the neighboring loop-count lifetime, the best still differed in those two bytes.

### Actor controller constant loads

In `fn_80026184`, the two-byte candidate computes the address high half for the 500.0 distance threshold before the one for the 6.0 speed clamp. Retail computes them in the opposite order at offsets `+0x3F8` and `+0x3FC`. The first ProDG loop-optimization dump already shows this order. It survives both scheduling passes and register allocation. Changing the clamp and threshold between external objects and local literals reproduced the two-byte result or increased the difference.

A second C reconstruction places the clamp address in the retail position but exchanges r9 and r11 for the subsequent loads of 500.0 and 3.0. The five instructions at offsets `+0x3F8` through `+0x408` were evaluated with symbolic incoming registers for both candidates and the disc. Both read `0x801F82F0` and `0x801F82F4` in retail order and produce identical register values at exit. No direct branch in the function targets the interior of those five instructions. The rest of each 1,948-byte instruction stream matches retail. The actor controller remains blocked on byte identity.

## PowerPC 750 checks for the two event handlers

The eight-byte checkpoint for `fn_80133ACC` and the disc routine produced the same effect records and call trace in 36 emulated cases. The harness varied actor lookup success, fallback creation success, the initial position, and which of the fifteen effect allocations succeeded. Across 360 allocation calls, both functions requested effect IDs 0x227 through 0x22B at the original X coordinate, then at X + 350 and X − 350. The harness checked the position passed to every call, all 256 bytes of each effect slot, and the number of random draws. A failed actor creation exited before allocating effects. The game services were replaced with deterministic test doubles.

For `fn_801832C0`, 20 runs varied the seven returned actor addresses and the actors’ initial bytes. The four-byte checkpoint and retail produced identical spawn, placement and animation arguments for all 140 actors. The test also checked the seven event pointers, actor flag changes, scale writes and data pointers at actor offset 0xE4 against independently specified values.

The menu checkpoint now represents offsets 0xE8 through 0x100 as an array of seven actor pointers. The actor type groups its three scale values at 0x78, flags at 0x8C and the data pointer at 0xE4. The typed C emitted the same bytes as the previous four-byte checkpoint and passed the same 140-placement test. Factory attempt 9 archived that source and header in experiment `0d9dacadd43845d98f9a200f5d16b104`.

The remaining differences are still present in fresh ProDG output. In `fn_80133ACC`, the loop pass places the integer-conversion bias before the direction initializer for the first and third effect loops, and after it for the second. All 27 structured permuter variants compiled and tied the baseline score of 120. In `fn_801832C0`, the first scheduling pass moves the high halves of the −450 and 10 coordinate addresses across earlier calls. Independently changing the scopes of the two constants left either two or six instruction differences in the symbolic assembly comparison across 972 variants. The best standalone byte comparison still differs at offsets +0x94 and +0x9C. The stage functions remain open.

A second menu candidate already has the retail loads at +0x94 and +0x9C. Its remaining differences occur when preparing the final placement call. Testing all 720 orders of the six local declarations under four operand-constraint variants gave the same best distance of four bytes. This accounts for 2,880 variants plus the original candidate.

## Save record and restoration counter

In `fn_8011A468` the 24-byte options block at save offset `0x7c` is copied to context offset `0x14c`. Its counter lies 19 bytes into that block, at `0x802D905F`, the first byte of the next BSS symbol. The following 792-byte payload starts at save offset `0x94`. The typed candidate uses the original base pointer for both copies. Addressing the payload through the second BSS symbol plus five produced 318 differing bytes. The record view compiles to the existing four-byte near-match across 448 bytes. Testing 240 combinations of symbol bases, field expressions, and pointer lifetimes for the two mirrored stores left the distance at four bytes.

The pre-restore mode and the restored active field govern the callback independently. An emulated PowerPC 750 ran every initial saved counter byte from 0 through 255, with the old and restored mode deliberately different. The disc function and the candidate produced the expected context, both mirrored counter bytes, player halfword, flags, and all surrounding tested save bytes. The callback ran in the expected 85 of 256 cases. The signed counter comparison leaves bytes 100–127 unchanged, advances bytes 128–254, and wraps 255 to zero. Attempt 14, experiment `b44324aaaeb2472aab81c118825d8dc3`, preserves the verified typed C and header.

### Exact counter-mirror fallback

The ordinary-C checkpoint differs at four byte offsets, `+0x14c`, `+0x15d`, `+0x160`, and `+0x169`. ProDG uses r7 for the high part of each mirror address and as the base for its byte store. Retail uses r31 in all four places. The corresponding instructions start at `+0x14c`, `+0x15c`, `+0x160`, and `+0x168`.

The structured permuter tried 16 combinations of lvalues and pointer lifetimes with a starting score of 20. All tied. Separate compiler experiments covered 1,800 label and lifetime variations, 676 byte-copy forms, and 513 placements of additional uses across the existing control flow including the baseline. ProDG's local-allocation dump assigned both address temporaries to r7. Excluding the caller-saved choices assigned both to r29 and enlarged the stack frame. Upstream GCC 2.95.3's local allocator explicitly reserves the frame-pointer register at this stage. Its PowerPC target specifies r31. This is consistent with the observed ProDG behavior and does not establish that every C spelling will fail. [Local allocator](https://github.com/gcc-mirror/gcc/blob/releases/gcc-2.95.3/gcc/local-alloc.c) · [PowerPC register definitions](https://github.com/gcc-mirror/gcc/blob/releases/gcc-2.95.3/gcc/config/rs6000/rs6000.h)

The [mixed C/PowerPC fallback](save-restore/fn_8011A468.c) specifies only the two address loads and two byte stores in instruction-emitting inline assembly. Both destinations remain symbolic. The object has a high-adjusted and a low relocation for each counter. All 448 relocated bytes match the disc, SHA-256 `c8221449ade203a80e7cf73a8d26c18dadff3ecb92498b59fec320fe9e143796`.

A private full-game link compiled the fallback from a copy of the source unit and substituted that function in the save-menu object. All 2,452,928 bytes of the resulting DOL match the disc, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Repeating the same link with the ordinary-C checkpoint produced exactly the four expected differences. The fallback also passed the 256-case PowerPC comparison above.
