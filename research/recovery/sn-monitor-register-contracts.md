# SN monitor register contracts

Rehashing the original GVJE08 DOL reproduced both linked archive text hashes recorded in the func_801B2D28 attempt 6 receipt. For libsn.a member ppcdown.o at 0x801B0340–0x801B23B0 the SHA-256 is d4ab205de6219384719f51544bf4be921a1d4f4890fb3e2e1ee21facd7e00c3b. For proview.o at 0x801B2700–0x801B3124 it is 8e24da9b7228e37ea772fe9645de4bae5ff1b6c2b6ff46f8bf34b4b5a0ba1845. The vendor object labels and hand-coded register conventions support retaining the following eight entries.

| Address | Archive identity | Evidence from original instructions |
|---|---|---|
| 801B0D5C | ppcdown.o + 0xA1C | Tests MMIO bits into CR0, clears r4 without changing CR0, and returns. The caller at 801B0D88 branches on CR0 immediately after the call. |
| 801B1FD8 | ppcdown.o + 0x1C98 | Reads incoming r10 and r4 and computes a mask in r12. The instruction decoder at 801B2010 calls this entry four times. |
| 801B289C | SNQueryData | Moves the word read into r5 and carries it across the call to the deselect helper at 801B2CEC, then returns it in r3. |
| 801B2D28 | SNSync | The leaf polls EXI control with r4 as its base and r3 as scratch. Its restricted clobber set lets SNRead32 preserve r5 across the nested poll. |
| 801B2D3C | SNRead8 | Saves and restores LR through r4, issues the one-byte read, calls SNSync and extracts the high byte of the data register. |
| 801B2D7C | SNWrite8 | Uses the same r4 link-register convention, shifts the byte into the high lane, issues command 5 and calls SNSync. |
| 801B2DB0 | SNRead32 | Uses the same r4 convention. SNInitComm keeps the previous word in volatile r5 across its next SNRead32 call. |
| 801B2DEC | SNWrite32 | Uses the same r4 convention, writes the word, issues command 0x35 and calls SNSync. |

The five contiguous EXI primitives occupy 0x801B2D28–0x801B2E1C. Together with their callers they show the register usage of the original transport implementation. See the [archive provenance](../../docs/DECOMP_JOURNAL.md) and [compiler comparisons](endgame-recovery-2026-11-22.md).
