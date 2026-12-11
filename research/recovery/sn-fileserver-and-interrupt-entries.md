# SN file-server fallback and interrupt handler

A fresh reference link of the ProDG 3.9.3 `libsn.a` members reproduced all
11,748 bytes of the three monitor text sections in the retail DOL. The link
used the original archive with SHA-256
`4386418ca66c39d38e3149f425482a9fc6ecc5337b01ca7301a157951a67c4a3`,
the attempt-6 section placement and external symbol bindings, and GNU gold.
The archive symbols, call sites and exact linked routines support two more
assembly decisions. [Original archive and link evidence](sn-monitor-register-contracts.md)

| Retail entry | Bytes | Assembly contract | Linked and retail SHA-256 |
| --- | ---: | --- | --- |
| `0x801B2674` | 44 | This internal label in `fileserver.o` is the fallback shared by the twelve two-instruction PC file-service veneers at `0x801B26A0..0x801B2700`. Each unpatched veneer branches here without setting LR. The fallback preserves the original caller's link, calls `OSReport` with a literal diagnostic and returns −1 directly to that caller. The initializer at `0x801B25B0` overwrites each veneer branch with its command word. | `99fd25b23be7d4cac0a8a74290595d85bc66e3c300dca4f64bf42293e5f40f7c` |
| `0x801B2C80` | 84 | The `proview.o` symbol `SNHandler` is installed for interrupt 25. It acknowledges the interrupt at `0xCC003000`, loads the callback into LR, sets the pending flag using r5, and invokes the callback with the incoming interrupt arguments still in r3 and r4. | `87a363659497191fde280a91df7c71cacbd8e9d53b8f15f1d7e755e3c41f2707` |

Both vendor objects have assembly-style temporary file names and unsized
`STT_NOTYPE` code labels. In this same archive, `dummy.o` records `dummy.c`.
The file-service diagnostic says the service is unavailable in non-debug
mode. Its final instructions restore LR and return −1.

The same link also reproduces `EnableMetroTRKInterrupts` at `0x801B04B8`
and `SNInitInterrupts` at `0x801B2854`. The former copies callback result r3
to r4 before calling `OSReport`, but the format string contains no conversions.
The latter installs the handler with ordinary SDK calls. Both remain candidates
for C.
