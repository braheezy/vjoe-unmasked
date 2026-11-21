# Scripted entity layout: identification and factory admission plan

**Decision: retain one unit, `game/scripted_entity_layout`, and propose both
functions for the pinned game C factory.** The complete 3,352-byte substantive
function now matches the original linked instructions exactly with ProDG 3.9.3
`-c -O3`. The four-byte companion hook also matches. The prior missing compiler
proof is resolved for this scope. This is an admission proposal, not applied
scaffolding or C promotion.

| Proposed unit | Text start inclusive | Text end exclusive | Functions | Bytes | Category / confidence | Disposition |
|---|---|---|---:|---:|---|---|
| `game/scripted_entity_layout` | `0x801AF590` | `0x801B02AC` | 2 | 3,356 | game C / high | Factory ready, subject to independent review and harness verification |

The name is **reconstructed from responsibility**, retained from the earlier
naming decision. No original source filename, historical function name, precise
asset name or historical compiler release is recovered. Confidence is high in
game responsibility and compatibility with the selected C lane; precise visual
interpretations below remain hypotheses.

## Inputs, provenance and complete coverage

Read AGENTS.md, the identification skill, research.md's selected-compiler evidence,
and the current shared journal through `python3 tools/decomp_journal.py show`.
Relevant prior work:

- [Original larger-region investigation](../unknown_game_or_lib_2_1-d3b90561/report.md): established the layout responsibility and deferred admission for lack of a qualifying in-segment probe.
- [Subsequent naming/application decision](../tiny-game-support/report.md): retained the same bounds and symbols under the current `game/` name, with zero new factory functions.
- [Stage-event callers](../unknown_game_or_lib_1_2_2-32940c5c/report.md): independently identified the game scene/controller cohort using this routine.

Primary inputs are `config/GVJE08/splits.txt`, `symbols.txt`, the active original
split assembly/object, and `out/P-GVJE/sys/main.dol`. DOL SHA-1 is
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Both entire scoped bodies and 17 related
caller/callee/neighbor bodies were checked byte-for-byte against that DOL.
[Coverage and hashes](artifacts/coverage.json) are reproducible with
[`evidence.py`](evidence.py). It filters by active split units: the shared build
directory also contains a legacy `unknown/scripted_entity_layout.s` export, which
would otherwise double-count this scope. No Ghidra, donor source or external
binary was used.

| Authoritative symbol | Start | End exclusive | Size | Useful reconstructed name / responsibility |
|---|---|---|---:|---|
| [`fn_801AF590`](artifacts/fn_801AF590.s) | `0x801AF590` | `0x801AF594` | 4 | `scripted_entity_layout_hook`: empty companion hook, one `blr` |
| [`fn_801AF594`](artifacts/fn_801AF594.s) | `0x801AF594` | `0x801B02AC` | 3,352 | `setup_scripted_entity_layout`: select resources and parameters, spawn and place a complete presentation arrangement |

These names are research descriptions only; authoritative address-based symbols
are unchanged. The two functions cover all 3,356 requested bytes, without padding,
gaps, overlaps or an unexplained remainder.

## Observations: complete layout routine

The large body takes one integer selector in `r3`, not an actor/instance pointer.
It has a `0x1B8`-byte frame, saves `r15..r31` and `f27..f31`, zeroes two local
three-float vectors, and copies nine immutable original tables into local arrays.
There are 23 static calls to the game entity allocator, 23 to the null-safe actor
setup helper, 12 to the three-float parameter setter, two zero-fill calls and one
conditional audio request. All arithmetic is scalar. The saved source implements
the **whole body**, including every guarded allocation, null check, parameter load,
flag write and the final position increment.

### Selector tables and observed inputs

Three resource tables at `0x8020DFD8`, `0x8020DFF4`, `0x8020E010` each contain seven
signed integers. Six parameter-component tables at `0x8020E02C`, `0x8020E04C`,
`0x8020E06C`, `0x8020E08C`, `0x8020E0AC`, `0x8020E0CC` each contain **eight** floats.
The first three components form parameter set A; the last three form set B.
[Exact table payloads and referencing PCs](artifacts/tables.json) retain every
entry. The following combines the seven observed selector positions:

| Selector | Resource 1 | Resource 2 | Resource 3 | Parameter set A | Parameter set B |
|---:|---|---|---|---|---|
| 0 | `0x92` | `0x9F` | `0xA4` | 64, 255, 64 | 96, 96, 255 |
| 1 | `0x93` | `0xA0` | `0xA5` | 64, 128, 255 | 96, 255, 96 |
| 2 | `0x94` | `0xA2` | `0xA7` | 255, 64, 64 | 96, 255, 255 |
| 3 | `0x95` | `0xA3` | `0xA8` | 255, 255, 64 | 96, 96, 255 |
| 4 | `0x96` | `0xEC` | `0xEE` | 64, 255, 255 | 255, 96, 255 |
| 5 | `0xEA` | `0xED` | `0xEF` | 255, 255, 255 | 255, 255, 255 |
| 6 | skip | skip | `0xAD` | 64, 255, 255 | 192, 255, 192 |

The skipped entries are `0x80000000`, tested as signed negative values. All six
parameter tables have a final eighth value of 255; this does **not** establish a
valid selector 7 because the resource tables have only seven entries. All nine
call sites establish selectors in `0..6`, including both 2 and 3, which the earlier
summary did not explicitly enumerate. There is no bounds check in the original;
the probe preserves that behavior rather than inventing a new supported domain.

### Entire allocation/placement sequence

Every allocation uses `fn_800C5228(resource, 0x21, position, 3)`. The local origin
starts at zero, so these are the observed initial position components; Z remains
zero. [All call PCs](artifacts/callee-map.json) and
[scalar constants with xrefs](artifacts/constants.json) accompany the complete
disassembly.

| Allocation call PC(s) | Resource(s) and condition | Position(s) | Additional work |
|---|---|---|---|
| `0x801AF994`, `0x801AF9DC` | Resource 1, then `0xAF`; if resource 1 is nonnegative | (64,15) twice | Set A on `0xAF` |
| `0x801AFA58` | Resource 2, if nonnegative | (396,46) | Actor setup |
| `0x801AFAC0` | Resource 3, if nonnegative | (256,386) | Actor setup |
| `0x801AFB28`, `0x801AFB88` | `0xB0`, then `0x98`; if resource 1 is nonnegative | (316,36) twice | Set B on `0xB0` |
| `0x801AFBE8` | `0x9E` | (128,434) | On nonnull result, byte `+0xCA = selector + 1` at `0x801AFC00` |
| `0x801AFC54`, `0x801AFCBC`, `0x801AFD38`, `0x801AFDAC` | Four `0xB1` | (48,356), (280,356), (48,396), (280,396) | Set B; OR actor `+0xD0` with 0/4/2/6 |
| `0x801AFE20`, `0x801AFE68`, `0x801AFEC8`, `0x801AFF28` | Four `0x97` | Same four positions | OR actor `+0xD0` with 0/4/2/6 |
| `0x801AFF90`, `0x801AFFF8`, `0x801B0074`, `0x801B00E8` | Four `0x8F` | (128,15), (384,15), (128,335), (384,335) | Set A; OR actor `+0xD0` with 0/4/2/6 |
| `0x801B016C`, `0x801B01D4` | Two `0x90` | (11,175), (501,175) | Set A; second actor OR `+0xD0` with 4 |
| `0x801B0250`, `0x801B027C` | Two `0x91` | (128,399), then (384,399) | Last placement increments the current X by 256 without a new origin copy |

A zero flag entry above means no OR is performed on that first actor, not that
its entire flags word is initialized to zero. The actor-setup call at
`0x801AFB94` is deliberately **outside** the preceding resource-1 guard. For
selector 6 it receives the retained last actor from resource 3, even though no
`0x98` actor was allocated. The exact candidate preserves this call, all null
checks, and all allocation-failure paths. There are 23 allocation sites, not 23
unconditional successful creations.

### Callees and actual provenance

| Callee | Size / inspected behavior | Consequence |
|---|---|---|
| [`fn_800C5228`](artifacts/fn_800C5228.s), `game/esp_effects_front` | 212 bytes; allocates via `fn_8019C998`, resolves resource via `fn_800C4A34`, copies the supplied vector to actor `+0x40/+0x44/+0x48`, stores mode at `+0xC9`, resource at `+0x222/+0x224`, final argument at `+0x226`, installs callback `fn_800C37E0` | Concrete game effect/entity creation, not a guessed library allocation API |
| [`func_801B02C4`](artifacts/func_801B02C4.s) | 116 bytes; null-safe; writes 4096 and 0.1 to `+0x138/+0x13C`, 125 to `+0x88`, 3 to `+0x98`, differences `256-x` / `224-y` to `+0x230/+0x234`, and ORs `+0x22C` with `0x40000` | The immediate right neighbor configures the exact actor layout used here |
| [`func_801B02AC`](artifacts/func_801B02AC.s) | 24 bytes; null-safe; stores `f1/f2/f3` at `+0xA8/+0xAC/+0xB0` | Directly establishes the parameter ABI; does not establish original field names |
| [`fn_80129D10`](artifacts/fn_80129D10.s), `game/stage_audio_controls_front` | 184 bytes; manipulates game audio request state and calls `fn_8012032C` | Request `(0,0x8E)` at `0x801AF934` is omitted for selector 1 |
| [`memset_like`](artifacts/memset_like.s), `0x801B8A6C` | 148 bytes; fills the destination with the low byte of argument 2 for argument-3 bytes and preserves the destination return register | Compatible target for compiler-generated standard `memset` calls; does not classify the caller as runtime code |

There is no directly referenced string, source path, assertion, SDK banner or
middleware signature in either scoped function. The allocator's failure path
loads `0x80200890` at `0x800C52CC/0x800C52D4`, then calls `debug_printf` at
`0x800C52E0` with `NO PULL ESP ==> ID[%x] ANM[%x]\n`. This corroborates game ESP
resource handling; the diagnostic belongs to the **callee**, not this unit's
source file. [String trace and search limits](artifacts/strings.json) are explicit.

## Observations: all callers and the empty hook

All nine direct layout calls come from the existing
`game/stage_scene_events_116_11c` cohort. Complete original caller bodies and
[argument-setup windows](artifacts/caller-windows.json) were inspected and
DOL-validated, including the large 1,948-byte and 3,640-byte state machines.
Their surrounding branches manipulate scene/actor state and context flags;
these are game-controller callers, independent of the layout probe's equality.

| Caller | Selector setup PC | Selector | Layout call PC |
|---|---|---:|---|
| `fn_80193110` | `0x801934B4` | 0 | `0x801934C8` |
| `fn_8019494C` | `0x8019499C` | 1 | `0x801949A0` |
| `fn_80195060` | `0x801951D4` | 6 | `0x801951E0` |
| `fn_80195404` | `0x801954A4` | 1 | `0x801954EC` |
| `fn_8019610C` | `0x80196374` | 2 | `0x801963D0` |
| `fn_8019837C` | `0x80198510` | 3 | `0x80198560` |
| `fn_8019916C` | `0x80199394` | 0 | `0x80199398` |
| `fn_8019A054` | `0x8019A1A0` | 4 | `0x8019A1A4` |
| `fn_8019A36C` | `0x8019A390` | 5 | `0x8019A3AC` |

`fn_80195404` immediately calls the empty `fn_801AF590` at `0x801954F0`, then
advances its state byte at `+0x91`. This is the hook's only direct caller found.
An aligned initialized-data scan finds no pointers into either scoped body,
including the screen-effect callback tables. This supports a direct scene-helper
cohort. It does not rule out a computed runtime pointer or an unseen asset/script
reference.

## Exact compiler evidence and reproducible admission proof

Both standalone C/header pairs are retained in `scratch/game/scripted_entity_layout/`
and durably copied under [`probes/`](probes/fn_801AF594.c). No source scaffold was
required and `init` was not used. All instructions are generated from C: no
instruction assembly, fixed registers, hardcoded branch displacements, patched
expected bytes, relocation masking or modified compiler flags are used.

| Probe | Ordinary experiment | Exact bytes | Role |
|---|---|---:|---|
| [`fn_801AF594.c`](probes/fn_801AF594.c), [header](probes/fn_801AF594.h) | `50ef25b675ee455196ad401f0ad5c689` | 3,352 / 3,352 | Qualifying representative probe; covers **all substantive in-scope code** |
| [`fn_801AF590.c`](probes/fn_801AF590.c), [header](probes/fn_801AF590.h) | `fc0a74f87b2c4f628c29f9e40f5386ca` | 4 / 4 | Companion-hook check only; independently insufficient compiler evidence |

Large-probe expected and actual SHA-256:
`31577f1e0c9714608009b30f66ff341a2f18977562ac01545c088aa05b078575`.
Flags are exactly `-c -O3`, compiler `prodg`, version `3.9.3`. An earlier full match
`226a9c08e55a4734b65df6ef07daf113` was cleaned into the final ordinary C source and
freshly rechecked. [`proof.json`](proof.json) retains source hashes, tool/input
hashes, zero-mismatch receipts, alias relocations and plan-validation results.

The two zero-initialized local arrays synthesize standard `memset` calls. The
probe header uses the supported C declaration
`extern void *memset(void *, int, unsigned int) __attribute__((alias("memset_like")));`
to bind that standard compiler name to the audited canonical address-based name.
This is a symbol alias with **zero emitted instructions**. Object relocations at
offsets `0x40/0x58` resolve to `memset_like`, matching original call PCs
`0x801AF5D4/0x801AF5EC`. The normal source-declaration collector preserves the alias.
Neither the oracle nor the canonical symbol/alias maps were changed.

Measured source-shape requirements in this probe were ordinary zero initializers
rather than explicit fill calls, named typed aggregate copies for the nine
immutable tables, and unwrapped placement/flag statements. `do/while(0)` wrappers
changed call-argument scheduling; removing the final flag wrappers changed the
152-byte-difference candidate into a full exact match. Detailed intermediate
experiments remain in scratch; these are local measurements, not a universal
codegen rule.

The reusable synthesized-`memset` symbol-binding finding was appended to the
latest canonical shared journal through its authorized `add --entry-json`
helper. Its applicability is limited to the tested ProDG configuration and
independently audited compatible callees; it does not authorize symbol renames
or skipping byte checks.

Reproduce from this workspace:

```sh
python3 research/regions/game_scripted_entity_layout-e90d3e14/evidence.py
python3 tools/decomp_function.py try game/scripted_entity_layout fn_801AF594
python3 tools/decomp_function.py try game/scripted_entity_layout fn_801AF590
python3 research/regions/game_scripted_entity_layout-e90d3e14/preserve_proofs.py
```

The final helper preserves compact proofs and calls the real
`harness.regions.validate_plan` without applying anything. It verifies exact
two-function coverage, original source/scaffold absence, unchanged protected
compiler/oracle/symbol/object inputs from the receipts, and both exact matches.
The supplied JSON proposal passes. Probes are not registered or promoted.

### Language/compiler classification and limits

The substantive function is procedural selector-driven game code with direct
integer/pointer calls, scalar floating-point arithmetic and local aggregate
copies. There are no in-scope virtual/indirect calls, constructors, exception/RTTI
operations, paired-single/GQR conversions or SDK hardware routines. Its only
other in-scope function is a completely inspected empty hook explicitly paired
by the game caller. This is not an inference from an unrelated easy leaf: **all
3,352 nontrivial bytes** match pinned ProDG C, and its dependencies and callers
positively establish game responsibility. Both functions can therefore be
proposed together for the existing game C adapter.

C++ could express the same procedural behavior; equality establishes supported
C compatibility rather than proving the original language or a unique historical
ProDG release. No compiler classification is transferred to `runtime/msl`, the
audio implementation or another unit merely because it is called here.

## Every boundary, alternatives and retained data ownership

| Boundary | Evidence on both sides | Decision |
|---|---|---|
| `0x801AF590`, requested start | Left body `fn_801AF4E4` is a 172-byte screen-effect draw wrapper: context `lbl_80338248`, rectangle 512x448, screen helpers `fn_801A94E0`, `fn_801A9614`, `fn_801A9AE4`, `fn_801AD060`. Right is the empty scene companion, immediately followed by the layout body. | Preserve the existing responsibility boundary; do not merge with unrelated screen callbacks. It is not proof of an original filename. |
| `0x801AF594`, internal function start | Left is the four-byte hook; right is the substantial layout function. Their direct pairing is observed at `0x801954EC/0x801954F0`. | No new split: an empty standalone unit would add no defensible responsibility or compiler group. |
| `0x801B02AC`, requested end | Left returns at `0x801B02A8`. Right `func_801B02AC` and next `func_801B02C4` are the actor setters called throughout the left body. Eight zero padding bytes at `0x801B0338` separate them from a later copy-support helper at `0x801B0340`. | Preserve the authorized scope end. The current `runtime/msl` header is **not** evidence that runtime begins here; review that neighbor separately. |

There is no justified internal division of the large routine: its blocks share
the same selector, vectors, local tables and actor ABI, and none can be split
without bisecting a function. A new name would only duplicate the existing
responsibility label. No unknown remainder is needed within the exact requested
range.

**All data remains in its existing owner.** The nine tables and position literals
lie in `unknown/game_or_lib_2_1`'s `.rodata [0x8020DD8C,0x8020E4A0)`. That owner
also includes unrelated data. The strongly referenced layout subset
`[0x8020DFD8,0x8020E138)` is evidence for future data research, not a data split
in this plan. The following helper literals `0x8020E138..0x8020E14C` are outside
the scoped text's direct ownership claim. [Shared data xrefs](artifacts/data-xrefs.json)
and raw table/literal addresses remain explicit; spatial adjacency is not treated
as source ownership.

## Hypotheses and specific unresolved research

- The 0..255 three-component parameters and actor `+0xA8/+0xAC/+0xB0` stores suggest tint/color channels. Trace the draw consumer of these fields before assigning RGB names or types canonically.
- Repeated rectangular positions and flag patterns 0/4/2/6 suggest reflected panel/frame parts. Decode the renderer's `+0xD0` bit consumers and resource metadata through `fn_800C4A34` before calling them flip flags or naming particular textures.
- Seven resource variants, the `selector+1` byte and scene callers support a staged presentation layout. Recover the resource-ID-to-asset mapping before asserting a particular episode/title/scene or replacing the useful coarse name with one of those guesses.
- The immediately following actor setters probably belong to the same logical family. Their original-file relationship and the first genuine runtime boundary need an independently scoped investigation preserving the existing runtime owner's text/history.

These naming/asset questions do not block the measured game C compatibility of
the complete requested scope. Bounds outside the observed selector domain remain
unspecified by this reconstruction.

## Concrete application plan and verification status

[`proposal.json`](proposal.json) and [`proposal.splits.txt`](proposal.splits.txt)
retain the current unit and text bounds, with `factory_ready: true` and
`probe_function: fn_801AF594`. Proposed effect: prepare **one existing unscaffolded
unit / two factory functions / 3,356 bytes**. No symbol rename, text expansion,
data reassignment, compiler change or task-history migration is part of this
proposal.

The harness must independently recompile the large probe and review the full
evidence, wait for canonical work to be idle, recheck source/history eligibility,
then generate the two INCLUDE_ASM stubs/snippets without replacing any existing C
or task history. It must retain data ownership, verify original and resulting
native DOLs/checksum, and only then synchronize the factory inventory. The exact
scratch candidate is evidence and a useful starting point; normal independent
source review/promotion checks still govern any later C replacement.

**Current verification:** original-DOL coverage PASS; both ordinary scratch byte
checks MATCH; structured plan validation PASS. **Application status:** proposed
only. No Ninja/full build, source promotion, queue change, canonical split/symbol
edit or compiler-selection change was performed. Full DOL verification is
reserved for the harness's reviewed application phase as requested.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 2,
  "new_units": [
    "game/scripted_entity_layout"
  ],
  "unprepared_functions": 0,
  "timings_seconds": {
    "starting": 0.198,
    "researching region": 2729.539,
    "checking compiler compatibility": 4.099,
    "reviewing region proposal": 131.176,
    "waiting to prepare factory units": 3592.546
  },
  "report": "research/regions/game_scripted_entity_layout-e90d3e14/report.md",
  "usage": {
    "input_tokens": 7341048,
    "cached_input_tokens": 7185792,
    "cache_write_input_tokens": 0,
    "output_tokens": 53841,
    "reasoning_output_tokens": 18666
  }
}
