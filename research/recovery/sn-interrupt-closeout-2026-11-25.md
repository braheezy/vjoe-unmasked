# SN interrupt entry audit, November 25

Investigated the two remaining blocked entries in `runtime/debug_monitor_support`.
Both have five preserved attempts. No C replacement was recovered. Retain
`func_801B04B8` (100 bytes); leave `func_801B2854` (72 bytes) blocked.

## Fresh C checks

All checks used the assigned ProDG 3.9.3 `-c -O3` profile and the ordinary
relocation mapper, without instruction masking or compiler changes. Inputs
were copied from attempt-5 checkpoints; the checkpoints were not modified.
Temporary canonical reservations excluded overlapping function work.

| Function | Source variant | Compiled bytes | Difference score |
| --- | --- | ---: | ---: |
| func_801B2854 | Saved constrained handler | 72 | 21 |
| func_801B2854 | Direct SDK calls, return last result | 72 | 27 |
| func_801B2854 | Direct SDK calls, void return | 72 | 27 |
| func_801B04B8 | Saved volatile context | 100 | 58 |
| func_801B04B8 | Nonvolatile context (diagnostic) | 100 | 61 |
| func_801B04B8 | Context bound to r31 | 92 | 90 |

Score is differing overlapping bytes plus absolute length difference. VM
receipts, source/header inputs, objects, expected bytes and actual bytes are
in `build/GVJE08/nov25-monitor/`; the probe is `scratch/nov25-monitor/probe.py`.
The nonvolatile variant tests scheduling only, not the correctness of removing
asynchronous access semantics.

## Vendor verification

Replayed `scratch/focus-next-decoder/monitor.py`, extracting unmodified
`ppcdown.o`, `fileserver.o`, and `proview.o` from the preserved ProDG 3.9.3
archive, then linking with the attempt-6 placement script and GNU gold.
All three complete text sections equal the original DOL (11,748 bytes).
The archive SHA-256 is
`4386418ca66c39d38e3149f425482a9fc6ecc5337b01ca7301a157951a67c4a3`.

| Function | Archive symbol | Linked/original SHA-256 |
| --- | --- | --- |
| func_801B04B8 | EnableMetroTRKInterrupts | 04dae1bd533c68e65b7ebab2a5f320ac3d86a6466475a7c3cdd83c6fb47ac59b |
| func_801B2854 | SNInitInterrupts | 6ba438f88da79fa6ced03abfee32144609195eff04ce20ec41ea1396913195cf |

Both archive symbols are zero-size STT_NOTYPE entries in objects with temporary
STT_FILE names; `dummy.o` instead names `dummy.c`. These are corroborating
assembly-provenance observations, not proof that ordinary C cannot implement
their behavior. See [the earlier audit](sn-fileserver-and-interrupt-entries.md).

## Decisions and limits

`func_801B04B8` calls the transport callback at context +0x698, copies the
resulting raw r3 to r4, and calls OSReport without normal variadic CR setup.
One transport table selects the established `void fn_801EEEC4(void)` no-op
(`blr`); a value-returning callback prototype would invent a return contract.
The diagnostic string has no conversions, so the raw extra argument is not
needed to print the message. Nevertheless these are actual vendor instructions:
preserving their raw-register forwarding in an ordinary C expression would
require a fabricated return value or an assembly adapter. Together with the
exact vendor object and assembly-style entry metadata, this supports retaining
the original entry. This is an explicit implementation decision, not a claim
that the high-level operation is impossible in C.

`func_801B2854` masks interrupts, installs a handler, then unmasks interrupts.
Its saved candidate has the correct calls and size; differences remain in
frame ordering and `lis/ori` versus `lis/addi` address formation. The final
mask result need not be a meaningful callback return: the caller's diagnostic
does not consume it. No required nonstandard register interface was established
here. Vendor membership and repeated C failures alone are insufficient for a
retention decision. Preserve this candidate for a targeted historical compiler
or source-context investigation; do not repeat generic C retries or change the
runtime profile globally.

Retention changes metadata only, preserves the five-attempt history, and does
not increase C coverage. Original names, source, compiler settings and split
objects are unchanged.

## Final verification

`task vm-build` passed, validating 5,381 registered C replacements. A separate
complete byte comparison of `build/GVJE08/main.dol` against the extracted input
passed with SHA-1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
The unit ledger now contains 30 integrated C functions, 92 retained assembly
entries and one blocked C candidate. The retained function still has its five
attempts and the original checkpoint path.
