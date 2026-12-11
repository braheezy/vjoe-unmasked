# SI transfer completion and AX output initialization

Ten blocked functions were rechecked with their assigned compilers. Two Dolphin SDK functions matched with CodeWarrior GC/1.2.5n and the project's `-O4,p` flags.

| Function | Original size | Previous closest comparison | Change that closed the gap |
| --- | ---: | --- | --- |
| `fn_801C6B10` in `dolphin/si_dvd` | 764 bytes | Eight differing bytes | Read the transfer length through a volatile pointer before the word copy and again before the trailing byte copy. |
| `fn_801D49A8` in `dolphin/vi_pad_ai_ar_ax_dsp_card` | 832 bytes | 18 differing bytes with the external buffer, eight in a two-array diagnostic | Use the verified output and surround array layout and declare both reset words volatile. |

The SI routine acknowledges the transfer interrupt, copies the received words and trailing bytes from the hardware registers, and updates the channel status. The original holds the address of the input length in `r6` and the word count in `r7`. The volatile reads recover both register assignments. The existing channel state and both timestamp arrays supply the storage.

The AX initializer clears and flushes two adjacent buffers before registering the DMA callback and starting playback. The original split object owns all `0x780` bytes at `lbl_8031C2E0`. The C unit uses two pointers into that owner. Only the disposable compiler input defines arrays, with 320 words at offset zero and 160 words at offset `0x500`. The split object and compiled function have corresponding high-adjusted and low relocations at `+0x12` and `+0x22`. Accessing both reset words through volatile declarations reproduces the order of the initial zero immediate and buffer address setup.

An ordinary compilation of the AX source references the external owner and emits zero bytes of BSS. The replacement path reproduced all 832 original text bytes. Negative controls rejected a nonzero relocation addend, a shifted instruction, a missing owner address, a different function address, and a 159-word surround array. The two existing DSP functions sharing the state declaration also matched independently (`fn_801D465C`, 392 bytes, and `fn_801D48DC`, 204 bytes).

The other closest candidates still have instruction differences. The sound debugger (`fn_801283A4`) differs by two bytes, the menu event (`fn_801832C0`) by four, and the stage effect (`fn_80133ACC`) by eight. Moving the stage effect's float initializers left three instructions in a different order before the second loop. Reordering the DVD read timing expressions (`fn_801CCDF0`) tied its existing 48-byte difference.

## Verification

SI attempt 2 passed independent review with scratch receipt `20b135dffbcd41a6b4e7e40c395eac7c`. AX review caught a pointer declaration for a helper that takes two 32-bit addresses. Both callers now use the helper's declared signature. AX attempt 9 passed with scratch receipt `0c82d49a18ca4794972680ce657ef379`, and all 324 replacements in the AX unit matched together.

Both integrations passed their native full-game builds. The final 2,452,928-byte DOL compared equal to the disc original, SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. The factory finished with 5,418 integrated C functions, 34 blocked functions and 200 retained assembly decisions.
