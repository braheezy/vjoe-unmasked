# VI initialization, OS reboot and DVD reads

The complete MKDD SDK translation units reproduce all three retail functions under the assigned Dolphin profile, CodeWarrior GC/1.2.5n with `-O4,p`. Each standalone replacement was also compiled in the project source context. The table gives the number of unequal bytes in the best restored candidate at the beginning of this pass.

| Retail function | SDK source | Initial differences | Function size |
| --- | --- | ---: | ---: |
| `fn_801CDB5C` (VIInit) | `vi/vi.c` | 172 | 1,200 bytes |
| `fn_801C47C4` (__OSReboot) | `os/OSReboot.c` | 530 | 832 bytes |
| `fn_801CCDF0` (DVDLowRead) | `dvd/dvdlow.c` | 48 | 664 bytes |

## VIInit

VIInit shares the register shadows, timing structures, filter taps and timing dispatcher already verified for VIConfigure. The initializer emits the first 608 bytes of initialized data, ending just after the dispatch table. The verifier compares this complete span, the two BSS owners, the dispatcher instructions and the 27 table entries. The helper definitions and tables now have one shared source region. Narrowing the masked VI interrupt register value to 16 bits recovered the last two instruction bytes. The regression test changes a tap coefficient in an otherwise matching object and requires rejection.

## __OSReboot

The 32-byte apploader header at `lbl_80317840` holds the loader size at offset 20 and reboot size at offset 24. Keeping the header in its original owner and adding the header size before the disc offset recovered the retail branch layout. The standalone compiler context carries the SDK's peephole setting. Removing the declaration of the hot-reset helper `void fn_801C1B90(s32)` from the exact candidate produces 63 differing bytes. Removing only the interrupt-enable prototype still produces exact code. Both declarations describe the actual interfaces.

## DVDLowRead

Two contiguous retail BSS objects, each 104 bytes, cover the complete DVD workspace. The first contains three 20-byte commands, four bytes of alignment padding and the 40-byte workaround alarm. The second contains two more 40-byte alarms and the 12-byte previous and current read descriptors. Ordinary C uses typed pointers into those two objects. In the isolated compiler input, file-local arrays in SDK declaration order recover the original single section-base calculation. The resolver verifies all six members, both retail owners and the high/low relocation sites.

Declaring the bus clock as an absolute-address SDK object at `0x800000F8` recovered the original scheduling of the timeout arithmetic. Reading the same address through a cast yielded a function of the same size with 58 unequal bytes. The arithmetic and the six BSS member offsets were identical in that comparison.

The revised owner declarations also reproduce the original bytes of all 121 previously registered replacements in `dolphin/si_dvd`, including the interrupt handler, queue alarm callback, seek and low-level read command.

## Donor provenance

The source files are under `libs/dolphin/` in the pinned MKDD snapshot `2f58d65b2df36fbcdebadc78732e8868a7222bd0619cbfa26aaad3ac4024027f`.

| File | SHA-256 |
| --- | --- |
| `vi/vi.c` | `a9273b2ddbf71e14f4ded26071377e36de8ca6d5f5182980bd32cc39d2004a33` |
| `os/OSReboot.c` | `7bf5ccc3d7a7548f6c2df4f1197a055af2d36a8ee72827902a881fb3cf269b89` |
| `dvd/dvdlow.c` | `aa328489785f58836ff24b3562875bb436400d199d4c37f8eba97fba846fbeb6` |

## Verification receipts

| Function | Approved attempt | Exact scratch experiment | SHA-256 of relocated function bytes |
| --- | ---: | --- | --- |
| VIInit | 6 | `d979a061770b44f2a6a30e91162ebbf0` | `da8c97211b661a0ff6bf3731fbf09685f5857c3dc9547836b33be701b6c6ab41` |
| __OSReboot | 5 | `814723c13e4f4cc4aad4c74099efced8` | `8c07cb70ee7c10b096109dd28c6b2f064e92eb8d5c6ee00f2b57ff4d320b13b3` |
| DVDLowRead | 4 | `2171aef577144738b5f5655af2d3152f` | `984e4492450d5b9bb524337b8552f670d12e81872bb79b36576bfbb9b11c8fd8` |

All three submissions passed independent review and a full native build. The final executable matched the extracted disc byte for byte across 2,452,928 bytes, with SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The ledger recorded 5,424 integrated C functions, 28 blocked functions and 200 retained as assembly.
