# AUX effect controller front: identification and factory preparation

Session `d821ca77`, 2026-10-10. **Proposal only; ready for independent review.**

Scope: `unknown/game_systems_2`, `.text [0x8011FD08, 0x8012005C)`;
four complete functions, 852 bytes (`0x354`). Read AGENTS.md,
research.md, the identification skill, and the prior
[container report](../game_systems_2.md). That earlier report identifies the
same AUX responsibility but its 80-byte initializer probe did not match.
Its already applied entity/shop portions are outside this scope.

## Decision

One reconstructed unit, `audio/aux_effects_front`, covers the complete scope.
This name denotes a partial responsibility, not an original filename.
Responsibility and C-lane compatibility have high confidence. **All four
functions exactly match standalone C with pinned ProDG 3.9.3 `-c -O3`**,
including the 380-byte selector. Use `fn_8011FD58` as the representative
admission probe. Both 196-byte lifecycle functions reproduce conditional branches,
callback calls, effect teardown, state transitions, indexed tables, and varargs
diagnostics. The initializer supplies additional loop/layout corroboration.
Factory readiness is proposed subject to independent recompilation/review.
Historical C versus procedural C++, original file identity, and unique compiler
release remain unrecovered; the conclusion concerns concrete current C-lane
support for every function. It does not classify the adjacent sound container.

The reconstructed unit does not reuse an existing split/source unit. No unknown
remainder is required: all four scoped functions have one observed responsibility
and measured C support. All 852 bytes (213 instructions) are covered exactly.
Deliverables: [proposal.json](proposal.json), text-only
[proposal.splits.txt](proposal.splits.txt), this report, and scratch evidence.

| Function | End exclusive | Bytes | Observed responsibility |
| --- | --- | ---: | --- |
| `0x8011FD08` | `0x8011FD58` | 80 | Byte-clear two 0x6A8-byte AUX state records; assign bus IDs |
| `0x8011FD58` | `0x8011FED4` | 380 | Select/update/replace effect, OFF/STOP dispatch, failure and size diagnostics |
| `0x8011FED4` | `0x8011FF98` | 196 | Unregister AUX callback, shut down active effect, reset flags/type |
| `0x8011FF98` | `0x8012005C` | 196 | Register buffer-clearing callback, shut down effect, transition to STOP |

## Observations and boundary evidence

All four bodies inspected in original split assembly. The initializer and
selector reference `0x802D9664`; records have flags at +0, bus at +2, effect
at +4, and a diagnostic allocation size at +8. The selector invokes the two
in-scope shutdown/stop functions at `0x8011FD8C` and `0x8011FDA0`.
Actual effect-name lookup instructions at `0x8011FE88..0x8011FE98` use
the pointer table at `0x8023B804`; AUX name lookup at
`0x8011FE68..0x8011FE78` uses `0x80337830`. The failure format string
at `0x80205220` is loaded at `0x8011FE10/0x8011FE18` and printed at
`0x8011FE20`. These references support audio effect control, independently
of string adjacency.

The left neighbor `fn_8011FADC` belongs to the already identified upgrade
shop. The right neighbor `fn_8012005C` is effect initialization and callback
installation. `fn_801201AC`, `fn_8012024C`, and `fn_801202D4` continue the
same effect lifecycle; the final one clears three 0x280-byte audio buffers.
Thus `0x8012005C` is an imposed scope boundary, not a recovered source-file
boundary. No internal subdivision of these four tightly related functions
is justified. A future complete AUX unit would require a separately authorized
investigation/application through `0x8012032C`.

## Research and application scope

Disposition: identified game audio service, proposed factory admission with
the exact 380-byte selector probe and three further exact C matches.
Probes use the ordinary original-instruction oracle and relocation handling;
there is no assembly injection, byte masking, source promotion, or flag change.
The actual adjacent `snd_seq2.cpp` source-path references were traced outside
this scope, as detailed below. Proximity does not establish this front's file.

Only session research and standalone scratch probes may be written. Data
ownership is unchanged; this proposal has text only. No splits, compiler pin,
source, manifest, tool code, original inputs, shared build outputs, queue,
or canonical checkout are changed. No full build or application performed.

## Inputs and preserved analysis

Read current split/symbol/compiler files and existing split assembly/ELF inputs.
Original DOL SHA1 is d146bb1d3ee33a3350a5c22117f64b65cd19296d, agreeing
with research.md. All 852 scoped assembly bytes were independently checked
against original DOL addresses before compiler comparison. No Ghidra-derived
names or decompiler output were used.

Inspected all four complete bodies, both boundary neighbors, actual callers,
effect helpers, callback setters, SDK initialization, allocation accounting,
tables, and direct source-path references. A whole-assembly scan records direct
calls and data references, including interior aliases of both AUX records.
Scanning aligned words in original data sections found no pointers to the four
entries or silence callback. Code demonstrably installs the latter. Static scans
do not exclude computed addresses or runtime-built tables.

Reproduce the read-only analysis:

~~~sh
python3 research/regions/unknown_game_systems_2-d821ca77/analyze.py
~~~

It writes only this session's artifacts:

- [Function inventory](artifacts/functions.csv).
- [Calls, xrefs, and original instruction hashes](artifacts/inventory.json).
- [All scoped assembly](artifacts/region.s).
- [Related and boundary assembly](artifacts/related.s).
- [Decoded original tables and strings](artifacts/tables.json).
- [Compiler receipts index](artifacts/compiler-probes.json).

The prior entity/shop divisions are already applied and outside this session.
The earlier 92-versus-80-byte audio initializer probe was a source-shape diff;
this session resolves C-lane feasibility for the complete remaining scope.

## Full behavior and useful research names

The descriptive function names here are reconstructed roles, not symbol renames:
fn_8011FD08 = aux_effects_reset; fn_8011FD58 = aux_effect_select;
fn_8011FED4 = aux_effect_disable; fn_8011FF98 = aux_effect_stop_to_silence.
All four have the same unit/disposition in the function table above.

### Reset and layout: observations

The initializer clears two 0x6A8-byte records at 0x802D9664 with a counted
incrementing pointer loop at 0x8011FD34..0x8011FD3C. It writes bus IDs 0/1
into halfword +2 and effect zero into halfword +4. Base construction occurs
at 0x8011FD08/0x8011FD10; stride multiplication at 0x8011FD1C.

Other bodies establish unsigned flags at +0, signed bus at +2, signed type at
+4, and a 32-bit allocation diagnostic at +8. Remaining bytes hold effect work.
These fields are inferred, not recovered typedefs. The second record's alias
0x802D9D0C, used independently by fn_80129C9C, is base +0x6A8.

### Largest selector: observations

The 380-byte selector takes bus/effect in r3/r4, indexes by bus *0x6A8,
and accesses sound control at 0x802D95C0.

- Type 0 calls disable at 0x8011FD8C; type 6 calls STOP at 0x8011FDA0.
- Otherwise it clears control +0x5C. With flags bit 0 active and matching
  type, it calls update fn_801201AC at 0x8011FDD0. Otherwise it initializes
  through fn_8012005C at 0x8011FDE0 or 0x8011FE00. For active replacement
  it then tears down the old type through fn_8012024C at 0x8011FDF0.
  The observed create-before-teardown order is preserved by the probe.
- A helper result of 1 prints failure at 0x8011FE20, clears flags, sets
  ERROR/type 7, records allocation size, and returns 1.
- Success sets flags 1/selected type, records control +0x5C except for
  CHORUS/type 3's fixed 0x1680, prints bus/type/size, and returns 0.
  OFF/STOP paths also return 0.

The allocation interpretation has further evidence: sound startup installs
allocation/free callbacks fn_80122610/fn_80122650 at
0x80122498..0x801224A8. The former adds its byte-count argument to control
+0x5C at 0x8012262C..0x80122638 before allocating from a heap.
SDK chorus initializer fn_801D847C requests 0x1680 bytes at 0x801D84A0,
corroborating the special diagnostic size.

### Disable and STOP: observations

Disable tests flags &3 and chooses AUX A/B using the bus halfword. It registers
NULL callback/context at 0x8011FF08 or 0x8011FF18, shuts down at 0x8011FF30
if flags bit 0 is set, resets flags/type to OFF, and prints bus/type.

STOP acts when flags bit 0 is set. It installs fn_801202D4 with NULL context
at 0x8011FFD0 or 0x8011FFE4, shuts down at 0x8011FFF0, and stores flags 2/
type 6 at 0x8011FFFC/0x80120000. Diagnostics run even when its condition
was false. The callback at 0x801202D4..0x8012032C clears three 0x280-byte
buffers through pointers at argument offsets 0/4/8. STOP therefore leaves a
silence-producing callback; OFF unregisters it.

## Actual callers, strings, tables, and service identity

| External caller / actual call site | Target | Observed context |
| --- | --- | --- |
| fn_801224C8 / 0x80122548 | reset | Sound-control startup |
| fn_80129B5C / 0x80129B80 | select | Bus 1/OFF |
| fn_80129B94 / 0x80129C0C | select | Gameplay-context-dependent bus 1/OFF path |
| fn_80129C20 / 0x80129C84 | select | Writes bus A delay parameters, requests bus 0/type 4 |
| fn_80129C9C / 0x80129CFC | select | Writes bus B reverb parameters, requests bus 1/type 2 |

The selector is the only observed direct caller of disable/STOP. In addition,
fn_80128FBC selects a shared record at 0x80128FD8..0x80129008 and renders
effect settings using the game's UI text helper. A debug/settings-menu role
is a hypothesis supported by rendering and AUX/effect labels; its actual
record accesses and the parameter writes above are observations.

The original DOL table at 0x80337830 contains pointers 0x802051A8/
0x802051B4 to the AUX A/B labels. The table at 0x8023B804 contains eight
pointers 0x802051C0..0x80205214 to OFF, REV HI, REV STD, CHORUS, DELAY,
REV DPL2, STOP, ERROR. Actual lookup sites are given above, with repeated
uses at 0x8011FF40/0x8011FF64 and 0x80120008/0x80120028. Formats at
0x80205244/0x80205248/0x80205258 print labels and decimal/hex allocation
diagnostics. These are decoded original bytes with actual xrefs, not ownership
claims from string adjacency.

The two 12-byte callees 0x801D3F18/0x801D3F24 each store r3 callback
and r4 context into their own small-data globals. Their use and the published
callback signatures support inferred identities AXRegisterAuxACallback/
AXRegisterAuxBCallback.
[The primary dolsdk2001 AX header](https://raw.githubusercontent.com/doldecomp/dolsdk2001/master/include/dolphin/ax.h)
was checked on 2026-10-10, declarations at lines 232–233. The previous
implementation comparison's [provenance](../game_systems_2/artifacts/sdk-reference.json)
is retained. This identifies an API by inference, not an exact SDK release.

The proposed code owns OFF/STOP/ERROR transitions, combined records, application
allocation diagnostics, and game control entry points. Reverb/chorus DSP
implementations are callees in the separate SDK range. Sampled SDK prologues at
0x801D72C8/0x801D847C save LR before stack allocation, unlike the front's
stwu-first ProDG-compatible prologues. This fingerprint is corroboration only.
No runtime, middleware, or SDK implementation identity is evidenced for the front.

## Detailed boundaries and alternatives

**Left 0x8011FD08:** preceding fn_8011FADC (0x8011FADC..0x8011FD08)
is a price/affordability switch using catalog 0x802D93B8, gameplay currency
+0xF8, and pending payment 0x802C6280 +0x28E8. Its last return is at
0x8011FD04. The next function resets sound records, called by sound startup
and with no catalog/payment references. This is a responsibility boundary;
original file separation is not proved.

**Internal starts 0x8011FD58/0x8011FED4/0x8011FF98:** keep one unit.
The record layout, direct calls, labels, and lifecycle tie all four together.
Separate original files for reset/selector/OFF/STOP would be speculative.

**Right 0x8012005C:** supplied scope limit at the next whole function, inside
the same responsibility. That helper selects work offsets
+0x0C/0x1EC/0x340/0x3DC/0x43C, initializes SDK effects, and installs callbacks.
fn_801201AC updates them; fn_8012024C tears them down; fn_801202D4 is
silence. fn_8012032C begins a sound request wrapper. The eight-function
extent [0x8011FD08, 0x8012032C) is a plausible future complete AUX unit,
requiring separate scope and adjacent scaffold/history review.

**Nearby C++ path:** snd_seq2.cpp at 0x80205440 has actual panic xrefs in
fn_801230C4 at 0x80123180/0x80123188, fn_80123300 at
0x80123490/0x80123498, and fn_801235EC at 0x801236BC/0x801236C4.
All are outside this scope. These are direct source-path evidence for those
paths; proximity cannot assign their original file/language to the front.
Historical procedural C++ or a larger shared sound file remain hypotheses.
The current C lane concretely supports every scoped function.

## Compiler receipts and admission rationale

Standalone sources contain ordinary C, declarations, and inferred records:
no inline assembly, instruction byte arrays, register prescriptions, pragmas,
or extra compiler flags. Directly wrote .c/.h under scratch/unknown/game_systems_2;
did not use missing-source init. Reproduce from this workspace:

~~~sh
python3 tools/decomp_function.py try unknown/game_systems_2 fn_8011FD58
~~~

Replace the final argument with each other function for corroboration.

| Function | Expected / actual bytes | Result | Final experiment |
| --- | ---: | --- | --- |
| fn_8011FD08 | 80 / 80 | MATCH, zero differences | 46f7f40fc0c44cd697a74ef6bb29c0df |
| fn_8011FD58 | 380 / 380 | MATCH, zero differences | d3755d876290434d9c08d5cf6affb03b |
| fn_8011FED4 | 196 / 196 | MATCH, zero differences | dd61528f44be4444b797a300a881bbf0 |
| fn_8011FF98 | 196 / 196 | MATCH, zero differences | 5fde68f82b9043088ccaef005cda614d |

The [receipts index](artifacts/compiler-probes.json) records full receipt/source/
header paths, hashes, and exploratory diffs. The representative probe's
expected/actual SHA256 is
94a9fc7bb7ac316c7e95b0a8cfeaba5cc6416f71c83ac6a10cb86c58939e62ec.

The ordinary oracle materializes relocations and compares exact original linked
instructions, including calls, local branches, and SDA operands. Expected bytes
independently agree with the DOL. No differences are masked. Current candidate/
header hashes agree with the successful experiments.

Initial shutdown/selector diffs of two/six bytes remain archived and were resolved
by C statement ordering in independent state stores. Expressing reset as the
observed pointer/count loop also resolves the previous larger indexed-loop probe.
The compiler configuration was unchanged.

Both 196-byte bodies corroborate the selector by matching branches, callbacks,
teardown, state transitions, indexed tables, varargs setup, and stack/register
saves. Reset matches nested loops. All bodies use POD-style fields and direct
procedural calls; no virtual dispatch, vtable writes, constructors/destructors,
or exception support was observed. Their absence alone would not prove C origin.
Here every function additionally has positive exact C evidence. Category game_c
means supported game C matching, not historical .c or unique release proof.

## Data ownership hypotheses; no data application plan

| Data | Observed use / hypothesis | Application disposition |
| --- | --- | --- |
| .rodata 0x802051A8..0x8020525C | Front AUX/type labels and diagnostics | Retain in unknown/game_systems_2 |
| .data 0x8023B804..0x8023B824 | Eight type pointers | Retain in main_data |
| .sdata 0x80337830..0x80337838 | Two AUX pointers | Retain in main_data |
| .bss 0x802D9664..0x802DA3B4 | Inferred two records, shared with settings helpers | Retain current ownership and aliases |
| .bss 0x802D95C0..0x802D9664 | Shared sound control, allocation accumulator at 0x802D961C | Retain current ownership |
| .rodata 0x8020525C | DPL2 diagnostic referenced at 0x80120124/0x80120128 | Retain in redhot/snd_seq2 |

Current BSS symbols subdivide interior fields; their individual sizes do not
represent complete inferred records. The text fragment replaces only the old
text line; its unknown container retains the data stanza. No data ownership
changes or symbol renames are proposed.

## Admission plan, unresolved steps, and verification

Propose admitting all four functions as audio/aux_effects_front after independent
review/recompilation of the 380-byte fn_8011FD58 probe. The other probes are
corroboration/reusable research candidates, not promoted replacements. Adjacent
C++/SDK/runtime/middleware functions are not included; no unsupported remainder
is concealed.

The harness must check exact coverage, preserve data/symbol identities, change
only text ownership, create a new INCLUDE_ASM scaffold, verify original checksum
and baseline/changed full native DOLs, and sync four tasks when canonical work is
idle. There is no existing C, replacement, or factory history in this
unscaffolded remainder. Final application must recheck those invariants.

Specific unresolved next steps:

1. Independently recompile the saved selector and assess all four bodies before
   approving the game C disposition. All four exact probes are available.
2. Coordinate inferred external prototypes with adjacent sound code during
   source integration: init/update returns are used; teardown returns are unused.
   Exact instructions cannot recover unused source-level type information.
3. Investigate the four following helpers through 0x8012032C in a separate
   sound session before claiming a complete original file. Preserve adjacent
   redhot/snd_seq2 scaffold and history during migration.
4. Recover original filename/language from direct source/symbol provenance.
   Later .cpp assertions are leads. No alternate compiler or C++ adapter is
   needed to reproduce these four scoped functions in the existing C lane.

Verified: schema, harness read-only validate_plan, exact function extents/coverage,
original DOL instruction agreement, four zero-difference compiler receipts, and
current candidate/header hashes. A read-only harness split preview retains data.
The final verification result is preserved in
[validation.json](artifacts/validation.json).
No Ninja/full build, application, promotion, tool download, queue modification,
commit, or nested agent was run. Only this session's research and scratch probes
were intentionally written; source/configuration, tool/oracle code, installed
tools, original inputs, shared build outputs, and canonical checkout are unchanged.
The global research index was left unchanged under the user's edit restriction;
this report links the relevant previous decision directly.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 4,
  "new_units": [
    "audio/aux_effects_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_systems_2-d821ca77/report.md",
  "usage": {
    "input_tokens": 2078040,
    "cached_input_tokens": 1923200,
    "cache_write_input_tokens": 0,
    "output_tokens": 39596,
    "reasoning_output_tokens": 7197
  }
}
