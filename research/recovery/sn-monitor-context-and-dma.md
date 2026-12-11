# SN monitor exception context and DMA transport

The func_801B2D28 attempt 6 archive reference link identifies these entries in ppcdown.o and proview.o. The [object hashes and prior caller analysis](sn-monitor-register-contracts.md) establish the shipped implementation. The instructions below explain each retention decision.

| Address | Archive identity | Register or exception-context evidence |
|---|---|---|
| 801B03C8 | DBcallback | Saves the incoming exception context pointer from r4 on its stack, retrieves it after a callback, changes the saved machine state at +0x19c, inspects the instruction at the interrupted PC, and conditionally rewrites that PC at +0x198. |
| 801B051C | SNDebugInit | Supplies the implicit monitor context in r31 to the copy routine at 801B0340, which reads r31 before setting it. The early exit at 801B05CC leaves the context in r31; the normal exit restores the incoming r31. |
| 801B2700 | SNInitComm | Carries the first protocol word in volatile r5 across the second SNRead32, then keeps r5 and r6 across deselect before checking the SNDL signature and storing the negotiated transfer parameters. |
| 801B2924 | SNRead | Loads the negotiated DMA length into r5, writes it to EXI, calls SNSync, then adds that same r5 to the buffer pointer without saving or reloading it. |
| 801B2AE0 | SNWrite | Writes the 0x200-byte DMA length from r5, calls SNSync, and advances the source pointer with the surviving r5. Both transfer loops depend on the vendor poll routine clobbering only r3, r4 and condition state. |

The remaining four entries were outside this decision. In particular, archive identity alone was not used to retain the fileserver diagnostic fallback.
