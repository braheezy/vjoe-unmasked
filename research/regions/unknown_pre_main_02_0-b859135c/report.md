# Actor actions and controllers in unknown/pre_main_02_0

Session `b859135c`, 2026-10-17 UTC. Standalone identification and factory
preparation using `.agents/skills/identify-decomp-region/SKILL.md`.
**Proposed only; no splits, symbols, source, compiler decisions or queue changed.**

The requested `.text [0x80040494, 0x8004F998)` contains **101 functions /
62,724 bytes (0xF504)** of procedural actor action/controller code. Five coarse
responsibilities cover it exactly. Seven ordinary-C probes reproduce **1,676
bytes**, including the complete 836-byte common action. Each segment has a
nontrivial exact probe under **ProDG 3.9.3 `-c -O3`** and supporting inspection
of its larger functions. All five are recommended for independent game C lane
review. `factory_ready: true` means this evidenced recommendation, not approval,
integration, historical compiler identification, or an applied split.

Every proposed unit name and function responsibility is **reconstructed**. No
original filename, character name or source path was recovered here. Registry
selectors and action indices below are observed binary values; they are not
historical asset names. The numbered unknown container is not a source file.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Confidence |
|---|---|---|---:|---:|---|---|
| `game/actor_common_actions_14_16` | `0x80040494` | `0x8004147C` | 3 | 4,072 | `fn_8004093C`, 836 bytes | medium |
| `game/actor_controller_09` | `0x8004147C` | `0x800457B0` | 22 | 17,204 | `fn_80043FB4`, 104 bytes | medium |
| `game/actor_controller_0b` | `0x800457B0` | `0x8004C8B8` | 42 | 28,936 | `fn_80047AD0`, 196 bytes | medium |
| `game/actor_variant_actions` | `0x8004C8B8` | `0x8004D6F4` | 15 | 3,644 | `fn_8004CA10`, 108 bytes | medium |
| `game/actor_controller_0d_front` | `0x8004D6F4` | `0x8004F998` | 19 | 8,868 | `fn_8004EB24`, 176 bytes | medium |

There is no unidentified text remainder at this coarse responsibility level.
The alternate block's registry association and reachability remain unresolved
**inside its neutral name**. That uncertainty does not erase its observed actor
operations or exact C codegen. Original ownership and actor identities remain
unproved for every group.

## Inputs, previous research and reproducibility

Read `AGENTS.md`, `research.md`, the skill, current splits/symbols/config/compiler
settings, and the latest canonical journal with
`python3 tools/decomp_journal.py show`. Prior actor investigations
[`unknown_pre_main_00_1-475c6856`](../unknown_pre_main_00_1-475c6856/report.md),
[`unknown_pre_main_00_0-e80021a7`](../unknown_pre_main_00_0-e80021a7/report.md)
and [`unknown_pre_main_06-92a803b8`](../unknown_pre_main_06-92a803b8/report.md)
provided registry/layout context and reusable analysis methods. The first report
already noted `0x80043FB4` as a common-action reuse consumer. This session
independently read the relevant original consumers, tables and scoped functions.
No earlier detailed report for this exact container was found.

Primary sources are original assembly
`build/GVJE08/asm/unknown/pre_main_02_0.s`, its split ELF object, the authoritative
symbol map and `out/P-GVJE/sys/main.dol`. DOL SHA1 is
`d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Neighbor/callee assembly comes from
the same generated original inventory. No Ghidra program or external source
identification was used.

[`analyze.py`](analyze.py) maps every function, checks contiguous coverage and
compares every original assembly instruction byte to the original linked DOL.
[`survey.py`](survey.py) and [`deep_survey.py`](deep_survey.py) decode registry,
static tables, literal/string candidates, indirect calls and neighboring bodies.
[`map_functions.py`](map_functions.py) produces the complete
[101-row function map](function-map.md). All function descriptions are explicitly
reconstructed. [`validate.py`](validate.py) validates proposal coverage/names,
original symbol extents and exact-probe receipts without applying the proposal.

Generated local artifacts, reproduced by those scripts:

- [Coverage/original-byte validation](artifacts/validation.json),
  [full inventory](artifacts/inventory.json),
  [assembly](artifacts/region.s),
  [annotated function map](artifacts/annotated-function-map.json).
- [All logical tables](artifacts/all-tables.json),
  [256 registry pairs](artifacts/actor-registry.json),
  [12 indirect-call witnesses](artifacts/indirect-calls.json),
  [data function-pointer xrefs](artifacts/function-pointer-xrefs.json).
- [Direct call graph](artifacts/call-graph.json),
  [callers](artifacts/callers.json),
  [calls across ownership boundaries](artifacts/cross-boundary-calls.json),
  [shared data references](artifacts/shared-data-xrefs.json).
- [Referenced bytes/constants](artifacts/referenced-data.json),
  [string candidates](artifacts/string-candidates.json),
  [large-handler survey](artifacts/large-handler-survey.txt),
  [neighbor/ABI/registry assembly](artifacts/related.s).

Generated artifacts are local output. Preserve the report, proposal, split
fragment, generators, function map, probe C/headers/notes and compact receipts;
do not treat the generated tables/disassembly or compiler objects as source.

## Observed actor interface and language evidence

The engine consumer `fn_8009F5E4` reads actor byte **+0x9A** at `0x8009F5FC`,
scales it by eight at `0x8009F60C`, and invokes the first callback of registry
**0x8021CFC8** at `0x8009F618`. The original loops in `fn_8009F984` and
`fn_8009FB28` invoke the paired callbacks around actor/model/contact work;
`fn_8009F984` uses **0x1270-byte actor stride**. “Update” and “contact/response”
are operational interpretations, supported by these callers and response bodies.

| Selector | Registry pair | Update | Response |
|---|---|---|---|
| 0x09 | 0x8021D010 | 0x8004147C | 0x800416D0 |
| 0x0B | 0x8021D020 | 0x800457B0 | 0x80045A84 |
| 0x0D | 0x8021D030 | 0x8004D714 | 0x8004DB70 |

Major/action/substage/variant bytes are **+0x90/+0x91/+0x92/+0x93**.
`fn_800FE8C0` writes major/action and clears the other two bytes at
`0x800FE8C4..0x800FE8D0`; `fn_800FE8D8` writes all four. Actor **kind +0x94**,
**subtype +0x95** and registry **selector +0x9A** remain distinct. A kind comparison
to 0x0C does not establish that a nearby table is the selector 0C controller.

Repeated direct fields include position +0x60/+0x64/+0x68, heading +0x70, model
+0x84, flags +0x8C/+0x17C/+0x7A8, contact block +0x5E8 and signed health
+0xFAC. The context pointer is `lbl_803381B0`; context +0x52484 supplies a frame
factor in large staged handlers. `lbl_802C6280` is the repeatedly consulted
player/target-like actor record. “Player” is an interpretation of interactions
and prior code context, not a recovered symbol name.

All **12** scoped indirect calls load from fixed global arrays, indexed by actor
state bytes. Their instruction witnesses and table entries are preserved. None
of these calls obtains a vtable through the object. The larger bodies use the
same direct layouts, ordinary branches/switches, frame-scaled arithmetic and
shared animation/contact/effect/spawn/audio services as the exact probes.
No constructor/destructor, RTTI/exception machinery, SDK banner or runtime
primitive implementation was observed in the scoped bodies. Calls into math,
vector and library services do not make their gameplay callers library units.

**Inference:** these groups are compatible with the procedural game C lane.
This is supported by exact ordinary C codegen and many bodies, rather than one
stub or the absence of a C++ name. It does not prove historical source language
or distinguish ProDG 3.9.3 from every other historical release. No flags/profile
or compiler pin was changed; no C++/SDK/runtime adapter is requested here.

## Common actions 14..16

**Observations.** Logical common action array **0x8021405C** contains scoped
entries **14, 15, 16 (decimal)** at **0x80214094/98/9C**. Its actual consumer
`fn_8000D55C` indexes by action +0x91 and calls it at **0x8000D700**. The
logical 49-entry array crosses several original data labels and text containers;
that logical extent does not redefine any data owner. Preceding `0x8003FF48`
is action 13, while later action 17 is `0x80051CE4`, outside this scope.

- `fn_80040494` (1,192 bytes) switches +0x92 through stages 0..3, chooses
  kind 0x14 behavior at `0x80040508..0x80040540`, faces the target using
  `fn_800E9358` at `0x800405B8`, manages a contact window through
  `fn_800FE664/FE6DC` at `0x8004067C/0x800407D8`, and creates attached ESP
  0x124 at `0x80040874`. The callback passed at `0x80040710` is the common
  bone-effect helper `fn_80012E44` from the previously researched action tail.
- `fn_8004093C` (836 bytes) is a complete six-stage animation/movement/contact
  handler. Initial animation 0x26 is requested at `0x800409B8`; later stages
  select 0x17/0x18 at `0x80040AD4/0x80040B2C`. It updates vertical motion
  +0x7EC with the context factor, moves horizontally at `0x80040A9C` and
  `0x80040BE8`, registers template **0x80214510** at `0x80040BC4`, and checks
  floor/airborne/motion before transition `(1,1,3,0)` at `0x80040C64`.
  Its complete 836-byte ordinary C probe matches exactly.
- `fn_80040C80` (2,044 bytes) has stages 0..5, animation variants derived
  from +0x93, linked effect/actor state, scalar math-driven positions and
  attachment cleanup. Its final effect-id predicate and removal calls are at
  `0x80041408/0x80041418`, followed by a transition at `0x80041454`.
  The body completes at `0x80041478` immediately before selector 09's update.

**Interpretation/disposition.** Retain the three callbacks as one named common
action block, ready for C-lane review. Do not fold them into controller 07 merely
because that controller precedes them physically. Full common-action ownership
spans other containers. Next work: recover full actor/contact/audio declarations,
kind-specific behavior and assets before assigning attack/character names.

## Selector 09 controller

**Observations.** Its registry pair and major table establish the 22-function
family. The update handles frame-scaled gravity and floor/ceiling clamps, invokes
**0x80216B40** at **0x800415BC**, removes linked effects through an id predicate
at `0x80041628/0x80041658`, then registers contact templates **0x80216BC8** and
**0x80216B90**. The response callback `0x800416D0` interprets contact/health,
restores or selects states, and can return the actor to selector 0.

| Logical table | Index / call PC | Members |
|---|---|---|
| 0x80216B40, 7 entries | major +0x90 / 0x800415BC | init 0x80041B48; actions 0x80041E0C; responses 0x80043FB4; terminal 0x80044F0C; three small callbacks |
| 0x80216B5C, 4 entries | action +0x91 / 0x80041EC4 | 0x80041EE0, 0x800421B0, 0x80042E64, 0x80043928 |
| 0x80216B6C, 9 entries | action +0x91 / 0x80044008 | local reactions, with entries 3..6 reusing 0x80016FC0/0x80017588/0x80017C78/0x8001815C |

Representative large bodies are **0x800421B0** (3,252 bytes), **0x80042E64**
(2,756), **0x80043928** (1,676) and **0x80044F0C** (1,308).
`0x800421B0` combines staged target-relative movement, vector operations and
paired model-attached **ESP 0x823D** allocations at `0x800423DC/0x800425F8`,
storing them at actor +0xFEC/+0xFF0. It ticks animation and an interruption
helper at `0x80042860/0x80042868`, then changes actions at
`0x80042E14/0x80042E28`. `0x80042E64` has eight stages, actor spawning at
`0x80042F94`, orbital/dive/rise arithmetic, contact windows and recovery.
`0x80044F0C` runs six debris cases, model-bone queries, ESP allocation, sounds
and terminal/removal flags; its loop is visible at `0x80045338..0x80045340`.
These are substantial procedural gameplay handlers, not opaque library wrappers.

The exact **104-byte** `0x80043FB4` probe covers flag masking, opacity and static
response dispatch. The exact **128-byte** `0x80044E8C` probe independently covers
an audio-handle call, flag/count reset, a six-slot loop, pointer tests, effect
fade **0.95** at effect +0xC4 and nulling each link. Cleanup is called at
`0x80041E44`; its loop bound and slot base are at `0x80044ECC/0x80044ED8`.

**Interpretation/disposition.** One coherent selector 09 controller with shared
common responses; ready for C-lane review. Its final interruption helper
`0x80045684` is directly used by its actions and can switch back to selector 0;
that behavior does not make it a new source file. Next work: recover complete
actor/model/ESP layouts, audio handle types and callback declarations, then
identify assets. Character identity and historical filename remain unknown.

## Selector 0B controller

**Observations.** The registry pair is **0x800457B0/0x80045A84**. The update's
major dispatch at **0x8004598C** uses **0x80216CC8** and is surrounded by frame,
gravity/contact, bounds and removal behavior. Seven contact templates are passed
to the shared contact service at `0x800459F8..0x80045A58`.

| Logical table | Index / call PC | Members |
|---|---|---|
| 0x80216CC8, 7 entries | major +0x90 / 0x8004598C | init 0x80045EC4; actions 0x80046050; responses 0x8004912C; terminal 0x8004AA7C; three small callbacks |
| 0x80216CE4, 14 entries | action +0x91 / 0x80046098 | local action bodies; action 1 is nested dispatcher 0x8004B654 |
| 0x80216D1C, 8 entries | action +0x91 / 0x80049174 | first four reuse 0x800491D0; then 0x800496E4/0x80049D70/0x8004A1D0/0x8004A920 |
| 0x80217020, 8 entries | substage +0x92 / 0x8004B73C | 0x8004B770 through 0x8004C728 |

Large inspected bodies include **0x800462BC** (1,456 bytes), **0x80046D34**
(2,124), **0x80047580** (1,360), **0x800488C8** (1,584), **0x800496E4**
(1,676), **0x8004A1D0** (1,872), and nested action **0x8004BE84** (1,132).
`0x80046D34` switches through eleven +0x92 stages, records target state bytes
into a linked ESP at `0x800470D8..0x800470F4`, registers a contact descriptor at
`0x80047158/0x80047298`, and manages attached-effect fade/allocation at
`0x800472CC/0x80047430/0x80047484`. It then chooses follow-up actions.

The longer response bodies `0x800496E4/0x8004A1D0` each switch through stages
0..12, combine health/terrain checks, animation, ESP/actor creation and contact
callbacks to **0x8004AF6C** (passed at `0x800497DC/0x8004A2CC`). Nested dispatcher
`0x8004B654` routes the eight substage functions using a fixed global array;
`0x8004B3F0` provides target-height/environment decisions used across those
bodies. Thus the out-of-order action-1 implementation and support tail belong
with 0B despite lying after its terminal callbacks.

Exact probes cover **196 bytes** of `0x80047AD0` (animation 0x1F setup,
fallthrough to tick/end test, +0x830 clear and timer-dependent action 1/7), and
**128 bytes** of `0x8004B370` (audio cleanup and **32** effect links). The latter's
original bound is `li r0,0x20` at **0x8004B3B0**; it is not the six-slot 09
cleanup, even though the shapes are similar. Both clear actor flag **0x200**.

**Interpretation/disposition.** Keep all 42 functions together as the 0B
controller and nested action/support tail; ready for C-lane review. Next work:
recover contact/spawn callback ABI and complete linked-effect records. Preserve
the actual 32-slot cleanup extent and distinguish kind/subtype/selector fields.
Asset, character and historical file names remain unknown.

## Alternate actor action block

**Observations.** An apparent nine-entry major callback array starts at
**0x80217068**, inside the coarse original data symbol **lbl_80217040**. It
contains initializer **0x8004C8B8**, dispatcher **0x8004CA10**, response dispatcher
**0x8004D4A0**, terminal **0x8004D508**, three small callbacks, then earlier
**0x800355D8/0x80035744**. Its action/response subgraphs share many earlier actor
callbacks:

| Logical table | Observed consumer | Contents |
|---|---|---|
| 0x8021708C, 15 entries | 0x8004CA3C, action +0x91 | local actions 0/1/14; entries 2..13 point into earlier 0x80036EC0..0x8003C398 actor code |
| 0x802170C8, 5 entries | 0x8004CDC4, substage +0x92 | local 0x8004CDF4 twice, 0x8004CFD8, earlier 0x80037948/0x80037C24 |
| 0x802170DC, 9 entries | 0x8004D4F4, action +0x91 | earlier reaction bodies 0x80037E74..0x8003CD40 |

`0x8004C8B8` (344 bytes) uses the same contact templates **0x802162E0** and
**0x80216350** as earlier initializer `0x80033C84`; it writes health **1000**
except for subtype 0xF, configures model/flags and selects major state based on
subtype 0xE/0xF. `0x8004CA10` dispatches actions and updates signed health tiers
**<250 / <666**; all **108 bytes** match ordinary C exactly.

Other inspected bodies establish the procedural actor responsibility beyond
that dispatcher: `0x8004CA7C` (448 bytes) randomizes a waiting interval, faces
the target and calls decision helper **0x8004CC44** (324), which combines target
position/state, a floating RNG result and health tier. `0x8004D1B0` (752) has
four stages of randomized leap/trajectory, animation and shared movement through
**0x800369B4** at `0x8004D434`. `0x8004D508` (420) clears an earlier-controller
link, manages a timer and creates ESP 0x126 at `0x8004D62C` before removal.
Forwarding helper **0x8004D6D4** calls the shared actor-setup function
**0x800A42C4**, with external callers including `0x8003CDA4`, `0x80142050`
and `0x80142ED8`. Its full ABI needs those callers, not just its empty wrapper.

**Unresolved observations and hypotheses.** No confirmed code consumer of the
major array **0x80217068** was found in the symbolic references or the direct/
data-pointer surveys. A reference to the containing symbol **0x80217040** at
`0x800375D4/0x800375DC` uses its preceding command records; it is not evidence
of calling this array. Lack of a discovered consumer is not proof of dead code:
base-plus-offset addressing, alternate initialization or unrecognized table
ownership remain possible. Registry selector **0x0C** actually has the earlier
pair **0x8003330C/0x800337A0**, also used by selector 06. A 0C identity for this
block is therefore a hypothesis, not a recovered registry fact.

**Interpretation/disposition.** Use neutral `game/actor_variant_actions` for
these 15 C-compatible functions. The exact dispatcher, substantial actor bodies,
fixed-table calls, shared earlier callbacks/templates and compatible codegen
support C-lane review; registry reachability is a separate uncertainty. Next
identification work should trace constant/base-plus-offset and data references
to the major array, then inspect earlier 06/0C initialization and state routing.
Do not rename this unit `actor_controller_0c` or label it unused without that
proof. Audit the shared forwarding helper's complete signature before lifting it.

## Selector 0D front

**Observations.** The registry pair **0x8004D714/0x8004DB70** dispatches major
states from the eight-entry array **0x80217118** at **0x8004D814**. The segment
begins one function earlier at **0x8004D6F4**, a state-transition wrapper whose
observed callers all belong to this 0D family, including later functions beyond
the requested end. It is not used as compiler evidence.

The 1,116-byte update body registers many contact templates and updates model
bones 4/5 through paired matrix/vector-looking services at
`0x8004DA34..0x8004DA54` and `0x8004DB14..0x8004DB38`. The 800-byte response
reads contact block +0x5E8, health and stored state bytes, calls later helper
**0x800518BC** at `0x8004DBB4`, then restores or selects states. Its physical
position does not imply all dependencies are inside this scope.

Initializer **0x8004E9C8** uses descriptors **0x8021734C/0x80217384/0x802173BC**,
health/model/animation setup and paired attached effects through **0x8004DE90**.
Exact dispatcher **0x8004EB24** sets +0x2E8 to **800.0**, sets a countdown of
**50** and mode byte when range/timer gates allow, invokes the 14-entry action
array **0x80217138** at **0x8004EB94**, and updates signed health tiers
**<1000 / <2666**. All 176 bytes match ordinary C.

Representative actions and helpers include **0x8004E598** (1,072 bytes), which
selects three actor/projectile creation cases with transformed vectors;
**0x8004EBD4** (720) and **0x8004F084** (580), which combine animation, contact,
heading and target decisions; **0x8004F3F0** (800) and **0x8004F710** (648),
which configure timed contact windows, motion and linked actor interaction.
Shared visual helpers **0x8004DFE0** and **0x8004EEA4** also have callers before
this region; those shared uses are preserved, not mistaken for new ownership.

The excluded next function **0x8004F998** (2,320 bytes) is action **7**, at array
word **0x80217154**. It calls scoped helpers at `0x8004FA7C` (0x8004DFE0),
`0x8004FFC0` (0x8004D6F4), `0x800501F8/0x80050234` (0x8004E598). Its original
assembly shows continuing staged actor behavior. This is a front portion of a
continuing responsibility, not an original-file endpoint.

**Interpretation/disposition.** Ready for game C lane review as a 19-function
front. Next work: follow the remaining 0D major/action callbacks through the next
container, recover model/actor/projectile interfaces and audit shared visual
helper ABIs. Do not extend this proposal beyond the supplied scope.

## Boundary decisions and alternatives

All ends are exclusive and at actual function starts; no function is bisected.
The complete map and coverage receipt account for each byte exactly once.

| Boundary | Evidence and rejected interpretation |
|---|---|
| 0x80040494, supplied start | Common action 14 follows action 13 at 0x8003FF48. It is a scope cut within the common action family, not a recovered file start. |
| 0x8004147C | Common action 16 ends at 0x80041478; the registered 09 update starts here. The actions before it belong to the common global table. |
| 0x800457B0 | 09's interruption helper ends immediately before the independently registered 0B update. Keeping 09 helpers through 0x800457AC avoids a speculative helper-only split. |
| 0x8004C8B8 | 0B's final decision helper ends at 0x8004C8B4 and is called by 0B actions; a distinct initializer and earlier-controller-reusing alternate tables begin here. This does not establish selector 0C. |
| 0x8004D6F4 | The preceding 0x8004D6D4 wrapper has variant and external actor callers; 0x8004D6F4 has only observed 0D-family callers. Include the latter with the 0D update starting 32 bytes later at 0x8004D714. Cutting at the registered update would leave a family-specific helper in the alternate unit. |
| 0x8004F998, supplied end | Last scoped function 0x8004F710 ends here; next action 7 continues the same 0D table. The `_front` name records that limit. |

There are **zero observed direct call edges between the five proposed segments**
with this division. External common services, reused action tables and calls
across the original outer limits remain in the saved xrefs. This supports coarse
responsibility grouping but does not prove translation-unit boundaries.
A single actor blob would be safe but less useful; finer attack/effect files
would overstate original ownership and lack independent boundary evidence.

**Data is not split or reassigned.** Existing `.rodata`
`[0x801F96DC,0x801FA40C)` remains with `unknown/pre_main_02_0`; all `.data`,
`.sdata` and BSS ownership also stays unchanged. Literal and table clusters support
text identification, not a proposed data migration. Cross-container constants,
common contact templates, adjacent logical table labels and broadly shared actor
records make text/data ownership symmetry unjustified.

## Exact probes, verification and application plan

[`compiler-probes.json`](compiler-probes.json) records seven successful probes,
input/source hashes, original target hashes, compiler settings and experiment
paths. [`probe-attempts.json`](probe-attempts.json) preserves all 19 attempt
statuses, including rejected/differing candidates. Only exact current-source
receipts count as evidence. Each exact probe has C, header, notes and original
result receipt under [`probes/`](probes/).

| Function | Segment | Exact bytes | What the probe exercises |
|---|---|---:|---|
| fn_8004093C | common actions | 836 | six-stage handler, branches, calls, FP motion/literals, contact and transition |
| fn_80043FB4 | 09 | 104 | flag masks, byte store and static indirect call |
| fn_80044E8C | 09, supplemental | 128 | audio-handle call, six-link pointer loop, literal fade and nulling |
| fn_80047AD0 | 0B | 196 | staged animation setup/fallthrough, end test, timer branch and transitions |
| fn_8004B370 | 0B, supplemental | 128 | audio-handle call, 32-link pointer loop and far-address fade constant |
| fn_8004CA10 | variant | 108 | fixed action dispatch, signed health comparisons and tier stores |
| fn_8004EB24 | 0D front | 176 | float gates, mode/countdown stores, dispatch and signed health tiers |

Run any retained candidate from this workspace with:

```sh
python3 tools/decomp_function.py try unknown/pre_main_02_0 fn_8004093C
```

Substitute the other function names as needed. They are standalone scratch C and
headers under `scratch/unknown/pre_main_02_0/`; no `init` or absent source unit is
required. If reconstructing scratch after cleanup, copy the corresponding saved
C/header/notes from this report's `probes/<function>/` to those original-unit
paths first. The preserved receipts use the ordinary compiled-and-relocated
linked-instruction comparison, with no operand masking or inline assembly.

The complete common-action match required a source-shape adjustment to its
initial independent resets; all floating motion and later stages were already
close under the fixed compiler. No compiler switch was used. Supporting cleanup
`0x8004B370` first exposed a local-literal mapping limit: original rodata label
**0x801F9F74** spans 12 bytes. The retained source models that real constant
storage as `extern const float lbl_801F9F74[3]`, reads only element zero and
matches exactly, preserving its far-address relocation. This does not claim the
original declaration was a three-float array. The rejected 16-slot candidate and
small-data/global variants are not exact evidence. The final loop has 32 slots.

Partial probe structs preserve measured offsets and access widths; their field
names and unobserved signedness are not recovered full game types. In particular,
byte fields used only as zero/one flags do not establish historical signedness.
The animation request declaration follows the recovered `fn_800E348C` ABI
(integer result; actor plus unsigned index/frame/speed and integer flags), and
the animation/tick and state-change callees were inspected. Simple wrappers and
empty functions supply no compiler-family evidence. The shared 0x8004D6D4
wrapper still needs a full argument audit before normal matching.

Verification performed here: original DOL/assembly agreement for all 62,724
bytes; exact function/symbol/segment coverage; safe unique new names; current
probe C/header/notes hash agreement with successful receipts; exact compiler
and original target hash equality. **No Ninja/full build, tool download, source
promotion or canonical application was performed.** A new full native DOL result
is therefore not claimed. The harness owns independent probe reproduction,
review, text-only ownership application, INCLUDE_ASM generation, preservation of
existing data/tasks/history, full native DOL comparison and factory synchronization.

All five `factory_ready` recommendations depend on that independent review and
fresh harness probe checks. Normal matching still requires exact bytes for each
function. Research on full actor types, alternate-table reachability, source
ownership and assets continues under the specific per-segment next steps above;
none is represented as an already solved historical identity.

No journal entry was appended: the observations are useful local research, but
no new rare generally reusable finding was established beyond existing ABI,
literal-ownership and source-shape guidance.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 101,
  "new_units": [
    "game/actor_common_actions_14_16",
    "game/actor_controller_09",
    "game/actor_controller_0b",
    "game/actor_variant_actions",
    "game/actor_controller_0d_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_02_0-b859135c/report.md",
  "usage": {
    "input_tokens": 9123325,
    "cached_input_tokens": 8800512,
    "cache_write_input_tokens": 0,
    "output_tokens": 48280,
    "reasoning_output_tokens": 14039
  }
}
