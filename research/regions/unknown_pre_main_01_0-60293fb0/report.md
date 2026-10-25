# unknown/pre_main_01_0: four actor-controller portions

Standalone identification and factory preparation, session `60293fb0`, 2026-10-17.
**Proposed, not applied.** All **97 functions / 65,512 bytes (`0xFFE8`)** in
`.text [0x800200EC, 0x800300D4)` have an evidenced gameplay responsibility.
Recommend four coarse game C segments for independent admission review. Each has
a fresh, nontrivial, byte-exact ordinary-C probe under the pinned
**ProDG 3.9.3 `-c -O3`** configuration. Five probes reproduce **1,000 bytes**.

The names below are **reconstructed responsibility names**, using observed actor
registry selectors. They are not recovered filenames, character names, or claims
about original translation-unit boundaries. The supplied anonymous container's
outer boundaries cut continuing controllers. Confidence is medium for the whole
naming/boundary/classification claim, with stronger evidence for numeric dispatch
membership than for original source organization.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Disposition |
|---|---|---|---:|---:|---|---|
| `game/actor_controller_02_b2_tail` | `0x800200EC` | `0x800237F8` | 19 | 14,092 (`0x370C`) | `fn_800232C4`, 172 bytes | game C; ready for review |
| `game/actor_controller_03_b4` | `0x800237F8` | `0x80028150` | 27 | 18,776 (`0x4958`) | `fn_800276F8`, 140 bytes | game C; ready for review |
| `game/actor_controller_04_b5` | `0x80028150` | `0x8002DDA0` | 38 | 23,632 (`0x5C50`) | `fn_80028980`, 148 bytes | game C; ready for review |
| `game/actor_controller_05_front` | `0x8002DDA0` | `0x800300D4` | 13 | 9,012 (`0x2334`) | `fn_8002E4B0`, 264 bytes | game C; ready for review |

No anonymous text remainder is needed at this coarse resolution. Historical
source/character identity and several action meanings remain unknown **within**
the groups; their absence does not make the observed actor-controller membership
ambiguous. `factory_ready` is a research recommendation, not an integrated match
or completed factory admission. The 32-byte forwarding helper at `0x8002DDA0`
and four-byte no-op at `0x80023104` are explicitly not compiler-family proofs.

## Inputs, prior research and reproducibility

Read `AGENTS.md`, `research.md`, the project identification skill, compiler pin,
current splits and symbols, and the latest canonical journal via
`python3 tools/decomp_journal.py show`. The most relevant prior investigation is
[the preceding region](../unknown_pre_main_00_1-475c6856/report.md): it identifies
the 02/B2 front ending at this scope and establishes the actor registry/interface.
The current split map already assigns that front to a distinct unit. Later
[controller research](../unknown_pre_main_02_0-b859135c/report.md) provides context
for the shared 0D helpers; its category labels are not substituted for local proof.
The journal's 2026-10-17 difficulty finding supports context byte +0xF1's meaning.

Primary inputs: `build/GVJE08/asm/unknown/pre_main_01_0.s`, its original split
ELF object, `config/GVJE08/symbols.txt` and the extracted original DOL. Original
DOL SHA1 is `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. No Ghidra program,
unverified decompiler names, external source donor, or internet identification
was used. Calls into libraries are traced locally, not attributed by name alone.

[`analyze.py`](analyze.py) maps every function and compares **all 65,512 original
instruction bytes** with the DOL. This is input verification, not a claim to have
compiled the whole region. It also inventories global direct callers, data xrefs
and function pointers. It selects current text owners from `splits.txt`; obsolete
generated split assembly can coexist with current output and must not double-count
callers. A zero-length runtime label at 0x801BC720 is excluded from function-body
inventory, outside this region. No original input is rewritten.

[`evidence.py`](evidence.py) decodes eleven dispatch-table views, registry pairs,
all nine scoped indirect calls, selected data and 32 original-DOL-checked neighboring
or service functions. [`prepare.py`](prepare.py) writes the complete function map
and preserves exact probe sources/receipts. [`validate.py`](validate.py) performs
read-only harness/schema, coverage, name, probe and fragment checks.

Durable compact outputs: [`compiler-probes.json`](compiler-probes.json),
[`probe-history.json`](probe-history.json), [`validation.json`](validation.json),
[`function-map.md`](function-map.md), [`proposal.json`](proposal.json), and
[`proposal.splits.txt`](proposal.splits.txt). Generated details under `artifacts/`
include [`inventory.json`](artifacts/inventory.json),
[`region.s`](artifacts/region.s), [`functions.csv`](artifacts/functions.csv),
[`callers.json`](artifacts/callers.json),
[`shared-data-xrefs.json`](artifacts/shared-data-xrefs.json),
[`referenced-data.json`](artifacts/referenced-data.json),
[`function-pointer-xrefs.json`](artifacts/function-pointer-xrefs.json),
[`tables.json`](artifacts/tables.json), [`registry.json`](artifacts/registry.json),
[`cross-boundary-calls.json`](artifacts/cross-boundary-calls.json),
[`indirect-calls.json`](artifacts/indirect-calls.json), and
[`neighbor-receipts.json`](artifacts/neighbor-receipts.json). Commit the generators,
report, sources/headers and compact receipts; generated inventories/disassembly
are local output. Probe compiler objects and expected/actual binaries remain in
scratch rather than durable source artifacts.

## Observations: actor interface and dispatch

The engine loop `fn_8009F984` obtains the actor array from context +0x04, its count
from +0x38, and uses **0x1270-byte stride** at `0x8009F9A0/0x8009FAB0`.
`fn_8009F5E4` loads actor **selector +0x9A** at `0x8009F5FC`, scales by eight
at `0x8009F60C`, and calls the first pair member at `0x8009F618`.
The main loop calls second/first members at `0x8009FA2C/0x8009FA44`;
`fn_8009FB28` calls the second at `0x8009FB80` then contact processing at
`0x8009FB88`. “Update/contact callback” describes observed use, not recovered
original callback identifiers. Saved bodies verify these relationships.

| Selector | Pair address | Update | Contact |
|---|---|---|---|
| 02 / B2 | `0x8021CFD8` / `0x8021D558` | `0x8001EC2C` | `0x8001EDFC` |
| 03 / B4 | `0x8021CFE0` / `0x8021D568` | `0x800237F8` | `0x80023AC4` |
| 04 / B5 | `0x8021CFE8` / `0x8021D570` | `0x80028150` | `0x800285F4` |
| 05 | `0x8021CFF0` | `0x8002DDC0` | `0x8002E06C` |
| 06, next distinct controller | `0x8021CFF8` | `0x8003330C` | `0x800337A0` |

Actor **kind +0x94**, **subtype +0x95** and **selector +0x9A** are distinct.
For example `fn_80028828` rewrites kind to 4 at `0x80028964..0x80028968`
after using kind/subtype for initialization. The numeric names refer to registry
selectors, not an assertion that +0x94 always retains the selector value.

`fn_800FE8C0` writes state/action bytes **+0x90/+0x91** and clears
**+0x92/+0x93**; `fn_800FE8D8` writes all four supplied values. The engine saves
these to +0xFA8..+0xFAB after updates. These bytes repeatedly control the large
scoped handlers. Position floats +0x60/+0x64/+0x68, facing +0x70, animation
block +0xCC (frame +0xF4), model +0x84, contact block +0x5E8, flags
+0x8C/+0x17C/+0x7A8, health +0xFAC/+0xFAE, and frame factor from context
+0x52484 recur. `lbl_803381B0` is the context pointer; `0x802C6280` is the
shared player/target record in this established game-code context.

All nine scoped indirect calls have global-array setup, not object-vtable setup:

| Controller/view | Table | Index | Indirect-call PC |
|---|---|---|---|
| 02/B2 reactions | `0x80214DE8` | +0x91 | `0x80021C28` |
| 03/B4 major | `0x80214F7C` | +0x90 | `0x800239B8` |
| 03/B4 actions | `0x80214F98` | +0x91 | `0x80023F6C` |
| 03/B4 reactions | `0x80214FC4` | +0x91 | `0x80027728` |
| 04/B5 major | `0x802155F8` | +0x90 | `0x8002826C` |
| 04/B5 actions | `0x80215618` | +0x91 | `0x800289AC` |
| 04/B5 reactions | `0x802156AC` | +0x91 | `0x8002C254` |
| 05 major | `0x80215844` | +0x90 | `0x8002DECC` |
| 05 actions | `0x80215864` | +0x91 | `0x8002E500` |

No scoped constructor/destructor, exception/RTTI setup, SDK-banner registration,
object-vtable dispatch, runtime primitive implementation or middleware-specific
interface was observed. This plus representative C probes and broad large-handler
inspection supports **C-lane compatibility**. It does not prove the historical
sources could only have been C, or uniquely identify the historical ProDG release.

## 02/B2 tail: observations and interpretation

**Membership.** The update/contact pair is before scope. Saved predecessor
`fn_8001F174` dispatches the action view at `0x8001F318`. Slots 3..8 at
`0x80214DD0..0x80214DE4` point to the six leading actions `0x800200EC`,
`0x80020B5C`, `0x80020E30`, `0x800213E0`, `0x80021654`, `0x80021900`.
The three reaction pointers at `0x80214DE8..0x80214DF0` point to
`0x80021C3C`, `0x800223F8`, `0x80022564`; these are also the contiguous action
view's slots 9..11. The canonical symbol at `0x80214DC4` is size **0x24**
(nine entries), followed by the three-entry reaction symbol. The twelve-entry
**dispatch view** describes linked indexing and storage, not recovered C array
ownership. Major table `0x80214DA8` also points to reaction wrapper `0x80021BF4`,
terminal `0x80022F70` and the three small state entries ending at `0x8002316C`.

**Large handlers.** `fn_800200EC` (2,672 bytes) branches on +0x92 stages 0..12.
At `0x80020284..0x800202A0` it supplies `fn_8002316C` as a callback to the
common effect service. It spawns/attaches actors at `0x80020450/0x80020468`,
selects kind-dependent actor IDs **0x94/0xE5** at `0x800204F4..0x80020504`,
uses collision descriptor `0x80214F44` at `0x800205C0/0x8002090C/0x80020A1C`,
and changes actor/player motion and flags. This is a large procedural gameplay
sequence, not a math/library implementation. `fn_80020E30` and `fn_80021900`
create attached effect **0x203** and activate descriptor `0x80214F0C` at
`0x80021350/0x80021B00`.

`fn_80022564` (1,956 bytes) has ten reaction stages, gravity/clamping,
randomized sounds, effect cleanup, a grounded effect **0x12C** at `0x8002286C`,
timed health subtraction of five near `0x80022A48`, and subsequent action routing.
It calls `fn_800232C4` at `0x80022CE0` and `fn_80023370` at `0x80022CEC`.
The latter creates position-dependent effects at animation frames **5/11/17**;
frame loads/conversion start `0x800233B0`, with frame comparisons at
`0x800233E8/0x80023434/0x80023478`.

**Helpers and boundary.** `fn_8002316C` copies the signed bone list at
`0x801F8098`, stops on the sign bit, creates requested effects and stores their
handles at actor +0x8B4. The service `fn_800A22D0` invokes this callback convention
with actor/effect-ID registers. `fn_80022D08` starts sound/timer plus up to six
bone attachments; `fn_80022EF0` expires the six handles and stops the sound.
`fn_800232C4` routes active mode through predicate(30), alternating actions 4/5,
or action 0. It is an exact **172-byte** primary probe. Its ABI is actor pointer,
void return, supported by call sites and the shared state setter.

The five direct external call sites into this tail are all in the preceding
02/B2 front: three to `fn_80023370`, one to `fn_800232C4`, one to `fn_80022EF0`.
This establishes continuity rather than an isolated original file.
**Disposition:** retain all 19 functions as the supported tail. The next update
pair at `0x800237F8` is a stronger division than splitting the local effect
helpers away from their action callers.

## 03/B4: observations and interpretation

**Membership.** Registry pairs for selectors 03/B4 agree exactly. Its seven major
entries at `0x80214F7C`, eleven actions at `0x80214F98`, and nine reactions at
`0x80214FC4` all resolve inside the proposed 27-function segment. Reaction slots
0..6 share `fn_80027784`; slots 7/8 use `fn_800279B8` / `fn_80027B04`.
The generated global direct-call map finds no callers from outside this group;
registry/static pointers still make it reachable from the engine.

Update `fn_800237F8` (716 bytes) performs gravity/bounds and gated major dispatch,
then builds repeated 0x38-spaced collision descriptors. Contact callback
`fn_80023AC4` (668) examines actor +0x5E8 contacts, chooses damage amounts
**100/10/20** near `0x80023C20..0x80023C54`, changes actions and selects
major 6 when health is exhausted at `0x80023D2C..0x80023D44`.
Initializer `fn_80023D60` sets health **5000/7000**, with the latter for kind B4
at `0x80023D7C..0x80023D94`; context difficulty scales it afterward.

**Large actions.** `fn_800242AC` (2,556) classifies both actor and player through
`fn_80027DD4` at `0x800242E8/0x800242F4`, constructs targets from player position
or halfword coordinates at `0x802153D8/0x802153DC`, turns toward the target,
transforms a movement vector at `0x800245C0/0x800245D0`, and applies it to actor
position. The later stages choose jump/movement animations and cycle actions
3/4/7 via actor counters. Saved local bodies and call arguments ground these
responsibilities without naming an attack or character.

`fn_80024EAC` (2,536) similarly uses sector-aware targets, animation and effects
**0x119/0x23C** at `0x800250A4/0x80025418`. Frame windows activate contact
descriptors `0x80215218/0x802152C0` at `0x80025550/0x80025560`;
vector transformation occurs at `0x800255C0/0x800255D0`. Later facing interpolation
uses the journal-correct `float(float,float,float)` service `fn_800E93E8`.
Actions at `0x80026184`, `0x80026920`, `0x80026F6C` continue the same staged
movement/effect/contact architecture and local helpers.

**Probe and tail.** `fn_800276F8` is an exact **140-byte** static reaction dispatch
plus `float` countdown, `<=0` test, expiry service and flag update. This exercises
indirect calls, float constants, branch behavior and service ABI. It is not an
empty callback or one-store setter. `fn_80027DD4` compares position with
height **0** and longitudinal **1800/3100** thresholds to classify four sectors;
its callers are the sector-aware large actions. `fn_80027E28` manages nine bone
effect attachments and `fn_800280D0` expires exactly nine slots, proving the
helpers at the right edge remain part of this controller. **Disposition:** one
coherent supported controller. Original character, animation/resource labels and
historical file boundaries remain unproved.

## 04/B5: observations and interpretation

**Membership.** Registry pairs for 04/B5 agree. Major table `0x802155F8` contains
**eight entries**, including shared no-op `fn_80032CF4` outside scope. Its 25-entry
action table is `0x80215618`; nine reactions are at `0x802156AC`. The action
table reuses `fn_80029394` and `fn_8002AA94` several times and has outside
callbacks **`fn_8003C398` (11), `fn_8003BF24` (12)**. These are saved and inspected
as procedural actor handlers; no movement of that out-of-scope text is proposed.
Thus this group is a coherent registered controller implementation and nearby
support, not a perfectly closed callback set or proven complete source file.

Update `fn_80028150` (1,188 bytes) combines gravity and major dispatch with angle
wrapping, subordinate handle +0xB28, attached actor +0x1070, flags and repeated
contact descriptors. Contact callback `fn_800285F4` (564) gates on subtype,
handles linked actor loss at +0x1074 and contact flags, applies health deltas and
chooses reaction/death states. Initializer `fn_80028828` (344) selects
**4000/5000** health, scales for difficulty, initializes subordinate fields and
finally writes kind 4. This distinguishes the registry alias B5 from a persistent
kind-field identity.

**Large actions.** `fn_8002AA94` (2,212) is a shared handler for action indices
4/6/10/20. At `0x8002ABF0` it uses the paired-flag helper; at `0x8002AC40` it
creates attached effect **0x12F**. A large phase/action decision tree calls
`fn_8002D67C` with different subtype/slot arguments (e.g. `0x8002ACF0`,
`0x8002AD9C`, `0x8002AE90`, `0x8002AFD0`). It sets actor/context flags and
chooses subsequent actions. The calls and directly addressed scalar fields give
procedural actor behavior, not a C++ constructor/vtable pattern.

`fn_8002B338` (1,760) uses spatial sector * 11 at `0x8002B634..0x8002B638`,
a random remainder modulo 11 at `0x8002B6A0..0x8002B6D4`, and 12-byte triples
at `0x802153E8`. It allocates/manages a subordinate +0x1074, copies that actor's
position at `0x8002B914..0x8002B944`, handles animation events and expires the
subordinate later. This table has **44 triples** (four sectors, eleven slots),
also consistent with its canonical 0x210-byte symbol. The coordinate table is
not a vtable or evidence for a library implementation.

`fn_8002D67C` spawns kind **0xA4** at `0x8002D6B0`, selects vector tables,
stores subtype and parent +0x1068 at `0x8002D814..0x8002D818`, and returns the
new actor. `fn_8002D854` spawns kind **0xA5** with reciprocal links +0x106C.
`fn_8002DAF0` spawns kind 4/B5 subtype 1 under context-dependent selection.
These are related gameplay helpers, even when they call runtime memory or
SDK paired-single vector services.

**Probe and shared support.** Primary `fn_80028980` is exact **148 bytes**:
static action dispatch and health comparisons at **1333/2666**, updating phase
+0x9B4 and resetting +0x9B6 on changes. Corroborating `fn_8002DBE0` is exact
**276 bytes**, with branch-rich kind-dependent paired flag selections at +0x17C.
The latter has **ten** direct external call sites; coordinate classifier
`fn_8002DCF4` has **two**. The classifier wraps longitudinal position by context
width +0xC9C, then tests **900/2100/3240** boundaries; its loop begins at
`0x8002DD08` and branch tests are at `0x8002DD34/0x8002DD4C`.

**Disposition:** keep 38 functions together. A separate two-function common-helper
unit would be possible later, but external reuse alone does not recover an original
file boundary. Keeping text ownership here does not restrict callers or change
symbol linkage. The next function at `0x8002DDA0` has exclusively controller-05
callers and is assigned with that controller despite preceding its update pair.

## 05 front: observations and interpretation

**Membership.** The state forwarding helper at `0x8002DDA0` precedes registered
pair `fn_8002DDC0` / `fn_8002E06C`. All **43 direct call sites** to it (17 in
scope, 26 afterward) lie in controller 05's continuation through `fn_80031A20`.
It forwards actor/major/action registers to `fn_800FE8C0`; its 32 bytes are not
used to infer a compiler. Major table `0x80215844` has eight entries, including
shared outside no-op `fn_80032CF4`; only initialization/action wrappers are in
scope. Its 17-entry action table at `0x80215864` includes slots 0..7 in scope,
8..13/15..16 after scope, and shared callback **`fn_8004F3F0` at slot 14**.
Actions 5/6 share `fn_8002F578`; action 7 wraps the large `fn_8002F854`.

Update `fn_8002DDC0` (684 bytes) stores this actor into the player record at
`0x8002DDEC`, handles gravity/bounds, dispatches major states at `0x8002DECC`,
maintains paired effect handles +0xFE0/+0xFE4 and contact descriptors.
Contact callback `fn_8002E06C` (708) can restore saved state bytes
+0xFA8..+0xFAB at `0x8002E11C..0x8002E138`, handles damage and secondary
float gauge +0x9DC, and selects reactions/terminal states.
Initializer `fn_8002E330` sets **6000/9000** health (difficulty==2), further
scales for difficulty==3, sets collision/animation and display state.

**Large actions.** `fn_8002F080` (1,272) selects attack animation by health phase
+0x9BA at `0x8002F118..0x8002F154`, supplies effect callback `fn_80032060`
at `0x8002F208..0x8002F230`, interpolates facing, activates descriptor
`0x80215F24` at `0x8002F39C`, interacts with the player through
`fn_800FE970` at `0x8002F3E8`, and chooses movement and next actions.
`fn_8002F854` (2,176) stages approach, repeated animation/attack phases,
state +0x92/+0x93, effect capture/cleanup and descriptors
**0x80217544/0x8021757C** at `0x8002FEF0..0x8002FF18`.
Calls to shared helper `fn_8004DFE0` at `0x8002F938/0x8002FDFC/0x80030038`
are explicitly traced: it creates/attaches an effect and records actor state.
They do not merge the callers with the later 0D controller.

**Probe and scope end.** `fn_8002E4B0` is exact **264 bytes**: float setup,
static action dispatch, flags, gated collision registrations and health thresholds
**1500/4000** into +0x9BA. The boundary neighbor `fn_800300D4` is action 8,
pointed to by `0x80215884`; it calls the same state helper at
`0x80030114/0x800302DC` and uses the same animation/facing/contact architecture.
That body was checked against the original DOL and saved, but remains outside
this proposal. **Disposition:** supported controller front, not a complete file.

## Strings, constants, data ownership and called services

The scoped relocation-reference scan has **690 distinct referenced addresses**,
including code callbacks, constants and globals. None yields a meaningful scoped
source path, assertion, actor name or SDK banner. Eleven ASCII-like raw prefixes
are numeric data, not strings: e.g. `?fff` at `0x801F7FD8`, `?s33` at
`0x801F8400`, and `Gt$` at `0x801F8870/0x801F8878`. Consumers load floats or
numeric words. Debug text used inside an external effect service cannot establish
a caller's historical source filename.

Supporting data observations:

- `0x801F8098`: ten copied bytes forming a signed bone-index list with a sign-bit
  sentinel, used at `0x8002319C..0x800231CC`. Handle storage/callee argument setup
  identifies its role; pool adjacency is not the evidence.
- `0x802153E8`: 44 coordinate triples, decoded in
  [`coordinate-table.json`](artifacts/coordinate-table.json). Index arithmetic,
  copies and spawn targets establish coordinate use.
- 0x38-spaced descriptor families are passed to `fn_800DD9A0`: it reads mode
  +0x2D and bone +0x2E, creates a contact record, attaches/transforms it and returns
  it. Saved body anchors “collision/contact descriptor” semantics.
- Direct referenced `.rodata` extrema are 02/B2 **0x801F7EAC..0x801F80F0**,
  03/B4 **0x801F80F8..0x801F8400**, 04/B5 **0x801F8408..0x801F872C**, and
  05 front **0x801F8730..0x801F88C0**. These clusters corroborate text groups,
  but maxima are symbol starts, not inclusive object ends or ownership claims.
- Context/player records and the global registry are shared. Later groups reuse
  earlier/later descriptor families (e.g. 05's 0x80217544/0x8021757C) across coarse
  text/data neighborhoods. This argues against mechanically slicing all data at
  each text boundary.

**No data splits are in the plan.** Preserve the original unit's `.rodata
[0x801F7EAC,0x801F88C4)` ownership and all existing main/shared data ownership.
A future data reassignment would need complete incoming xrefs, symbol/array bounds,
access widths, relocation and padding checks.

Called services inspected and saved include animation setup/tick
`fn_800E348C` / `fn_800E36CC`, state setters, effect allocation/attachment
`fn_800C503C`, contact registration `fn_800DD9A0`, positional audio
`fn_80129E1C`, feedback random-byte state `fn_8019D630`, and selected shared
controller helpers. `fn_801C8A50` actually performs paired-single matrix/vector
arithmetic; `fn_801C8C60` adds three-component vectors with paired singles.
These library bodies are outside scope. Calling them does not turn the actor
handlers into SDK or handwritten assembly. The two effect-cleanup helpers call
`fn_801208B0` in the known audio/C++ neighborhood; they remain procedural game
callers with ordinary scalar/handle state, not evidence for a C++ actor unit.

## Compiler proofs and limits

Supporting code-generation observations outside the probes are consistent across
the proposed groups. The 02/B2 tail's `fn_8002314C` and 03/B4's
`fn_80027D4C` use eight-byte frames with LR saved at +0x0C; their larger handlers
`fn_800200EC` / `fn_800242AC` use the corresponding frame+4 LR slot and contiguous
GPR/FPR saves. The 04/B5 initializer/update prologues at `0x80028828..0x80028834`
and `0x80028150..0x8002815C` use 0x10/0x18 frames, `stmw` and +0x14/+0x1C LR
slots. In 05, the non-probe `fn_8002E8A8` saves f31/r31 in a 0x18-byte frame
(`0x8002E8A8..0x8002E8B8`); the large `fn_8002F854` expands that pattern to a
0x38-byte frame and r28..r31 (`0x8002F854..0x8002F868`). Direct-field state tests,
branch trees, r9/r11 temporaries and float comparisons recur across those bodies.
These are compatibility observations, not unique compiler signatures: ordinary
PowerPC ABI code and procedural C++ can share them. The fresh exact ordinary-C
probes provide the measured pinned-compiler evidence; actor-table/language
inspection supplies the classification beyond those samples.

All probes are standalone `.c`/`.h` under
`scratch/unknown/pre_main_01_0/`, written directly because the original unit is
unscaffolded. Each used the ordinary command:

```sh
python3 tools/decomp_function.py try unknown/pre_main_01_0 <function>
```

No inline assembly, expected-byte injection, relocation masking, alternate flags,
compiler change, promotion or source scaffolding was used. `try` compiles and
relocates against the original linked instructions; receipts preserve input
hashes, target hash, compiler/version/flags and zero differing bytes. Source,
header and receipt copies are under [`probes/`](probes/); complete binary/object
experiments remain in scratch for independent harness reproduction.

| Function | Bytes | Exact experiment | Role in admission |
|---|---:|---|---|
| `fn_800232C4` | 172 | `74243a3641344563a47436bf0da9836c` | 02/B2 primary; branches, service calls and alternating state |
| `fn_800276F8` | 140 | `dace654835004697a6df78c47b040413` | 03/B4 primary; indirect dispatch, floats, expiry and flags |
| `fn_80028980` | 148 | `9fc9db15f5994496b7292786c205b41b` | 04/B5 primary; dispatch and health/phase logic |
| `fn_8002DBE0` | 276 | `f8f7c5bab41c494d9dbee8b6c395f071` | 04/B5 corroboration; paired kind-specific flag decisions |
| `fn_8002E4B0` | 264 | `784ec33653a146e89519d9b3e6cc97e7` | 05 primary; dispatch, collision, health/phase and float setup |

Eight experiments total: five exact results and three source-shape differences.
For `fn_80028980`, stating phase before resetting its counter recovered the
original shared branch/store arrangement. For `fn_8002E4B0`, a numeric 650.0f
literal and an absolute-address view of `0x802C738C` recovered the original
literal/HA+LO loads. Its `extern int lbl_802C738C[]` declaration is a partial
aligned view of the first accessed word, **not proof of an original int array**:
the canonical symbol spans 0x1E bytes. The first scalar declaration selected SDA
addressing and was a DIFF, retained in history. These are scoped probe details,
not new compiler-family claims or generally new journal findings.

ABI follows observed callers/callees: four primary probes are void actor callbacks;
`fn_8002DBE0` additionally takes two integer selectors. Typed accesses reproduce
observed signed health halfwords, unsigned flag words, bytes and floats. Existing
shared type definitions must be reconciled when eventual matching/promotion is
performed; partial scratch views do not establish complete original actor structs.

**Limits:** 1,000 exact bytes do not compile the remaining 64,512 bytes. Admission
rests on these nontrivial probes **plus** broad static-table, shared-layout and
large-handler inspection. Fresh exact matching remains required for every future
replacement, and independent review may reject/refine any segment. No comparative
compiler search establishes a unique historical release; the claim is compatibility
with the pinned lane. No compiler configuration/profile changes are proposed.

## Boundary defense and alternatives

- **0x800200EC, supplied left edge:** preceding `fn_8001FDBC` ends here. The next
  action pointer at `0x80214DD0` enters the first scoped handler. Both sides were
  inspected. Keep the existing earlier front and use a new `_tail` unit; do not
  overwrite or merge its scaffold/history.
- **0x800237F8:** the frame-dependent effect helper `fn_80023370` ends here and
  only serves 02/B2's action sequence. A distinct 03/B4 registered update/contact
  pair and different major/action/reaction tables start here. Its data pool also
  advances. Both edge bodies were inspected; callbacks/callers are the principal
  evidence, not pool adjacency.
- **0x80028150:** 03/B4's nine-effect cleanup `fn_800280D0` ends here, and a distinct
  04/B5 registered pair begins. New subtype/phase/subordinate layouts and action
  tables follow. Keeping effect setup/cleanup with their only controller callers
  is stronger than introducing a tiny generic effects unit.
- **0x8002DDA0:** 04/B5 coordinate helper `fn_8002DCF4` ends here. The small next
  state-forwarder has no observed 04/B5 callers and 43 callers in 05's continuing
  implementation, before its update pair at `0x8002DDC0`. Choose **0x8002DDA0**
  instead of blindly cutting at the registry entry. Both adjacent full bodies and
  all direct callers are recorded. It remains an organizational reconstruction,
  not proof that the original file began with that helper.
- **0x800300D4, supplied right edge:** the complete 2,176-byte action-7 body ends
  here; action 8 starts and continues 05's table, helpers and data. The boundary is
  an administrative scope cut. `_front` records this limitation; no extra text
  outside the original request is proposed.

One whole “early actors” unit would preserve coverage but discard strong distinct
registry/table structure. More detailed action/effect/helper files would imply
boundaries not established by this binary. A shared-support split around
`fn_8002DBE0`/`fn_8002DCF4`, or merging the 02/B2 tail into its earlier front, can
be researched separately; the latter requires preserving existing source/history
and is outside this automatic workflow.

## Admission plan, remaining work and verification

Recommend all four segments for the pinned game C lane, using the four primary
probes listed above. The proposal is complete and exactly covers the original
text, in ascending order, without overlaps/gaps or bisected functions. New names
are checked against existing split units. The independent harness must freshly
recompile probes, review language/boundary assumptions, then apply **text-only**
ownership when canonical work is idle. Existing data ownership, symbol identities,
compiler pin, source/replacement manifests and task history remain intact.

Specific remaining research for each part:

| Part | Unresolved question / next investigation |
|---|---|
| 02/B2 tail | Recover resource/animation names for action 3 and reaction states; trace callback bone-list/effect IDs through resources. Full-controller/source consolidation needs a separate history-preserving migration with the existing front. |
| 03/B4 | Map selector aliases and animation/resource IDs to character/attack identities; complete field types and verify larger pursuit/trajectory functions individually before replacement. |
| 04/B5 | Explain subtype and B5-to-kind-4 normalization, shared action slots 11/12, and outside reuse of paired-flag/sector helpers. Trace spawn kinds A4/A5 plus resource tables before assigning subordinate names or finer source boundaries. |
| 05 front | Research continuation 0x800300D4 through the next controller, shared slot 14 and effect helpers. Resolve gauge +0x9DC and effect-capture semantics through callers/resources; establish full compatible actor declarations before promotion. |

No missing compiler adapter or unknown-language remainder was observed within this
scope. The unresolved semantic questions above do not assert future functions are
already matched. Successful schema/coverage/probe checks are recorded in
[`validation.json`](validation.json). The generators validate original bytes and
32 neighboring/service bodies; all five probe comparisons are exact.

**No split was applied, no canonical source/configuration/tool/queue edit was made,
and no Ninja/full native build was run.** Complete-DOL application verification
belongs to the harness after independent review. The shared research index was not
edited because this session permits writes only in its report directory and probe
scratch. No journal entry was appended: these findings are region-specific and
repeat existing reusable codegen/ABI lessons.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 97,
  "new_units": [
    "game/actor_controller_02_b2_tail",
    "game/actor_controller_03_b4",
    "game/actor_controller_04_b5",
    "game/actor_controller_05_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_01_0-60293fb0/report.md",
  "usage": {
    "input_tokens": 6942377,
    "cached_input_tokens": 6613120,
    "cache_write_input_tokens": 0,
    "output_tokens": 43547,
    "reasoning_output_tokens": 10336
  }
}
