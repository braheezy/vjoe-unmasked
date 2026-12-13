# unknown/pre_main_00_1: actor actions and controllers

Session `475c6856`, 2026-10-10. Standalone identification and factory preparation
using `.agents/skills/identify-decomp-region/SKILL.md`. **Proposed, not applied.**

The entire requested `.text [0x80012E44, 0x800200EC)` is gameplay actor code.
Three coarse responsibilities account for all **61 functions / 53,928 bytes
(0xD2A8)**: a common-action tail, controller selectors 01/B3, and the front of
controller selectors 02/B2. Each has a nontrivial exact ordinary-C scratch probe
under the pinned **ProDG 3.9.3 `-c -O3`** configuration. All three are recommended
for independent review and C-lane admission; `factory_ready` records that research
recommendation, not completed admission or an applied split.

All proposed names are **new reconstructed responsibility names**. No original
filename or character name was recovered. Registry selectors are observed binary
values, not original source names. The numbered container is not an established
source file. Its outer limits cut through continuing responsibilities.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Disposition | Confidence |
|---|---|---|---:|---:|---|---|
| `game/actor_common_actions_tail` | `0x80012E44` | `0x80018E80` | 27 | 24,636 / 0x603C | game C; primary exact probe `fn_8001887C`, 360 bytes | medium |
| `game/actor_controller_01_b3` | `0x80018E80` | `0x8001EC2C` | 27 | 23,980 / 0x5DAC | game C; primary exact probe `fn_8001EB18`, 276 bytes | medium |
| `game/actor_controller_02_b2_front` | `0x8001EC2C` | `0x800200EC` | 7 | 5,312 / 0x14C0 | game C; primary exact probe `fn_8001EDFC`, 564 bytes | medium |

No unknown text remainder is needed at this coarse resolution. Unknown historical
filenames, actor identities, detailed attack names and some field meanings remain
explicit uncertainties within the groups. Gameplay/dispatch membership has
stronger evidence than original file boundaries or character identity.

## Provenance and reproducibility

Read before decisions: `AGENTS.md`, `research.md` including selected game C
compiler and mixed-toolchain caveats, the project skill, current config/splits/
symbols/compiler pin, and previous `research/regions/game_systems_2.md` and
`research/regions/unknown_game_systems_2-d821ca77/report.md` / proposal. Those
reports concern a different region and are methodological context, not actor
identification evidence. No earlier detailed report for this scope was found.

Primary inputs are local original split assembly
`build/GVJE08/asm/unknown/pre_main_00_1.s`, the corresponding split ELF object,
and `out/P-GVJE/sys/main.dol`. Neighbors/callees were read from the same build.
DOL SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
No Ghidra program, external game-source comparison, internet identification or
unverified demangled names were used.

[`analyze.py`](analyze.py) checks every scoped function's extent and assembly
bytes against the DOL; [`validation.json`](artifacts/validation.json) confirms
exact coverage and agreement. This validates original inputs. It does not claim
all 53,928 bytes have been compiled from C; five exact C probes cover 1,520
distinct bytes. The complete ascending 61-row map is in
[`function-map.md`](function-map.md), with exclusive ends, sizes, assigned units
and reconstructed responsibilities. Machine-readable equivalents:
[`functions.csv`](artifacts/functions.csv),
[`functions-annotated.json`](artifacts/functions-annotated.json),
[`inventory.json`](artifacts/inventory.json). Full disassembly:
[`region.s`](artifacts/region.s).

Saved relationships and raw data:
[`call-graph.json`](artifacts/call-graph.json),
[`callers.json`](artifacts/callers.json),
[`shared-data-xrefs.json`](artifacts/shared-data-xrefs.json),
[`referenced-data.json`](artifacts/referenced-data.json),
[`function-pointer-xrefs.json`](artifacts/function-pointer-xrefs.json),
local table data in `artifacts/tables.json`. These retain addresses and actual
referencing instructions rather than just adjacency-based associations.

## Observed actor interface and callers

The engine loop `fn_8009F984` reads actor-array pointer at context +0x04,
count at +0x38, and uses **0x1270-byte stride** at `0x8009F9A0/0x8009FAB0`.
`fn_8009F5E4` loads actor byte **+0x9A** at `0x8009F5FC`, multiplies by eight
at `0x8009F60C`, and calls the first registry member at `0x8009F618`.
The loop calls the second member at `0x8009FA2C`, then the first at
`0x8009FA44`. `fn_8009FB28` calls the second at `0x8009FB80`, followed by
contact service `fn_800DD4C4`. This grounds an update/contact-processing pair
by behavior; historical callback names are unknown. See
[`fn_8009F5E4.s`](artifacts/fn_8009F5E4.s),
[`fn_8009F984.s`](artifacts/fn_8009F984.s),
[`fn_8009FB28.s`](artifacts/fn_8009FB28.s).

| Selector +0x9A | Pair address | Update function | Contact function |
|---|---|---|---|
| 0x00 | 0x8021CFC8 | 0x8000C4E0 | 0x8000C8E4 |
| 0x01 | 0x8021CFD0 | 0x80018E80 | 0x80019184 |
| 0x02 | 0x8021CFD8 | 0x8001EC2C | 0x8001EDFC |
| 0xB2 | 0x8021D558 | 0x8001EC2C | 0x8001EDFC |
| 0xB3 | 0x8021D560 | 0x80018E80 | 0x80019184 |

Major/action/substage/variant bytes are **+0x90/+0x91/+0x92/+0x93**.
`fn_800FE8C0` writes major/action and clears substage/variant at
`0x800FE8C4..0x800FE8D0`; `fn_800FE8D8` writes all four supplied values.
The engine snapshots these to +0xFA8..+0xFAB after updates. See
[`fn_800FE8C0.s`](artifacts/fn_800FE8C0.s) and
[`fn_800FE8D8.s`](artifacts/fn_800FE8D8.s).

Actor **kind +0x94** and **subtype +0x95** are distinct from registry selector
+0x9A. Do not merge them or assume every kind value is a dispatch selector.
Position +0x60/+0x64/+0x68, model pointer +0x84, flags +0x8C/+0x17C/+0x7A8,
health +0xFAC/+0xFAE and contact block +0x5E8 recur in gameplay arithmetic.
`lbl_803381B0` is the shared context pointer. `lbl_802C6280` is the repeatedly
consulted actor/player record; “player” follows known game-code context and
target/state interactions, not its anonymous symbol spelling. Context +0x52484
supplies the frame/time factor in large handlers.

All **six** scoped indirect calls resolve to static global state/action arrays:
`0x80013BDC`, `0x8001907C`, `0x80019708`, `0x8001E44C`, `0x8001ECEC`,
`0x8001F318`. None loads an object vtable. No constructor/destructor,
exception/RTTI, SDK banner or runtime-primitive implementation pattern was
observed. This supports procedural C-lane classification; it does not prove the
historical sources could only have been C.

## Common actions: observations and interpretation

**Observed membership.** The seven-entry common major-state array at
`0x80214040` is dispatched by `fn_8000C4E0` at `0x8000C694` using +0x90.
Its entries are before this scope, including the three neighboring tick
wrappers. Action wrapper `fn_8000D55C` calls the 49-entry table `0x8021405C`
at `0x8000D700` using +0x91. It includes `fn_80013A64` as action 1 and
`fn_8001560C..fn_800189E4` as actions **40..48**. This table spans other
containers, showing the supplied unit is not a complete common-actor file.
See [`fn_8000C4E0.s`](artifacts/fn_8000C4E0.s) and
[`fn_8000D55C.s`](artifacts/fn_8000D55C.s).

`fn_80013A64` dispatches seven substates from `0x80214938` at `0x80013BDC`,
indexed by +0x92: `fn_80013C10`, `fn_80013F14`, `fn_800141F0`,
`fn_800145F8`, `fn_80014A3C`, `fn_80014BD4`, `fn_80014DD0`. These use +0x93
substages, facing/motion calls, kind-specific animation and common action
selection. Examples: animations 2/0x8A at `0x80013D28/0x80013D44`, 5/0x75
at `0x80014060/0x8001408C`, and height/terrain choice through `fn_80013800`.

**Representative large handlers and helpers.**

- `fn_80015054` (1,464 bytes) reads signed health +0xFAC/+0xFAE at
  `0x800150BC/0x800150C0`, compares quarter-derived thresholds, updates +0x17C
  flags and creates effect 0x160 at `0x80015178/0x80015308/0x8001549C` and
  related sites. Other thresholds are half/quarter; randomized effect helper
  `fn_80014EF8` is called at `0x80015590`, with sounds 0x55/0x54 at
  `0x800155D4/0x800155F0`. “Health-threshold effects” is reconstructed from
  operations and initializer/contact-handler use, not recovered text.
- `fn_8001560C` (2,416 bytes, action 40) has multiple +0x92 stages. It sets
  +0x7D4, calls common setup `fn_80012538` at `0x80015678`, health/effect
  helper `fn_80015054` at `0x80015684`, animation at `0x80015828`, performs
  kind-specific sound/random decisions, and selects normal/reaction/terminal
  states. Halfword table `0x80214920` is indexed by +0xFB4-derived arithmetic
  near `0x80015998..0x800159D4`. Calls to `fn_800A23F8` pass `fn_80012E44`
  as a callback; callee `fn_800A22D0` invokes it at `0x800A2348/0x800A235C`
  with effect IDs 0x122/0x11F. This connects the leading bone-effect helper
  to the reaction family. See [`fn_800A22D0.s`](artifacts/fn_800A22D0.s).
- `fn_80016638` (2,440 bytes, action 42) and actions 41/43..46 repeat actor
  kind, health, animation, sound, +0x92 stage and terminal-state machinery
  with differing movement/effects. Direct actor fields and normal shared
  service calls give no separate library ABI or object-method dispatch.
- `fn_8001887C` (360 bytes, action **47**) initializes then falls through to
  update: animation 0x3A, positional sound 0x39 or 5, vector
  `[110, actor[+0x7C] * 2, 110]`, +0x92 increment, countdown setup and
  animation-end transition to major/action 1/7. Constants load at
  `0x8001893C/0x80018948/0x80018954`. The exact probe covers float loads,
  calls and branches as well as state updates.
- `fn_800189E4` (764 bytes, action 48) chooses animations 0x23/0x24, tests
  health/terrain, manages +0x7E0/+0x7DC timers and restores flags through
  `fn_80018CF0`. `fn_80018DA8` selects countdown durations 80/240, 60, or
  `max(120 - (int)subtype * 20, 30)` and sets +0x7A8 bit 0x100.

**Cross-boundary observations.** External direct call-site counts include 41 to
`fn_80018CF0`, 18 to `fn_800133F8`, eight to `fn_80015054` and five to
`fn_80018DA8` (excluding this scope). Examples: `0x8000D3E8`, `0x8004029C`,
`0x80049240`, `0x800449B8`. Data tables reuse common action 47 at
`0x802158EC/0x802171B8` and actions 43..46 at `0x80216B78..0x80216B84`.
Actual consumers `fn_80030FC8` / `fn_80043FB4` / `fn_80050B94` dispatch these
global action tables at `0x80030FEC/0x80044008/0x80050BB8`; saved callee assembly
rules out mere pointer-looking data coincidence.

**Interpretation/disposition.** Keep the 27-function tail together as
`game/actor_common_actions_tail`, ready for C-lane review. Shared gameplay plus
the 360-byte exact handler and separate 184-byte helper support compatibility.
Finer helper/steering/reaction files would lack a decisive original boundary.
“Tail” acknowledges the continuing common responsibility before this scope.

## Controller 01/B3: observations and interpretation

`fn_80018E80` / `fn_80019184` form the independently registered pair for
selectors 0x01/0xB3. The update reads bounds, frame factor and flags, dispatches
major states, registers collision descriptors and calls shared engine services.
Three nested tables enclose a coherent controller responsibility:

| Table | Index / indirect call | Observed entries |
|---|---|---|
| 0x80214978, 7 entries | +0x90 / 0x8001907C | 0x800194B0 initializer; 0x800196C8 actions; 0x8001E41C reactions; 0x8001E9A8 terminal sequence; three tick wrappers |
| 0x80214994, 14 entries | +0x91 / 0x80019708 | Actions 0..13, 0x80019778 through 0x8001DFB4, as enumerated in the function map |
| 0x802149CC, 8 entries | +0x91 / 0x8001E44C | Seven copies of 0x8001E4A4, then 0x8001E79C |

Initializer `fn_800194B0` writes health 3,000 or 5,000 depending on kind +0x94
== 0xB3 (`0x80019510/0x80019518`), scales it with context byte +0xF1,
configures collision/animation/attachment and calls display/effect setup
`fn_800A3118` at `0x800196B0`. “Difficulty” for +0xF1 and “boss” for these
actors are hypotheses, not recovered field or character labels.

Large handlers inspected include `fn_80019A50` (1,816 bytes), `fn_8001A168`
(2,420), `fn_8001AADC` (1,752), `fn_8001B1B4` (1,804), `fn_8001C094`
(2,108), `fn_8001D398` (2,260). They use branch-driven +0x92 stages,
direct actor/player fields and regular shared services:

- `fn_8001A168` calls facing/motion at `0x8001A26C`, advances stages at
  `0x8001A248/0x8001A5A4`, activates collision at `0x8001A6B0`, and creates
  attached effect **0x128** on model bones 0xD/0x10 at
  `0x8001A750/0x8001A7A4/0x8001A804/0x8001A858`. Target distance and +0x93
  variants choose later actions at `0x8001A8E4..0x8001A9CC`.
- `fn_8001C094` combines target distance/trajectory arithmetic, animation,
  effects and state changes. Its +0x92 flow and frame-factor access agree
  with the other controller actions.
- `fn_8001D398` uses staged facing/vertical movement at
  `0x8001D484/0x8001D6A4/0x8001D93C`, +0x93 variants via the state setter at
  `0x8001D7F0..0x8001D878`, distance tests at `0x8001DA00/0x8001DBB4`, and
  alternating actions 6/7 near `0x8001DBD0..0x8001DC0C`.
- Router `fn_8001EB18` resets +0x7D3. Active +0x7D0 mode alternates actions
  6/7 through +0x7D5 and limits action 5 repetition through +0x7D4. In the
  other mode, requested 3/4 routes to state 1/2 with variant 2, otherwise
  action 11. Callers are inside this group (e.g. `0x80019CE0/0x8001CF40/
  0x8001E6C4`), grounding its placement before the next controller.
- Exact 136-byte corroborating probe `fn_8001E41C` dispatches the static
  reaction array, subtracts a float timer, expires/clamps it and clears a flag.
  This tests indirect callbacks and float behavior beyond the integer router.

**Interpretation/disposition.** Keep all 27 functions as
`game/actor_controller_01_b3`, ready for C-lane review. The closed dispatch tables,
registered pair and private routing give stronger evidence than pool adjacency.
Character identity, selector relationship and original filename remain unknown.
Shared physics/collision helpers with the next controller are ordinary actor
services, and do not negate separate callback pairs and action tables.

## Controller 02/B2 front: observations and interpretation

`fn_8001EC2C` / `fn_8001EDFC` form the pair for 0x02/0xB2. The update calls
the seven-entry major table **0x80214DA8** at `0x8001ECEC`. Two entries are
scoped (`fn_8001F030`, `fn_8001F174`); five are outside (`0x80021BF4`,
`0x80022F70`, `0x80023104`, `0x80023108`, `0x8002314C`). The wrapper calls
the **12-entry** action table **0x80214DC4** at `0x8001F318`. This scope contains
actions 0/1/2, followed by action 3 `fn_800200EC` and eight more beyond it.

- `fn_8001EDFC` (564 bytes) reads contact count +0x102 and record pointer
  +0xC0 inside actor +0x5E8, tests hit flags, updates health/damage,
  distinguishes amounts **100/50/10**, selects reactions, calls health services
  and selects major state 6 when health is exhausted. The exact probe covers
  all 564 linked bytes; it is not a short setter/empty function.
- `fn_8001F030` initializes health 1,000 or 4,000 (kind +0x94 == 0xB2 at
  `0x8001F064..0x8001F074`), configures contact records, stores animation-remap
  table **0x80214D34** to actor +0xE4 at `0x8001F0F8`, starts state 1/1 and
  calls display/effect setup at `0x8001F15C`. The 29-word permutation is decoded
  in `tables.json`.
- `fn_8001F174` copies player position to target +0x7C4 at
  `0x8001F1BC..0x8001F1D0`, chooses target coordinates from height/position
  comparisons and sets +0x7D5 before dispatching actions.
- `fn_8001F6E8` (1,748 bytes) stages target following, animation/sound,
  timers and phase-driven vertical oscillation. Math calls at
  `0x8001F96C/0x8001F9A0/0x8001F9E4/0x8001FA10` consume evolving phases;
  results update actor height. Calling math services does not make the
  enclosing gameplay function a runtime implementation.
- `fn_8001FDBC` (816 bytes) stages animation 8/9/10, movement and timed effect
  **0x203** on model bone 1 at `0x8001FF18/0x8001FFF4`, then activates
  descriptor **0x80214F0C** at `0x80020044`.
- Outside neighbor `fn_800200EC` (2,672 bytes) was inspected and saved:
  [`fn_800200EC.s`](artifacts/fn_800200EC.s). It continues +0x92/+0x93
  action machinery and common helper `fn_80023370`; the pointer at
  **0x80214DD0** proves action-table continuation precisely at the requested
  end. It is excluded from this application proposal.

**Interpretation/disposition.** The seven scoped functions form
`game/actor_controller_02_b2_front`, ready for C-lane review. “Front” explicitly
does not imply a complete controller/source file. The substantial contact probe
is corroborated by the other six scoped functions and adjacent large handler.

## Strings, data and traced services

No meaningful source path, assertion, actor name, SDK banner or diagnostic string
was found among scoped direct references. The relocation scan has 599 distinct
referenced symbol addresses, including code callbacks (not 599 data objects).
Six printable prefixes from a raw heuristic are **float-pool bytes**, e.g.
`?333` at 0x801F7880/0x801F7918 and `?fff` at 0x801F7EA8. Actual consumers use
`lfs`, not string arguments. These and adjacent unrelated strings are rejected
as naming evidence.

Observed constants/tables:

- **0x801F7560:** signed bone indices `[1,2,4,12,8,19,16,15,18,-1]`, copied
  by `fn_80012E44`; the negative sentinel ends its effect loop.
- **0x80214920:** halfwords beginning `[0,0,300,500,800,10000,...]`, read in
  action 40. Exact bytes are saved; “reaction probability thresholds” follows
  random/threshold arithmetic and is a hypothesis. A final scanned zero can
  be alignment/adjacent data, not proof of another entry.
- **0x80214954/0x80214964:** fixed float/vector values used in 01/B3 movement
  and trajectory handlers, including 9,650/2,850 and 9,790/3,510.
- **0x802149EC onward:** 0x38-byte-spaced contact descriptors for 01/B3;
  **0x80214E2C/0x80214E64/0x80214E9C/0x80214ED4/0x80214F0C** are analogous
  02/B2 records. Callee `fn_800DD9A0` reads descriptor mode +0x2D, bone +0x2E
  and attachment +0x28 and constructs/transforms dynamic contact records.
  This grounds the descriptor responsibility in actual use:
  [`fn_800DD9A0.s`](artifacts/fn_800DD9A0.s).
- Read-only reference extrema are common **0x801F7560..0x801F7960**, 01/B3
  **0x801F7968..0x801F7DA8**, and 02/B2 front **0x801F7DB0..0x801F7EA8**.
  Clustering corroborates the text groups; extrema do not prove exclusive
  ownership, padding or complete pool boundaries.

**No data splits are proposed.** Current data ownership remains intact, including
shared registry arrays, context/player records and constants. Any later data
reassignment needs separate complete-xref/width/padding research.

Selected callees were inspected to challenge gameplay/library interpretations:

- `fn_800C503C` allocates/selects an effect and attaches to a parent model/bone;
  `fn_800EA618` updates attachments. Debug strings inside that service cannot
  recover the caller's filename: [`fn_800C503C.s`](artifacts/fn_800C503C.s).
- `fn_80129E1C` uses actor/listener positions, sound control and distance
  attenuation before the lower request. Positional sound is grounded in its
  body, not guessed from adjacency: [`fn_80129E1C.s`](artifacts/fn_80129E1C.s).
- `fn_8019D630` updates a two-byte feedback random state at context +0xC2.
  Random-byte semantics follow body/caller use; it was not called an LCG
  without evidence: [`fn_8019D630.s`](artifacts/fn_8019D630.s).
- `fn_800E90A4` is the known matched squared three-component distance helper.
  `func_801B5900` after it plausibly supplies square root; `func_801B5C1C` on
  phases plausibly supplies trigonometry. Exact library identities are not
  required for grouping and are not claimed from a generic call alone.
- `fn_800A3118` selects display/effects by actor kind (1/2/B2/B3). A boss/HUD
  role is plausible but does not recover character names:
  [`fn_800A3118.s`](artifacts/fn_800A3118.s).

The aligned data scan found 65 words equal to scoped function entries and one
word **0x80020000 at 0x80241B00** pointing inside a function. That nonentry word
was not accepted as a callback without a consumer. Pointer-looking raw numbers
alone do not establish responsibility/ownership.

## Boundary decisions and alternatives

**0x80012E44, supplied start:** preceding `fn_80012DE4`, `fn_80012E04` and
`fn_80012E24` are common-major-table animation wrappers. The leading effect
callback belongs to shared reactions and the common action table has earlier
handlers in other containers. This is a scope limit, not a recovered file start.

**0x80018E80, internal cut:** immediately before it, `fn_80018DA8` serves common
actions and external actor families. At the cut a new registered update/contact
pair begins, with new closed major/action/reaction tables and initializer.
Caller membership keeps the timer helper with the common group; treating it as
the new controller's private method would contradict that graph.

**0x8001EC2C, internal cut:** preceding `fn_8001EB18` routes only the 01/B3
family's normal/recovery actions. The cut begins a different registered pair,
new tables, different health/remapping initialization and action family. Shared
engine calls do not erase that independent dispatch identity.

**0x800200EC, supplied end:** `fn_8001FDBC` ends here; the next whole function
is action 3 in the same 02/B2 table. This is not a controller/file end. “Front”
preserves that limit without assigning out-of-scope text.

Finer helper/reaction files, separate normal/variant files and character/boss
filenames were rejected: no direct name evidence, selector pairs share
functions, and common tables reuse helpers/actions. One all-actor group would
cover the bytes but lose two defensible controller identities. Three groups
match the evidence's current resolution.

## Measured compiler evidence

All probes are standalone `scratch/unknown/pre_main_00_1/<function>.c` / `.h`,
written directly because this unit is unscaffolded. Command:

```sh
python3 tools/decomp_function.py try unknown/pre_main_00_1 <function>
```

No `init`, promotion, changed flags, byte masking, inline assembly, oracle edit
or downloaded tool was used. Existing tooling compiles/materializes relocations
and compares all linked instruction bytes. Fresh final receipts:

| Function / group | Bytes | Final experiment | Admission use |
|---|---:|---|---|
| `fn_8001887C` / common | 360 | `9ce841872d7948b9817162a52a1533cc` | Primary: stages, gameplay calls and float vector |
| `fn_80018CF0` / common | 184 | `5832c6955c8c40cc8c74c03fe6d6f2d7` | Corroborating kind/flag helper |
| `fn_8001EB18` / 01/B3 | 276 | `19ca2149049f466da984e4d1a0908e70` | Primary: branch-rich router and state calls |
| `fn_8001E41C` / 01/B3 | 136 | `1f40b5bd1e524d288352b8ccb76faa9d` | Corroborating callback dispatch and float timer |
| `fn_8001EDFC` / 02/B2 front | 564 | `5ceb2de0775d41c6ab1cd4a3b2cac615` | Primary: contact/damage, health and state choices |

All report zero mismatches.
[`compiler-probes.json`](artifacts/compiler-probes.json) records scratch receipt
paths and hashes. Each [probe archive](probes/) preserves C/header/notes, compiled
ELF, receipt and identical expected/actual binaries. Current source/header bytes
were checked against the fresh saved inputs before archiving. Scratch candidates
remain under their original unit for independent reproduction.

These are positive **lane compatibility** measurements, not unique historical
release identification or proof that every function is already matched. The
larger handlers in each group corroborate direct actor/state access and the
same stack/save/branch style. No C++/SDK/runtime/middleware responsibility was
observed requiring another adapter. Tiny 32-byte tick wrappers and the 16-byte
clear were not used to establish compiler family.

[`probe-history.json`](artifacts/probe-history.json) retains all 21 receipts:
10 matches including rechecks, eight differences, three literal-mapping errors.
For `fn_8001887C`, scalar extern floats selected SDA loads; literal 2.0 selected
addition instead of multiply; one pi/2 literal candidate failed existing pool
mapping. External unsized float-array declarations at the original pool symbols,
reading only element zero, reproduced absolute loads. Ordering the two equal
vector component assignments resolved the last two store-offset bytes. These
are probe declarations for linked constants, not recovered original arrays.
For `fn_8001EDFC`, ordinary pointer initialization and hit-load/flag-store order
resolved the preceding 23-byte difference. `fn_8001E41C` matched with actual
1.0/0.0 literals. Exploratory `fn_80018DA8` and `fn_8001F030` candidates remain
nonexact; they are not admission proofs and do not justify a compiler change.

## Unresolved work and application disposition

| Group | Remaining uncertainty | Specific next investigation |
|---|---|---|
| Common tail | Historical helper/reaction file boundaries; detailed effect/state meanings | Trace table 0x8021405C into preceding containers and effect resource/model mappings for 0x11F/0x122/0x160; reconcile all callers before wider ownership proposals. For matching, inspect `fn_80018DA8` signed conversion/pool shape while keeping compiler/tooling fixed. |
| Controller 01/B3 | Character identity, selector relationship, attack and phase-field names | Follow selector assignment and kind-to-model/resource mappings for 01/B3; inspect attachment IDs 0x68/0xE2 and action collision records; add a large action match during normal matching. |
| Controller 02/B2 front | Character identity, full controller end and detailed phase math | Separately research the adjacent action/major table continuation through 0x8002314C; follow resource mappings and helpers `fn_800232C4`/`fn_80023370`. Resolve the retained `fn_8001F030` signed-halfword/source-order nonmatch in normal matching; it is not the admission probe. |

Concrete deliverables are [`proposal.json`](proposal.json) and text-only
[`proposal.splits.txt`](proposal.splits.txt). Final schema, name uniqueness,
ordered function coverage, split-fragment agreement, original DOL checksum and
current exact primary-probe checks passed. The read-only harness validator was
used without opening its task queue. Results are recorded in
[`plan-validation.json`](artifacts/plan-validation.json); rerun with
`PYTHONDONTWRITEBYTECODE=1 PYTHONPATH=. python3 research/regions/unknown_pre_main_00_1-475c6856/validate.py`.

The harness reviewer must recompile the three primary probes and assess names,
boundaries and language before admission. The harness owns subsequent application
when canonical work is idle: retain data and symbol identity, preserve source/task
history, create supported INCLUDE_ASM scaffold, verify the whole native DOL and
original checksum, then sync inventory. **No split application or full build was
run in this session.** Only the supplied session directory and local probe scratch
were written; source, splits/symbols, manifest, compiler pin, tools/oracle, original
inputs, shared build, queue and canonical checkout were unchanged by this work.
The user's narrower restriction supersedes the skill's general research-index
update instruction; `research.md` was not edited.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 61,
  "new_units": [
    "game/actor_common_actions_tail",
    "game/actor_controller_01_b3",
    "game/actor_controller_02_b2_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_00_1-475c6856/report.md",
  "usage": {
    "input_tokens": 7705357,
    "cached_input_tokens": 7261440,
    "cache_write_input_tokens": 0,
    "output_tokens": 76578,
    "reasoning_output_tokens": 21137
  }
}
