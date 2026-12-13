# SN ProView DVD transport assembly

Seven contiguous commands at 0x801B2E1C–0x801B3124 use the same four-instruction entry and five-instruction exit. Each saves r28 through r31 at offset 8 in a 24-byte frame. Read initialization uses none of those registers in its body. Write initialization uses r31, while the no-DMA writer uses all four. The fixed frame spans distinct command bodies and actual register requirements.

The ProDG 3.9.3 libsn.a reference-link receipt identifies the entire enclosing proview.o text and data sections. Rehashing the original DOL text at 0x801B2700–0x801B3124 reproduced the recorded proview.o text SHA-256, 8e24da9b7228e37ea772fe9645de4bae5ff1b6c2b6ff46f8bf34b4b5a0ba1845. The member has temporary file metadata and zero-size untyped text labels. Together with the shared frame this supports retaining these vendor transport entries as assembly.

| Address | Archive identity | Bytes |
|---|---|---:|
| 801B2E1C | SNDVDRead_init | 80 |
| 801B2E6C | SNDVDReadAsync_next | 112 |
| 801B2EDC | SNDVDReadSync_next | 104 |
| 801B2F44 | SNDVDWrite_init | 100 |
| 801B2FA8 | SNDVDWriteAsync_next | 112 |
| 801B3018 | SNDVDWriteSync_next | 104 |
| 801B3080 | SNDVDWriteNoDMA_next | 164 |

The func_801B2D28 attempt 6 checkpoint contains the archive extraction, link script, section hashes and target symbol table. See also the [prior frame experiments](endgame-recovery-2026-11-22.md) and [archive provenance](../../docs/DECOMP_JOURNAL.md).
