# Identification and factory preparation: unknown/pre_main_04_0

Session `8a32c174`, 2026-10-11. **Proposed, not applied.** The 184 original functions are procedural gameplay actor actions/controllers and their helpers. Four reconstructed responsibility groups cover all 51,824 bytes. Every group has a representative exact ordinary-C probe with pinned ProDG 3.9.3 `-c -O3`; 13 distinct probes reproduce 2,420 bytes in total. Readiness is a recommendation for independent region review, not a completed factory admission or integration.

## Scope, inputs and limits

Requested `.text`: **[0x800800A8, 0x8008CB18)**, start inclusive/end exclusive. Original input is `out/P-GVJE/sys/main.dol`, SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Original split assembly, split ELF object, current canonical symbol map and compiler configuration were read locally. All 184 function extents are contiguous, all sizes equal the instruction-byte count, and each full original body equals the corresponding linked DOL bytes; see [coverage/input validation](artifacts/validation.json).

The project skill, `AGENTS.md`, `research.md`, current split/symbol maps, and latest shared journal were read before classification/probing. Relevant prior evidence is [the earlier actor-controller investigation](../unknown_pre_main_00_1-475c6856/report.md): its actor registry/state offsets and procedural game-C matches provide context, not compiler proof for this region. Other region reports were consulted for evidence/proposal conventions. No earlier detailed report for this exact scope was found. The selected game C compiler pin is supported by existing matches but does not classify runtime, SDK or C++ code by itself.

No Ghidra name/decompiler output, external source donor or web signature was used. Static calls and symbol-bearing assembly references were scanned across the original game. These xrefs cannot prove all dynamic users or recover stripped source types. The original numbered container and its `.rodata` range are coarse scaffold ownership, not evidence of one historical source file.

Edits are confined to this session directory and standalone scratch probes under `scratch/unknown/pre_main_04_0/`. Source, symbol identities, compiler settings, canonical splits, manifests, tools, original inputs, queues and shared build inputs were not changed. No promotion, full build, Ninja invocation, download, commit or nested agent was performed. The user restricted edits to session research/scratch, so the skill's general research-index update is represented by this self-contained report rather than a canonical `research.md` edit. No shared-journal entry was added: the ABI/probe lessons here are already covered by reusable findings or are region-specific.

## Proposed coarse ownership

Every name below is **newly reconstructed**, not a recovered filename. Registry/action numbers are retained as evidence labels; character, prop and stage names remain unresolved. Confidence is medium for reconstructed naming/ownership; byte coverage and recorded exact probes are measured facts.

| Proposed unit | Text range, end exclusive | Functions | Bytes | Disposition | Confidence | Primary probe |
|---|---|---:|---:|---|---|---|
| `game/common_action35_effect_support_tail` | `0x800800A8..0x8008131C` | 5 | 4,724 | game C compatible; proposed ready | medium | `fn_80080DB4` |
| `game/stage_actor_controllers_4d_74` | `0x8008131C..0x8008ADC4` | 155 | 39,592 | game C compatible; proposed ready | medium | `fn_80081ADC` |
| `game/linked_actor_motion_75_90_9e` | `0x8008ADC4..0x8008C3EC` | 19 | 5,672 | game C compatible; proposed ready | medium | `fn_8008BE04` |
| `game/actor_controller_76_front` | `0x8008C3EC..0x8008CB18` | 5 | 1,836 | game C compatible; proposed ready | medium | `fn_8008C7F8` |

The incremental [proposal](proposal.json) and [text-only split fragment](proposal.splits.txt) are the application plan. The [complete function map](function-map.md) assigns every original function exactly once, including all 56 four-byte empty callbacks and four 16-byte flag-clearing callbacks. No text remainder is unclassified: uncertainty is about assets, historical language and source-file boundaries within evidenced game C compatible responsibilities. Selectors absent from this range are registry holes/other code, not missing bytes.

## Observations: engine interface and table membership

The initialized actor registry starts at **0x8021CFC8**, with two 32-bit callback entries per selector. `fn_8009F5E4` loads the actor byte at **+0x9A** at PC **0x8009F5FC**, scales it by eight at **0x8009F60C**, and invokes the first callback at **0x8009F618**. `fn_8009F984` iterates records with stride **0x1270** and invokes the registry callbacks; `fn_8009FB28` invokes the secondary callback before common model work. In this report “update” labels the first callback and “secondary/response” the second; contact interpretation is supported by the response bodies, not recovered names. [All 256 decoded registry pairs](artifacts/actor-registry.json) include **23 selectors** with a scoped callback.

Scoped bodies repeatedly index static major/action arrays using actor bytes **+0x90/+0x91** and branch on substage **+0x92**, with **+0x93** another state byte. `fn_800FE8C0` writes major/action and clears the last two bytes; `fn_800FE8D8` writes all four. The actor's kind **+0x94**, subtype **+0x95**, and registry selector **+0x9A** are separate fields; the research does not equate them. Model pointer **+0x84**, position floats **+0x60/+0x64/+0x68**, flags **+0x8C/+0x7A8**, contact structure **+0x5E8**, health-like signed/unsigned halfword **+0xFAC**, context pointer **0x803381B0**, and shared target/player-like record **0x802C6280** recur. “Health” and “player-like” are operational interpretations, not recovered type names.

Time-sensitive handlers read context **+0x52484**; some wrappers use **+0x52478**, suspension halfword **+0x52430**, and actor gate byte **+0x15B**. Several wrappers cache a frame factor in small-data globals **0x80338128..0x8033813C**. Full related engine/state routines and neighbors are preserved in [related assembly](artifacts/related.s).

There are **29 indirect-call sites**. Inspection of their preceding loads identifies 28 static global array dispatches and one stack-array dispatch: `fn_8008AF80` copies seven initialized function pointers from **0x801FDBE8** to its local array before calling through it at **0x8008AFE8**. None of these sites loads a method pointer from an actor/model vtable. [Indirect-site instruction windows](artifacts/indirect-sites.json) and [29 referenced table objects with actual referencing PCs](artifacts/referenced-tables.json) preserve this distinction.

## Group 1: common action 35 and shared effect support tail

**Observed:** `fn_8000D55C` loads actor action **+0x91** at **0x8000D6E4**, reads array **0x8021405C**, and calls it at **0x8000D700**. Entry **35 decimal / 0x23** at **0x802140E8** contains **0x800800A8**. The full 40-entry [common action array](artifacts/common-action-table.json) disproves any assumption that action index follows address order: immediately preceding function **0x8007FE48** is common action 30, and **0x8007F4C8** is action 29, while action 34 lives at **0x8005CD2C**.

`fn_800800A8` (2,892 bytes) branches on substage 0..12, invokes animation setup/completion helpers **0x800E348C/0x800E36CC**, combines frame factor and target-relative position/angles, and invokes sound, actor spawning and local effect support. `fn_80080BF4` (448) transforms an offset, spawns through **0x8009F4E8**, and sets a parent link **+0x7A4**, motion and flags. `fn_80080DB4` (136, exact C) conditionally creates model/joint-attached effect **0x128** through **0x800C503C**, installs **0x1040100** flags and position/float fields. `fn_80080E3C` (884) branches on kind **+0x94 == 0x14**, creates linked actors/effects through **0x800F47C8/0x800C513C**, and makes sound/state calls. `fn_800811B0` (364) compares terrain/target-relative fields, invokes **0x800FE8D8**, and returns whether it selected a new state.

The helpers have genuine cross-container users: **0x8007E134** calls **0x80080BF4/0x80080DB4**, **0x8007EFF8/0x8007F4C8** call **0x80080E3C**, and **0x8007CB6C/0x8007CD2C/0x8007CF28/0x8007D6D8** call **0x800811B0**. Their concrete call PCs are retained in [incoming calls](artifacts/callers.json). Selector **0x4B** instead registers update **0x8007C8A4** at **0x8021D220**; its major table is **0x8021AA94**. Consequently, describing all five scoped functions as controller 4B would discard the common-action/shared-helper evidence.

**Interpretation and disposition:** a scoped tail of common action/effect support is coherent and C compatible; its 136-byte conditional effect probe plus substantial action/helper bodies justify the proposed lane. The left edge is the requested container boundary inside a broader common-action responsibility. Preserve the five functions together rather than isolate the short effect probe as a synthetic ready unit.

**Unresolved next steps:** recover action 35's animation/actor identity from model/resource selectors and runtime registration; trace preceding common actions before proposing a whole original-file extent. Do not rename canonical functions based on numeric action identity alone.

## Group 2: coarse stage/game actor controllers 4D..74

**Observed:** 155 functions form 15 contiguous callback/state/helper families registered under **19 selectors**. These are mapped below as internal evidence, not proposed fine source-file splits. Each major table has seven entries, often repeated empty slots. Secondary callbacks can be external: selector 5B uses **0x800C25B8**.

| Selectors, hex | Scoped family range | Functions | Update / secondary pointer | Major table | Registry pair address(es) |
|---|---|---:|---|---|---|
| 4D/4E/4F | `0x8008131C..0x80081630` | 7 | `0x8008131C / 0x800813E4` | `0x8021AE54` | 0x8021D230, 0x8021D238, 0x8021D240 |
| 51 | `0x80081630..0x80081840` | 7 | `0x80081630 / 0x80081734` | `0x8021AF50` | 0x8021D250 |
| 54 | `0x80081840..0x80083BE0` | 16 | `0x80081840 / 0x800819E0` | `0x8021AF6C` | 0x8021D268 |
| 55 | `0x80083BE0..0x80084B6C` | 15 | `0x80083BE0 / 0x80083CE0` | `0x8021B080` | 0x8021D270 |
| 58 | `0x80084B6C..0x80085064` | 9 | `0x80084B6C / 0x80084C3C` | `0x8021B168` | 0x8021D288 |
| 5B | `0x80085064..0x80085620` | 6 | `0x80085064 / 0x800C25B8` | `0x8021B264` | 0x8021D2A0 |
| 5D/5F | `0x80085620..0x80086334` | 8 | `0x80085620 / 0x800856DC` | `0x8021B6A8` | 0x8021D2B0, 0x8021D2C0 |
| 5E | `0x80086334..0x80086E2C` | 12 | `0x80086334 / 0x80086404` | `0x8021B6C4` | 0x8021D2B8 |
| 60 | `0x80086E2C..0x800879C0` | 7 | `0x80086E2C / 0x80086FA4` | `0x8021B75C` | 0x8021D2C8 |
| 61 | `0x800879C0..0x80088610` | 12 | `0x800879C0 / 0x80087ADC` | `0x8021B9A8` | 0x8021D2D0 |
| 62 | `0x80088610..0x800896C4` | 13 | `0x80088610 / 0x80088708` | `0x8021B9D0` | 0x8021D2D8 |
| 63 | `0x800896C4..0x80089A0C` | 12 | `0x800896C4 / 0x8008971C` | `0x8021BB4C` | 0x8021D2E0 |
| 6C/6D | `0x80089A0C..0x80089C38` | 9 | `0x80089A0C / 0x80089A64` | `0x8021BB74` | 0x8021D328, 0x8021D330 |
| 6E | `0x80089C38..0x8008A58C` | 12 | `0x80089C38 / 0x80089C9C` | `0x8021BB90` | 0x8021D338 |
| 74 | `0x8008A58C..0x8008ADC4` | 10 | `0x8008A58C / 0x8008A650` | `0x8021BC98` | 0x8021D368 |

Substantial handler inspection supports the whole coarse block:

- **54:** `fn_80081FAC` (1,776), `fn_8008269C` (1,816), `fn_80082DB4` (1,548), and `fn_800833E0` (1,308) combine explicit actor substages, animation, rotation/float smoothing, sound/effects and state changes. Action arrays **0x8021AF88/0x8021AF98** connect them. Primary exact probe **0x80081ADC** (408) applies a subtype/time test, float-to-unsigned conversion and division by 60, clamps three byte fades at 90, then dispatches the first action array at **0x80081C60**. The denominator and fade pattern are observed, not evidence for a named animation effect.
- **55:** contact handler **0x80083CE0** (112, exact) routes response flags 0x40/0x10 to states (2,1)/(2,5)/(2,4); action array **0x8021B0A4** repeats **0x80084194** for indices 0/2/3/4 and **0x800843D0** for 5/6, with **0x80084634** at 1. The 572/612/604-byte bodies change animation/motion and effects via helper **0x80084890**. They are gameplay callers of shared math/model services.
- **58/5B:** **0x80084C98** (940) uses initialized motion/keyframe-like rows **0x801FD5C0** and local effects. **0x80085334** (588) has three substages, changes height/orientation, decrements +0xFAC, wraps angle values with float arithmetic, and transitions state. Its signed conversion bias constant is compiler support within a gameplay body, not a separate runtime function.
- **5D/5F:** **0x80085854** (2,584) is a multi-substage motion/audio/effect sequence using numeric rows **0x801FD6A0** (120 bytes), pair **0x801FD718**, context records of stride 0x3C and handles at **+0x79A/+0x79C**. **0x8008626C** releases controller-specific handles. The update **0x80085620** (188) exactly compiles as ordinary C.
- **5E/60:** **0x80086730** (1,588) spawns effects and invokes event services **0x800DE5C4/0x8018D940**. **0x80086FE4** (420) copies a 168-byte initializer to the stack and applies three templates, then configures optional effect and vector limits. **0x80087188** (1,500) has timed model/audio phases, stored handle **+0x800**, effect pointer **+0xFE4**, audio stop/status calls **0x801208B0/0x8012A0C4**, and context/event changes; **0x80087764** (596) continues the sequence. A local initialized record copy is not a C++ constructor/vtable observation.
- **61/62:** **0x80087CE4/0x80087F1C/0x8008805C** (568/320/400) use animation and linked transforms. **0x8008845C** (436) builds an articulated model transform with trig and matrix calls. Controller 62's four action bodies **0x800887C0/0x80088BB4/0x8008908C/0x80089408** (1,012/1,240/892/540) perform timed movement/rotation, interpolation and effects. Its update **0x80088610** (248, exact) combines suspension/major dispatch, context-bit handling, teardown and template calls; the 124-byte initializer **0x8008870C** remains unmatched (six differing store-order bytes), and is not counted as proof.
- **63/6C/6D/6E:** **0x80089780/0x800898B4** (308 each) wrap phases and compute trig displacement; **0x80089A90** (392) wraps rotation and uses linked-state fading. **0x80089CA0** (276, exact) initializes templates/sound/effect/subtype; **0x80089DEC** (172, exact) compares a linked state word and fades a byte across switch substages. **0x80089E98** (1,080) and **0x8008A2D0** (668) implement spawned actor/effect substages and interpolation. Only the first three words of canonical object **0x8021BBAC** are evidenced action pointers; its 124-byte symbol extent includes trailing non-function data.
- **74:** **0x8008A758** (848), **0x8008AAA8** (296), and **0x8008ABD0** (284) track spawned links **+0x1060/+0x1064**, proximity, linked model flags and context bit grids. **0x8008ACEC** (136, exact) dispatches **0x8021BCB4** then passes current-minus-base position to a linked transform service. **0x8008AD74** (72) resets the marker and changes state; **0x8008ADBC/0x8008ADC0** are empty major slots.

The remaining small bodies and empty/flag slots have explicit registry/action membership and retained instructions in the complete function map; they have not been excluded or inflated into compiler probes.

**Interpretation and disposition:** eight exact C probes span seven families: 4D/4E/4F, 54, 55, 5D/5F, 62, 6E and 74. Large intervening families use the same procedural actor layouts, static tables, call ABI and ProDG-like scheduling/conversion patterns. There is no observed object-vtable dispatch, allocation/destructor/EH cluster, SDK initialization/banner or standalone library implementation requiring a separate unsupported category. Historical C versus C++ that happens to express the same procedural code is not recoverable from stripped addresses; the claim is measured **game C lane compatibility**, not proof of the original file extension.

A provisional internal cut at **0x800896C4** was rejected: it is a real selector-63 update start, but provides no stronger historical file evidence than the other fourteen family changes. The four broad output groups are responsibilities for scaffold ownership, and do not assert link independence. This deliberately large middle block avoids manufacturing fifteen original files from callback tables.

**Unresolved next steps:** tie selectors to actor/model/resource records and level placement data; recover shared actor field types and helper signatures while matching each function; inspect/rematch the larger table-copy, math and event bodies as needed. If a future function establishes a different compiler or C++ requirement, preserve it outside admission rather than change the shared pin. Do not generalize these eight exact probes to uninspected game/SDK regions.

## Group 3: linked actor motion, selectors 75/90/9E

**Observed:** registry pairs **0x8021D370/0x8021D448/0x8021D4B8** share update **0x8008ADC4**, with external secondary **0x800C25B8**. The seven-entry major table **0x8021BD30** contains init/update/reset bodies and repeated empty slots. The local action array **0x801FDBE8** contains **0x8008B094, 0x8008B368, 0x8008B444, 0x8008BAA4, 0x8008BC4C, 0x8008C05C, 0x8008BF4C** in that order; helper source order does not determine action order.

`fn_8008ADC4` (316) handles time/gates, gravity clamp and major dispatch. Exact initializer **0x8008AF00** (128) changes flags/template by subtype, sets +0xFAC=1000, +0x9DC=300 and +0xA4=1, and changes state. **0x8008B094** (724) discovers a tracked actor and establishes pose/links; **0x8008B368** (220) follows its position and tests a timer; **0x8008B444** (612) coordinates linked-motion/contact helpers. **0x8008B6A8/0x8008B7C8** (288/732) explicitly compare kind values 0x75/0x90/0x9E, validate target state and transform positions, with angle/terrain corrections. **0x8008BAA4/0x8008BC4C/0x8008C05C** (424/168/424) add prospective-link following, contact/ground waiting and interpolation.

Links **+0x109C/+0x1098** are central. **0x8008BDBC** installs a linked actor and copies its **+0x1260** identifier into **+0x9B4**. Primary exact helper **0x8008BE04** (144) obtains a model matrix from **0x8019D610**, reads translation fields, adds 40 to two coordinates, calls matrix/vector service **0x801C8A50**, and conditionally configures effect **0x22C**. **0x8008BE94** (184) rotates a vector offset and adds it to position; it has outside callers **0x8009DA7C/0x8009E680**. **0x8008BF4C** (272) uses matrix/length tests to assign a prospective link; **0x8008C204** (488) queries contact/proximity and coordinates both pointers.

**Interpretation and disposition:** all nineteen functions comprise a coherent linked-actor motion/control family and procedural shared vector helpers. Two exact C probes plus the substantial attachment/movement bodies support the fixed game C lane. Rideable/transport/platform behavior is a plausible asset interpretation, not established identity; the proposed name claims only links and motion. Outside use of the vector helper is documented rather than interpreted as a library/compiler boundary.

**Unresolved next steps:** correlate kind/subtype and tracked-actor identifiers with resource/placement records, establish link lifetime semantics, and inspect secondary **0x800C25B8** separately without importing it into this scope.

## Group 4: controller 76 front

**Observed:** pair **0x8021D378/0x8021D37C** registers update **0x8008C3EC** and secondary response **0x8008C4E4**. The major table **0x8021BD4C** has entries **0x8008C7F8, 0x8008C8BC, 0x8008CF78, 0x8008DD18, 0x8008DE94, 0x8008DE98, 0x8008DE9C**; the last five lie beyond the requested scope. Action table **0x8021BD68** contains **0x8008C908/0x8008CB18**.

The update (248 bytes) handles time/gates, major dispatch and template/physics services. The response (788) reads contact and health-like state, changes recoil/flags/angles/scale, invokes **0x800A0C40**, and selects major states 2/3. Primary exact initializer **0x8008C7F8** (196) applies template **0x8021BDC4**, sets model scalar 1.6, +0xFAC=4000, three unit vector fields and three scale fields .3, timers/angles 180/360, and state (1,1). Exact **0x8008C8BC** (76) combines flag test and action dispatch. **0x8008C908** (528) implements timed/trig motion, gravity and terrain alignment. Immediately following **0x8008CB18** (outside scope) has related substage/time/motion/scale logic and is explicitly referenced by the same action table.

**Interpretation and disposition:** the five scoped functions are the front of a continuing game C compatible controller. The suffix `front` records that the supplied endpoint is not a natural full-controller/file boundary. Two nontrivial exact C bodies plus update/contact/movement inspection justify this scoped recommendation; later functions are not admitted by inference.

**Unresolved next steps:** research through the remaining major/action handlers and the next registered update **0x8008DEA0** before extending ownership; recover actor/model identity. Keep outside state handlers under existing ownership until separately authorized/reviewed.

## Boundary justification and cross-boundary dependencies

- **0x800800A8, supplied left edge:** immediate left neighbor **0x8007FE48** ends at this address and is common action 30; right starts action 35. Both use actor substages/animation. This is an exact function/container edge, not a recovered original-file break. `tail` records the partial broader responsibility.
- **0x8008131C:** left is shared motion/state helper **0x800811B0**, with previous-container callers; right is newly registered update 4D/4E/4F with major table **0x8021AE54** and its own callback/state sequence. This cleanly separates common action/shared-effect support from the coarse controller block.
- **0x8008ADC4:** left ends selector-74 marker reset and two table-owned empty callbacks; right starts shared registered update 75/90/9E, new major array **0x8021BD30**, local action array and recurring tracked/prospective links. This is a justified change of observed responsibility, although not proof of a historical file break.
- **0x8008C3EC:** left is linked-motion contact/proximity helper **0x8008C204**; right is selector-76 registered update with distinct response and state arrays. The static membership separates these responsibilities.
- **0x8008CB18, supplied right edge:** left body **0x8008C908** ends exactly here; right body is the second action in table **0x8021BD68**. Preserve the supplied range and label it `front`; expanding it would exceed authorization.

The full cross-boundary direct-call inventory has 0 sites between the proposed groups and 35 sites entering from outside this scope; see [calls with PCs and both owners](artifacts/cross-boundary-calls.json). Most calls leave the groups for common actor/state/model/effect/audio/math services. Common context/layouts and shared-helper callers mean these are not isolated modules. Static callback and state tables provide functional ownership even where there is no direct `bl` caller; absence of a direct edge is not source-file evidence. A single 184-function gameplay unit would be valid but hide the common-action tail and distinct linked-controller responsibilities. Fifteen-plus fine splits would overstate recovered source structure.

## Strings, constants and retained data ownership

No source filename, assertion text, SDK banner or distinctive literal string is directly referenced by a scoped function in the symbol-bearing xrefs. The [strict ASCII string scan](artifacts/scoped-string-xrefs.json) is empty. Early raw numeric windows happened to decode short printable strings from float bits; these are not names/provenance. Known embedded RedHot paths were traced to their actual referencing PCs in [source-path xrefs](artifacts/source-path-xrefs.json); those users are outside this scope. This does not prove there are no indirect string/resource references, and proximity to a path string cannot name these files.

References are primarily float/double constants, actor/model templates, static callback arrays and game globals. Numeric rows **0x801FD6A0/0x801FD718**, local initialized action array **0x801FDBE8**, and the mixed **0x8021BBAC** object are saved byte-for-byte in [selected data](artifacts/selected-data.json); [651 referenced addresses](artifacts/referenced-data.json) and [whole-game shared users](artifacts/shared-data-xrefs.json) permit follow-up. The all-data pointer scan found 201 aligned words in the address range, of which 199 name actual function entries; two occurrences of **0x80080200** at **0x80240A38/0x80240AB0** are non-entry coincidences and are not asserted callbacks.

**No data split is proposed.** Original `.rodata [0x801FD1F4,0x801FDD44)` stays owned by `unknown/pre_main_04_0`. Shared registry/state arrays and templates in `.data`, context/player records and small-data caches keep their current owners. Adjacent numeric rows are plausible controller-local pools, but callback tables and template reuse cross responsibility boundaries. Probe relocation checks already support referenced constants from other existing objects; ownership need not move for exact C matching.

## Compiler measurements and admission plan

All exact probes were written directly as standalone `.c/.h`, then checked with:

```sh
python3 tools/decomp_function.py try unknown/pre_main_04_0 <function>
```

No absent source unit was initialized, no flags were changed, and no candidate was promoted. Successful receipts record **ProDG 3.9.3, exactly `-c -O3`**, full original linked size, zero byte differences, input/source hashes and target/actual hashes. [Probe index](artifacts/compiler-probes.json) and each archive preserve candidate/header, notes, receipt, expected/actual bytes and relocated disassembly. Current successful scratch candidates equal their matching experiment snapshots. Expected bytes also equal the original DOL body. No instruction or relocation field is masked; literal mapping uses the existing canonical helper.

| Probe and ordinary C source | Bytes | Admission role | Exact receipt |
|---|---:|---|---|
| [`fn_80080DB4`](probes/fn_80080DB4/fn_80080DB4.c) | 136 | **primary** | [`ed9e610c7e324f6d95414e829c5343a0`](probes/fn_80080DB4/result.json) |
| [`fn_8008131C`](probes/fn_8008131C/fn_8008131C.c) | 200 | corroborating | [`34b23b5cec884d4e80fe40ff35fd174b`](probes/fn_8008131C/result.json) |
| [`fn_80081ADC`](probes/fn_80081ADC/fn_80081ADC.c) | 408 | **primary** | [`9edc28c99cd14cc7854c7f4fd94ce66a`](probes/fn_80081ADC/result.json) |
| [`fn_80083CE0`](probes/fn_80083CE0/fn_80083CE0.c) | 112 | corroborating | [`bcf80b8ec02c489788d4f7ae1075822e`](probes/fn_80083CE0/result.json) |
| [`fn_80085620`](probes/fn_80085620/fn_80085620.c) | 188 | corroborating | [`2d9d18b11c6b49709f4eabdc4c1ce680`](probes/fn_80085620/result.json) |
| [`fn_80088610`](probes/fn_80088610/fn_80088610.c) | 248 | corroborating | [`6e7a2038eacb4dd6b5985abb136d7bb9`](probes/fn_80088610/result.json) |
| [`fn_80089CA0`](probes/fn_80089CA0/fn_80089CA0.c) | 276 | corroborating | [`e80876554a1340baa1a09338e865cd60`](probes/fn_80089CA0/result.json) |
| [`fn_80089DEC`](probes/fn_80089DEC/fn_80089DEC.c) | 172 | corroborating | [`3ab2b8e690a94632af41fdbf7ef035c7`](probes/fn_80089DEC/result.json) |
| [`fn_8008ACEC`](probes/fn_8008ACEC/fn_8008ACEC.c) | 136 | corroborating | [`0675ce2359fc4f188bee69225344a039`](probes/fn_8008ACEC/result.json) |
| [`fn_8008AF00`](probes/fn_8008AF00/fn_8008AF00.c) | 128 | corroborating | [`f0614f38b963420bb477974c2360626a`](probes/fn_8008AF00/result.json) |
| [`fn_8008BE04`](probes/fn_8008BE04/fn_8008BE04.c) | 144 | **primary** | [`92d697323f1e48d982057b48ed9279b3`](probes/fn_8008BE04/result.json) |
| [`fn_8008C7F8`](probes/fn_8008C7F8/fn_8008C7F8.c) | 196 | **primary** | [`c1e07bac42884de4879f78affa5ff90e`](probes/fn_8008C7F8/result.json) |
| [`fn_8008C8BC`](probes/fn_8008C8BC/fn_8008C8BC.c) | 76 | corroborating | [`a8844aff4a7c4080be1389ff8b196d40`](probes/fn_8008C8BC/result.json) |

The four primary probes total **884 bytes**; thirteen distinct exact probes total **2,420**. They exercise conditional effects, unsigned float conversion/constant division/byte clamps, state and callback arrays, pointer returns, stack vectors, mixed GPR/FPR calls and multi-branch actor logic. Empty callbacks/simple setters were never counted as compiler evidence. A matched caller invoking matrix/trig SDK/runtime helpers remains gameplay code; this session establishes neither their compiler nor source provenance.

Scratch layout macros/partial records are measured byte-offset interfaces, not recovered full structs. In particular **0x800DD9A0** returns a pointer (original **0x800DDA08** returns zero and **0x800DDA7C** returns the constructed record in r3); used declarations were corrected and rechecked. **0x8019D610** returns the matrix pointer consumed by the effect probe. Ordinary expression/assignment order and an unsized external callback-array declaration reproduce codegen without assembly, explicit registers or injected bytes. Unsuccessful histories remain preserved: **0x8008870C** is excluded, and initial literal/register/scheduling guesses were not treated as matches. These probes are lane evidence, not approved source replacements.

Application is owned by the harness after independent review. It must recompile the selected primary probes, assess the substantial surrounding bodies and medium-confidence responsibility boundaries, verify exact function ownership/unique new names, preserve existing data ownership and history, create approved scaffolds while canonical claims are idle, and pass the complete native DOL comparison plus original-input checksum. This research ran no full build and makes no relink claim for unapplied splits. If review rejects a proposed readiness or boundary, retain its text under original ownership with this evidence rather than force admission or change compiler selection.

## Durable evidence index

- [Original extents/full instructions/calls/references and per-body SHA256](artifacts/inventory.json), [CSV inventory](artifacts/functions.csv), [full scoped assembly](artifacts/region.s), and [per-function read/write survey](artifacts/function-survey.json).
- [Complete annotated map](function-map.md), [machine-readable map](artifacts/annotated-function-map.json), and [controller family/registry membership](artifacts/controller-families.json).
- [Whole-game static call/reference metadata](artifacts/call-graph.json), [incoming calls](artifacts/callers.json), [cross-boundary calls](artifacts/cross-boundary-calls.json), and [related engine/helpers/neighbors](artifacts/related.s).
- [Registry](artifacts/actor-registry.json), [common action array](artifacts/common-action-table.json), [state/action objects](artifacts/referenced-tables.json), [indirect call windows](artifacts/indirect-sites.json), [raw data words targeting the scope](artifacts/function-pointer-xrefs.json), [string/path findings](artifacts/source-path-xrefs.json).
- [Coverage and original-input validation](artifacts/validation.json), [exact compiler-probe index](artifacts/compiler-probes.json), and [proposal validation](artifacts/proposal-validation.json).

Final checks passed the read-only harness proposal validator: all four names are new, all 184 functions have exact ordered coverage, the text-only fragment agrees with the proposal, all thirteen archived bodies equal the original DOL, and all four primary receipts still agree with current input/oracle/compiler hashes. No ownership was applied and no full DOL build was run.

The local analysis scripts reproduce the session artifacts from original inputs and write only inside this directory; they do not apply ownership or alter the oracle.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 184,
  "new_units": [
    "game/common_action35_effect_support_tail",
    "game/stage_actor_controllers_4d_74",
    "game/linked_actor_motion_75_90_9e",
    "game/actor_controller_76_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_04_0-8a32c174/report.md",
  "usage": {
    "input_tokens": 7232447,
    "cached_input_tokens": 6708096,
    "cache_write_input_tokens": 0,
    "output_tokens": 55882,
    "reasoning_output_tokens": 15608
  }
}
