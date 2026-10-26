# unknown/pre_main_05_0: actor controllers and shared actor services

Session `ab53ffd0`, 2026-10-25. **Proposed only; no splits applied, source promoted or factory tasks created.** All **237 functions / 69,016 bytes (0x10D98)** in `.text [0x8009A538,0x800AB2D0)` are accounted for by four reconstructed gameplay/actor-service groups. **Thirteen standalone ordinary-C probes reproduce 2,704 linked bytes exactly** using unchanged **ProDG 3.9.3 `-c -O3`**. Recommend all four groups for independent game C admission review. Readiness is this research recommendation, not completed admission or a proof of original source-file boundaries.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Disposition / confidence |
|---|---|---|---:|---:|---|---|
| `game/actor_controllers_91_tail_9f` | `0x8009A538` | `0x8009F0F8` | 59 | 19,392 | `fn_8009D34C`, 180 | game C compatible; ready recommendation; medium |
| `game/actor_lifecycle_combat_support` | `0x8009F0F8` | `0x800A4344` | 78 | 21,068 | `fn_800A270C`, 428 | game C compatible; ready recommendation; high for responsibility |
| `game/actor_controllers_a0_a4` | `0x800A4344` | `0x800AA66C` | 94 | 25,384 | `fn_800A4344`, 276 | game C compatible; ready recommendation; medium |
| `game/actor_controller_a5_front` | `0x800AA66C` | `0x800AB2D0` | 6 | 3,172 | `fn_800AA73C`, 296 | game C compatible; ready recommendation; medium |

[proposal.json](proposal.json) and the [text-only split fragment](proposal.splits.txt) are the application plan. The [complete function map](function-map.md) has one ascending row for every original function, with exclusive end, size, family, reconstructed responsibility and state-table membership. The [internal family map](families.md) explains twelve responsibility domains inside the four proposed units. No unknown remainder is needed on the current game C compatibility evidence. Unknown historical filenames, identities, detailed field types and function semantics remain explicit limits within these groups; they do not by themselves imply an unsupported compiler/language segment.

All proposed unit names are **new responsibility names**. Hexadecimal selectors are observed registry indices, not recovered character names, model IDs or original filenames. `tail`/`front` acknowledge that the supplied outer boundaries cut continuing controllers. No symbol rename or data split is proposed. Final read-only validation **passed**: exact ascending ownership, canonical symbol extents, original-DOL instructions, all thirteen current scratch/archive/receipt inputs, unique unused unit names, strict JSON and all local report links agree; protected source/config/tool inputs remain unchanged.

## Inputs, prior research and restrictions

Read before decisions: `AGENTS.md`, `research.md` including mixed-toolchain and selected-compiler evidence, `.agents/skills/identify-decomp-region/SKILL.md`, current config/splits/symbol map/compiler settings and the latest canonical journal via `python3 tools/decomp_journal.py show`.

Relevant earlier work was read first: [immediate preceding 91/96/B9 front](../unknown_pre_main_04_1-c8901159/report.md), [immediate following A5 tail/A7/A8/A9 front](../unknown_pre_main_05_1-45ff391b/report.md), [later A9 tail and controller families](../unknown_pre_main_05_2-3e54a2f9/report.md), and [earlier actor registry/ABI study](../unknown_pre_main_00_1-475c6856/report.md). Their registry/field clues were independently checked against original instructions/data here. Their matches are context, not counted among this session's thirteen probes. The journal's allocation-label finding supports the operational EM/OM/ESP pool labels; it does not establish original C declarations.

Primary inputs are `build/GVJE08/asm/unknown/pre_main_05_0.s`, its original split ELF, whole-game original split assembly, authoritative symbols/splits, and `out/P-GVJE/sys/main.dol`, SHA1 **d146bb1d3ee33a3350a5c22117f64b65cd19296d**. [Original-input validation](artifacts/validation.json) checks exact contiguous scope coverage and equality of every scoped assembly instruction with this DOL. [coverage.json](coverage.json) adds authoritative symbol extents, proposal/schema/fragment/map agreement, current probe inputs and exact comparison receipts. These are original-input and scratch checks, **not** a full DOL relink/build claim.

The whole-game scan deduplicates **276 retained/superseded assembly addresses**, requires their bodies/sizes to agree and prefers current split ownership. It avoids counting old anonymous files as additional callers. The scoped map has **729 distinct symbol-referenced addresses**, **207 aligned data words targeting scoped function starts**, plus two words equal to interior instructions, and **2,599 incoming direct call sites** (128 inside the original scope, 2,471 outside). No scoped `bctr` indirect tail branch occurs. Static scans can miss aggregate/interior strings, computed resource references and dynamic callback paths. No Ghidra program, donor source, runtime trace, external signature or internet asset identification was used.

All session edits are confined to this supplied research directory and `scratch/unknown/pre_main_05_0/`. Pre-existing unrelated source/config edits were observed and preserved. Canonical source, splits/symbols, manifest, compiler pin, oracle/tools, original inputs, shared build outputs and queue were not edited. No promotion, Ninja/full build, download, commit or nested agent ran. Only the read-only `functions_in_scope` and `validate_plan` harness helpers are used for final validation; the queue-opening `scope` and application functions are not called. The skill's generic index-update advice is superseded by the explicit edit restriction. No journal entry was added: the conversion/store-order observations repeat existing lessons rather than establish a rare general finding.

## Observed actor ABI, tables and language evidence

The two-word callback registry is **0x8021CFC8**, 256 selector pairs. Its first word is one symbol and its remaining 2,044 bytes another (`0x8021CFCC`); symbol extents do not make the latter an independent 511-method vtable. **0x8009F5FC** loads actor selector **+0x9A**, **0x8009F60C** scales it by eight, and **0x8009F618** invokes the first registry word. **0x8009F984** invokes secondary/primary words at **0x8009FA2C/0x8009FA44**. **0x8009FB28** invokes the secondary word at **0x8009FB80**. Contact-body behavior supports the operational update/contact descriptions; the registry itself stores plain callback addresses.

**0x8009F984** reads context pool/count **+0x04/+0x38**, computes **0x1270-byte** stride at **0x8009F9A0**, and advances records at **0x8009FAA4**. **0x8009F25C** clears and links that EM pool; **0x8009F65C** separately visits OM records through context **+0x08/+0x3C** at stride **0xA88**, while **0x8009FF1C** visits ESP records through **+0x10/+0x44** at stride **0x388**. These measured differences prevent inferring pool identity merely from a shared state-byte offset.

State fields are major/action/substage/auxiliary-substage **+0x90/+0x91/+0x92/+0x93**. Original transition helpers **0x800FE8C0/0x800FE8D8** corroborate these writes. Kind **+0x94**, subtype **+0x95**, and registry selector **+0x9A** are distinct. Shared fields include position **+0x60..+0x68**, orientation **+0x6C..+0x74**, scale **+0x78..+0x80**, model **+0x84**, flags **+0x8C/+0x7A8**, contact record **+0x5E8** with contact count **+0x102**, health **+0xFAC**, active-list link **+0x784**, and various ESP/actor links. Context pointer **0x803381B0** supplies suspension **+0x52430**, frame snapshot **+0x52478**, frame factor **+0x52484**, freeze flag **+0xA80 & 0x2000** and difficulty/character selection fields from the journal. **0x802C6280** is the shared player/target-like record. Layout facts do not recover a complete type or original variable names.

All **33 indirect call sites** were traced. **26** use fixed global major/action/substage arrays, **four** use the plain global actor registry, and **three** invoke explicit callback arguments. The latter are the two branches of **0x800A22D0** and one call in **0x800A457C**:

- **0x800A22F4** copies incoming **r4** to r10; **0x800A2344/0x800A2358** move that callback into LR before calls **0x800A2348/0x800A235C**. Forwarder **0x800A23F8** only supplies final mode zero. Concrete caller **0x8001171C** supplies callback **0x80012E44** in r4 at **0x80011824/0x8001182C**, then calls the forwarder at **0x8001183C**; another branch repeats this at **0x80011848..0x80011860**.
- **0x800A4590** saves the actor and **0x800A4594** copies incoming callback r4 to r10. **0x800A45C0** loads LR from that explicit callback and **0x800A45CC** invokes it. A0 initializer supplies local helper **0x800A5A8C** at **0x800A44C4/0x800A44D0**, then calls at **0x800A44E0**.

No scoped indirect site loads a method from an object vtable. Substantial bodies operate on explicit state bytes, contact data, position vectors, health, timers and fixed resource/effect IDs. Numeric template copies, float conversion biases and matrix clients have concrete gameplay uses. No scoped RTTI/EH/constructor machinery, SDK implementation or middleware identity was observed. Combined with thirteen exact ordinary-C reproductions, this supports **compatibility with the pinned game C lane**. It does not prove that historical sources could not contain C++ syntax, or uniquely distinguish ProDG 3.9.3 from every other historical release. External SDK/math/audio callees retain their separate classifications.

## Interpretations and hypotheses

Observed facts are instruction bytes, function extents, actual reference/call PCs, decoded registry/table words, field offsets and complete scratch comparisons. Terms such as actor, contact response, target-health display and controller are reconstructed responsibilities inferred from those operations and their callers; they are not recovered source identifiers. Original file organization, actor/character identities, full field declarations and exact historical toolchain release remain hypotheses. No speculative character, enemy, boss or stage name is used to set a split. The lack of scoped vtable/EH evidence is bounded negative evidence; positive procedural bodies and independent exact C probes are the basis for lane compatibility.

## Group 1: 91/96/B9 tail and four smaller aliased families

These five internal families are retained as one coarse 59-function unit. The names record callback registration, not a claim that they shared an original source file.

| Family | Scoped text interval | Functions | Main evidence |
|---|---|---:|---|
| 91/96/B9 tail | `0x8009A538..0x8009CE80` | 15 | Earlier update/action dispatchers use `0x8021C944/0x8021C960`; terminal array `0x8021C9E0` |
| 94/E5 | `0x8009CE80..0x8009D1A0` | 9 | Registry pairs `0x8021D468/0x8021D6F0`, major array `0x8021CBF4` |
| 56/99/9A/9B/B6 | `0x8009D1A0..0x8009D758` | 7 | Five aliased registry pairs, major array `0x8021CE40` |
| 8C/9C/9D/AB/AC/B1 | `0x8009D758..0x8009E9A4` | 17 | Primary callback aliases, major/action arrays `0x8021CE94/0x8021CEB0` |
| 9F | `0x8009E9A4..0x8009F0F8` | 11 | Registry `0x8021D4C0`, major/action arrays `0x8021CF9C/0x8021CFB8` |

**91 continuation.** Earlier **0x80099F94** references major array **0x8021C944** at **0x8009A04C/0x8009A050**. Earlier **0x8009A500** references ten-entry action array **0x8021C960** at **0x8009A510/0x8009A514**. Its first word is exactly scope start **0x8009A538**; entries 3/5/6 reuse **0x8009B938**. Scoped **0x8009CDC4** sets flag 0x1000 and dispatches seven-entry **0x8021C9E0** (all entries reuse **0x8009CE0C**). The final major callbacks **0x8009CE34/44/6C/7C** remain part of that same family.

The initial large actions share randomized angular motion, gravity/floor clamp, scales, contact geometry and terminal effects. **0x8009B300 (1,592 bytes)** has three substages, growing scale, wrapped rotation, explicit vector/matrix calls, contact submission and alpha removal. **0x8009C30C (784)** combines growth, movement, target-state-dependent contact and timed fade. **0x8009CA88 (828)** stages gravity/impact, delay, contact and fragmentation. **0x8009AE8C (1,140)** is the local five-way fragmentation helper, selecting ESP IDs **0x822F..0x8233**, random model-relative offsets/velocities and per-mode terminal feedback. Actual direct callers **0x8009A99C/0x8009CA88** tie it to these actions; adjacency alone is not the membership argument.

**94/E5.** **0x8009CEDC (432)** chooses animation parameters by subtype, allocates attached ESP **0x203**, configures scalar/flag fields, then transitions to major one. **0x8009D08C (244)** changes visibility from context flags, updates animation, rotates with the frame factor and decreases alpha or marks removal. Its complete ordinary-C probe matches all bytes, including signed float conversion and the unsigned byte-range comparison. The latter needed a signed integer temporary for conversion and an explicitly unsigned comparison; the initial nonexact attempts remain in scratch and are not separate admitted matches.

**Aliased 99 family.** **0x8009D1A0 (428)** performs suspension/dispatch, subtype-dependent contact descriptor submission, player-state gating and cooldown/model work. Exact **0x8009D34C (180)** interprets contact count/flags and subtype, calls shared damage and routes zero health to major three. **0x8009D4CC (648)** copies two numeric event tables, sets a context completion bit, selects subtype/B6 feedback, creates ESP **0x126** and calls shared terminal feedback. Subtypes 2/3 with positive health instead return to major one. These table-copy loops are ordinary data handling, not inferred constructors.

**Aliased 8C family.** **0x8009D758 (356)** maintains gravity/bounce and attachment cleanup, then dispatches **0x8021CE94**. **0x8009DA7C (1,772)** uses six substages: proximity approach, model attachment, quadratic motion, bitset-gated completion, detach/return and final sound/state handling. Helper **0x8009E47C (172)** implements the quadratic endpoint/control interpolation and derivative fields; **0x8009E680 (612)** follows a linked model transform, adds a sinusoidal bob and caches detach positions. **0x8009E168 (620)** performs B1-specific beam/feedback effects toward kind B7. **0x8009E528/0x8009E544** set/clear context **+0xA8C & 0x2000** and global actor pointer **0x802C7234**; they do not alone identify a character state. Exact **0x8009E59C (228)** independently covers a complete three-stage interpolated return/countdown/transition. Local attachment helper **0x8009E564** also has a caller in shared service **0x800A016C**, a documented cross-group reuse rather than proof of another historical file boundary.

**9F.** **0x8009EAC4 (484)** initializes health 30,000, creates a CE child and ESP **0x11C**, and sets subtype-dependent contact/visibility flags. **0x8009E9A4 (284)** maintains the child height, state dispatch, cleanup and contact/model work. **0x8009EEB4 (364)** stages visibility flags using timer modulo six; **0x8009F020 (208)** resets cooldown and chooses sound/next state. The two empty functions at **0x8009F0F0/F4** finish its major table.

**Disposition and limits.** Four exact probes span 724 bytes and four of the five internal families, including contact and float state handlers; substantial 9F and large 91 actions corroborate the procedural layout. Recommend the whole aggregate for game C admission. Do not infer original filenames or asset names from these selectors. Next: correlate placement/model/resource records to selectors, recover complete attachment/contact types, and preserve the already established 91 front and all external alias users. A larger 91 fragmentation/action probe would provide additional codegen evidence if the independent reviewer asks for a narrower family-specific result.

## Group 2: shared lifecycle, scheduling, lookup, combat and effect support

This 78-function region differs operationally from the surrounding table-registered controllers. It creates and enumerates records, schedules callbacks and implements services called across the game. The [incoming-call counts](artifacts/incoming-call-counts.json) and [cross-boundary call PCs](artifacts/cross-boundary-calls.json) preserve this evidence.

**Spawning, pools and scheduling.** **0x8009F0F8 (356)** accepts a spawn descriptor/resource row, checks completion bits, allocates through **0x8019C478**, loads/applies initialization resources, sets selector bits and cleans up on failure. **0x8009F3C4 (292)** builds the descriptor from explicit GPR/FPR parameters, creates it, runs its initial callback and optionally adds children. Its **507 direct call sites across 200 functions** establish shared service use. The related **0x8009F350/0x8009F4E8** accept an existing descriptor or omit the immediate-update step. Mixed integer/float ABI must remain explicit; a byte match of an argument-transparent wrapper would not establish it.

**0x8009F25C (244)** clears/links the EM pool; **0x8009F65C (272)** separately handles unattached EM/OM records. **0x8009F5E4/0x8009F984/0x8009FB28** are the registry scheduling/snapshot passes described above. Lookup/count functions **0x8009F76C..0x8009F984** and active-list variants **0x800A1BEC..0x800A1DF8** filter kind, subtype, flags or self. Exact **0x8009F844 (96)** traverses the original pool using a signed-short index. Exact **0x800A1D10 (156)** follows the active list, excludes self, tests flags **0x100007 == 7**, calls float distance helper **0x800E90A4**, and keeps the nearest actor under **9,000,000.0f** from **0x801FEC84**. Three actual callers include A0 action **0x800A5578 at 0x800A55A8** and earlier controllers at **0x800828A0/0x80089438**.

**Filtering and target selection.** **0x8009FC80..0x800A00E0** reset/append/evaluate actor and ESP filter arrays, each with up to sixteen entries; **0x8009FCA0 (544)** also checks parent kind/variant and special category masks. **0x800A1240 (736)** and **0x800A1520 (608)** collect eligible active-list actors, check screen-space bounds and exclusion-list membership, compute planar distances and sort pointer arrays **0x802C60A4/0x802C6184**. **0x800A3BF0 (580)** sorts by distance/height and assigns per-side ranks/counts. These are actor-selection services, not library `qsort` implementations.

**Combat.** Primary exact **0x800A270C (428)** derives damage from contact count/records, actor multiplier **+0x1058**, passed amount and integer division by 100. It applies context character-code 6, mode/difficulty-related flags, contact multipliers, major/action modifiers, then updates health **+0xFAC** and counters **+0x1054/+0x1056** and notifies the player-like record when this actor is its target. Its 80 direct call sites and full exact C reconstruction support a shared damage service. **0x800A28B8** applies global damage multiplier/override. **0x800A0740 (64)** separately applies the context difficulty 2/3 health increase.

Representative large **0x800A29A8 (1,904)** selects hit sounds, derives contact multipliers/flags, handles special context/player conditions, and routes death/reaction major/action states. Its direct caller is common actor action **0x800FB054 at 0x800FB4A4**; one caller does not make this part of a neighboring local controller. **0x800A214C** handles periodic health decrement; **0x800A2260..0x800A26D0** maintain response countdowns, explicitly supplied callbacks, linked effects and response-mode gates. The ordinary callback arguments and shared actor layout are positive C-compatibility evidence.

**Effects, display and teardown.** **0x800A0DB0 (1,000)** divides an amount using halfword denominations at **0x801FEBE8**, emitting ESP pieces with randomized positions/velocities and actor payload. The numeric divide/remainder and `0x4330` float-conversion constants are inside a concrete effect client. **0x800A0430 (784)** and **0x800A1780/0x800A1924** generate and configure model/contact-relative ESPs with original actor/state payloads. **0x800A3350 (1,352)** uses target health, segmented values, colored vertices and primitive client **0x80009BF4** to update a target-health display; this calls the primitive service rather than implementing a Dolphin renderer. **0x800A3898** constructs overlap query geometry. **0x800A39E0/0x800A3B84** release effect links; the latter visits 32 links and validates ID **0x122**.

**0x800A402C (80)** calls sound/effect/geometry/allocator cleanup functions and has **90 direct sites across 89 functions**. **0x800A3E34..0x800A3F44** are health/contact/cooldown helpers, while **0x800A42C4 (68)** selects animation resources and is used at **210 direct call sites**. **0x800A4308 (60)** resets actor motion/position/reference-height flags for scripted callers at **0x801740D8/0x801748BC/0x8017B6D4/0x8017D3E8**, supporting its placement at the service tail rather than in A0.

**Disposition and limits.** Three independent exact probes cover **680 bytes** of lookup, float list search and the substantial damage calculation. Full service survey and large-handler/caller evidence support admission of all 78 as game C compatible. High confidence concerns the shared actor-service responsibility, not an original file named `actor_lifecycle_combat_support.c`. Next: reconcile mixed spawn GPR/FPR signatures with original callers and allocator initialization, recover EM/OM/ESP/contact types and bounded filter arrays, distinguish screen-distance versus world-distance helpers, and verify each future function separately. No current unknown/runtime/SDK/C++ adapter blocker was established for this segment.

## Group 3: five A0 through A4 controller families

| Family | Text interval | Functions | Registry pair | Major / nested arrays |
|---|---|---:|---|---|
| A0 | `0x800A4344..0x800A5BC0` | 19 | `0x8021D4C8` | `0x8021D7C8 / 0x8021D7E8 / 0x8021D80C` |
| A1 | `0x800A5BC0..0x800A6014` | 11 | `0x8021D4D0` | `0x8021D9B0 / 0x8021D9D0 / 0x8021D9D8` |
| A2 | `0x800A6014..0x800A7AE8` | 18 | `0x8021D4D8` | `0x8021DB3C / 0x8021DB58 / 0x8021DB64` |
| A3 | `0x800A7AE8..0x800A7C80` | 7 | `0x8021D4E0` | `0x8021DE20` |
| A4 | `0x800A7C80..0x800AA66C` | 39 | `0x8021D4E8` | `0x8021DE3C / 0x8021DE58 / 0x8021DEE4` plus substage arrays |

**A0.** Exact **0x800A4344 (276)** copies frame state, handles suspension/per-actor gate, height clamp, freeze/static major dispatch, removal and three contact submissions. **0x800A445C (288)** selects subtype-dependent flags/health and supplies local callback **0x800A5A8C** to response helper **0x800A457C**. Large **0x800A4824 (1,268)** performs transformed approach, alpha growth, turn acceleration, departure and contact/removal conditions; **0x800A4D18 (1,088)** is a related approach/departure path. **0x800A51BC (956)** adds target distance/timeout and heading setup. **0x800A5578 (824)** uses the shared exact nearest-actor helper, updates model-relative destination, chases it and submits contact before death/removal. **0x800A58B0** stages scale growth/alpha fade/removal. Static arrays and actor-local helper ownership close the family at **0x800A5BC0**; the callback relationship, not address proximity alone, retains the ESP helper after the empty callbacks.

**A1.** Independent exact **0x800A5BC0 (244)** covers update/clamp/freeze/major dispatch/contact/cleanup. **0x800A5D38 (312)** implements appearance, linked-parent flag wait, alpha fade and removal with animation updates; **0x800A5E70** provides the other action. The common response table at **0x8021D9D8** repeats **0x800A5FA0**. Shared secondary callback **0x800C25B8** remains out of scope and is not moved.

**A2.** **0x800A6014 (408)** maintains gravity/height/state/contact/effects. **0x800A61AC (300)** interprets contact, damage, saved-state recovery and death/reaction paths. **0x800A63E4 (896)** stages linked-parent signals **+0x1070**, health snapshots, effect generation and a child request through A9 helper **0x800B10A8 at 0x800A65BC**, then updates linked geometry from frame displacement. It shares services with A9 without establishing common source ownership. **0x800A6CB8/0x800A7008/0x800A7384** combine explicit reaction/animation, motion, cooldown and recovery. **0x800A7714 (920)** handles terminal randomized model effects, amount emission and disposal. Their procedures and calling conventions agree with the surrounding exact C controller samples; A2's larger actions were inspected, not claimed as exact compiler matches.

**A3.** This compact seven-function family still has its own registry/state array. Exact **0x800A7BA0 (100)** initializes health 30,000 and contact fields, applies measured masks, increments major state and changes visibility. The remainder is a gated primary update, empty callbacks, shared contact submission and cooldown/state reset. The initializer is corroborating evidence within a larger multi-probe aggregate; its size alone is not used to identify a compiler family.

**A4.** Exact **0x800A7E48 (176)** tests major states/contact predicate/gates, applies damage, updates a context aggregate and selects a terminal state on negative health. Initializer **0x800A7FD8 (212)** installs templates and ESP **0x2C8**. Actions use fixed arrays **0x8021DE58/0x8021DE80/0x8021DE8C/0x8021DEA4/0x8021DEB8/0x8021DECC**, chosen by action/mode/substage bytes. **0x800A8F74 (1,052)** has up to twelve auxiliary substages of vector-based approach/retreat, variable speed, linked effects and state transitions. **0x800A9904 (668)** grows/changes an effect, copies a 56-byte contact descriptor from inside **0x8021DF60**, checks other active A4 actors, then fades/removes. That concrete copy/use relationship does not imply C++ construction. **0x800A9C30 (264)** limits repeated recovery and restores saved states with randomized depth jitter. **0x800AA2FC (660)** clamps per-axis attached-effect scale and optionally drives a sinusoidal scalar. Final **0x800AA590 (220)** allocates/configures a positioned ESP and is called by A4 vector helper **0x800A84C4**.

**Disposition and limits.** Four independent exact probes cover **796 bytes** across A0/A1/A3/A4, and substantial A2 and A4 inspection extends beyond easy updates. Recommend all 94 functions as game C compatible. Keep five families in one coarse aggregate; split evidence identifies callback domains, not five historical files. Next: trace A0-A4 model/placement identity, fully define templates/linked actor and ESP lifetimes, verify A2/A9 mixed helper ABI and A4 float/vector interfaces, then consider finer names only with stronger resource/source evidence.

## Group 4: A5 front, continuing into existing tail

Registry pair **0x8021D4F0/0x8021D4F4** contains update **0x800AA66C** and response **0x800AA73C**. Major array **0x8021E0E8**, referenced at **0x800AA6A8/0x800AA6AC** and invoked at **0x800AA6C0**, contains initializer **0x800AA864**, action wrapper **0x800AAB48**, and cleanup/empty callbacks in the existing following A5 tail. Five-entry action array **0x8021E164**, referenced at **0x800AAB58/0x800AAB5C**, contains scoped **0x800AB000/0x800AAB80** and later **0x800AB2D0/0x800AB9A4/0x800ABB84**. Callback order is not source-address order.

Primary exact **0x800AA73C (296)** selects damage by subtype and contact mask, applies common damage, handles zero health and a threshold of 749, then chooses a reaction or restores all four saved state bytes. Exact **0x800AA66C (208)** independently covers suspension/dispatch, motion flag handling, two contact submissions and model work.

**0x800AA864 (740)** initializes flags, health 1,000, subtype-specific state, numeric position rows **0x8021E104/0x8021E144**, and an E9 linked child. **0x800AAB80 (1,152)** has three substages of target-relative placement, subtype-specific heights, vector flight, scale/flag change and exit routing. **0x800AB000 (720)** has four substages of traversal, timer-controlled child creation, distance checks, angular descent and alpha transitions. It calls existing tail child helper **0x800AC39C at 0x800AB110**. Immediate out-of-scope **0x800AB2D0** is the next motion action in the same array, and also uses the same numeric row objects as initialization. These are substantive continuity facts, not evidence of a historical source boundary at the supplied end.

**Disposition and limits.** Two exact probes cover 504 bytes; initializer and both large actions were inspected fully. Recommend all six functions for game C admission as a reconstructed A5 front. Preserve `game/actor_controller_a5_tail` and its existing source/history. Next recover resource/placement identity, reconcile front-tail fields and spawn signatures, and investigate full A5 behavior without extending the authorized text ownership.

## Boundary reasoning and alternatives

| Proposed edge | Left-side evidence | Right-side evidence | Interpretation |
|---|---|---|---|
| `0x8009A538`, supplied start | Earlier `0x8009A500` action dispatcher ends here | First entry of that same `0x8021C960` action array | Authorized internal controller cut; first aggregate explicitly includes a tail |
| `0x8009F0F8` | Empty `0x8009F0F4` completes 9F's `0x8021CF9C` major entries | Spawn-descriptor/resource allocator wrapper, followed by pool initialization and widely used spawn/lookup/update services | Strong reconstructed controller-to-shared-service boundary |
| `0x800A4344` | Script-used motion-reset helper `0x800A4308` ends here; preceding shared cleanup/animation services have many external callers | Registered A0 primary callback, own state arrays/templates and complete local action family | Strong shared-service-to-controller boundary |
| `0x800AA66C` | A4 effect helper `0x800AA590` ends here and has actual A4 caller | Registered A5 update/response, distinct major/action/numeric-row arrays that continue into existing tail | Strong controller-domain boundary; useful separate continuing A5 front |
| `0x800AB2D0`, supplied end | A5 motion/spawn action `0x800AB000` ends here | Another entry of the same A5 action table | Authorized internal A5 cut, not original-file evidence |

One monolithic actor-code unit would discard the highly useful shared-service boundary and both continuations. Conversely, splitting all twelve internal domains would overstate historical file evidence and needlessly fragment tiny callback families. The four groups preserve coherent operational responsibilities. Cross-boundary calls (services, explicitly passed effects callbacks, A2/A9 child requests and front-tail helpers) are expected and saved; they constrain finer claims but do not undermine these coarse classifications.

## Strings, constants and data ownership

Strict extraction at referenced symbol starts finds **zero directly referenced ASCII string objects** of at least eight printable characters. All six known embedded RedHot source paths were followed to their actual users in [source-path-xrefs.json](artifacts/source-path-xrefs.json); none is referenced by scoped code. Nearby string-table location does not recover a filename, SDK banner or middleware identity here. Interior/aggregate or dynamically reached strings remain a limitation. Short printable float encodings are not counted as strings.

Concrete constants/tables include 91 fragmentation ESP IDs, 94 effect/alpha/rotation constants, quadratic-motion coefficients, **0x801FEBE8** denomination halfwords, **0x801FEC84 = 9000000.0f** nearest-search threshold, copied contact templates, static callback arrays and A5 numeric rows. Their actual load/user PCs are saved in [referenced data](artifacts/referenced-data.json), [shared xrefs](artifacts/shared-data-xrefs.json), [referenced tables](artifacts/referenced-tables.json), [raw callback pointers](artifacts/function-pointer-xrefs.json) and the instruction survey. The binary's template/literal object extents are not asserted to equal original source declarations.

Two additional aligned words at **0x80240A44/0x80249000** equal interior instruction addresses **0x800A0200/0x800A0208**. They have no established callback use and are retained only as raw code-looking values, not promoted into function-table evidence.

**No data split is proposed.** Existing `.rodata [0x801FE780,0x801FF368)` remains with `unknown/pre_main_05_0`; registry/state/template `.data`, global pool/context `.bss` and small-data caches remain with current owners. Earlier 91 actions refer to data shared with their existing front; the global registry spans nearly all actor families; A5 rows also serve the existing tail. These relationships argue against mirroring text bounds into data ownership. Existing literal relocation support checks referenced exact contents/widths and maps cross-owner constants without moving original data.

## Compiler probes, receipts and admission conditions

Standalone `.c/.h` files were written directly under `scratch/unknown/pre_main_05_0/`; no absent unit source was initialized. Every command was `python3 tools/decomp_function.py try unknown/pre_main_05_0 <function>`, with no flag/version overrides or promotion. Each exact receipt compares the complete compiled and relocated body to original linked instructions, including literal references, small-data operands, branch/call targets and all original bytes. No instruction operand was copied/masked, no inline assembly/forced-register trick was used, and no compiler setting was changed.

| Function | Bytes | Evidence role | Durable inputs / receipt |
|---|---:|---|---|
| `fn_8009CDC4` | 72 | 91-tail flag/static-dispatch corroboration | [C](probes/fn_8009CDC4/fn_8009CDC4.c), [receipt](probes/fn_8009CDC4/result.json) |
| `fn_8009D08C` | 244 | 94/E5 context/rotation/alpha action | [C](probes/fn_8009D08C/fn_8009D08C.c), [receipt](probes/fn_8009D08C/result.json) |
| `fn_8009D34C` | 180 | Group 1 primary contact/damage routing | [C](probes/fn_8009D34C/fn_8009D34C.c), [receipt](probes/fn_8009D34C/result.json) |
| `fn_8009E59C` | 228 | Three-stage interpolated return | [C](probes/fn_8009E59C/fn_8009E59C.c), [receipt](probes/fn_8009E59C/result.json) |
| `fn_8009F844` | 96 | Pool lookup | [C](probes/fn_8009F844/fn_8009F844.c), [receipt](probes/fn_8009F844/result.json) |
| `fn_800A1D10` | 156 | Float nearest-actor list search | [C](probes/fn_800A1D10/fn_800A1D10.c), [receipt](probes/fn_800A1D10/result.json) |
| `fn_800A270C` | 428 | Group 2 primary full damage calculation | [C](probes/fn_800A270C/fn_800A270C.c), [receipt](probes/fn_800A270C/result.json) |
| `fn_800A4344` | 276 | Group 3 primary A0 update | [C](probes/fn_800A4344/fn_800A4344.c), [receipt](probes/fn_800A4344/result.json) |
| `fn_800A5BC0` | 244 | Independent A1 update | [C](probes/fn_800A5BC0/fn_800A5BC0.c), [receipt](probes/fn_800A5BC0/result.json) |
| `fn_800A7BA0` | 100 | A3 initializer corroboration | [C](probes/fn_800A7BA0/fn_800A7BA0.c), [receipt](probes/fn_800A7BA0/result.json) |
| `fn_800A7E48` | 176 | A4 contact/health response | [C](probes/fn_800A7E48/fn_800A7E48.c), [receipt](probes/fn_800A7E48/result.json) |
| `fn_800AA66C` | 208 | Independent A5 update | [C](probes/fn_800AA66C/fn_800AA66C.c), [receipt](probes/fn_800AA66C/result.json) |
| `fn_800AA73C` | 296 | Group 4 primary A5 response | [C](probes/fn_800AA73C/fn_800AA73C.c), [receipt](probes/fn_800AA73C/result.json) |

[compiler-probes.json](compiler-probes.json) records input hashes, receipt paths, statuses, sizes, compiler settings and equal linked hashes. All thirteen current sources/headers match their exact experiment snapshots and durable archives. Earlier scratch failures are retained: wrong guessed nearest threshold was rejected by the literal mapper; raw unsigned-byte-to-float spelling selected a different conversion bias; one intermediate signed comparison differed by one byte; independent clamp-store order and incorrectly decoded rotate-mask constants were corrected with fresh ordinary checks. These are source reconstruction corrections, not evidence for switching the compiler. There is no current nonexact probe presented as an admission proof.

The scope contains **22 empty callbacks and seven 16-byte flag leaves**; none is used as compiler evidence. The 36-byte parameter-forwarder is likewise not an admission proof. Exact probes alone would not establish a language for 237 functions; their significance comes from the table/ABI/large-handler survey across all twelve domains. The partial pointer/field macros in scratch are measured views for independent reconstruction, not a final shared header ready for promotion. Normal factory matching must reconcile types/signatures with existing callers and retained neighbor source, then pass normal per-function checks.

After independent review and probe recompilation, the harness may change **only scoped text ownership**, retain current data ownership, validate function coverage, create supported new INCLUDE_ASM units, compare the complete native DOL and sync inventory when canonical work is idle. Existing 91 front, A5 tail, source/task history, symbol identities, replacement manifest and compiler pin must be preserved. No such application or full build was run in this session.

## Reproduction and outstanding research

The durable generators are [analyze.py](analyze.py), [evidence.py](evidence.py), [archive_probes.py](archive_probes.py), [classify.py](classify.py), [view_function.py](view_function.py) and [validate.py](validate.py). Generated large inventories/disassembly/xrefs are local `artifacts/` output. Recreate them using the existing installed tools and original split inputs; archive inputs/compact receipts are preserved under `probes/`. No tool download or full build is needed for these research generators.

```sh
python3 research/regions/unknown_pre_main_05_0-ab53ffd0/analyze.py
python3 research/regions/unknown_pre_main_05_0-ab53ffd0/evidence.py
python3 research/regions/unknown_pre_main_05_0-ab53ffd0/archive_probes.py
python3 research/regions/unknown_pre_main_05_0-ab53ffd0/classify.py
python3 research/regions/unknown_pre_main_05_0-ab53ffd0/validate.py
```

Remaining work is specific: trace resource/placement records to actual actor identities; reconcile spawn GPR/FPR signatures and complete pool/contact/ESP layouts; recover A0-A4 linked lifetimes and A2/A9 cooperation; and connect both continuing controller fronts/tails without overwriting existing source or task history. Historical C versus C++ syntax and exact historical compiler release remain unproved; present evidence establishes compatibility with the pinned C lane. Further source-file splitting or canonical symbol/type changes require their own evidence and explicit authorized task.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 237,
  "new_units": [
    "game/actor_controllers_91_tail_9f",
    "game/actor_lifecycle_combat_support",
    "game/actor_controllers_a0_a4",
    "game/actor_controller_a5_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_05_0-ab53ffd0/report.md",
  "usage": {
    "input_tokens": 10296952,
    "cached_input_tokens": 9943808,
    "cache_write_input_tokens": 0,
    "output_tokens": 55702,
    "reasoning_output_tokens": 16315
  }
}
