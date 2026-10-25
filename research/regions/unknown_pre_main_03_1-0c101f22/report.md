# Identification and factory preparation: unknown/pre_main_03_1

**Proposed only.** Two reconstructed game C responsibilities cover **220 functions / 65,556 bytes**, with **seven exact ProDG 3.9.3 `-c -O3` probes totaling 1,256 bytes**. The recommendation is to submit both groups for independent region review. No source, symbol, split, compiler, replacement manifest or queue decision was applied.

## Scope and measured result

Session `unknown_pre_main_03_1-0c101f22`, researched 2026-10-18 UTC (2026-10-17 local). Requested `.text` is **[0x80070094, 0x800800A8)**, inclusive at the start and exclusive at the end. All 220 function extents are contiguous and agree with the authoritative symbol map. All **16,389 instructions** equal the corresponding linked bytes in the original `out/P-GVJE/sys/main.dol`, SHA1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. The original-byte/coverage checks are reproducible, not assumptions based on generated labels.

| Proposed unit | Text range, end exclusive | Functions | Bytes | Category / disposition | Confidence | Primary exact probe |
|---|---|---:|---:|---|---|---|
| `game/stage_actor_controllers_26_4b` | `0x80070094..0x8007C9D8` | 201 | 51,524 | game C compatible; recommend review/admission | medium | `fn_80070C50`, 224 bytes |
| `game/common_actions27_30_effect_support` | `0x8007C9D8..0x800800A8` | 19 | 14,032 | game C compatible; recommend review/admission | medium | `fn_8007D898`, 252 bytes |

Both names are **reconstructed responsibilities**, not recovered source filenames. Controller numbers are hexadecimal registry selectors; common action numbers are decimal array indices. The first name includes aliases and dormant support; it does not imply every numeric selector between 26 and 4B occurs here. Assets, original function names and original translation-unit boundaries remain unresolved.

The complete [function map](function-map.md) assigns every body exactly once, records positive callback membership or direct callers, and describes its observed operation. The [internal family map](families.md) distinguishes 23 registered update families, one dormant callback family and the common-action block. These internal groupings are evidence, not 25 proposed source files. All 46 empty `blr` callbacks are retained in their functional context and excluded from compiler evidence. No text is omitted or left between proposed segments.

## Inputs, previous research and limits

Read the project identification skill, `AGENTS.md`, `research.md`, current splits/symbol map/compiler configuration, and the latest canonical shared journal through `python3 tools/decomp_journal.py show` before probing. Relevant preceding research was [the adjacent controller investigation](../unknown_pre_main_03_0-36b6fabb/report.md), [the right neighbor/common-action investigation](../unknown_pre_main_04_0-8a32c174/report.md), and [the later controller continuation](../unknown_pre_main_04_1-c8901159/report.md). These establish hypotheses about actor/state tables and known interfaces; their conclusions were checked against this scope's original instructions and DOL tables rather than imported as compiler proof. No earlier detailed report specifically for this range was found.

Analysis uses local original split assembly and ELF object, original DOL, and canonical map. No Ghidra connection, external donor, web signature or inferred original function name was used. The whole-game static assembly scan prefers the current split owner when generated files contain stale former ownership; it discards 126 stale duplicate bodies. Static references cannot establish all dynamic users, pointer arithmetic users or runtime reachability.

The numbered container and its `.rodata` ownership are scaffold partitions, not original source-file evidence. Current named neighbors already exist. All edits are confined to this supplied session directory and standalone probe scratch in `scratch/unknown/pre_main_03_1/`. The user's explicit restriction supersedes the skill's general research-index update; `research.md` was not edited. No Ninja/full build, download, promotion, commit, nested agent or factory scheduling occurred. No journal entry was added: the findings are region-specific or already covered by existing ABI/codegen entries.

## Observations: registry, state, layout and dispatch

The actor registry is an initialized pair array at **0x8021CFC8**, with eight bytes per selector. Its actual consumer **0x8009F5E4** loads selector **actor +0x9A** at **0x8009F5FC**, scales it by eight at **0x8009F60C**, reads the first pointer and calls it at **0x8009F618**. The actor loops **0x8009F984/0x8009FB28** supply the secondary callback and common actor/model work; their original bytes are saved in [related assembly](artifacts/related.s). Here “update” and “response” are operational labels for those two words, not recovered original names.

**34 selectors** point at **23 distinct scoped updates**. Aliases matter: 2D/2F/BB/D6 share **0x80071F08**, 32/43/98 share **0x80073DBC**, 37/92 share **0x8007514C**, and 3F/5C share **0x80079250**. A numeric gap is not missing code. Selectors 3E and 4B use the external empty secondary **0x800C25B8**; selector 2E uses preceding-unit response **0x8006B878**. These cross-container relationships preclude treating the supplied range as one original self-contained file.

State writer **0x800FE8C0** stores major **+0x90**, action **+0x91**, and clears **+0x92/+0x93**; **0x800FE8D8** writes all four bytes. Scoped code uses major/action arrays and explicit substage branches on the same offsets. Kind **+0x94**, subtype **+0x95**, and registry selector **+0x9A** are distinct fields, even when numbers happen to agree. Model **+0x84**, position **+0x60/+0x64/+0x68**, flags **+0x8C/+0x7A8**, contact structures around **+0x5E8**, signed health-like halfword **+0xFAC**, and links/effect slots **+0x1060/+0xFE0/+0xFE4/+0xFE8** recur.

Context pointer **0x803381B0** supplies suspension halfword **+0x52430**, frame factor **+0x52484**, actor list **+0xC78**, context flags and subtype bit grids. Wrappers gate work with actor **+0x15B**. Updates 45/46/47/4B cache the factor at **0x80338118/11C/120/124**. The record **0x802C6280** supplies target position/state/relations; calling it player-like is an interpretation, not a recovered canonical symbol.

All **29 indirect calls** have positive static-array load witnesses in [indirect-resolution.json](artifacts/indirect-resolution.json): **28** in the controller block and **one** common-action substage dispatcher. None of those sites loads a method pointer from an actor/model vtable. There are **31 decoded logical arrays**, including the external common-action array and one dormant major-like array; their exact original words, entry addresses and referencing PCs are in [logical-tables.json](artifacts/logical-tables.json). Canonical symbol sizes sometimes include trailing numeric data or another array: **0x80219D08**, **0x80219EE4**, and **0x8021A464** must not be read as homogeneous callback objects for their entire symbol extents.

### Dormant support is explicit, not an invented controller

The seven pointers at **0x80219FE0..0x80219FF8** refer to state callbacks in **[0x80075034,0x8007514C)**; including their direct flag helper, this is **six functions / 280 bytes**. Initializer **0x80075034** sets health-like +0xFAC, +0x2E8, flags, calls **0x80075098**, then advances +0x90. **0x800750AC** tests **kind +0x94 == 0x35** and signed contact **+0x6EA > 0**, then selects major 3. **0x80075118** clears +0x8C and enters state (0,0); other entries change state or clear/set lifecycle fields; **0x80075148** is empty. Every body is mapped and byte-checked.

No direct symbol-start consumer of this array was established. Registry 35/36 instead points at **0x800C2560**, whose actual major table is **0x8021F614**. Therefore “controller 35/36” would be an unsupported identity. The dormant block remains inside the coarse actor-controller responsibility because its state operations, layout, callback table and ordinary procedural code are positively observed. Reachability/selector identity is unresolved; it is not a newly observed SDK/C++/runtime island. Next work should trace pointer arithmetic/data references to **0x80219FE0** or obtain a runtime use before naming the selector or declaring it unreachable.

## Group 1: stage actor controllers 26..4B and aliases

**Observed responsibility:** registered actor updates, contact responses, initialization/state callbacks, movement/terrain/linked-actor behavior, and animation/effect/terminal helpers. The [25-row family map](families.md) gives every internal range/count and the actual registry/major array addresses. Representative inspection extends across the full 51,524 bytes:

- **26/27/29/2A:** 26's **0x80070184** follows two +0x1060 links, copies position and adds **100.0** to height (constant **0x801FC36C**). 27 initializer **0x8007036C (812 bytes)** copies local spawn records **0x801FC37C/0x801FC3D4**, creates parent/child links and caches pose. **0x80070698 (1,212)** performs action/substage movement, angular changes, linked transforms and occupancy-dependent height. Its exact **0x80070C50 (224)** walks list links **+0x784**, checks relation IDs **+0x304/+0x30C** and ground equality, counts with `extsb`, includes target **0x802C6280**, and moves toward occupied/unoccupied heights using constants **6.0 / 0.3** at **0x801FC4BC/C0**. **0x80070E1C (936)** is a trigger-bit-driven angular oscillation with damping, timers and context-flag reset. **0x8007152C (1,704)** coordinates linked actors, subtype/list peers, contact templates, fade bytes, sound, context gates and motion. Its integer conversion/loop patterns are procedural game behavior, not standalone runtime routines.
- **2C/2D/2F/BB/D6:** 2C's **0x80071E88 (128)** is a terrain+80 fall/clamp helper with acceleration 0.8 and a boolean result; **0x80071DC0 (196)** emits terminal effects, sound and state changes. Shared update **0x80071F08** dispatches **0x802197AC**. **0x800722A0 (2,772)** applies transformed offsets through **0x800F89C4/0x801C8A50**, context-dependent effects **0x29F/0x2A0**, alpha/time gates, kinds 2F/D6 versus 2D, and multiple contact patterns/templates. **0x80072D74 (760)** handles fade/release/state progression; **0x80073080 (532)** emits randomized terminal effects and context changes. Calls to matrix and math libraries are gameplay clients, not proof that these actor functions belong to those libraries.
- **2E/30/31/32/43/98:** exact initializer **0x800733FC (148)** installs templates **0x802199C0/0x802199F8**, flags, short timers, health and state. **0x80073494 (604)** combines subtype proximity, stage-context marker, movement, sound and state; **0x800736F0 (452)** emits randomized fragments. 30/31 actions **0x80073978/0x80073B94/0x80073CA8** connect linked-state behavior with opposite-direction staged movement. Large update **0x80073DBC (856)** and **0x80074284 (648)** manage subtype/context gates, target-relative motion, child actors and completion/event flags. Their helper calls and explicit eight-substage switch are recorded at original PCs.
- **33/34, dormant support and 37/92:** **0x80074ACC** uses major table **0x80219EE4** and target action conditions to apply templates; **0x80074C10/0x80074E68** create a linked actor or terminal effects. The six dormant bodies are handled explicitly above. Update **0x8007514C (204)** chooses custom contact records **0x80219FFC/0x8021A0A4** by kind, then calls shared collision/model services; **0x80075218 (268)** is its response. **0x8007534C (204)** tests stage code **0x04010000** and target ground/relation, changes context bits and sound. Those concrete gates support game code, not a generic middleware implementation.
- **38/39, 3A and 3B:** seven-entry action array **0x8021A11C** routes kind 39 to bounce/movement variants. **0x80075CB8/0x80075F80/0x8007631C/0x8007675C** combine turn smoothing, angle wrapping, model/terrain checks, sounds and contact queries; **0x80076A7C (1,524)** performs interaction/terminal fragment work. Exact **0x80077468 (144)** sets a contact template, model scalar **1.6**, health, angle and state. 3A response **0x800771D0 (664)** performs state/health gates, scale interpolation, model transform/proximity checks. **0x80077654 (1,496)** copies a local initialized record and emits five randomized fragment types before terminal cleanup. 3B terminal **0x80078220 (2,840)** contains several explicit fragment loops, effect IDs **0x25D..0x263**, two contact queries and removal. Initialized-record copying is not a constructor/vtable observation.
- **3E, 3F/5C and 42:** **0x80078F90 (380)** uses trig to update cached position/angles; **0x80079134 (280)** uses vector/transform, sound and effects. Update **0x80079250 (536)** varies gravity/contact by subtype, dispatches its major table and stops a stored sound handle at removal. Three-entry subtype table **0x8021A57C** routes **0x80079558/0x800797E8**, which invoke sound, spawn, template and local effect-offset helpers. **0x80079F74 (1,596)** copies/edits contact templates **0x8021A650/688/6C0/6F8** for variants 2..5 under context gates. Its caller **0x8007A898 (1,096)** runs animation/time and smoothing, calls all four variants, and emits their effects periodically. These sizeable bodies share the direct actor layout and ordinary C call interface observed in the probes.
- **45/46/47/48/49/4A/4B:** **0x8007ADC8 (840)** uses subtype-indexed context bits, alternate attached effects and trig-driven color bytes; **0x8007B114 (356)** initializes two model-attached effects/custom collision, and **0x8007B368 (348)** releases collision and changes event bits/state. **0x8007B5E8/0x8007B8B4 (412/348)** implement staged motion/fading, sounds and removal. Exact response **0x8007BB24 (152)** compares absolute target displacement against double **150.0** at **0x801FCE38**, subtracts 101 from the health-like short and chooses state. **0x8007BC10 (696)** is a context-triggered shake/rotation sequence for kind 48. **0x8007C104 (312)** advances terrain bounce/model-matrix state. **0x8007C23C (1,636)** chooses a target-relative breakup direction, emits fragment loops, optionally spawns a child, then cleans up. Final family 4B uses major table **0x8021AA94**, custom-collision initializer **0x8007C958**, fixed transition **0x8007C9A8**, and empty terminal entries through **0x8007C9D4**.

**Interpretation and admission:** the responsibility is procedural game actor code. Five exact probes distributed across families 26, 27, 2E, 3A and 48/49 total **820 bytes**, covering table dispatch, signed-byte list iteration, floating arithmetic, initialization/calls and nontrivial contact/state logic. Inspection of all internal families, substantial handlers, original static tables and consistent layouts supports C-lane compatibility beyond those exact bodies. No inspected scoped implementation shows SDK initialization/banner, standalone runtime algorithm, object-vtable dispatch, constructor/destructor or exception/RTTI mechanism requiring a different lane. That is supporting evidence, not proof of a historical `.c` extension: procedural C++ can compile equivalently. Keep confidence medium and retain function-level byte checking.

**Unresolved next work:** correlate registry selectors with model/resource/placement records before assigning asset names; reconstruct common actor and effect/contact layouts and exact helper ABI while matching; trace dormant table usage; resolve the ordinary source-shape difference in the exploratory gravity probe without changing the compiler. There is no evidence here to select another compiler or automatically classify neighboring unresearched code.

## Group 2: common actions 27–30 and effect support

**Observed membership:** actual consumer **0x8000D55C** loads action **+0x91** at **0x8000D6E4**, reads array **0x8021405C**, and calls it at **0x8000D700**. Entries **27..30** at **0x802140C8/CC/D0/D4** contain **0x8007DFB4/0x8007EFF8/0x8007F4C8/0x8007FE48**. The [complete 40-entry action array](artifacts/common-action-table.json) also places action 35 at right neighbor **0x800800A8** and actions 31..34 earlier elsewhere: address order is not action order.

**0x8007DFB4 (384)** handles target-height/context and terrain gates, computes absolute distance and a mode value in r4, then uses actor **+0x92** to call nine-entry array **0x8021AAB0** at **0x8007E10C**. Entries are **0x8007CB6C, 0x8007CD2C, 0x8007CF28, 0x8007D264, 0x8007D540, 0x8007D6D8, 0x8007D898, 0x8007D994, 0x8007DC48**. They combine explicit animation setup/completion, motion, distance/contact tests and common state helpers. Primary exact **0x8007D898 (252)** falls through substage 0 into 1, sets animation using variant `(actor+0x98 & 3)*4`, initializes/decrements a 15.0 timer, tests zero/distance 450.0, selects state, and moves using the frame factor. Its callback has actor in r3, mode in r4 (unused in this particular body), and distance in f1. The mode argument is retained because the dispatcher supplies it; an ignored argument is not grounds to erase the shared interface.

**0x8007EFF8 (1,232)** is common action 28: staged animation, link/effect cleanup and calls to **0x8007E134/0x8007E588/0x8007E8DC/0x8007EC30 (1,108/852/852/968)**. Those four variants branch on actor **+0x93**, choose kind-specific animations, rotate/transform offsets, spawn effects/projectiles through **0x80080BF4/0x80080DB4**, play sounds, and choose completion/combo states. **0x8007F4C8 (2,432)** is action 29 with context/variant gates, paired effect links, timed animation and frame-specific emissions. **0x8007FE48 (608)** is action 30 with six substages, repeated animation/countdown and kind-specific control flag changes before returning to state (1,1).

The first two functions are shared effect support. Exact **0x8007C9D8 (184)** creates effect **0x22C** on model joints 8 and 12; each successful result gets flags **0x01040100**, short **-1**, and float fields **1.2 / 0.1**. **0x8007CA90 (220)** uses related parameters and resets actor marker/control flags. It is directly called by scoped action helpers and by existing right neighbor **0x800800A8** at **0x80080B0C**. Local caller/constant evidence connects these helpers to the common actions, whereas preceding controller 4B's major array ends at empty callbacks.

**Interpretation and admission:** these are common actor animation/motion actions and their shared effects, with **two exact C probes / 436 bytes**, static substage dispatch and substantial ordinary procedural bodies. Calls to the SDK/memory/trig/effect services are dependencies, not a library identity for this block. Preserve the coarse 19-function group and recommend C-lane review. The 252-byte primary is representative control flow/mixed ABI; readiness is not resting on a trivial effect setter.

**Unresolved next work:** recover action/animation names through asset data, establish compatible mixed integer/float signatures for all nine callbacks, and reconstruct effect/link lifetimes before individual promotion. Keep the out-of-scope matrix/vector and effect helpers under their existing owners. The broad responsibility continues into the already prepared right neighbor; this session does not expand or overwrite it.

## Boundaries and alternatives

| Boundary | Evidence and limit |
|---|---|
| **0x80070094** supplied start | Left function **0x80070090** is a four-byte callback in the preceding 25/28/2B family; right is separately registered selector-26 update using major table **0x80219598**. Preserve this existing function/container edge. No original filename break is recovered. |
| **0x8007C9D8** proposed internal cut | Left **0x8007C9D4** is the final empty major slot for selector 4B in **0x8021AA94**. Right begins the paired effect support called by common actions 28/29; following array **0x8021AAB0** belongs to common action 27. This positive change from actor-specific registration to shared action/effect support is stronger than a numeric/address convenience cut. |
| **0x800800A8** supplied end | Left **0x8007FE48** (action 30) ends here; right **0x800800A8** is action 35 in existing `game/common_action35_effect_support_tail`. They share animation/motion/effect responsibilities. This is a required scope edge within the broader action support, not a historical file assertion. |

The full direct-call graph records **zero calls between the two proposed groups**, **784 outgoing sites** to external shared services, and **one direct incoming site** from the right neighbor to **0x8007CA90**. Static data supplies the principal incoming control edges: **266 aligned data words** target scoped function starts, all confirmed to be actual entries, not interior coincidences. The registry/action arrays explain functional ownership even where no direct `bl` caller exists. Absence of a direct call does not prove an original file boundary or absence of a dynamic caller.

Keeping all 220 functions together would preserve coverage but hide the concrete registry-versus-common-action distinction. Splitting at every registered update would manufacture 23-plus original files without source-path evidence. Cuts near **0x8007548C** or **0x8007ADC8** would separate some motion-heavy/event-heavy families, but those transitions have no stronger source-file evidence than many other internal changes. Two broad responsibility units are the defensible preparation plan. The dormant six functions do not justify a fabricated selector or another speculative file.

## Strings, constants and data ownership

Across **783 directly referenced symbol addresses** and a one-level pointer-string survey, no source path, assertion, SDK banner, diagnostic or credible actor/asset name was found. Six printable candidates are float bits; their actual `lfs` users disprove treating them as provenance. Examples: **0x801FC4EC** (`=VwP`, approximately 0.052359879) is loaded at **0x80071124/0x8007114C**; **0x801FC91C** (`A333BH`, first float 11.2) at **0x800760E0**; **0x801FD06C** (`?333`, float 0.7) at **0x8007DC00**. Full addresses/users are in [string-candidates.json](artifacts/string-candidates.json). Known embedded RedHot source paths were traced to their actual outside-scope users in [source-path-xrefs.json](artifacts/source-path-xrefs.json); adjacency cannot name these units. Indirect resource/string references remain possible.

Concrete probe constants are recorded with exact contents: **100.0** at **0x801FC36C**, occupancy delta/speed **6.0 / 0.3** at **0x801FC4BC/C0**, model scalar **1.6** at **0x801FCA58**, double **150.0** (`0x4062C00000000000`) at **0x801FCE38**, and effect parameters **1.2 / 0.1** at **0x801FCF28/2C**. Numeric initialization rows and templates, static arrays, shared target/context records and cached frame globals support the operational interpretation, not an original source filename.

**No data split is proposed.** Original `.rodata [0x801FC36C,0x801FD1F4)` and every existing `.data/.sdata/.bss` owner remain unchanged. Several logical callback arrays share larger canonical symbols; a text responsibility grouping does not prove a corresponding data object/file split. Exact scratch relocation checks use original referenced literals and the canonical helper, which supports data owned by other units. Moving data is unnecessary for this preparation.

## Compiler probes, failures and reproducibility

All probes were written directly as standalone `.c/.h` under the **original** unscaffolded unit, then checked with:

```sh
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/pre_main_03_1 <function>
```

No absent `src` unit was initialized. No flags, oracle, expected instructions or canonical declarations were changed. Successful ordinary-C probes contain no assembly, explicit registers, injected instructions or masked relocation comparisons. The original linked function bytes, relocated compiled bytes, sizes and SHA256 values agree exactly. [compiler-probes.json](compiler-probes.json) records source/header/compiler hashes and each exact receipt; ordinary experiment snapshots remain in scratch for independent recompilation.

| Function | Bytes | Role | Exact source and receipt |
|---|---:|---|---|
| `fn_80070094` | 152 | controller 26 update; corroborating | [C](probes/fn_80070094/fn_80070094.c), [receipt](probes/fn_80070094/result.json) |
| `fn_80070C50` | 224 | **controller primary**: occupancy loop/height | [C](probes/fn_80070C50/fn_80070C50.c), [receipt](probes/fn_80070C50/result.json) |
| `fn_800733FC` | 148 | controller 2E initializer; corroborating | [C](probes/fn_800733FC/fn_800733FC.c), [receipt](probes/fn_800733FC/result.json) |
| `fn_80077468` | 144 | controller 3A initializer; corroborating | [C](probes/fn_80077468/fn_80077468.c), [receipt](probes/fn_80077468/result.json) |
| `fn_8007BB24` | 152 | controller 48/49 contact/distance response; corroborating | [C](probes/fn_8007BB24/fn_8007BB24.c), [receipt](probes/fn_8007BB24/result.json) |
| `fn_8007C9D8` | 184 | conditional two-effect support; corroborating | [C](probes/fn_8007C9D8/fn_8007C9D8.c), [receipt](probes/fn_8007C9D8/result.json) |
| `fn_8007D898` | 252 | **common-action primary**: animation/timer/motion, mixed ABI | [C](probes/fn_8007D898/fn_8007D898.c), [receipt](probes/fn_8007D898/result.json) |

The two primary probes total **476 bytes**. Seven distinct exact probes total **1,256**, distributed over the controller range and common-action responsibility. This establishes compatibility with the pinned current lane, not which historical ProDG release produced the whole DOL. It does not classify the callees' compilers or imply every future function will be easy to match.

Exploratory **0x80071E88** remains unmatched: the last candidate is 132 bytes versus original 128, with branch/layout differences. Initial relational forms also differed in unordered floating comparison handling. Its three attempts remain in scratch/[attempt history](artifacts/probe-attempt-history.json); it is not a qualifying probe and no unsupported compiler conclusion is drawn. Initial store-order and target-address-shape differences in successful probes were resolved using ordinary C and independently fresh exact comparisons. Byte equality alone does not establish complete shared ABI or structure declarations; the probes' offset macros are measured partial interfaces, not final actor/effect types.

Local evidence generators write only within this session. `analyze.py` regenerates the DOL-checked inventory and whole-game static references; `survey.py` decodes the registry and raw referenced symbols; `evidence.py` refines logical arrays, resolves indirect sites, checks neighboring/callee bytes and strings; `map_functions.py` creates complete annotated maps; `archive_probes.py` preserves exact C/header/notes and compact receipts. `restore_probes.py` can restore missing qualifying scratch pairs from the archives without overwriting different current work. `validate.py` performs read-only validation.

```sh
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_03_1-0c101f22/analyze.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_03_1-0c101f22/survey.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_03_1-0c101f22/evidence.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_03_1-0c101f22/map_functions.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_pre_main_03_1-0c101f22/validate.py
```

Generated instruction/reference inventories stay under `artifacts/`; preserve the generators, report/maps, C/header/notes and compact compiler/coverage receipts as durable research. This report never treats a regenerated table as a canonical symbol/ownership edit.

## Validation and application disposition

[coverage.json](coverage.json) records a passing read-only `harness.regions.validate_plan` check: unique new unit names, all 220 functions exactly once, correct function-boundary coverage, no bisected body, fragment/JSON agreement, no data ownership proposal, seven archived/current exact candidates, and unchanged oracle/compiler input hashes. All seven compiled bodies also equal their corresponding original DOL bodies. [Original input validation](artifacts/validation.json) independently covers the complete requested 65,556 bytes; [related validation](artifacts/related-validation.json) covers twenty external boundary/interface bodies.

The supplied [proposal.json](proposal.json) and [proposal.splits.txt](proposal.splits.txt) are the concrete application plan. **Both groups recommend `factory_ready: true` with medium confidence, subject to independent review.** No unsupported remainder is concealed: the remaining uncertainties concern asset/original-file names, complete declarations, dormant-table reachability and ordinary per-function matching. Their observed operations and compiler/language compatibility support retaining them in the coarse groups rather than creating speculative files or labels.

The harness must independently recompile **0x80070C50** and **0x8007D898**, assess the surrounding substantial bodies and naming/boundary limits, wait for canonical coordinator/dedicated claims to be idle, preserve existing source/history/symbols/data ownership, create only approved new text scaffolds, and pass the full native DOL comparison plus original checksum before admission. This standalone session ran no full build and makes no relink claim for unapplied ownership. If review finds a function or subrange requiring an unsupported compiler/language adapter, retain it explicitly outside admission and preserve these receipts; do not alter the compiler pin to force the queue.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 220,
  "new_units": [
    "game/stage_actor_controllers_26_4b",
    "game/common_actions27_30_effect_support"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_03_1-0c101f22/report.md",
  "usage": {
    "input_tokens": 7821380,
    "cached_input_tokens": 7507584,
    "cache_write_input_tokens": 0,
    "output_tokens": 45425,
    "reasoning_output_tokens": 13527
  }
}
