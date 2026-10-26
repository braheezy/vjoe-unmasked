# Actor controllers and common actions in unknown/pre_main_02_1

Six reconstructed game C groups exactly cover the requested `.text
[0x8004F998, 0x80060094)`: **142 functions / 67,324 bytes (0x106FC)**.
**Eleven ordinary C probes reproduce 1,940 original linked instruction bytes
exactly with ProDG 3.9.3 `-c -O3`.** Every proposed group has a nontrivial
primary probe, supported by its larger handlers, static dispatch consumers,
callers, data references and neighboring functions. All six are recommended for
independent factory admission review.

**Proposed only.** `factory_ready: true` expresses this evidenced admission
recommendation. It is not an independent review decision, a promotion, an applied
split, proof of an original source file, or proof of the historical compiler
release. Source, symbols, compiler selection, manifests, split layout, shared
build output and queues were not changed. No Ninja, full build, downloads,
commits or nested agents were used. Harness application and full native DOL
verification remain separate, required work after review.

Session `27575192`, 2026-10-25 UTC. Used the project
`.agents/skills/identify-decomp-region/SKILL.md` as a standalone identification
and factory preparation session. Edits are confined to this session directory
and standalone probe scratch under the supplied original unit.

| Proposed text unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Confidence |
|---|---|---|---:|---:|---|---|
| `game/actor_controller_0d_tail` | `0x8004F998` | `0x80051930` | 19 | 8,088 | `fn_80051270`, 248 bytes | medium |
| `game/actor_controller_0e_52` | `0x80051930` | `0x80051CE4` | 9 | 948 | `fn_80051930`, 88 bytes | medium |
| `game/actor_common_actions_17_19_38` | `0x80051CE4` | `0x80053160` | 5 | 5,244 | `fn_800526C4`, 484 bytes | medium |
| `game/actor_controllers_10_13_and_1f` | `0x80053160` | `0x80059ED8` | 72 | 28,024 | `fn_800585F4`, 168 bytes | medium |
| `game/actor_common_actions_31_37_support` | `0x80059ED8` | `0x8005D778` | 19 | 14,496 | `fn_8005D4C4`, 160 bytes | medium |
| `game/actor_controller_15_front` | `0x8005D778` | `0x80060094` | 18 | 10,524 | `fn_8005E190`, 220 bytes | medium |

All unit names are **newly assigned descriptions**. Controller selectors are
hexadecimal observed registry indices; common-action indices in names are
**decimal**, following the earlier common-action reports. In particular, common
17..19/38 does not denote selector 17, and common 31..37 has an external action-35
gap. No character, asset name or original filename was recovered. The numbered
unknown container is a coarse allocation of text, not evidence of an original
translation unit. There is no unsupported remainder at this coarse
responsibility/compiler-compatibility level; many precise action meanings,
complete types and original ownership questions remain unresolved inside these
neutral names.

**Inputs and prior research.** Read `AGENTS.md`, `research.md`, the skill,
`config/GVJE08/config.yml`, current splits/symbols/compiler configuration and the
latest canonical journal with `python3 tools/decomp_journal.py show`. The directly
relevant previous reports were
[pre_main_02_0](../unknown_pre_main_02_0-b859135c/report.md) and
[pre_main_03_0](../unknown_pre_main_03_0-36b6fabb/report.md). They supplied actor
registry/layout context, the preceding 0D front, the following selector-15 effect
helper, and analysis methods. This session independently checked their relevant
binary relationships. Their conclusions were not substituted for scoped
inspection. No prior detailed report for this exact container was found.

Original inputs are `out/P-GVJE/sys/main.dol`, generated original assembly/object
`build/GVJE08/asm/unknown/pre_main_02_1.s` and
`build/GVJE08/obj/unknown/pre_main_02_1.o`, plus authoritative symbol extents.
DOL SHA1 is **d146bb1d3ee33a3350a5c22117f64b65cd19296d**. Every one of the 142
scoped bodies, including 25 empty callbacks, is contiguous, agrees with the
symbol map and was compared byte-for-byte against the original DOL. Twenty-five
additional neighboring, caller and ABI bodies were checked against that DOL.
No Ghidra program, external web/source identification or donor comparison was
used. Generated stale duplicate assembly owners outside this scope are removed
from the global call map by preferring the current split owner; see the explicit
[discarded-copy inventory](artifacts/discarded-stale-asm.json).

The durable decision is [proposal.json](proposal.json) and the strictly text-only
[split fragment](proposal.splits.txt). The complete
[142-row function map](function-map.md) accounts for every function, extent,
proposed owner, neutral responsibility and observed table membership.
[compiler-probes.json](compiler-probes.json) records compact compiler/source/input
hash receipts; [probes/](probes/) preserves the exact standalone C, headers,
notes and receipts. [probe-attempts.json](probe-attempts.json) retains failed and
successful experiment summaries, separately from admission evidence.
[coverage.json](coverage.json) records read-only validation. Generated artifacts
are local output: preserve their generators, report, function map, proposal and
compact receipts, rather than treating disassembly/tables/objects as source.

**Observed actor interface and language evidence.** The registry is a table of
callback pairs at **0x8021CFC8**. Actual consumer `fn_8009F5E4` loads actor
selector **+0x9A at 0x8009F5FC**, scales it by eight at **0x8009F60C**, loads a
callback and invokes it at **0x8009F618**. Original loops `0x8009F984` and
`0x8009FB28` provide paired callback/contact/model context; the former uses
**0x1270-byte actor stride**. “Update” and “response” below describe the observed
operations, not recovered declarations.

| Selector(s), hex | Pair address | Update | Response |
|---|---|---|---|
| 0D, preceding family | `0x8021D030` | `0x8004D714` | `0x8004DB70` |
| 0E / 52 | `0x8021D038` / `0x8021D258` | `0x80051930` | `0x80051988` |
| 10 / 1F | `0x8021D048` / `0x8021D0C0` | `0x80053160` | `0x80053304` |
| 11 | `0x8021D050` | `0x800563E4` | `0x80056578` |
| 12 | `0x8021D058` | `0x800577CC` | `0x800578FC` |
| 13 | `0x8021D060` | `0x80058990` | `0x80058B20` |
| 15 | `0x8021D070` | `0x8005D778` | `0x8005D8F8` |
| 16, following family | `0x8021D078` | `0x800600F4` | `0x80060250` |

Kind **+0x94**, subtype **+0x95** and selector **+0x9A** are different fields.
Selectors **0F and 14 actually share earlier 0x8000C4E0/0x8000C8E4**. Therefore
physical position between 0E/10 or 13/15, and comparisons with actor kind 0x14,
do not identify an intervening controller as selector 0F/14.

State writer **0x800FE8C0** stores major **+0x90** and action **+0x91**, clearing
substage **+0x92** and secondary state/variant **+0x93** at
`0x800FE8C4..0x800FE8D0`. **0x800FE8D8** writes all four fields. Scoped bodies
use these direct fields, position **+0x60/+0x64/+0x68**, orientation around
**+0x6C/+0x70**, scale **+0x78/+0x7C/+0x80**, model pointer **+0x84**, flags
**+0x8C/+0x17C/+0x7A8**, contact block **+0x5E8**, ground **+0x2D4**, and linked
effects around **+0x834/+0xFE0**. A context pointer is loaded from **0x803381B0**;
**context +0x52484** supplies the common frame factor. The target/player-like
record at **0x802C6280** supplies position, model and state. “Player-like” is an
operational interpretation, not a recovered symbol name.

All **19 scoped indirect calls** load from fixed global arrays indexed by actor
state bytes **+0x90/+0x91/+0x92**, scale by four and branch through LR. Every
site has a saved consuming instruction window and decoded table. None obtains
its call target through an object-loaded vtable. The full table and indirect-site
map is in [logical-tables.json](artifacts/logical-tables.json) and
[indirect-resolution.json](artifacts/indirect-resolution.json).

The larger inspected bodies implement procedural staged animation, input,
contact, effects, model transforms, actor spawning and shared state transitions.
They share direct layouts and code-generation patterns with the ordinary-C
probes: small stack frames, r9/r11/r0 temporaries, `stmw/lmw` save ranges,
frame-scaled `fmadds`, explicit `andi./andis.` tests and radian wrap loops.
No constructor/destructor, RTTI/exception machinery, SDK banner, runtime primitive
implementation or handwritten support routine was observed in the scoped bodies.
Calls to vector SDK or MSL math services describe dependencies, not the ownership
or source language of their gameplay callers.

**Inference and limits:** the combined positive evidence supports compatibility
with the pinned **game C** lane. C++ can express procedural code too; absence of
a vtable or source-path string alone would not establish language. Exact C
probes plus the independently inspected larger callback graphs are the basis
here. These tests do not establish the precise historical ProDG release, prove
that all functions will match easily, recover original types, or imply that
nearby runtime/SDK/C++ code should enter the same lane.

**Strings and constants.** The survey followed **865 distinct referenced symbol
addresses**, recorded actual referencing PCs, and checked one-level data-pointer
string candidates. No diagnostic/source path, SDK banner or meaningful asset
string was established. Four printable candidates are float storage beginning
`3F333333` (approximately 0.7), not identity strings:

| Address | Referencing load PC(s) | Binary interpretation |
|---|---|---|
| `0x801FA668` | `0x800529F4`, `0x80052A74` | `lfs`, 0.7 followed by another numeric literal |
| `0x801FAA50` | `0x800574C4` | `lfs`, 0.7 followed by numeric bytes |
| `0x801FAE0C` | `0x8005B2A0` | `lfs`, 0.7 |
| `0x801FAF74` | `0x8005D238`, `0x8005D2A4` | `lfs`, 0.7 followed by another numeric literal |

See [string candidates](artifacts/string-candidates.json) and
[referenced binary values](artifacts/referenced-data.json). This negative result
is limited to the symbolic and one-level survey; dynamically computed resource
names remain unexamined. Numerical constants do support responsibilities: action
18 uses pi/2, pi, vertical velocity **12**, speed **8**, acceleration **1.4** and
floor offset **20**; the exact distance predicate uses **32400 = 180²** and pi/2;
selector 12's countdown recovery uses floor offset **40**; selector 15 action 2
uses speed threshold **5**. These are observed code operands, not asset names.

**0D tail: observations.** The preceding update **0x8004D714** consumes major
array **0x80217118** at **0x8004D814**. Its action dispatcher **0x8004EB24**
consumes **0x80217138** at **0x8004EB94**. The scoped first body **0x8004F998**
(2,320 bytes) is action **7**, at **0x80217154**. This supplies direct continuity
with the existing earlier 0D front; it is not a new controller at the supplied
start. Other scoped action slots 8..13 reach `0x800502A8`, `0x800505D4`,
`0x80050788`, empty `0x800508F4`, `0x8005095C` and empty `0x80050B58`.

The large first action runs stages **0..8** with frame-scaled facing/easing,
contact templates **0x8021742C/0x80217544/0x8021757C**, animation and repeated-hit
counters. It calls earlier paired-effect helper **0x8004DFE0** at
`0x8004FA7C/0x8004FCFC/0x8004FF98`, earlier transition wrapper **0x8004D6F4** at
`0x8004FFC0/0x8004FFD4/0x800501B4`, and earlier projectile/actor helper
**0x8004E598** at `0x800501F8/0x80050234`. The physical range is therefore a
continuing controller tail with preserved external dependencies.

Two local dispatchers consume **0x8021717C** (eight entries) at **0x80050B80**
and **0x8021719C** (ten entries) at **0x80050BB8**. They route shared reactions
`0x80050BCC/0x80050D78`, the external common response **0x8001887C** in slot 7
of the latter, and local reactions **0x80051100/0x80051270** in slots 8/9.
`0x80051100` combines descriptor registration, animation, easing and two radian
wrap loops with frame-scaled retreat; its ordinary-C candidate is retained as
an incomplete 368-byte experiment, not as exact evidence. **0x80051270** fully
matches 248 bytes, covering frame timers, context input rearm, a halfword toggle,
five-unit alternating Z shake and state restoration.

Terminal handler **0x80051368** (1,304 bytes) clears participation flags, runs six
cases using model bones **1/3/8/11/15/18**, creates ESP **0x3BD..0x3C0** with
randomized velocity/scale/fade, then advances timed phases and removal flags.
The final helper **0x800518BC** produces a four-way +0x9B4 mode from +0x9DC and
+0x9D4 for kind 0D; all 116 bytes also match. Its preceding-family callers at
**0x8004DBB4** and **0x8004EC04** prove the dependency despite its tail placement.
Small helper **0x80051888** calls earlier **0x8004DE90** and clears +0x9BE; its
observed caller **0x800C0994** is outside this controller.

**0D interpretation/disposition.** Keep all 19 functions as the reconstructed
0D tail; recommend C-lane review using the full 248-byte reaction, with the small
mode predicate only as support. Recover complete contact/model/paired-effect and
projectile interfaces and identify assets before finer naming. Preserve the
existing front's source, symbols and history and all shared helper calls.

**0E/52: observations.** Two registry slots, **0x8021D038** and **0x8021D258**,
share update **0x80051930** and empty response **0x80051988**. The update's fixed
major array **0x80217720** is consumed at **0x8005195C**; afterward a signed
+0x7A8 removal gate calls cleanup **0x800A402C**. All **88 bytes** match ordinary
C exactly. This is a dispatch-plus-removal routine, not an empty stub or a pure
forwarding thunk. Initializer **0x8005198C** clears flags and selects state (1,0).
Major state 3 **0x80051CC8** sets the removal bit; the other small major callbacks
are empty.

The substantial action **0x800519CC** (760 bytes) loads parent **+0x250** at
**0x800519E8**. With a non-null parent, it grows scales **+0x78/+0x7C/+0x80**,
updates/wraps rotation **+0x74**, branches on parent selector/state and context
input masks, and issues audio changes through **0x80129E1C**. Stage 1 shrinks or
clears scales and can rearm when parent selector 09 returns. Missing parent or
parent major 3 sets actor removal at **0x80051CA0..0x80051CA8**.

**0E/52 interpretation/disposition.** These nine functions are a coherent,
directly registered, procedural linked-actor controller. The paired selector
values are observed aliases; “parent-linked” is reconstructed from operations.
Recommend C-lane review with the exact update plus the whole large sibling's
language/layout evidence. Resolve parent lifetime/type, scale/rotation meanings,
input bits and asset identity during matching. No original filename is claimed.

**Common actions 17..19 and 38: observations.** The actual common-action consumer
**0x8000D55C** indexes action **+0x91** into **0x8021405C** and invokes it at
**0x8000D700**. Its words at **0x802140A0/A4/A8/F4** identify decimal actions
**17/18/19/38** as **0x80051CE4/0x800526C4/0x800528A8/0x80052DE0**.
The logical table crosses several original data labels; this is not a proposed
data split or proof of an original C array declaration's complete extent.

**0x80051CE4** (2,528 bytes) has five +0x92 stages, randomized pattern-byte table
**0x801FA5C0**, animation selection, target-relative heading, timed ESP **0x119**
at **0x800520D0**, and contact windows **0x80214860** through
**0x80052320/0x80052370**. Its kind-0x81 branches alter contact scale; failed hit
handling copies **0x38-byte** records from **0x80214318** before registration at
**0x80052490**. Multiple counters and flags choose recovery/follow-up actions.
The complete **484-byte 0x800526C4** probe preserves stage fallthrough, animation
parameters, heading clamp, motion flags, movement/gravity and floor transitions.
**0x800528A8** (956 bytes) runs nine stages of airborne animation/acceleration,
contact registration **0x80214510 at 0x80052BB0**, and ground-state recovery.

**0x80052DE0** (896 bytes) runs twelve animation/subtype/flag stages. It allocates
attached ESP **0x128** at **0x80052F5C**, constructs orientation/matrix and vector
arguments, and calls local helper **0x80052C64 at 0x8005302C**. That 380-byte
helper transforms/scales two vectors, chooses spawn code **0x162013/0x162017**,
spawn arguments **0xBB/0xB0**, creates an actor at **0x80052D34**, stores the parent at
new actor **+0x7A4**, and derives orientation through **0x800E9124**. Its calls to
SDK vector services implement game projectile placement rather than an SDK unit.

**Common-action interpretation/disposition.** Keep these five related action and
projectile-support bodies together, separate from adjacent registry controllers.
Recommend C-lane review with the complete 484-byte action. Recover the contact
record and projectile/spawn ABI, subtype semantics and assets. Do not rename the
block selector 0F or infer contiguous action indices across the whole unit.

**Controllers 10..13 plus 1F: observations.** Four independently registered
families fit one deliberately coarse 72-function block. Each has static major,
action and response arrays and direct actor/effect operations. The per-family
boundaries below are observed family starts, **not additional proposed splits**.

| Family | Physical range | Functions / bytes | Major dispatch | Supporting exact probe |
|---|---|---:|---|---|
| 10 / 1F | `0x80053160..0x800563E4` | 24 / 12,932 | `0x8021773C` at `0x80053268` | `0x80056378`, 108 bytes |
| 11 | `0x800563E4..0x800577CC` | 15 / 5,096 | `0x802178B8` at `0x800564F8` | `0x800574E8`, 108 bytes |
| 12 | `0x800577CC..0x80058990` | 16 / 4,548 | `0x802179A0` at `0x80057874` | `0x800585F4`, 168 bytes |
| 13 | `0x80058990..0x80059ED8` | 17 / 5,448 | `0x80217AB0` at `0x80058AA0` | `0x80059CA4`, 96 bytes |

10/1F uses action array **0x80217758** (eight entries), response array
**0x80217778** (seven) and terminal array **0x80217794** (three). Large action
**0x80054B8C** (1,872 bytes) transforms target-relative position, configures
linked ESP **0x122/0x103**, interpolates to randomized offsets, then uses
trigonometric motion, timers and target state to choose terminal routing. Its
contact descriptor **0x80217848** is registered at **0x80055238**. Reactions
**0x800557E0/0x80055A00/0x80055C5C** call the exact 108-byte audio/attached-effect
helper **0x80056378**; terminal action **0x80056028** shares it. Effect id **0x105**
is stored at +0x834, and effect +0x98 is set to **2.5**.

11 has two normal actions in **0x802178D4** and seven responses in **0x802178DC**.
The 840-byte response **0x80056578** handles contact descriptor flags **0x40/0x10**,
frame-scaled timers, target-bone squared-distance checks, opacity/color clamps and
sine-driven scale oscillation. Response bodies **0x80056DE8/0x80057024/0x80057294**
share the separately checked **108-byte 0x800574E8** audio/attached-effect helper.
The same helper shape in two families is supporting codegen evidence, not proof
of shared original source ownership.

12 has five action entries in **0x802179BC**. Large action **0x80057A4C**
(1,020 bytes) measures distance to a target model bone, chooses a randomized or
aimed trajectory, integrates timed motion using transforms/acceleration and
chooses a follow-up after actor-count/range tests. It calls **0x800587D0**, a
five-state **opacity/flag** helper using +0xA2, +0x277 and +0xB0; it is not a
heading service. Other actions call effect helper **0x80058758**, which configures
attached ESP **0x240**. Exact **168-byte 0x800585F4** creates ESP **0x124**, runs
a 16-tick byte countdown and restores Y to floor+40 before state change.

13 uses four actions in **0x80217ACC** and seven responses in **0x80217ADC**.
Large action **0x800593B4** (1,072 bytes) reverses facing in stages, creates ESP
**0x242/0x22E**, modifies a model-bone offset, periodically calls **0x800067D0**,
removes the linked effect via **0x8019CAC0**, then restores flags and state.
Responses **0x8005983C/0x80059A80** use exact **96-byte 0x80059CA4** plus the
244-byte model/contact helper **0x80059D04**, whose copied descriptor is 0x38 bytes.

**Combined-controller interpretation/disposition.** Recommend one C-lane unit,
with a representative exact probe from **each of the four constituent families**.
The chosen primary 0x800585F4 is supported by the other three exact receipts and
substantial inspected bodies; a single easy effect helper is not the basis for
all 72 functions. Their shared direct layouts and service interfaces justify a
coarse controller grouping, while original file ownership and assets do not
justify four claimed historical files. Further splitting at the three internal
registered starts is a possible future responsibility refinement, not required
for admission. Recover full contact/effect/actor-spawn types, audio return/handle
interfaces and model-bone declarations before lifting larger functions.

**Common actions 31..37 and support: observations.** Common table
**0x8021405C** entries **31/32/33/34/36/37**, at
**0x802140D8/DC/E0/E4/EC/F0**, identify callbacks
**0x8005B8BC/0x8005BA48/0x8005C608/0x8005CD2C/0x8005D0CC/0x8005D0D0**.
Entry **35 at 0x802140E8 is 0x800800A8**, outside this scope. This is a common
combat/motion block, not a selector-14 controller.

The earlier local functions **0x80059ED8..0x8005B2CC** are the nine substage
callbacks of action 31, through fixed table **0x80217BE0** consumed at
**0x8005BA14**. Their physical position before the dispatcher is explained by
that table, not by association with preceding selector 13. The dispatcher
computes absolute target Z separation in **f1** and a height gate in **r4** at
**0x8005B998..0x8005B9E4**. Subhandlers preserve these arguments: for example,
**0x8005A2B0** saves f1 and **0x8005A2B8** saves r4 in `0x8005A27C`; likewise
**0x8005A694/0x8005A69C** in `0x8005A660`. Recover a compatible
`(actor, int height_gate, float separation)` table interface; do not declare every
callback as `(actor)` merely because some entries ignore additional arguments.
Secondary stages often use **+0x93**, while the dispatcher uses **+0x92**.
Terrain/target decision helper **0x8005B5F8** selects transitions from floor,
ceiling/platform and directional counter conditions.

Large common action **0x8005BA48** (3,008 bytes) runs nine stages, sets animations,
passes earlier bone-effect callback **0x80012E44 at 0x8005BBD4**, manages a linked
effect at +0xFE0, spawns actors under context gates at **0x8005C0E0**, and runs
contact window **0x80217C40** through **0x8005C4C0/0x8005C4FC**. It registers
contact descriptors **0x80217D28/0x80217E40** at
**0x8005C514/0x8005C524**, with recovery/flag transitions afterward.
Large **0x8005C608** (1,828 bytes) has six stages and uses contact-table stride
**0x38** at **0x8005CA7C/0x8005CA94**. It calls exact predicate **0x8005D4C4 at
0x8005C7E4**, registers contact windows, handles hit results and changes follow-up
animations/states. Later bodies 0x8005CD2C/0x8005D0D0 remain ordinary actor
motion/effect handlers; 0x8005D0CC is the empty common-action-36 callback.

Primary **0x8005D4C4** matches all **160 bytes**: three-dimensional squared
distance from original helper **0x800E90A4**, threshold **32400**, context input
mask **0x40000000**, opposite-facing tests at pi/2, integer return. Supporting
**0x8005D564** matches **144 bytes** of two-argument mode/flag selection. The
latter has six observed direct callers in earlier common-action units, including
**0x8000D160**, **0x80018D18** and **0x80040520**; it is shared support, not a
newly local private helper. The trivial-setter concern is avoided by using the
full distance/input/facing predicate as the primary probe.

The final **0x8005D5F4** (388 bytes) is a five-actor spawn helper with loop indices
**0..4**, parameterized positions and actor state initialization. Its only observed
direct caller is **0x8009696C** in `0x8009681C`, outside this scope. There is no
observed direct call from the local common actions. Its placement in this coarse
unit is a **support-region grouping**, not proof that it belonged to the same
original common-action file. The `_support` suffix records that limit.

**Common-action/support interpretation/disposition.** Recommend the 19 procedural
C-compatible bodies together. Splitting out a single shared spawn helper would
add ownership speculation without a source boundary; cutting at the following
registered selector-15 update is the stronger coarse boundary. Specific next
work is to recover the mixed-register substage ABI, contact record types/strides,
terrain fields, complete spawn arguments and assets. Keep action 35 external and
preserve earlier common-action and later-stage helper callers.

**Selector-15 front: observations.** Registry pair **0x8021D070** selects
update **0x8005D778** and response **0x8005D8F8**. The update uses major array
**0x80217E80 at 0x8005D878**. The seven-word normal action symbol
**0x80217E9C** is indexed at **0x8005DBE4**; terminal dispatcher **0x8005FBE4**
uses the adjacent two-word **0x80217EB8 at 0x8005FC08**. Together these are nine
consecutive callable words, explaining the neighboring report's nine-entry
logical view, but this session does not claim normal actions 7/8 are reachable
or that they were one original array. Direct consumers identify the separate
seven-action and two-terminal bases; retain the ambiguity rather than inferring
bounds from pointer adjacency alone.

Exact primary **0x8005E190** (220 bytes), normal action 2, has stage fallthrough,
animation `(0,0,0x11,6)`, vertical +0x7BC integration, frame-scaled horizontal
movement through +0x7C0, speed decrement, threshold **5** and pitch/state reset.
Large action **0x8005EC40** (2,204 bytes) transforms position relative to the
shared target, uses model-attached effects, interpolated and trigonometric
movement and terminal-state decisions, then settles/wraps pitch at
**0x8005F37C..0x8005F4BC**. **0x8005F4DC** (1,796 bytes) has five stages of
randomized launch/trajectory with vector normalization/cross-product/math calls,
orientation wrapping and recovery gates. Response **0x8005D8F8** gates on
contact, subtype and flags, clamps color bytes and drives scale oscillation;
it is not an SDK/vector implementation.

Terminal **0x8005FCF0** (920 bytes) performs launched motion, transform/effect
work and state routing. Its call **0x8005FD8C** reaches excluded helper
**0x80060094** (96 bytes), which ensures attached ESP 0x105 and assigns +0x98=2.5.
That helper is immediately followed by separately registered selector-16 update
**0x800600F4**. This independently confirms the neighboring report's
selector-15 support tail beyond the supplied end.

**Selector-15 interpretation/disposition.** Recommend the 18 scoped functions as
an explicitly partial front. Preserve the external effect-helper dependency and
the next report's existing disposition; this plan does not extend past 0x80060094.
Recover the matrix/vector, contact, audio and spawn interfaces and identify
assets before action or character naming. Do not claim an original source-file
endpoint at the supplied boundary.

**Boundary decisions.** Every boundary is a function start; ends are exclusive.
No function is bisected. The following immediate neighbors and dispatch roots
support each cut. The full [boundary record](artifacts/boundaries.json) includes
original owners and extents.

| Boundary | Left/right evidence and interpretation |
|---|---|
| `0x8004F998`, supplied start | Earlier action `0x8004F710` ends here; next function is action 7 in the same 0D table. Forced scope cut within a continuing family; `_tail` records it. |
| `0x80051930` | Final 0D mode predicate `0x800518BC` ends here and has earlier 0D callers; independently registered 0E/52 update begins here. Keep both 0D helpers in the tail. |
| `0x80051CE4` | Empty 0E/52 major callback `0x80051CE0` ends here; common-action-17 callback begins, referenced by a different global consumer/table. |
| `0x80053160` | Common action 38 `0x80052DE0` ends here; independently registered 10/1F update begins. Keep its directly called vector/projectile helper `0x80052C64` with action 38. |
| `0x80059ED8` | Empty selector-13 major callback `0x80059ED4` ends here; next function is substage 0 of common action 31, through `0x80217BE0` consumed much later at `0x8005BA14`. Table graph defeats a misleading physical assignment to selector 13. |
| `0x8005D778` | Shared five-actor helper `0x8005D5F4` ends here; independently registered selector-15 update begins. The helper's original file ownership is unresolved inside the neutral support grouping. |
| `0x80060094`, supplied end | Final empty selector-15 major callback `0x80060090` ends here. The next body remains selector-15 support and is directly called from `0x8005FD8C`; actual selector-16 update starts later at `0x800600F4`. `_front` records this scope limit. |

There are **zero observed direct call edges between the six proposed segments**.
[Incoming calls](artifacts/callers.json), [shared symbol xrefs](artifacts/shared-data-xrefs.json)
and [159 data function-pointer xrefs](artifacts/function-pointer-xrefs.json)
retain outer-boundary dependencies. This absence of cross-segment direct calls
supports the coarse division; shared services, registry pairs and indirect table
reuse still connect the wider actor system. It does not establish separate
historical translation units.

A single whole actor blob would conceal two different dispatch roots and useful
controller boundaries. Conversely, separate files for every attack, response,
effect helper or the final shared spawner would overstate ownership. Four
internal registry families are deliberately grouped in the 72-function block,
with per-family evidence retained, to avoid unnecessary fine splits. Reuniting
0D/15 portions with their neighbors would require a separately scoped migration
that preserves existing source and task history.

**Data ownership.** Propose only `.text` ownership. Existing `.rodata
[0x801FA40C,0x801FB1C4)` stays with `unknown/pre_main_02_1`. The common action,
controller, contact and registry tables remain in `main_data`'s existing `.data`
range; target actor/context storage remains in its `.bss/.sbss` ownership. No
`.data`, `.rodata`, `.sdata`, `.bss` or `.sbss` ranges are added to the fragment.
Shared literals and logical arrays crossing coarse data labels are evidence for
references, not permission to reassign data. The journal's existing cross-owner
literal resolution is relevant after text ownership changes; application must
still pass fresh checks.

**Compiler probes and ABI limits.** All primary probes exceed 32 bytes, use
ordinary standalone C with explicit partial layouts and run through
`python3 tools/decomp_function.py try unknown/pre_main_02_1 <function>`.
No `init`, promotion, altered flags, inline assembly, volatile forcing, operand
masking or expected-byte substitution was used. Expected linked instructions,
relocated actual bytes, sizes and SHA256 agree in each exact receipt.

| Function | Bytes | Role in admission |
|---|---:|---|
| `fn_80051270` | 248 | primary 0D tail; complete timer/input/shake reaction |
| `fn_800518BC` | 116 | supporting four-way 0D mode predicate |
| `fn_80051930` | 88 | primary 0E/52 static dispatch and cleanup gate |
| `fn_800526C4` | 484 | primary common 17..19/38; complete staged motion action |
| `fn_80056378` | 108 | supporting 10/1F audio/attached-effect control |
| `fn_800574E8` | 108 | supporting 11 audio/attached-effect control |
| `fn_800585F4` | 168 | primary combined controllers; selector-12 staged recovery |
| `fn_80059CA4` | 96 | supporting 13 attached-effect control |
| `fn_8005D4C4` | 160 | primary common 31..37/support; distance/input/facing predicate |
| `fn_8005D564` | 144 | supplemental shared orientation/flag-mode setter |
| `fn_8005E190` | 220 | primary 15 front; complete staged frame-scaled movement |
| **Total** | **1,940** | **11 exact probes** |

The probes' partial `Actor` layouts cover only the fields needed; they do not
recover the full 0x1270 record, complete enums or lifetime/alias rules. Do not use
their shortened struct size for actor arrays. Original ABI callees were inspected:
**0x800C503C** takes four integer/pointer registers and returns an effect pointer;
**0x800E348C** is the existing integer-returning animation setup;
**0x800E36CC** returns an integer animation result; **0x800FE808** takes actor plus
two floats; **0x800E90A4** returns squared vector distance in f1;
**0x800E93E8/0x800E9408** preserve the three-float easing ABI already in the
journal. **0x800DD9A0** returns a contact pointer, not void. Ignored returns do
not prove a historical source return type. Headers were audited for these
register classes and appropriate used/known returns before the eleven final
fresh successful checks. Full shared declarations must compose during eventual
source lifting and promotion.

Two [incomplete probes](incomplete-probes/) are deliberately excluded:
`0x800508F8` produced 104 bytes against 100 in its last check, and
`0x80051100` produced 368 bytes with 31 differing bytes. Subsequent declaration
annotation was not rechecked for those two unused candidates; archived receipts
explicitly mark that distinction. They are matching/source-scheduling work,
not evidence for switching compilers or claiming exactness. The initial
`0x800526C4` ternary spelling differed, while ordinary branch spelling matched.
The first distance probe used an incorrect **40000** literal and correctly failed
the unique-literal mapper; reading original **0x801FAF90 = 32400** corrected it.
All 28 attempt summaries are retained; only the eleven final exact results are
admission evidence. No rare new reusable finding warranted a journal append.

**Validation and reproducibility.** Run the supplied analysis generators from
this workspace. They read original inputs and write only this session's local
artifacts. `analyze.py` is the expensive whole-assembly inventory pass; the others
use its saved inventory. `validate.py` performs the real read-only
`harness.regions.validate_plan` check, checks every function/byte and verifies
saved probe input hashes/receipts without applying anything.

```sh
python3 research/regions/unknown_pre_main_02_1-27575192/analyze.py
python3 research/regions/unknown_pre_main_02_1-27575192/survey.py
python3 research/regions/unknown_pre_main_02_1-27575192/decision.py
python3 research/regions/unknown_pre_main_02_1-27575192/evidence.py
python3 research/regions/unknown_pre_main_02_1-27575192/map_functions.py
python3 research/regions/unknown_pre_main_02_1-27575192/archive_probes.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_02_1-27575192/validate.py
python3 tools/decomp_function.py try unknown/pre_main_02_1 fn_800526C4
```

For an independent probe recheck, use the current files at
`scratch/unknown/pre_main_02_1/<function>.c/.h/.notes.md`; identical durable copies
are under `probes/<function>/`. Failed experiments remain separate. No shared
Ninja graph or full DOL build was run; those were prohibited in this session.
Coverage, plan validation, exact-receipt hashes, unique names and text-only
fragment agreement are checked in [coverage.json](coverage.json).

**Factory admission plan and remaining work.** The independent reviewer should
check the six boundaries, neutral names, complete function map, ordinary C
language reasoning, each group's primary exact probe and supporting larger-body
and ABI evidence. The 72-function group also has a separate exact representative
from each constituent family. The harness independently recompiles the primary
probes using the unchanged original unit/pinned compiler before admission.
No C++/SDK/runtime/middleware adapter or compiler change is proposed.

After approval and idle canonical claims, the harness may apply only these six
text ownership ranges, retaining every existing data owner, function identity,
replacement, earlier source and task history. It must check exact function
coverage, create supported INCLUDE_ASM scaffolds without overwriting existing C,
verify existing and changed full native DOL comparisons and the original checksum,
then sync approved factory inventory. These are required application gates, not
checks this research claims to have performed.

Normal matching should start from the preserved exact probes and observed
per-family interfaces, then recover complete actor/contact/model/effect/audio and
spawn declarations. Specific unresolved work is recorded with every group above:
parent lifetime in 0E/52, common-action mixed-register ABI, contact descriptor
sizes, the shared spawner's original ownership, assets, and the 0D/15 continuation
boundaries. None is resolved by renaming fields or moving data. The research
recommends **all 142 functions for supported game C review**, with eleven exact
C examples; it does not claim 142 completed replacements.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 142,
  "new_units": [
    "game/actor_controller_0d_tail",
    "game/actor_controller_0e_52",
    "game/actor_common_actions_17_19_38",
    "game/actor_controllers_10_13_and_1f",
    "game/actor_common_actions_31_37_support",
    "game/actor_controller_15_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_02_1-27575192/report.md",
  "usage": {
    "input_tokens": 8468835,
    "cached_input_tokens": 8227840,
    "cache_write_input_tokens": 0,
    "output_tokens": 52578,
    "reasoning_output_tokens": 15567
  }
}
