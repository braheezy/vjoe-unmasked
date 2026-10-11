# Region identification and factory admission: unknown/game_or_lib_1_2_1

## Decision

Propose three reconstructed game C units covering exactly `.text
[0x8018F740, 0x80193110)`: **34 functions, 14,800 bytes (0x39D0)**. All three
are compatible with the pinned **ProDG 3.9.3 `-c -O3`** factory lane on the
available evidence. Each has its own substantial, ordinary-C exact scratch
probe; a fourth exact probe corroborates the mixed helper group. Admission is a
recommendation for independent review, not a completed application.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Confidence | Disposition / primary probe |
|---|---|---|---:|---:|---|---|
| `game/scripted_actor_sequence_tail` | `0x8018F740` | `0x80190A04` | 3 | 4,804 | medium | game C; ready; `fn_801908C8`, 316-byte exact |
| `game/stage_flow_effect_helpers` | `0x80190A04` | `0x8019309C` | 29 | 9,880 | medium | game C; ready; `fn_80191928`, 240-byte exact |
| `game/stage_event_116_front` | `0x8019309C` | `0x80193110` | 2 | 116 | medium | game C; ready; `fn_8019309C`, 104-byte exact |

The unit names are **new responsibility names**, not recovered filenames.
`116` is the measured hexadecimal event selector `0x116`; the original scene,
character/event name and source filename have not been recovered. Confidence in
instruction behavior and table relationships is high; confidence in original
source-file organization and semantic labels is only medium. There is no
compiler-uncertain or unsupported remainder on the evidence inspected here.
The empty callbacks are classified by context, never used as compiler probes.

[proposal.json](proposal.json) is the region-result schema and application plan.
[proposal.splits.txt](proposal.splits.txt) proposes **text ownership only**.
All data ownership, symbols, compiler configuration, source, manifests and queue
remain unchanged. No source/scaffold generation, promotion, Ninja/full build,
commit, tool download or nested agent was performed. The harness must independently
recompile probes, review boundaries and perform its baseline/changed full-DOL
verification before application.

## Scope, inputs and provenance

Read `AGENTS.md`, `research.md`, `.agents/skills/identify-decomp-region/SKILL.md`,
and the latest canonical journal using `python3 tools/decomp_journal.py show`.
Also read the previous `game_systems_2`, `unknown_game_systems_2-d821ca77` and
`unknown_pre_main_00_1-475c6856` analyses where relevant to compiler proofs,
original-DOL validation and static gameplay callback tables. No previous detailed
report for this particular container was found. `research.md` already cautions
that the numbered container cuts at `0x8018F740` / `0x80193110` only reflect major
function starts, not original source boundaries.

The primary evidence is `build/GVJE08/asm/unknown/game_or_lib_1_2_1.s`, its original
split object, `config/GVJE08/{splits,symbols}.txt`, and the original
`out/P-GVJE/sys/main.dol`. The DOL SHA1 is
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`, agreeing with the GVJE08 provenance in
`research.md`. All 34 functions' emitted linked instruction bytes were compared
with that DOL, with exact coverage and no discrepancy. Another 175 related
caller/callee/neighbor bodies saved for this investigation also match the DOL.
No Ghidra database or inherited decompiler names were used.

The read-only analysis enumerated 5,653 split functions across the DOL, finding
227 direct call sites into this scope from 74 distinct callers, and two static
initialized-data locations pointing to scoped function starts. It retains 176
relevant functions in the saved call graph. This census includes indirect
registration evidence via data; it does not pretend that direct calls enumerate
all run-time callers or dynamically assigned callbacks.

Useful artifacts:

- [Complete function map](function-map.md), [machine-readable map](artifacts/responsibility-map.json), and [function extent/call CSV](artifacts/functions.csv).
- [Original scoped assembly](artifacts/region.s), [related assembly](artifacts/related.s), [direct caller sites](artifacts/callers.json), and [relevant call graph](artifacts/call-graph.json).
- [Referenced data](artifacts/referenced-data.json), [shared data xrefs](artifacts/shared-data-xrefs.json), [tables](artifacts/tables.json), and [static function-pointer xrefs](artifacts/function-pointer-xrefs.json).
- [Compiler receipts](artifacts/compiler-probes.json), preserved [probe inputs and bytes](probes/), and [coverage/DOL validation](artifacts/validation.json).
- [Related byte checks](artifacts/related-byte-validation.json), [analysis census](artifacts/analysis-summary.json), and [proposal validation](artifacts/plan-validation.json).

The analysis helper and validator write only this session directory. The user
limits this session to its report/probes, so no shared research index was edited.
No journal entry was appended: the signed-short loop and independent reset-store
scheduling corroborate existing journal advice, not a rare new general finding.

## Observations supporting the division

### 1. Scripted actor sequence tail: 0x8018F740..0x80190A04

**Observed control relationship.** The immediately preceding 256-byte
`fn_8018F640`, outside scope, routes record major state `+0x91` to the three
scoped functions: call sites `0x8018F6B8` -> `fn_8018F740`, `0x8018F6D4` ->
`fn_80190690`, and `0x8018F700` -> `fn_801908C8`. Success resets substate `+0x92`
and advances major state. No other direct caller was found for these three
functions. This is unusually strong cohesion for a three-function tail.

**Large handler inspected in full.** The 3,920-byte `fn_8018F740` dispatches
substates `0..9`, `100`, `101`, `200`; it uses a global game context pointer at
`0x803381B0`, shared actor storage at `0x802C6280`, record links `+0xD8/+0xDC`,
substate `+0x92`, short counters/markers `+0x9C/+0xA2`, and float timer `+0xA4`.
It copies ten sequence/resource selectors `[9,6,6,7,9,4,8,8,8,8]` from
`0x8020D06C` to the stack and indexes them by the signed byte at context `+0xC8C`.
Stage-specific high-word checks appear at `0x8018F818..0x8018F8BC`, including
`0x01000000`, `0x01010000`, `0x02010000`, `0x04000000`, `0x06030000`.

At `0x8018FBEC/0x8018FC54` it calls the same gameplay spawn helper twice and
stores the results in the record links. It applies scale/actor flags, computes
matrix-transformed offsets at `0x8018FCD0/0x8018FCE0`, and updates camera-like
vectors via `fn_80005078` / `fn_80004FF8`. Later phases emit effects with
`fn_800C513C` / `fn_800C52FC`, wait on audio wrappers, change actor actions and
update a three-pointer group at linked actor `+0x1060`. The completion phase
`0x80190620..0x80190660` sets a context `+0xC5C` MSB-first bit when its selector
is not -1, resets/prepares the record and returns 1.

**Second and third phases inspected.** `fn_80190690` is a six-substate timer and
linked-actor animation sequence: context `+0xAAC` controls its starting path,
linked actor `+0x90` high-word state gates progress, and timed calls at
`0x801907D4`, `0x80190820`, `0x8019086C` use the record's short marker.
`fn_801908C8` waits for an audio sequence, consumes linked actor `+0x790` bit
`0x40000`, then uses a signed-short index over three entries at `+0x1060`, updates
`+0xA14` flags, sets record marker -1 and completes. Its exact C probe includes
all these operations and local literal relocation to `0x8020D11C`.

**Hypothesis / naming limit.** This is actor/scene choreography, possibly an
entrance or scripted handoff. The specific actor, scene, animation names and
original module remain unknown; `scripted_actor_sequence_tail` deliberately
avoids claiming those identities. The text starts in the middle of the parent
controller responsibility, not at its original source-file start.

### 2. Stage flow and effect helpers: 0x80190A04..0x8019309C

**Observed transition router and descriptors.** The 396-byte `fn_80190A04`
starts a different reusable major-state router with states `0..4,100,101`.
It invokes skip/preparation helper `fn_8018AE80`, common reset `fn_8018A344`,
then the scoped staged helpers at `0x80190AB4`, `0x80190AC8`, `0x80190AD8`,
`0x80190B10`, and the completion/next-stage helper at `0x80190B68`. Five direct
callers elsewhere use it; it is not a phase of `fn_8018F640`.

The 1,044-byte `fn_80190B90` selects a **56-byte** descriptor at `0x8024A2E4`
using the signed context byte `+0xC8C` (`0x80190BC4..0x80190BD8`). It gets a
linked actor/node with `fn_8009F844` / `fn_8019D610`, stages actor actions,
camera coordinates, global flags, audio initialization and a timed effect record
at `+0x198`. The helper at `0x8019D610` actually walks linked nodes at `+0x84`;
no model-array ownership is assumed. `fn_80190FA4` and the 892-byte
`fn_801915AC` independently select **20-byte** descriptors at `0x8024A1C8`.
They use audio wrappers and resource/timing arrays, including nested `+0x93`
states and 12-byte timed resource entries. `fn_801915AC` calls the same scheduler
helper as `fn_801920F4` at `0x801917D8`.

The 988-byte `fn_801911D0` changes global timing at `context+0x52478`, sets actor
and context flags, attaches another object, sequences frame counters and camera
vectors, and calls `fn_80191A18` for repeated transformed effect emission. The
608-byte `fn_80191B7C` interpolates four actor channels, while the 756-byte
`fn_80191DDC` interpolates context camera-like channels and sequences fade/effect
cleanup. Both are used by the same substantial out-of-scope stage handlers
`fn_8016F25C` / `fn_80174A58`, which also use the preceding transition helpers.
These relationships support keeping the cluster coarse.

**Measured completion helper.** `fn_80191928` is a 240-byte three-state,
fallthrough transition. It prepares the actor system and releases the record's
`+0x158` effect. It waits for global `+0xA74` bit `0x04000000` to clear and for
`fn_80114120` to finish, writes pending byte `+0xC97` and two destination bytes
`+0x158/+0x159`, resets the 0x208-byte event record and returns 1. Its C probe
matches the entire function exactly. Inspection of `fn_80114120` shows a large
stage-dependent result/presentation state machine; interpreting every score/
rank/resource value remains outside this proposal.

**Other helper families inspected, not inferred from adjacency alone.**

- `fn_801920D0/F4` and `fn_801921D0` form a timed-resource scheduling API:
  fields `context+0x524F0/+0x524F4/+0x524F8/+0x524FC/+0x52500`; 12-byte entries;
  option bits produce +/-10 timing offsets; the periodic updater is called by
  `fn_80189D1C` at `0x80189D44`. The updater calls `fn_8018B2E8` with an entry's
  two resource parameters and advances counters. Start/clear functions are
  deliberately not the compiler evidence.
- `fn_801921F0` (536 bytes) and `fn_80192408` (560 bytes) use an input ID array
  and a signed-short count loop to spawn effects, copy vectors, assign actor
  selector byte `+0x794` to effect byte `+0x24C`, and randomize rotation/velocity.
  Calls at `0x801922FC/0x80192344` and `0x80192524/0x8019256C` reach the game PRNG
  `fn_8019D630`, which mutates context short `+0xC2`; `fn_8019D6A4/D704` derive
  floating random values. These are game-specific particle/effect helpers,
  rather than generic library routines. `fn_80192640` emits four symmetric
  effects of ID `0x128` around a supplied point. `fn_80192638/3C` are true
  four-byte no-op callbacks with gameplay callers and no independent fingerprint.
- `fn_8019284C/0x80192930` implement proximity-controlled effect lifecycle:
  squared-vector distance `fn_800E90A4`, a floating helper at `0x801B5900`, a
  threshold, effect handle `+0x158` and two audio handles `+0x1C0/+0x1C4`.
  The creator initializes two effects of ID `0x12F`. The floating helper's
  normalization/exponent and bitwise-root behavior supports square-root
  interpretation; no historical runtime source identity is claimed.
- `fn_80192A6C` maps signed context byte `+0x160` values 6/7/8 to variants 1/2/3,
  default 0. `fn_80192AA0`, `fn_80192C20` index four-entry selection arrays using
  this variant and a special stage high word `0x06040000`. `fn_80192B94` maps
  several other stage high words to resource IDs `0xC2/0xC3/0x0A/0`. Character,
  costume or difficulty interpretations of `+0x160` remain hypotheses.
- `fn_80192CE4`, `fn_80192D40`, `fn_80192DA8` manipulate shared actor counters,
  variant-dependent flag pairs, and attachment/detachment and animation state.
  They use the same game actor storage at `0x802C6280`, not hidden class vtables.
- `fn_80192EDC` consumes context trigger bits at `+0xA90`, updates actor float
  timers `+0x99C/+0x9A0`, drives effect/audio helpers and clears the consumed bit.
  Its parent `fn_80180030` calls this helper and the following geometry helper.
  `fn_80193028` performs four strict Y/Z bounds tests and sets an MSB-first bit
  in that same context block; X is not tested. Its **116-byte exact C match**
  corroborates C codegen in this distant part of the group.

**Hypothesis / naming limit.** The transition phases probably perform stage
completion/results and scene handoff; the nearby utility block mixes timed
presentation, particles, variant selectors and spatial triggers. Exact original
file boundaries are not recovered. `stage_flow_effect_helpers` is intentionally
a broad engineering grouping, not a claim that all 29 functions originated in
one file or that every helper is exclusive to stage transitions.

### 3. Event selector 0x116 front: 0x8019309C..0x80193110

**Observed registration and both sides of the boundary.** The 104-byte
`fn_8019309C` starts a distinct event update callback. An initialized pointer
at `0x80249A24` refers to it. The containing array begins at `0x802495CC`, and
`(0x80249A24 - 0x802495CC)/4 == 0x116`. Its actual dispatcher is `fn_80189D78`:
`0x80189DD0/0x80189DFC` load event selector `+0x200`, indexed loads at
`0x80189DDC/0x80189E08` fetch a global callback, `blrl` invokes it, and
`0x80189E18` advances a **0x208-byte** record. Context `+0x20/+0x54` supply the
record pool/count. This numeric selector is observed, not guessed from proximity.

`fn_8019309C` clears its event via `fn_8019CF9C` when context `+0x100` bit
`0x10000000` or `+0xA8C` bit `0x4000` is set. Otherwise context `+0xAB0` bit
`0x40` gates dispatch through the static table `0x8024A520`, indexed by event
state byte `+0x90` at `0x801930D8..0x801930F0`. That table has eight entries:
`[0x80193104,0x80193110,0,0,0,0,0,0]`. The 12-byte `fn_80193104` initializes
state 1. The **1,948-byte `fn_80193110`**, immediately outside scope, is therefore
the active next state of this very controller, not a new unrelated file.

The entire neighboring handler was inspected and validated against the DOL.
It uses event major state `+0x91`, actor lookup `fn_8009F844`, the shared actor
at `0x802C6280`, position separation tests, animation, effects/fades, audio and
a 0x388-stride effect-pool flag loop. This is the same procedural game ecosystem.
The reset helper `fn_8019CF9C` zeroes `0x208` bytes and sets `+0xCF` to -1,
confirming the event pool's independent record layout.

**Language observation.** Both levels are explicit global tables with numeric
record state/selectors, not per-instance object vtables. The exact probe covers
the two cancellation tests, update flag, table indexing and indirect call.
The tiny initializer is contextual evidence only. No constructor/destructor,
RTTI or exception machinery is present in these inspected bodies. C++ can of
course implement procedural callbacks; the claim is demonstrated compatibility
with the pinned C lane, not proof of the original source language or release.

**Hypothesis / naming limit.** The longer event appears to coordinate a scripted
actor interaction/cutscene. Its scene and character identity remain unresolved.
The proposed name contains only the measured selector and explicitly says
`front`; neither the 1,948-byte continuation nor any neighboring event is included
in this task's ownership plan.

## Why these boundaries, and alternatives

- **0x8018F740 (supplied left edge):** preceding `fn_8018F640` owns the parent
  router. The scoped tail is classified without altering that outside function.
  Future identification should inspect the parent and its callers to recover the
  whole controller/module. The edge is not an original-file claim.
- **0x80190A04:** follows the final phase `fn_801908C8` of that parent router and
  begins a differently called reusable transition router. Both sides have been
  inspected; no state table connects them as consecutive phases. Shared game
  globals/API calls do not override the distinct parent/control relationships.
- **0x8019309C:** the preceding `fn_80193028` is a spatial trigger setter called
  by gameplay code and pairs with `fn_80192EDC`'s trigger consumer. The following
  function is separately registered as event selector `0x116`, with its own
  eight-entry state table. That direct registration supports a clearer boundary
  than the previous arbitrary end of the unknown container.
- **0x80193110 (supplied right edge):** the state table and initializer prove
  continuity into the following container. Keep the edge because scope cannot
  expand; the reconstructed name records this limitation.

A single unit for the entire range would conflate two individually identifiable
controller edges with the common helper area. Conversely, a finer split at
`0x80191A18`, `0x801920D0`, `0x801921F0`, `0x8019284C`, `0x80192A6C`, or
`0x80192EDC` would overstate file boundaries. Those are recognizable helper
families, but interleaved APIs, shared stage callers and globals provide no
source-path or compilation-unit proof. The selected three-part division preserves
that uncertainty while giving the factory useful controller/helper ownership.

## Strings, constants, tables and retained data ownership

No direct relocation-referenced printable string, source pathname, assertion or
SDK banner was found in the 34 scoped functions. The search checked all 108
referenced symbol addresses against original-DOL contents; many addresses are
numeric literals, tables or uninitialized globals. This is not evidence against
indirect text or resource references. No `redhot/*` original filename is assigned.

Transitive diagnostic evidence is saved in [transitive-strings.json](artifacts/transitive-strings.json):
`fn_800C513C` loads `0x80200890` at `0x800C51F8/0x800C5200` and prints
`NO PULL ESP ==> ID[%x] ANM[%x]`. Its pool allocation, effect IDs and animation
parameters substantiate the effect interpretation. This string belongs to the
callee, not an original filename for this region.

| Address / current ownership | Observation and ownership hypothesis |
|---|---|
| `0x8020D06C..0x8020D11C`, original unknown `.rodata` | ten sequence selectors and first controller literals; directly referenced by the first three functions |
| `0x8020D120..0x8020D268`, original unknown `.rodata` | transition camera/timer/effect literals and four-entry selectors; mostly helper-group use |
| `0x8020D268..0x8020D278`, original unknown `.rodata` | trigger consumer's conversion double and timer floats; still helper-group use |
| `0x802495CC` / pointer `0x80249A24`, `main_data .data` | shared event registration table; selector 0x116 is one entry, so table ownership is broader than this front |
| `0x8024A520..0x8024A540`, `main_data .data` | event 0x116 state table; references scoped initializer and outside continuation, making front-only data reassignment inappropriate |
| `0x8024A1C8`, `0x8024A2E4`, `main_data .data` | 20-byte/56-byte stage descriptors and nested timing/resource pointers; helper-group candidates, not an applied data split |
| `0x802C6280`, `main_data .bss` | heavily shared actor storage; not private data of these segments |
| `0x803381B0`, `main_data .sbss` | heavily shared game context pointer; not private data of these segments |

These are reference-based hypotheses only. **Retain the entire original
unknown/game_or_lib_1_2_1 `.rodata [0x8020D06C,0x8020D278)` ownership** and all
existing main-data sections. The proposal deliberately contains no data ranges.
The controller front references its table in shared `.data`; it has no private
rodata in the supplied range.

SDK/math calls do not make these callers SDK code. The rotation helper
`0x801C85D8` and paired-single vector multiply `0x801C8A50` were inspected in
full; they live inside the existing coarse `dolphin/si_dvd` container but have
matrix/vector behavior. Their math-library prologues differ from the scoped game
handlers. Likewise the proximity helper's call into `runtime/msl` and the audio
wrappers' calls toward known sound-sequence C++ are external dependencies, not
evidence to admit those external library/C++ implementations to this lane.

## Compiler and language evidence; reproduction

Every supported segment has ordinary procedural source constructs, explicit
static game tables/context/record offsets and a nontrivial exact C probe. Larger
handlers consistently use volatile r9/r10/r11 temporaries, `stwu`-first prologues,
8-byte-compatible frames and grouped `stmw/lmw` saves seen in the pinned ProDG
lane. Branching, integer/float stores, short-loop truncation and indirect `blrl`
are reproduced in the probes. No scoped paired-single hand-assembly body,
runtime numeric algorithm, SDK initialization/banner, or C++ object ABI pattern
was found. These supporting fingerprints alone would not establish readiness;
the byte proofs and game responsibilities are essential.

| Function | Segment | Bytes | Exact receipt under `scratch/unknown/game_or_lib_1_2_1/<function>/experiments/` |
|---|---|---:|---|
| `fn_801908C8` | sequence tail | 316 | `5a0374b130c248c48f9c85c180515718/result.json` |
| `fn_80191928` | stage/effect helpers | 240 | `949d794d35ef47c6a21cc85c7dfb9e12/result.json` |
| `fn_80193028` | stage/effect helpers, corroboration | 116 | `35831e31e91e47c6a2bf76669d81abbc/result.json` |
| `fn_8019309C` | event 0x116 front | 104 | `80916d9157a24fd5a288a0d3f4b5bd0a/result.json` |

Each result records equal expected/actual sizes, **zero mismatched bytes**, equal
SHA256s, compiler/version/flags, input hashes and source/header hashes. Preserved
C, headers, notes, logs, result JSON, expected bytes and relocated actual bytes
are in this session's `probes/<function>/`. Original-unit scratch paths remain
available for the harness to reproduce. Run from this workspace:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_1 fn_801908C8
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_1 fn_80191928
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_1 fn_80193028
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_1 fn_8019309C
python3 research/regions/unknown_game_or_lib_1_2_1-62dccd43/validate.py
```

The primary 316-byte probe was freshly rechecked after separating its partial
sequence-record and linked-game-actor layouts; the final receipt above refers to
that exact current source/header. Earlier 340-byte and six-byte-difference
attempts remain in scratch and are not counted as evidence. No inline asm,
byte patching, operand masking or alternate flags were used. Literal relocation
uses the normal original-object oracle. The exact matches show **compatibility**
with 3.9.3 `-O3`, not unique identification of a historical compiler release.

Probe declarations are reconstructed **partial views**, not complete original
ABI/header recovery. Byte field state, signed short marker/loop, unsigned flag
words and float timers follow observed accesses. Unused caller parameters and
mixed integer/float prototypes must be recovered across both sides when workers
lift larger functions. Passing these scratch checks does not authorize promoting
partial declarations over existing unit declarations.

## Admission steps and unresolved work

All 34 supplied functions have an explicit disposition in the function map;
three segments are proposed as `game_c` / `factory_ready: true`. There is no
required C++/SDK/runtime/middleware adapter for the scoped bodies on current
evidence. The independent reviewer should challenge the broad middle grouping
and the two continuing outer controllers, and recompile each primary probe.
After approval, only the harness may change text ownership, retain data, generate
new supported INCLUDE_ASM scaffolds, preserve symbol identities and existing
source/task/replacement history, perform both native-DOL comparisons and sync
inventory while canonical work is idle. No application is claimed by this report.

Specific remaining research:

1. **Sequence tail:** inspect the parent `fn_8018F640`, its out-of-scope callers
   and resource lookup paths to identify the scripted actor/scene and complete
   controller boundary. Recover spawn prototypes and record/actor layouts before
   lifting `fn_8018F740`; prioritize its fixed phase graph and skip path.
2. **Stage/effect helpers:** decode the ten stage descriptor rows and resource
   assets behind `0x8024A1C8` / `0x8024A2E4`; identify exact result/presentation
   meanings and variant `+0x160`. Trace the common `fn_8016F25C/0x80174A58`
   callers and timed-resource scheduler for narrower source-boundary evidence.
   Reconcile shared declarations and numeric/float call ABI per lifted function;
   keep generic particle helpers within this coarse ownership until evidence
   supports refinement. Unused no-op arguments need caller-side recovery.
3. **Event front:** identify event selector `0x116` in the event creation/loading
   path and resource records; research the entire `fn_80193110` continuation and
   its nested helpers to recover the controller end and scene identity. Do not
   extend this application beyond `0x80193110`.

Validation checks exact function coverage, unique new names, text-only split
agreement, correct probe membership/size, current source/header and oracle hashes,
relocated byte equality and original-DOL equality. Full relink verification is
pending the harness application workflow, as required by this session's scope.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 34,
  "new_units": [
    "game/scripted_actor_sequence_tail",
    "game/stage_flow_effect_helpers",
    "game/stage_event_116_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_1_2_1-62dccd43/report.md",
  "usage": {
    "input_tokens": 4750773,
    "cached_input_tokens": 4486528,
    "cache_write_input_tokens": 0,
    "output_tokens": 36394,
    "reasoning_output_tokens": 10253
  }
}
