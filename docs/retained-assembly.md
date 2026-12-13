# Retained assembly

Run `task vm-build` to generate the local listings before opening the factory.
The retained decisions and listing digests are versioned in the registry.
Generating the listings never changes those decisions or their digests.

`config/GVJE08/retained_assembly.json` records explicit decisions to keep a
function in its original assembly form. Each entry needs a reason, supporting
research/ABI evidence, an acceptance timestamp and SHA-256 of its assembly
listing. This is appropriate for established assembly contracts (patch slots,
register-specific entry points, hardware operations), not merely a failed C
attempt. Do not automatically accept difficult functions or broaden a worker's
scope to change these decisions.

The dashboard function detail offers **Accept as retained assembly** and
**Reopen decision**. Accepted entries use `retained_asm` in the ledger, stay out
of matching/review retry queues and attention counts, and retain all attempt
history. Inventory synchronization preserves the decision. A changed listing
requires renewed review. Reopening restores an unfinished state; assembly-only
runtime policy still prevents dispatch through an ordinary C lane.

Blue-grey map segments and the Retained Assembly count show these separately.
C source coverage remains C-only; handled coverage is C plus accepted assembly.
The Functions in C denominator excludes accepted assembly functions: C targets
= all sized functions minus retained ASM. Reopening a decision restores that
function to the C target; it never creates an additional C match.
Acceptance changes metadata only: it neither modifies original code nor proves
a new C replacement. Shared blockers affecting only accepted assembly disappear
from the active dashboard view, while their historical records remain intact.

## Checking a decision

The [decision file](../config/GVJE08/retained_assembly.json) groups the 200
accepted entries by split unit. Hash the listing as stored, including whitespace,
and compare it with the recorded digest before relying on an entry. Run
`task coverage` for the complete inventory. The runtime report also describes
[the unsized label at 0x801BC720](../research/regions/runtime_msl-2b04b425/report.md).
It has no separate function extent in the symbol map.

The [audit](../research/recovery/retained-assembly-audit-2026-11-18.md) and
[monitor register contracts](../research/recovery/sn-monitor-register-contracts.md)
record how the decisions were made. A source replacement can contain inline
PowerPC and still be a compiled replacement. A retained function has no
replacement entry.
