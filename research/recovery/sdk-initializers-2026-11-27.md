# Four blocked Dolphin SDK initializers, November 27

The SRAM and CARD initializers are integrated as byte-exact C under GC/1.2.5n. At the end of the first pass, PADInit and AX output initialization still differed. The follow-up below recovered PADInit.

| Function | Original size | Result |
| --- | ---: | --- |
| `fn_801C2394`, SRAM initialization | 308 | Exact with a definition covering the retail 88-byte BSS extent. The previously saved external version reproduces 304 bytes and differs in one instruction at +0x24. |
| `fn_801E1450`, CARDInit | 172 | Exact with the two-element CARDControl array defined in the compiler input and the loop pointer reinitialized after SDK setup. The starting candidate compiled to 176 bytes. |
| `fn_801CFE10`, PADInit | 536 | Best still differs by 17 bytes. The discrepancies are confined to +0x1c0 through +0x1e3, during reset-mask and origin-pointer setup. All 24 inline clear-helper argument variants retained the same score. |
| `fn_801D49A8`, AX output initialization | 832 | Best in these ordinary checks still differs by 18 bytes. The final 792 bytes match. Explicit 320-word output and 160-word surround views reproduced that score. Moving the base setup after the reset stores worsened it. |

The generated original split inventory identifies `main_data.o` as the unique owner of both `lbl_80316DE0` (0x58 bytes) and `lbl_80335C40` (0x220 bytes). The SRAM donor declares 0x54 bytes of fields. The probe treated the remaining four bytes as reserved storage. With the complete extent, the existing mapper independently validated the section anchor and both address relocations. The first exact patches defined the shared objects in their candidate units, which the reviewers rejected.

The external-storage follow-ups tested 36 SRAM pointer and scheduling combinations, then 36 first-call and DMA argument combinations on the archived four-byte candidate. Its remaining difference is a register move versus an add-immediate with zero. The 36 CARD external variants covered fixed and unsized arrays, a containing structure, pointer and index loops, and local scheduling settings. None matched. Both matches required a separate check of storage ownership.

The VM preserves the source, objects, comparison bytes and scores under `build/GVJE08/nov27-sdk/`. The SRAM exact proof is `fn_801C2394/definitionTrue` with SHA-256 `1d01a2e1637cc218ebbb3fa56e0ae3e9dc4e7b3010d955f458b9a170c7555d5a`. The CARD proof is `fn_801E1450/submission` with SHA-256 `0da4e103177b1c19808396d9c3cb52f31df52db90779e1121e83ca2161c1ea78`. The harness artifacts preserve both patches, their checkpoints and the independent reviews under SRAM attempt 7 and CARD attempt 8. Probe drivers are under `scratch/nov27-sdk/`.

The initial spike ended at 69 blocked. The canonical VM build passed validation of 5,383 replacements.

## Shared BSS ownership

Both unit sources declare the shared object `extern`. A comment inside the initializer’s private compilation context marks the declaration for isolated MWCC compilation. The adapter gives MWCC a tentative definition in its temporary C input so it can reuse the section base across field accesses. Neighboring functions retain the external declaration. The relinker installs only the compiled instructions. Its existing relocation check requires a complete BSS object of the same name and extent in exactly one original split.

Compiling the ordinary source produced an undefined symbol for each object. Compiling the isolated input produced one BSS symbol of 88 bytes for SRAM and 544 bytes for CARD. The VM run directories contain both objects and the original inventory records in `bss-proof/`. SRAM attempt 9 and CARD attempt 10 passed independent review.

The two affected units passed all 128 and 320 replacement checks, respectively. The final ELF contains one SRAM object at `0x80316DE0` and one CARD array at `0x80335C40`. The rebuilt DOL matched the original (SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The ledger now records 5,385 integrated and 67 blocked.

## Follow-up across the remaining 67 blocked functions

Of the 42 blocked MWCC functions, 15 contain a zero-addend high/low address pair for a uniquely owned retail BSS object. Compiling the saved candidates with one named object at a time produced no new exact matches. Replaying 81 distinct archived candidates with earlier BSS failures exposed three functions where the original compiler had addressed several adjacent arrays from one base.

| Function | Use | Size | Single-object candidate | Verified array layout |
| --- | --- | ---: | ---: | ---: |
| `fn_801CF7AC` | PAD type and status callback | 812 bytes | 420 differing bytes | Exact |
| `fn_801CFE10` | PADInit | 536 bytes | 17 differing bytes | Exact |
| `fn_801D58C4` | AX voice synchronization | 616 bytes | 219 differing bytes | Exact |

The PAD type words fill the 16-byte object at `0x80318E60`. The adjacent 112-byte object at `0x80318E70` begins with 48 bytes of origins and 16 bytes of probe commands. AX uses the first `0x8B00` bytes of the `0x11400`-byte workspace at `0x80320B40`, with array starts at offsets `0`, `0x3B00` and `0x4B00`. Ordinary-object address relocations verified every pointer against its retail symbol and offset. The isolated-build mapper additionally checks compiled member names, offsets, extents and section size against the original storage owners and the exact relocation sites. Each instruction comparison includes all relocated bytes.

Two near matches remain. The SI transfer callback `fn_801C6B10` still interchanges registers r6 and r7 at eight instruction sites. Changing either BSS declaration, local declaration order, scope or register hints did not fix it. The AX output initializer `fn_801D49A8` improved from 18 differing bytes to eight in a diagnostic build with two arrays of `0x500` and `0x280` bytes. The remaining difference is the order of a zero immediate and the high half of the buffer address at offsets `0x04` and `0x10`. This diagnostic does not qualify it for promotion.

The VM receipts are under `build/GVJE08/bss-followup/`. `inventory.json`, `elf.json` and `history-rechecks.json` record the survey. `verified-layouts.json` records the archived full-byte comparisons. `ordinary.json` records the ordinary C address relocations.

Independent review approved all three C replacements. All 323 replacements in the affected unit matched in both the proposed and canonical source. The private and canonical full-game builds matched the original disc executable byte for byte (SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`). The final ELF retained one definition at each original BSS address. The ledger moved from 67 to 64 blocked, with 5,388 functions integrated. [Integration receipt](../sdk/imports/45aac124e5a04a03ba1885aa4cd26432.json)
