# Actor controllers in unknown/pre_main_03_0

Four reconstructed game C groups cover the complete requested `.text
[0x80060094, 0x80070094)`: **186 functions / 65,536 bytes**. Eight ordinary C
probes match **1,408 linked instruction bytes** exactly under pinned **ProDG
3.9.3 `-c -O3`**. Each group has a nontrivial probe and supporting inspection of
its larger handlers, callback arrays, callers and object layouts. All four are
recommended for independent factory admission review.

**Proposed only.** `factory_ready: true` records this research recommendation;
it does not mean approval, promotion, application, or historical compiler/source
identification. No canonical source, symbols, splits, manifest, compiler choice,
queue, tooling or original inputs were edited. No Ninja or full native build was
run. The harness owns application and complete DOL verification after review.

Session `36b6fabb`, 2026-10-17 UTC. This standalone session used
`.agents/skills/identify-decomp-region/SKILL.md` within the supplied scope.

| Proposed text unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Confidence |
|---|---|---|---:|---:|---|---|
| `game/actor_controllers_15_tail_16` | `0x80060094` | `0x800619F0` | 22 | 6,492 | `fn_80060250`, 156 bytes | medium |
| `game/actor_controller_17_d1` | `0x800619F0` | `0x80065A98` | 40 | 16,552 | `fn_80064F54`, 324 bytes | medium |
| `game/actor_controller_18_97` | `0x80065A98` | `0x80069AC8` | 40 | 16,432 | `fn_8006915C`, 192 bytes | medium |
| `game/actor_controllers_1a_25_and_aliases` | `0x80069AC8` | `0x80070094` | 84 | 26,060 | `fn_8006F674`, 228 bytes | medium |

Every proposed unit name is **newly assigned by responsibility**. Registry
selectors are observed values, not recovered character names or filenames.
The first group explicitly contains the last support function of preceding
selector 15. The final group's numeric interval has gaps: selector 1F/20 updates
are outside this scope, while 28/2B alias its final update family. No original
source-file boundary or asset identity is claimed.

There is no unsupported text remainder at this coarse responsibility level.
Precise action meanings, original declarations and assets remain unresolved
within the named groups. The numbered input container was an arbitrary coarse
partition and is not evidence of a source file.

## Inputs, prior work and reproducibility

Read `AGENTS.md`, `research.md`, the identification skill, current
`config/GVJE08/config.yml`, splits, symbols and compiler configuration, and the
latest shared journal using `python3 tools/decomp_journal.py show`. Relevant
prior reports were
[pre_main_02_0](../unknown_pre_main_02_0-b859135c/report.md),
[pre_main_04_1](../unknown_pre_main_04_1-c8901159/report.md), and
[pre_main_06](../unknown_pre_main_06-92a803b8/report.md). They supplied actor
registry/layout hypotheses and analysis techniques. This session independently
checked the original registry consumer, state writers, relevant table entries,
scoped bodies and neighboring functions. No earlier detailed report for this
exact container was found.

Primary binary inputs:

- Original DOL: `out/P-GVJE/sys/main.dol`, SHA1
  `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.
- Original split assembly/object:
  `build/GVJE08/asm/unknown/pre_main_03_0.s` and
  `build/GVJE08/obj/unknown/pre_main_03_0.o`.
- Authoritative function boundaries/names: `config/GVJE08/symbols.txt`.
  All 186 supplied extents agree with this map and the original DOL.
- Neighbor/callee assembly from the same generated original inventory. Nineteen
  additional bodies were individually checked against original DOL bytes.

No Ghidra program, external source donor or web identification was used. No
compiler version comparison was attempted; these measurements establish
compatibility with the pinned lane, not the exact historical release.

Durable deliverables are [proposal.json](proposal.json),
[proposal.splits.txt](proposal.splits.txt), the complete
[186-row function map](function-map.md), [family map](families.md),
[compiler-probes.json](compiler-probes.json), [coverage.json](coverage.json),
[probe assessment](probe-assessment.md), and the archived
[standalone C/header probes](probes/). The detailed artifacts are generated local
output, not source files or proposed canonical changes.

Reproduce the analysis from this workspace:

```sh
python3 research/regions/unknown_pre_main_03_0-36b6fabb/analyze.py
python3 research/regions/unknown_pre_main_03_0-36b6fabb/survey.py
python3 research/regions/unknown_pre_main_03_0-36b6fabb/evidence.py
python3 research/regions/unknown_pre_main_03_0-36b6fabb/map_functions.py
python3 research/regions/unknown_pre_main_03_0-36b6fabb/archive_probes.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_03_0-36b6fabb/validate.py
```

The probes remain at `scratch/unknown/pre_main_03_0/<function>.c` and `.h`.
For example, reproduce the primary parent/child dispatcher check with:

```sh
python3 tools/decomp_function.py try unknown/pre_main_03_0 fn_80064F54
```

`analyze.py` validates all scoped instruction bytes and coverage, and records
incoming calls, referenced symbols and function-pointer data. It discards 126
stale duplicate assembly bodies outside this scope by preferring current split
owners; former generated owners are not counted twice. `survey.py` decodes
registry slots, referenced table objects and indirect-call windows.
`evidence.py` records 28 logical callback arrays (25 scoped and three neighboring
arrays), resolves every indirect call, validates neighboring/ABI bodies and
surveys strings. `view.py` prints any original body by inventory name.

Useful generated evidence:

- [Original-byte validation](artifacts/validation.json),
  [inventory](artifacts/inventory.json), [region assembly](artifacts/region.s),
  [annotated map](artifacts/annotated-function-map.json).
- [Registry slots](artifacts/actor-registry.json),
  [logical callback arrays and consumers](artifacts/logical-tables.json),
  [29 resolved indirect sites](artifacts/indirect-resolution.json),
  [function-pointer data xrefs](artifacts/function-pointer-xrefs.json).
- [Direct callers](artifacts/callers.json),
  [shared data xrefs](artifacts/shared-data-xrefs.json),
  [cross-segment calls](artifacts/cross-segment-calls.json),
  [whole-function operation survey](artifacts/function-operation-survey.json).
- [Referenced bytes/constants](artifacts/referenced-data.json),
  [string candidates](artifacts/string-candidates.json),
  [neighbor/ABI assembly](artifacts/related.s),
  [neighbor byte checks](artifacts/related-validation.json).

## Observed interface, strings and language/compiler evidence

The actual registry consumer `fn_8009F5E4` loads actor **selector +0x9A** at
**0x8009F5FC**, scales it by eight at **0x8009F60C**, and invokes the first word
of the pair at **0x8009F618**, using base **0x8021CFC8**. Original actor loops
`0x8009F984/0x8009FB28` use the paired callback and contact/model services.
The former uses **0x1270-byte actor stride**. These consumers were read from
original assembly, not inferred solely from nearby table values. “Update” and
“response/contact” are operational descriptions rather than original names.

State writer **0x800FE8C0** writes **major +0x90**, **action +0x91**, and clears
**+0x92/+0x93**. **0x800FE8D8** writes all four state bytes. Scoped code
repeatedly uses these same bytes, position **+0x60/+0x64/+0x68**, model **+0x84**,
flags **+0x8C/+0x7A8**, contact block **+0x5E8**, signed health-like halfword
**+0xFAC**, and linked slots around **+0x1060**. Kind **+0x94**, subtype **+0x95**
and registry selector **+0x9A** are distinct even where values coincide.

Context pointer **0x803381B0** supplies frame factor **+0x52484**, copied frame
value **+0x52478**, and a suspension halfword **+0x52430**. Actor **+0x15B** gates
update/frozen paths. Families 17, 18 and 1A cache the factor in separate globals
**0x8033810C/110/114**. The object at **0x802C6280** repeatedly supplies target
positions, state and attachment relations; “player-like target” is an
interpretation, not a recovered symbol.

All **29 indirect calls** have positive static-table explanations: four in
group 1, eleven in group 2, three in group 3, eleven in group 4. Parent/child
callbacks in `0x80064F54/0x80065124` use fixed global arrays indexed by child
+0x91; **0x8006CCA4** copies the five pointers from **0x801FBE10** onto the stack
before kind-indexed dispatch. None of these sites loads a vtable through the
actor. The complete load/call witnesses are preserved. Parent in r3/child in r4
is positively corroborated by bodies **0x80063ED4/0x80064BAC**, not guessed
from the dispatcher alone.

The substantial bodies use direct layouts, ordinary state branches, loops,
frame-scaled floating arithmetic, animation, contact, sound, effects and actor
spawning. Calls to SDK vectors/matrices or runtime math/memory routines are
clients of those libraries. No scoped SDK/runtime implementation, SDK banner,
constructor/destructor family, exception/RTTI mechanism or unsupported object
method-dispatch graph was observed. This negative inspection is corroboration;
it is not proof of the historical source language.

Across **926 referenced symbol addresses**, the direct string and one-level
pointer survey finds no credible source path, assertion or actor/asset name.
The sole printable candidate is **`?333` at 0x801FBC3C**, referenced by
**0x8006AF10/0x8006AF14** in `0x8006AD38`. Its bytes are **0x3F333333**, loaded
with `lfs`: a 0.7 float, not a diagnostic. No original filename is recovered.
Other concrete literals include attachment scalar **2.5** at **0x801FB1C4** and
**0x801FB2C4**, timer zero at **0x801FB6B0**, and float epsilon
**1.1920928955078125e-7** at **0x801FBAAC**. The last is the actual comparison
threshold in the exact `0x8006915C` probe; substituting zero changes bytes.

**Inference:** every proposed group is compatible with the procedural game C
lane. This combines multiple substantial bodies, explained table dispatch and
eight ordinary C exact matches. It does not derive classification from empty
callbacks, region position, or one simple setter, and does not establish the
compiler for neighboring libraries or C++ code elsewhere.

## Group 1: selector-15 support tail and selector 16

**Observations.** Selector-15 registry pair **0x8021D070** belongs to preceding
**0x8005D778/0x8005D8F8**. Its major array **0x80217E80** reaches the action
wrapper **0x8005DBC0**, which consumes action array **0x80217E9C**. Slot **8** at
**0x80217EBC** points to **0x8005FCF0** (920 bytes), a staged launch/movement
handler. Its call **0x8005FD8C** reaches the requested first function
**0x80060094**. Thus the supplied left edge cuts off that controller's final
support routine; it is not a new original-file boundary.

`0x80060094` allocates model-bound effect **0x105** only when actor link
**+0x834** is null, stores the link, and sets effect **+0x98=2.5** after successful
allocation. All **96 bytes** match C. Selector-16 helper **0x80061614** has the
same operation, with separate original call/literal addresses. This is a
specific shared implementation pattern, not a claim that both were one file.

Selector-16 registry pair **0x8021D078** registers update **0x800600F4** and
response **0x80060250**. Its fixed arrays are:

| Array | Consumer / index | Scope |
|---|---|---|
| `0x80218010` | `0x800601D0`, +0x90 | seven major slots |
| `0x8021802C` | `0x80060534`, +0x91 | four actions |
| `0x8021803C` | `0x80060B1C`, +0x92 | two nested callbacks |
| `0x80218044` | `0x80061044`, +0x91 | ten responses, including repeated targets |

The 348-byte update combines suspension/height clamps, dispatch, cleanup and
contact-template **0x8021806C**. The 548-byte initializer **0x800602EC** selects
subtype-dependent states/motion, health, saved positions and orientation.
Primary probe **0x80060250** handles widened subtype range **3..15**, signed
contact halfwords, the contact pointer's flags and three state transitions;
all **156 bytes** match exactly.

Large action **0x80060C7C (932 bytes)** has three +0x93 stages: animation setup
at **0x80060CE8**, target/terrain calculation at **0x80060D74**, angular motion
and frame-scaled displacement through **0x80060E14/0x80060EA8**, orientation
update at **0x80060EC8**, contact registration at **0x80060EF4**, then effect
**0x12E** at **0x80060FB4**. Reactions **0x80061058/0x8006129C** (580/548 bytes)
use local attachment/template helpers, animation and gravity/movement. The final
388-byte **0x8006186C** derives normalized displacement orientation and wraps
angles; it ends at **0x800619F0**.

**Disposition and limits.** Recommend all 22 functions for C-lane review. The
combined name intentionally avoids creating a separate one-function file for
the 96-byte tail. Recover full contact/animation/effect declarations and asset
identities during matching. Reuniting the helper with preceding selector 15
requires a separately scoped ownership migration; this proposal stays inside
the requested interval.

## Group 2: selector 17 / D1 linked actor controller

**Observations.** Registry pairs **0x8021D080/0x8021D650** share update
**0x800619F0** and response **0x80061B7C**. The update caches frame factor,
applies gravity/bounds, invokes major array **0x80218504** at **0x80061ACC**,
and performs linked cleanup or contact-template submission. Initializer
**0x80061D7C (1,168 bytes)** selects one of two seven-word rows at
**0x801FB344**, using **0x1C** row stride and a kind-17 test. It makes seven
actor requests, stores links **+0x1060/64/68/6C/70/74/78**, establishes parent
relations and configures templates **0x80218494/0x802184CC**.

Parent action array **0x80218520** has eight entries. Four additional arrays
**0x80218540/550/560/570** control the linked parts at **+0x1068/6C/78/74**,
respectively. Exact primary **0x80064F54 (324 bytes)** dispatches the parent,
then those four children using each child's action byte, subtracts the frame
factor from three timers **+0x9D8/+0x9DC/+0x9E0**, clamps each at zero and calls
shared attachment/update service **0x8019D93C**. This is positive C evidence
for parent/child argument passing, fixed arrays, scalar arithmetic and scheduling.

**0x800627D4 (1,344)** sequences six substages, changes linked states at
**0x80062850..0x80062908**, updates fade bytes **+0x275/+0x276**, stops a local
handle at **0x80062AE4**, emits configured effects and adjusts linked positions
before returning to action 0. Other substantial actions **0x80062D14/0x8006321C**
(1,288/1,072) use the same actor/effect/contact interfaces. Child callbacks
**0x80063ED4/0x80064BAC** demonstrate parent/child argument roles and wrapped
angle calculations.

**0x80065124 (1,660)** is a two-action terminal sequence. It forces child
states, emits five positioned **0x126** effects, plays feedback and calls
handle cleanup; its later action dispatches the same four child arrays at
**0x800654EC..0x80065558** and emits periodic randomized **0x128** effects.
The separate **140-byte exact 0x80065098** probe covers response reset, target
feedback and flag-dependent state choice.

Final helper **0x800658EC (428)** scans same-kind actors using **0x1270** stride
at **0x8006594C**, compares target distances, adjusts bounded scalar **+0x9F4**,
and writes context feedback fields. Its return ends immediately before
**0x80065A98**, whose distinct outer update/table belongs to 18/97.

**Shared dependency.** Contact feedback helper **0x80061C60** has local response
callers and three calls from later response **0x80065E50**, at
**0x80065EC8/0x80065EF0/0x80065F34**. These are the only three direct calls
crossing the four proposed segments. Shared helpers are compatible with this
coarse responsibility division; they prevent a claim of isolated original files.

**Disposition and limits.** Recommend all 40 functions. Recover complete
parent/child and mixed integer/float spawn signatures, template layouts and
resource identities. Do not infer nullability of every child slot or cleanup
coverage from one path. Keep the shared earlier response helper callable from
the next unit. Registry aliases and kind tests do not recover a boss/character
name.

## Group 3: selector 18 / 97 linked actor controller

**Observations.** Registry pairs **0x8021D088/0x8021D480** share update
**0x80065A98** and response **0x80065E50**. The 952-byte update caches frame
factor at **0x80338110**, handles explicit kind-97 variants, integrates motion,
updates linked actors, dispatches major table **0x80218908** at **0x80065D8C**,
and submits variant contact arrays **0x80218588/0x802186D8** or removes links.
Initializer **0x80065FFC (944)** supplies linked-actor/template/state setup.
The response interprets contact/health and calls the shared earlier helper
under kind-97 conditions.

Action array **0x80218924** has thirteen entries. Exact primary
**0x8006915C (192)** dispatches that array at **0x80069188**, decrements timer
**+0xA04**, compares it to float epsilon, clamps to zero, constructs the vector
difference between current **+0x60** and saved **+0x25C** positions, and calls
attachment propagation **0x800E9730** and **0x8019D93C**. The first service's
original implementation and existing source were checked: its ABI takes an
attachment identifier/pointer, displacement pointer and two integer modes.

**0x80068020 (1,520)** combines a four-phase timer/halfword state, frame/modulo
gates, nested randomized model-bound **0x244/0x29C** effect emission and a
conditional child spawn. It is a game-specific effect/motion client, not an
implementation of the math or vector services it calls. **0x800686BC (824)**
implements height/gravity/hover-like motion, kind-97 mode handling and a
trigonometric position adjustment; **0x800689F4 (792)** propagates relationships
among linked parts. The environmental meaning of those motion modes is unresolved.

Terminal **0x800692CC (1,048)** updates actor/context flags in two actions and
emits multiple positioned **0x126** effects before advancing its state.
Major-6 wrapper **0x800696E8** dispatches five entries from **0x80218958**;
its last action **0x800699C0** wraps angular motion, moves the actor and performs
a position-limited state transition. That function ends at **0x80069AC8**,
the separately registered 1A update.

**Disposition and limits.** Recommend all 40 functions. Recover complete
linked-object/contact/attachment declarations, model/effect resources, and
float-versus-double helper signatures. The shared 17/18 contact behavior does
not establish shared asset identity or original file ownership. Distinct
registry pairs, tables, factor cache and action graphs support keeping these
two large families separate rather than merging them merely for that helper.

## Group 4: smaller controllers, aliases and linked motion/event support

**Observations.** Eight scoped update families cover all 84 remaining functions.
The [family map](families.md) gives exact internal ranges and counts. Keeping
them as one coarse aggregate avoids speculative original-file claims while
preserving their membership for later refinement.

| Family | Registry pair(s) | Major array | Representative responsibility evidence |
|---|---|---|---|
| 1A | `0x8021D098` | `0x802189A4` | `0x80069C60` (436): five-substage animation/context-event handshake and target/attachment relation |
| 1B | `0x8021D0A0` | `0x80218AD8` | `0x80069E1C` (672): gravity/bounce, timed templates, motion feedback and sound-handle cleanup; `0x8006A5D8` emits positioned effects |
| 1C | `0x8021D0A8` | `0x80218AF4` | `0x8006AB60` (228): landing/contact/sound stages; action/response arrays `0x80218B10/1C` route movement variants and terminal effects |
| 1D | `0x8021D0B0` | `0x80218DD8` | `0x8006B994` (676): event-gated translation/rotation, contact feedback and sound |
| 1E | `0x8021D0B8` | `0x80218DF4` | `0x8006C2EC` (972): target-region tests, trigonometric drift, transformed movement, three contact templates and timed transition |
| 21/22/23 | `0x8021D0D0/D8/E0` | `0x8021934C` | `0x8006C754` (384): subtype/kind-based template addressing; `0x8006CCA4` invokes five kind-indexed release effect routines |
| 24 | `0x8021D0E8` | `0x802194F0` | `0x8006DE00/0x8006E1C0/0x8006EDB0`: linked-object construction, input/context-controlled movement, attachments, sound and effects |
| 25/28/2B | `0x8021D0F0/108/120` | `0x80219544` | `0x8006FE90` (432): parent/bone-relative position and angular motion with frame-scaled gravity/bounds |

Selector **2E** has its update **0x80073298** outside scope but reuses the
scoped 1D response **0x8006B878**, as registry word **0x8021D13C** proves.
The exact **108-byte** response probe uses a contact pointer/flags, context
mode and velocity **8.0**; it is supporting evidence for the early half of this
aggregate, not an admission claim for external selector 2E.

For 21/22/23, **0x8006CCA4** copies the five function pointers from **0x801FBE10**
and dispatches by **kind - 0x1F** at **0x8006CD94**. Its 592/584/600/544/452-byte
callbacks **0x8006CDBC..0x8006D6CC** emit model/positioned effects and share
randomized helper **0x8006D890**. The dispatch is a stack-local copy of static
data, not a virtual method table. The range covers kind-specific support for
1F..23, but registry selectors **1F/20 actually update at 0x80053160/0x800C2560**;
this distinction must survive naming and factory work.

Selector-24 initializer **0x8006DE00 (960)** copies spawn records, creates a
parent attachment and four linked parts, initializes another attachment and
configures contact. Main **0x8006E1C0 (1,076)** sequences speed/contact/audio and
context events, calls local terrain/movement helpers, constructs transformed
vectors, propagates attachment displacement and updates linked fields.
**0x8006EDB0 (1,536)** combines input/context bits, nested effect replacement,
state flags, sound and transformed offsets. **0x8006F3B0 (704)** repeatedly
replaces model-bound effects in two-by-two loops, checking effect ids before
removal. **0x8006FA2C (700)** performs model/terrain probes and calls completion
helper **0x8006FCEC**. All these helpers have positive local callers in this
same controller; their placement after an empty major callback is not evidence
of a new library boundary.

Primary exact **0x8006F674 (228)** rotates a copied vector using a 3x4 matrix,
adds the result to linked actor position **+0x60**, and returns the vector.
The final ordinary C probe uses **a by-value Vec return and two by-value Vec
arguments**, reproducing the hidden r3 result pointer and original caller-made
copies visible in **0x8006E1C0/0x8006EDB0**. `fn_800F89C4` builds the rotation
matrix; its original body and SDK-vector callee were inspected. The external
vector transform is paired-single support code; its instructions are outside
this proposed game C text. This is an actor
motion helper that calls math services, not a math-library implementation.
Original formal declarations remain unproved; see the ABI alternatives in
[probe assessment](probe-assessment.md).

The final family's **164-byte exact update 0x8006FD88** independently covers
context suspension, static major dispatch and removal/contact paths. Its
**0x8006FE90** action uses linked/model/bone positions and height clamps. Empty
**0x80070090** completes the family. The next function **0x80070094** is a new
selector-26 update registered at **0x8021D0F8**, with distinct major array
**0x80219598**. This supports the requested right boundary rather than merely
accepting the old container end.

**Interpretations and limits.** Several smaller families behave like animated
stage objects; selector 24 appears to control a movable linked assembly with
player/context interaction. Vehicle/platform/character identities require asset
and placement evidence and are deliberately absent from proposed names.
The exact C probes, static callbacks, large procedural bodies and shared actor
interface support admission of the entire aggregate. Recover full resource,
spawn, attachment, audio and contact interfaces before fine semantic names.

## Boundary decisions and alternatives

| Boundary | Evidence and decision |
|---|---|
| Left `0x80060094` | A scoped 96-byte selector-15 helper reached from action 8 outside scope. Preserve it explicitly in group 1; do not claim that selector 16 starts here. A separate tail unit is possible but adds a one-function partition without new source ownership evidence. |
| `0x800619F0` | Left `0x8006186C` completes selector-16 orientation support. Right begins the independently registered 17/D1 outer update, its own major/child tables and factor cache. Both complete bodies were inspected. |
| `0x80065A98` | Left `0x800658EC` completes 17/D1's actor-distance/context helper. Right begins the independently registered 18/97 outer update, variant templates, linked graph and distinct cache. Three shared contact-helper calls do not erase those separate responsibilities. |
| `0x80069AC8` | Left `0x800699C0` is the last 18/97 major-6 action. Right is registered 1A's update with its own table/cache, beginning the smaller-family aggregate. |
| Right `0x80070094` | Left final empty callback is a 25/28/2B major-table member. Right is independently registered selector 26 and consumes a new table; no function is bisected. |

Merging everything into one generic actor blob would hide supported registry
families. Splitting every registry pair, action array or effect helper would
imply unsupported file granularity and produce numerous tiny units. Four groups
preserve the two substantial linked controllers, a compact earlier family/tail,
and a coherent remaining actor aggregate. The detailed family map remains
available if later asset/source evidence justifies finer ownership.

## Data ownership and limits of the surveys

This is a **text-only proposal**. The existing original `.rodata
[0x801FB1C4,0x801FC36C)` stays owned by `unknown/pre_main_03_0`; all other data
owners also remain unchanged. A data-owner name may remain after its text moves.
The split fragment intentionally contains no data section entries.

There is strong reference affinity between successive literal pools and these
functions, but that does not prove original source ownership. Callback arrays
mostly reside in `.data`, while the release callback array at **0x801FBE10** is
read-only. **0x8006C754** uses symbolic template bases **0x8021815C/194** and
**0x8021838C/3C4** plus **kind * 0x70**, so a base label near earlier controller
data is not the actual selected record or ownership proof. Its effective-record
arithmetic must be preserved. Constants/records may be shared across text groups.

The direct call map cannot discover arbitrary computed jumps or dynamically
constructed pointers; here all 29 observed indirect calls were separately
resolved. Direct symbol-start and one-level string surveys cannot prove that
no dynamically addressed string exists. No unobserved name is used as identity
evidence, and no data split is proposed on the basis of adjacency.

## Compiler proofs, admission and concrete next work

| Exact probe | Bytes | Purpose | Role |
|---|---:|---|---|
| `fn_80060094` | 96 | Conditional effect creation/link/scalar | group 1 support, including left tail |
| `fn_80060250` | 156 | Subtype/contact/flag state decisions | group 1 primary |
| `fn_80064F54` | 324 | Parent/four-child dispatch, three float timer clamps | group 2 primary |
| `fn_80065098` | 140 | Response reset/feedback/flag branch | group 2 support |
| `fn_8006915C` | 192 | Action dispatch, epsilon clamp, displacement propagation | group 3 primary |
| `fn_8006B878` | 108 | Shared contact/context-conditioned velocity | group 4 early support |
| `fn_8006F674` | 228 | Aggregate argument/return, matrix/vector/actor motion | group 4 primary |
| `fn_8006FD88` | 164 | Suspension/static-dispatch/removal update | group 4 final support |
| **Total, distinct functions** | **1,408** | **Eight exact C probes** | |

Each receipt compares complete compiled **and relocated** bytes to original
linked instructions, including branch operands, data addresses and stack frames.
No relocation masking, copied expected instructions, inline assembly, compiler
flag changes or promotion was used. Typed actor probe views retain the measured
**0x1270** extent with compile-time size checks; untyped views name only observed
field accesses. These are standalone research contexts, not canonical ABI headers.

Early attempts with incorrect constants, an unbound target address, zero in
place of epsilon, or incomplete aggregate return/copy shape failed ordinary
checks. They remain in scratch history and are excluded from exact evidence.
The final eight C/header pairs equal their archived matching experiment inputs.

The admission recommendation for every segment is **game_c / medium / ready for
independent review**. Confidence in registry membership and measured byte
compatibility is higher than confidence in original ownership and semantic names.
No C++/SDK/runtime/middleware adapter requirement was found within this scope;
none of those classifications is silently admitted through the game C lane.

Specific next work is scoped by the proposed units:

1. **15-tail/16:** compose complete actor/contact/effect/animation declarations,
   verify subtype semantics and assets, and keep the external selector-15 caller
   intact. Any later move of that tail into an existing preceding unit needs its
   own history-preserving migration.
2. **17/D1:** recover complete parent/child callback declarations and mixed
   integer/float spawn parameters, templates and child-link lifecycle. Preserve
   the shared 0x80061C60 call interface from 18/97.
3. **18/97:** complete linked attachment/geometry/contact types, float/double
   helpers and variant resources; retain kind-97 behavior and epsilon comparison.
4. **1A..25/aliases:** recover effective 0x70-stride template layouts, aggregate
   call signatures, linked assembly/resource/audio interfaces and assets. Keep
   external 1F/20 updates and 2E's shared response association explicit. Resolve
   object identities before replacing neutral selector names or finer splitting.

The independent reviewer should assess boundaries, names, language assumptions
and the four primary probes; the harness independently recompiles them. If
approved, the harness waits for active canonical work, changes only scoped text
ownership, preserves data and existing history, creates supported INCLUDE_ASM
scaffolds, checks all existing/changed replacements and the complete native DOL
against the original checksum, and then synchronizes factory inventory. This
session has prepared that concrete input without applying it.

## Verification outcome

[coverage.json](coverage.json) records successful read-only harness
`validate_plan`, exact ascending coverage at function starts, authoritative
symbol/size agreement, all 65,536 original instruction bytes, eight matching
probe source/header snapshots and 1,408 exact probe bytes. Every saved probe's
oracle/compiler input hashes remain unchanged, names are new, and the split
fragment agrees with proposal.json. Original-DOL-checked neighboring bodies and
the complete function map support the boundary assessment.

Canonical source/layout/compiler decisions remain unchanged. Full relinking was
not run, as explicitly excluded from this research scope; it remains an
application gate. Shared research/index files were not edited. No journal entry
was appended: the useful registry, ABI and literal-handling techniques were
already documented, and the new findings are local to this region.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 186,
  "new_units": [
    "game/actor_controllers_15_tail_16",
    "game/actor_controller_17_d1",
    "game/actor_controller_18_97",
    "game/actor_controllers_1a_25_and_aliases"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_03_0-36b6fabb/report.md",
  "usage": {
    "input_tokens": 10997000,
    "cached_input_tokens": 10668544,
    "cache_write_input_tokens": 0,
    "output_tokens": 68254,
    "reasoning_output_tokens": 30002
  }
}
