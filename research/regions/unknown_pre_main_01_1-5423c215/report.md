# unknown/pre_main_01_1: actor controllers, wrapped geometry and common actions

Standalone identification and factory preparation, session `5423c215`, 2026-10-17.
**Proposed, not applied.** The supplied `.text [0x800300D4,0x80040494)` contains
**118 functions / 66,496 bytes (`0x103C0`)**. Recommend five coarse portions for
independent game-C factory-admission review. Nine current-source ordinary-C
probes reproduce **1,800 linked instruction bytes exactly** with the pinned
**ProDG 3.9.3 `-c -O3`**; every portion has its own nontrivial probe.

All names are **reconstructed responsibilities**, using observed registry
selectors. They are not recovered filenames, character names or stage numbers.
Confidence is **medium** for each combined name/boundary/language claim:
callback membership is direct evidence; historical source organization remains
unproved. No anonymous text remainder is needed at this coarse resolution:
every function has an observed registry/table/caller/helper-path witness.
That does not resolve every action's gameplay meaning or original source type.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Disposition |
|---|---|---|---:|---:|---|---|
| `game/actor_controller_05_tail` | `0x800300D4` | `0x80032CF8` | 25 | 11,300 | `fn_80031868`, 112 bytes | game C; ready for review |
| `game/wrapped_actor_geometry` | `0x80032CF8` | `0x8003330C` | 12 | 1,556 | `fn_80032F30`, 144 bytes | game C; ready for review |
| `game/actor_controller_06_0c_da` | `0x8003330C` | `0x8003D3CC` | 64 | 41,152 | `fn_80039050`, 276 bytes | game C; ready for review |
| `game/actor_controller_07_e9` | `0x8003D3CC` | `0x8003FCAC` | 15 | 10,464 | `fn_8003D574`, 240 bytes | game C; ready for review |
| `game/actor_common_actions_12_13` | `0x8003FCAC` | `0x80040494` | 2 | 2,024 | `fn_8003FCAC`, 668 bytes | game C; ready for review |

Application inputs: [proposal.json](proposal.json) and the text-only
[split fragment](proposal.splits.txt). `factory_ready` is a research recommendation
pending fresh harness reproduction and independent review, not an integrated C
replacement or completed factory admission.

## Inputs, previous research and reproducibility

Read `AGENTS.md`, `research.md`, the identification skill, current splits,
symbols, compiler configuration, and the latest canonical journal through
`python3 tools/decomp_journal.py show`. Relevant prior work:

- [Preceding 01_0](../unknown_pre_main_01_0-60293fb0/report.md): 05 front, actor
  interface and action-8 continuation at this start.
- [Following 02_0](../unknown_pre_main_02_0-b859135c/report.md): common actions
  14–16, later variant tables, and shared effect/motion helpers. Its unresolved
  major-table consumer remains unresolved here.
- [Earlier actor/common actions](../unknown_pre_main_00_1-475c6856/report.md):
  common-action and registry context.
- [Later A9](../unknown_pre_main_05_1-45ff391b/report.md): action-table reuse of
  scoped `0x80039A30`.

Those reports supplied leads, not local compiler proofs. Primary inputs are
`build/GVJE08/asm/unknown/pre_main_01_1.s`, its original split ELF object,
the original DOL and current authoritative maps. All scoped instruction bytes,
the cited tables and **58 neighboring/service bodies** were checked against the
DOL. SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. No Ghidra program,
external donor, internet identity or unverified decompiler names were used.
The numbered unknown container was treated as a convenient existing extent.

[analyze.py](analyze.py) maps all functions and checks every original byte. Its
global caller survey filters generated assembly by current split ownership;
stale outputs are not counted twice. It records **749 referenced addresses**,
**276 direct call sites** into scoped functions (including local calls), and
**162 candidate data words** whose values fall in scope. Some candidate words
are numeric values pointing into function interiors; only verified table/code
references are used as callback evidence.

[evidence.py](evidence.py) reproduces **18 table views**, registry aliases, all
**13 scoped indirect-call sites**, string/data xrefs, cross-boundary calls and
verified neighbors. [map_functions.py](map_functions.py) writes the
[complete 118-function map](function-map.md) and a membership witness for every
function. [archive_probes.py](archive_probes.py) freezes current exact inputs;
[validate.py](validate.py) checks the harness proposal schema, full coverage,
probe/input hashes, table words/consumers and text-only fragment without a build.

Compact evidence: [coverage.json](coverage.json),
[compiler-probes.json](compiler-probes.json), [probe-attempts.json](probe-attempts.json),
[function-map.md](function-map.md), and [saved probe inputs/receipts](probes/).
Generated local `artifacts/` include `inventory.json`, `region.s`, `functions.csv`,
`call-graph.json`, `callers.json`, `referenced-data.json`, `shared-data-xrefs.json`,
`function-pointer-xrefs.json`, `tables.json`, `registry.json`, `indirect-calls.json`,
`function-observations.json`, `cross-boundary-calls.json`, `membership.json`,
`ascii-prefix-xrefs.json` and `neighbor-receipts.json`. Keep their generators and
compact receipts; large generated inventories and compiler binaries are local output.

## Observations: actor interface and language/compiler evidence

The engine registry base is **0x8021CFC8**. Actor **selector +0x9A** indexes
update/contact pointer pairs: load, eight-byte scale and call appear at
**0x8009F5FC/0x8009F60C/0x8009F618**. The loop **0x8009F984** uses actor stride
**0x1270** and invokes members at **0x8009FA2C/0x8009FA44**. The contact pass
**0x8009FB28** calls the second member at **0x8009FB80**, then common processing
at **0x8009FB88**. These outside callers establish the interface.

| Selector(s) | Registry pair address(es) | Update | Contact/response |
|---|---|---|---|
| 05 | `0x8021CFF0` | `0x8002DDC0` | `0x8002E06C` |
| 06 / 0C / DA | `0x8021CFF8` / `0x8021D028` / `0x8021D698` | `0x8003330C` | `0x800337A0` |
| 07 / E9 | `0x8021D000` / `0x8021D710` | `0x8003D3CC` | `0x8003D574` |

**Kind +0x94**, **subtype +0x95** and **selector +0x9A** are distinct. The
initializer at **0x80033CC4..0x80033CD4** rewrites kind DA to 06, not the registry
selector. Helpers **0x800FE8C0/0x800FE8D8** write major/action bytes
**+0x90/+0x91** and reset or explicitly set **+0x92/+0x93**. Repeated layouts
include position +0x60/+0x64/+0x68, heading +0x70, animation frame +0xF4,
model +0x84, contact block/count +0x5E8/+0x6EA, health +0xFAC, flags
+0x8C/+0x17C/+0x7A8, context pointer **0x803381B0** and frame factor
**context+0x52484**. Geometry/common actions use player/target record **0x802C6280**.

Ten scoped indirect calls dispatch fixed global arrays indexed by state bytes.
The other three, **0x80036304/0x80036320/0x8003633C**, use a callback passed in
**r4**, saved as r30 by `fn_8003629C`. Both observed callers explicitly supply
**0x8003B2D8**, at **0x8003388C/0x80033890** and
**0x8003E0C0/0x8003E0C8**. This is an argument callback, not an object-vtable
load. No scoped reference/call pattern establishes constructors, RTTI, exception
machinery, SDK implementation or middleware identity. Their absence alone would
not identify a compiler: the substantial procedural actor bodies, game-specific
context dependencies, and multiple nontrivial ordinary-C exact probes provide
the positive evidence for compatibility with the pinned game C lane. This is
compatibility evidence, not unique identification of the historical compiler
release or proof that the original source could only have been C.

## Controller 05 tail

**Observed membership.** The preceding registered update consumes eight major
entries at **0x80215844**, call **0x8002DECC**. Its action dispatcher consumes
**0x80215864**, call **0x8002E500**. Action slots **8..13,15,16** point to
**0x800300D4/0x800302F8/0x8003049C/0x800305E8/0x80030830/0x80030AA0**;
the last function is reused for three slots. Slot **14**, **0x8004F3F0**, remains
an outside shared action with its current physical owner.

| Scoped view | Table / entries | Index / call PC |
|---|---|---|
| responses | `0x802158D0`, 9 | +0x91 / `0x80030FEC` |
| secondary responses | `0x802158F4`, 8 | +0x91 / `0x80031830` |

These reuse **0x80031000/0x800311A8**, earlier **0x8001887C**, and scoped
**0x80031534**. Terminal handler **0x80031700** clears flags, resets motion,
counts down with the frame factor and sets a removal-related high flag.

**Large handlers.** **0x80030AA0**, 1,212 bytes, has five substages, height gates,
animation/facing interpolation and repeated actor-pattern calls. Calls
**0x80030C4C/0x80030C5C**, **0x80030C80/0x80030C90/0x80030CA0** and
**0x80030CB4..0x80030CE4** select patterns 3/4/5 with differing counts. A second
phase repeats the patterns; **0x80030F04** invokes the gauge helper.

**0x80031A20**, 1,536 bytes, combines range/RNG/state decisions. Bits at +0x9B6
select **level 0..3**, with subdecision at +0x9C2; it chooses many 05 actions
through preceding wrapper **0x8002DDA0**. PCs **0x80031B0C/0x80031B14** load
**`level:%d\n` at 0x801F89EC** and **0x80031B1C** calls formatted output.
This identifies a logged local decision value, not game difficulty or a filename.

**0x800324C0**, 2,040 bytes, selects six actor-creation patterns, performs
model/vector transforms and initializes offsets, velocities, headings and links.
Creation calls include **0x800325A4/0x80032720/0x80032894/0x80032A20**;
transform calls include **0x800326C8/0x800326D8/0x8003283C/0x8003284C**.
Paired ESP **0x28D** setup at **0x800318D8** stores handles at +0xFE0/+0xFE4;
**0x80032060** builds bone-linked ESP **0x11C**, and **0x80032268** processes
32 links with transform/emission behavior. These helpers are connected to the
preceding 05 front through direct calls/static callback references; they are
kept with this tail rather than split into speculative effect files.

**Compiler/disposition.** Exact **112-byte 0x80031868** covers gauge subtraction,
clamping, thresholds **0/333.33334**, bit tests and a conditional helper call.
Exact **108-byte 0x80030F5C** independently covers a **32-slot +0x8B4** loop,
validation/removal and nulling. Together with the large actor handlers and
callback architecture, this supports game C admission. Next work: recover full
gauge/attachment/creation types and forwarding-helper ABIs; trace resources for
character identity. The tail is a physical continuation, not exclusive ownership
of every callback the controller can use.

## Shared wrapped actor geometry

**Observations.** Twelve routines share context **+0xC9C**, vectors and target
position. Each has an outside direct caller; **165 incoming direct call sites**
span earlier controller 04, 05, later actor units and engine helpers. They are
widely reused game-context services rather than exclusively 05 behavior.

- **0x80032EF8** loads the period at **0x80032F04**, forms half-period and
  subtracts/adds the period until the value lies in **[-half,+half]**. The whole
  **56-byte** loop matches C. The mathematical interpretation assumes the
  positive period expected by callers; no new edge-case validation is invented.
- **0x80033188** subtracts third components at **0x80033194..0x800331A8**,
  converts difference/period to integers, computes signed integer remainder at
  **0x800331D4..0x800331DC**, then wraps at **0x800331F8**. **0x80032CF8**
  supplies actor and player positions at +0x60.
- **0x80032D24/0x8003320C** combine vector subtraction, corrected third component
  and magnitude service **0x801C8D08**. **0x80032FC0** writes the three differences
  with that same special third-coordinate treatment.
- **0x80032E28** selects heading 0/pi from wrapped difference sign.
  **0x80032E68** wraps both positions before a two-vector heading call.
  **0x8003307C** derives an inclination-style value using a normalized wrapped
  Y/Z direction, dot product and scalar angle service. The exact coordinate
  convention and original math identifiers remain hypotheses.
- **0x800332C4** ends the block with vector scale/add services. Its floating scale
  argument arrives in f1 from the caller: **0x801C8CA8** multiplies by f1,
  then **0x801C8C60** adds the origin. Do not infer vector negation from the
  integer argument setup alone. Caller **0x800AE3B4** explicitly loads/multiplies
  f1 at **0x800AE6E0/0x800AE6F0** before **0x800AE6F4** calls this helper. Calling
  SDK-style vector primitives outside this scope does not classify these
  game-context wrappers as an SDK implementation.

**Compiler/disposition.** Exact **144-byte 0x80032F30** reproduces the wrapped
position-sign/heading-side predicate, bounds **+/-pi/2**, multiple FP branches,
external call and integer results. It supplements the exact wrap loop and the
substantial integer-conversion/vector helpers. This supports game C admission.
Next work: recover consistent vectors, angle/period types and caller coordinate
semantics. Preserve integer remainder/conversions rather than replacing them
with an assumed floating modulo or coordinate convention.

## Controller 06 / 0C / DA and shared action support

**Observed membership.** The three registry aliases share update/contact
**0x8003330C/0x800337A0**. The 1,172-byte update handles frame-scaled gravity,
floor/ceiling conditions, dispatch and contact templates. The 1,252-byte
response combines health, kind/subtype, linked effects, saved states and reactions.
The 800-byte initializer **0x80033C84** uses descriptors
**0x802162E0/0x80216350**, rewrites kind DA to 06 and selects model/health/
animation behavior by kind and subtype.

| View | Table / entries | Index / call PC |
|---|---|---|
| major | `0x80216898`, 10 | +0x90 / `0x8003350C` |
| actions | `0x802168C0`, 20 | +0x91 / `0x80033FEC` |
| action-1 substages | `0x80216910`, 5 | +0x92 / `0x80034428` |
| responses | `0x80216924`, 9 | +0x91 / `0x80034F64` |
| major-9 actions | `0x80216948`, 3 | +0x91 / `0x80035888` |
| action-5 substages | `0x80216960`, 3 | +0x92 / `0x8003913C` |

The tables explain actions/responses out of source-address order. Of 64 functions,
**53 roots** have a registry/table/outside-call/code-reference witness and
**11 helpers** are reached through local calls/references. The support tail
through **0x8003D224** stays with these actions.

**Large handlers.** **0x80036EC0**, 2,696 bytes, branches on +0x92/+0x93 and
kinds 06/0C, runs animation/heading/movement, selects contact records and effects.
It accesses command records **0x80216820** at **0x800375A4/0x800375AC**, and
**0x80217040** at **0x800375D4/0x800375DC**. The latter reference does not prove
consumption of the later callback array inside that larger data symbol. Contact/
linked-effect calls include **0x80037798/0x80037828/0x80037898/0x800378F0**.

**0x80039A30**, 2,368 bytes, combines attack substages, kind **06/0C/A9**
branches, audio handles, contact windows, positional ESPs and transitions.
**0x8003A370**, 2,072 bytes, combines animation/movement, target interaction,
attached effects and contact calls at **0x8003A988/0x8003AA50**.
Terminal handler **0x80034F78**, 1,516 bytes, creates randomized debris/effects,
cleans linked status and sets removal-related state. These provide substantial
procedural evidence beyond smaller dispatch/cleanup probes.

**Shared uses and unresolved reachability.** Later variant tables
**0x8021708C/0x802170DC** reuse many scoped callbacks. Preceding controller 04
reuses **0x8003BF24/0x8003C398** at **0x80215648/0x80215644**. Later A9 action
slot **21**, **0x8021E42C**, points to **0x80039A30**; its actual containing
function is **fn_800ADB88**, with dispatch instruction **0x800ADBB4**.
Reuse is preserved without transferring physical ownership.

There are **17 outside incoming direct call sites**, including nine from scoped
07/E9. Shared **0x8003629C** invokes ten-bone attachment callback **0x8003B2D8**;
**0x8003BCFC** filters/transforms linked effects; **0x8003B5FC** is a frame-gated,
parameterized random positional ESP emitter; **0x800369B4** is also used by a
later variant movement handler. Keeping these with the dense 06-family graph
is a coarse responsibility choice, not proof of one historical file. The later
variant major array **0x80217068** still has no verified consumer. Its adjacent
command records do not establish its selector or reachability.

**Compiler/disposition.** Exact **276-byte action 5, 0x80039050**, covers a
frame/timescale product, phase increment, two wrap loops, scalar trigonometric
service, FP multiply/add, three-way static substage dispatch and timer reset.
Supplemental **96-byte dispatcher 0x80033FA4** and **100-byte cleanup 0x80036B58**
also match. Cleanup iterates 32 links and tests IDs **0x11E/0x11F at +0x222**;
the different filter at **0x8003BCFC** reads **+0x224**. Do not merge those
fields solely because constants agree. This combined evidence supports game C
admission. Next work: full actor/effect/audio/contact declarations, callback ABI,
shared-helper parameters, alternate-table reachability and resource identity.

## Controller 07 / E9

**Observed membership.** The distinct registry pair **0x8003D3CC/0x8003D574**
uses seven major entries at **0x802169BC**, call **0x8003D4D8**. The 424-byte
update handles frame-scaled gravity/bounds and descriptors
**0x80216A60/0x80216AD0**. Initializer **0x8003D664**, 596 bytes, configures
animation/model state, paired attached effects and the initial state. Dispatcher
**0x8003D8B8** uses six action entries at **0x802169D8**, call **0x8003D910**,
then conditionally adds linked-status particles and descriptor **0x80216B08**.

Actions are **0x8003D9A8/0x8003DD30/0x8003E024/0x8003E5E4/0x8003ECA0/0x8003F4E0**.
The 1,472-byte action 2 supplies the shared attachment callback at
**0x8003E0C0..0x8003E0D8**, creates actors at
**0x8003E228/0x8003E26C/0x8003E2B0/0x8003E2F4/0x8003E338**, and combines effects
with trajectory/position math. Action 3 is 1,724 bytes; action 4 is 2,112 bytes
of six-substage targeting, scalar trigonometry, spawned/attached actors and
state decisions. Shared linked-effect transforms occur at
**0x8003F3A8/0x8003F4AC**. Major callbacks finish with response **0x8003F7A0**,
terminal cleanup **0x8003F9F8** and tick/event callbacks
**0x8003FC34/0x8003FC54/0x8003FC74**.

All 15 functions have registry/table witnesses. No outside direct caller enters
this segment in the global survey: registry/table entry is the observed mechanism.
Its nine outgoing calls to preceding shared support remain valid across the cut.

**Compiler/disposition.** Complete **240-byte response 0x8003D574** matches C:
contact gate, RNG-selected sounds, context mask **0x49000000**, response durations
**10/30**, and signed health <=0 selecting state `(6,0)`. The retained header
preserves the established **unsigned RNG return**, with an explicit signed cast
of its masked 0..3 switch expression. An initial unsigned-switch reconstruction
was eight bytes short (preserved DIFF); a temporary signed-return declaration
also matched, but is superseded by the compatible retained declaration/cast.
Exact bytes alone were not used to bless an incompatible shared declaration.
Substantial actions/initializer and static dispatch corroborate game C admission.
Next work: full paired-effect/model and creation interfaces, helper parameters,
shared types and resources; preserve E9 as an observed registry alias.

## Common actor actions 12–13

**Observed membership.** Common-action array **0x8021405C** is consumed by
**0x8000D55C**, indexed by +0x91 at **0x8000D700**. Words
**0x8021408C/0x80214090**, slots **12/13**, point to
**0x8003FCAC/0x8003FF48**. They do not belong to preceding 07/E9 tables.
The surveyed 17-word prefix continues with slots 14–16 outside scope at
**0x80040494/0x8004093C/0x80040C80**. Seventeen is the surveyed prefix length,
not a claim about the complete common-action table extent.

**0x8003FCAC**, 668 bytes, has six substages, animation requests
**0x45/0x46/0x47**, player/model-linked position addition, squared distance
**<=96100.0** at **0x8003FD88..0x8003FD9C**, target steering and heading wrap,
kind-0x14 model-flag behavior and final state `(1,1,3,0)` at **0x8003FF2C**.
The complete routine matches ordinary C, including branches, loops, literals
and relocated calls.

**0x8003FF48**, 1,356 bytes, combines staged animation/contact, kind-0x14
behavior, player state and effects. It supplies callback **0x80012E44** at
**0x800401F4/0x800401FC** to **0x800A241C**, call **0x80040204**. Contact records
**0x80214580/0x802145B8/0x802145F0** are used at
**0x8004034C/0x8004035C/0x8004036C**, with kind-specific **0x802147E8** at
**0x80040388**. Its complete body ends at the next common action.

**Compiler/disposition.** The complete substantial exact probe plus independent
inspection of the other large handler support game C admission. This is a common
action continuation, not a complete original source file. Next work: consistent
model flags, contact/audio declarations and action/resource meanings across
slots 12–16. Preserve outside callbacks and following ownership.

## Boundaries and alternatives

Both neighbors of every internal cut and both outside continuation neighbors
were inspected and verified against original bytes. Ends are exclusive.

| Boundary | Evidence and interpretation |
|---|---|
| **0x800300D4**, supplied start | Previous **0x8002F854** ends here; this is 05 action 8 at **0x80215884**, calling the preceding state wrapper. Scope cut within a controller, not a recovered file start. |
| **0x80032CF8** | **0x80032CB8** resets 05 motion; **0x80032CF4** is its shared four-byte major-7 no-op. Twelve widely used period/vector helpers follow. Retain the no-op with its preceding family; its many table uses do not prove original ownership. |
| **0x8003330C** | Geometry helper **0x800332C4** ends at **0x80033308**. Independently registered 06/0C/DA update and its major/initializer/action graph begin here. |
| **0x8003D3CC** | **0x8003D224** ends at **0x8003D3C8**, and is preceding action 19 at **0x8021690C**. A distinct 07/E9 registry root and major table start here. |
| **0x8003FCAC** | **0x8003FC74** ends at **0x8003FCA8**, 07/E9 major slot 6 at **0x802169D4**. Following two functions instead have common-action slots 12/13 and common dispatcher **0x8000D55C**. |
| **0x80040494**, supplied end | **0x8003FF48** ends at **0x80040490**; next function is common slot 14 at **0x80214094** and continues staged behavior. Existing following ownership stays unchanged. |

Observed direct edges between proposed portions: **12** from 05 to geometry,
**2** from 06/0C/DA to geometry, and **9** from 07/E9 to 06-family shared support.
These explicit service/helper edges are retained. Separate registry roots and
table membership support the division despite sharing.

**Alternatives/hypotheses:** geometry could historically have been a shared tail
inside an actor file; 06/07/effect support might have occupied combined or more
numerous files. One actor blob would hide independently evidenced responsibilities;
finer splits per attack/effect/reaction would overstate source ownership. These
five groups are useful reconstructed units, not archival filenames. The shared
no-op's conservative placement is especially weak evidence of a historical cut.

## Strings, constants and data ownership

The referenced-address scan recovered one meaningful textual message:
**`level:%d\n` at 0x801F89EC**, directly referenced at
**0x80031B0C/0x80031B14**. Seven other printable prefixes (e.g. `?fff` at
**0x801F8DB8**) are numeric float bytes confirmed by their load consumers.
No scoped source path, assertion filename, SDK banner or character name was
recovered. Outside formatted-output/math/vector/effect services do not establish
the caller's file or transfer library identity to the caller.

Measured constants include gauge thresholds **0/333.33334**, angles **0, +/-pi/2,
+/-pi, 2pi**, phase step **0.1**, amplitude **0.5**, timer **20** and squared
approach distance **96100**. The 05 effect initializer uses a byte bone list at
**0x80215914**; callback **0x8003B2D8** instead copies **ten signed shorts** from
**0x801F92C0** and uses signed-byte loop induction. Those layouts differ.

**No data ownership is proposed or changed.** Existing `.rodata`
**[0x801F88C4,0x801F96DC)** stays with `unknown/pre_main_01_1`; all `.data`,
`.sdata` and BSS ownership stays unchanged. Table views and literal clusters
support text interpretation, not exclusive source ownership. In particular,
**0x80217040** contains command data before alternate major array **0x80217068**;
references to the former do not prove dispatch through the latter. Shared data
and alternate reachability stay explicit research questions.

## Probe receipts, verification and factory preparation

Standalone C/header/notes live under `scratch/unknown/pre_main_01_1/`, written
directly because the original unit is unscaffolded. The requested oracle was used:

```sh
python3 tools/decomp_function.py try unknown/pre_main_01_1 fn_8003FCAC
```

Substitute any retained function. No `init`, promotion, compiler/flag change,
inline assembly or operand masking was used. The check compiles, resolves
supported relocations and compares every linked instruction byte. If scratch is
removed, copy the saved C/header/notes from `probes/<function>/` back to those
original-unit paths. Initial/final preparation generators are retained; archived
exact inputs and hashes are authoritative, including the corrected signed-switch
shape for the otherwise unsigned RNG ABI.

| Exact function | Bytes | What it exercises |
|---|---:|---|
| `fn_80030F5C` | 108 | 32-link loop, validation/removal/nulling |
| `fn_80031868` | 112 | FP subtract/clamp, thresholds, bits and conditional call |
| `fn_80032EF8` | 56 | context period and both wrap-loop arms |
| `fn_80032F30` | 144 | target delta, heading bounds, FP branches and return |
| `fn_80033FA4` | 96 | predicate, hook and indexed static call |
| `fn_80036B58` | 100 | 32-link loop and effect-ID range |
| `fn_80039050` | 276 | frame-scaled phase, wrapping, scalar math, FP motion and dispatch |
| `fn_8003D574` | 240 | RNG/signed switch, context flags, durations and health transition |
| `fn_8003FCAC` | 668 | complete six-substage common action, vectors, steering and transitions |
| **Total** | **1,800** | **9 exact current-source functions** |

[compiler-probes.json](compiler-probes.json) records exact experiment paths,
source/header/notes hashes, target/actual SHA256, compiler settings and original
input hashes. [probe-attempts.json](probe-attempts.json) preserves early DIFF and
superseded matches; they do not inflate current-source results. Partial probe
types preserve measured widths/offsets, not full recovered actor declarations.
Isolated exactness does not prove independently reconstructed structs compose.

[coverage.json](coverage.json) records passing read-only checks: harness schema
acceptance; ascending, gap-free coverage of all 118 functions and 66,496 original
bytes; unique new names; every function's membership witness; table words and
actual `blrl` consumers; primary probe membership; current source/header/notes
and oracle-input hash agreement; installed toolchain hashes; text-only fragment.
**No Ninja/full native build was run**, so no new relink/full-DOL output comparison
is claimed. Original input agreement is distinct from relink verification.

The harness owns independent primary-probe recompilation, classification/boundary
review, waiting for canonical work to be idle, approved text-only ownership,
INCLUDE_ASM generation, preservation of existing source/symbols/history/data,
full native DOL comparison and factory synchronization. This session scheduled
no factory work and changed no canonical source, split, symbols, manifests,
compiler settings, queue, build inputs or tools. Research-index edits were omitted
because write scope is restricted to this session directory and probe scratch.

| Portion | Specific unresolved next work |
|---|---|
| 05 tail | Gauge/attachment/creation interfaces and wrapper/callback ABI; resources for identity. |
| wrapped geometry | Vectors/period/heading types and third-coordinate semantics; integer conversion and wrap endpoints. |
| 06/0C/DA | Full actor/effect/audio/contact types, +0x222 versus +0x224 fields, callback ABI, variant-major reachability and resources. |
| 07/E9 | Paired effects/models/creation and shared-helper arguments; unsigned RNG ABI with signed masked switch; resource/alias meanings. |
| common 12–13 | Model flags/contact/audio and action meanings across 12–16; outside callback and following ownership. |

These are identification/type-lifting questions for later work, not hidden
compiler blockers or claims of complete normal matching. No shared journal entry
was appended: the session established local registry/geometry/dispatch evidence,
without a rare new generally reusable finding.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 118,
  "new_units": [
    "game/actor_controller_05_tail",
    "game/wrapped_actor_geometry",
    "game/actor_controller_06_0c_da",
    "game/actor_controller_07_e9",
    "game/actor_common_actions_12_13"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_01_1-5423c215/report.md",
  "usage": {
    "input_tokens": 7634321,
    "cached_input_tokens": 7349120,
    "cache_write_input_tokens": 0,
    "output_tokens": 69319,
    "reasoning_output_tokens": 20299
  }
}
