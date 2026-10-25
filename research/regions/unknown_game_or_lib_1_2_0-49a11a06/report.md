# Region identification and factory preparation: unknown/game_or_lib_1_2_0

## Decision

Propose **two reconstructed game C units**, covering all **136 functions and 63,248 bytes (0xF710)** of `.text [0x80180030,0x8018F740)`. Recommend both for the pinned **ProDG 3.9.3 `-c -O3`** lane, subject to independent review and fresh harness recompilation. Four ordinary-C probes reproduce **940 original linked instruction bytes exactly**. There is no unexplained or compiler-unsupported remainder on the inspected evidence.

| Proposed responsibility/unit | Start inclusive | End exclusive | Functions | Bytes | Category/confidence | Admission probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/stage_scene_menu_events` | `0x80180030` | `0x80188D68` | 53 | 36,152 | game C compatible / medium | `fn_80185120`, exact 272 bytes; menu corroboration `fn_801877B0`, 264 |
| `game/stage_event_services` | `0x80188D68` | `0x8018F740` | 83 | 27,096 | game C compatible / medium | `fn_80189D78`, exact 216 bytes; effect corroboration `fn_8018E070`, 188 |

These are **new responsibility names**, not recovered source filenames. Numeric event selectors, table contents, field offsets and instruction behavior are observations. Original translation units, scene/character identities, most resource meanings and the historical compiler release remain unresolved. Medium confidence reflects the coarse ownership/naming and original-language limits; it does not weaken the measured byte equality.

The [proposal](proposal.json) and [split fragment](proposal.splits.txt) change proposed **text ownership only**. All current data ownership remains intact. No split, symbol/source rename, scaffold, replacement, compiler decision or queue was applied. No Ninja/full build, tool download, commit or nested agent was run. Full native DOL verification belongs to the harness application transaction after review.

## Inputs and evidence preservation

Read `AGENTS.md`, `research.md`, the project identification skill, `config/GVJE08/{config.yml,compiler.json,splits.txt,symbols.txt}` and the latest shared journal through `python3 tools/decomp_journal.py show`. Relevant prior research was read first:

- [Previous event range](../unknown_game_or_lib_1_1-a83df1d0/report.md): event registry and record layouts, left neighbor, common services and timed resource tables.
- [Latest left-neighbor follow-up](../unknown_game_or_lib_1_1-154e2f83/report.md): same grouping with fresh proofs and corrected F9 counter/bit-mask interpretations; confirms that its +F1 meaning was still unresolved before the menu/store trace here. Its probes were not reused as current-scope evidence.
- [Following range](../unknown_game_or_lib_1_2_1-62dccd43/report.md): the `fn_8018F640` sequence continuation, stage helpers and independent compiler evidence.
- [Earlier event cohort](../unknown_game_or_lib_0_1_2-99179c79/report.md): external spawn-condition consumers, shared event table and actor pools.
- `research.md` and the journal's exact-match, ignored-argument, literal ownership and partial-type cautions. Their claims were treated as leads and rechecked against scoped instructions, not transplanted as compiler proofs.

Primary inputs are original split assembly/object `build/GVJE08/{asm,obj}/unknown/game_or_lib_1_2_0.{s,o}`, other active split assembly and `out/P-GVJE/sys/main.dol`. No Ghidra connection/database was used. The original DOL SHA1 is **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**, agreeing with project provenance. Every scoped function's linked instruction bytes and every saved related body agree with that DOL.

The census deliberately reads **only units currently present in splits.txt**. Stale generated assembly for older ownership would otherwise double-count external callers. Current active inputs contain **5,653 functions**. Scoped functions contain **1,116 direct call/tail-branch sites to 193 distinct targets**. There are **836 direct incoming sites from 357 distinct functions outside this scope**, plus **48 initialized data pointer sites** into the region. Initial registry-only direct-call closure leaves shared services and indirect callbacks unexplained; the full direct/static-table/external-entry analysis accounts for **all 136**. Static analysis does not claim to enumerate every dynamically constructed runtime pointer.

Durable deliverables and generators:

- [Every function's extent, suggested name and observation](function-map.md), [state-dispatch survey](state-survey.md), [compiler proofs](compiler-probes.json), [probe C/headers/notes/receipts](probes/), [tool provenance](tool-provenance.json), [coverage/admission checks](coverage.json).
- [analyze.py](analyze.py): original function/call/data census and DOL comparisons; [evidence.py](evidence.py): full symbol-sized constants, pointer tables, strings, neighboring/callee bodies and byte checks.
- [structure.py](structure.py): table/direct closure and codegen census; [identification.py](identification.py): difficulty-field instruction chain and tool hashes; [map_functions.py](map_functions.py): curated responsibility map; [dispatch_survey.py](dispatch_survey.py): bounded interpretation of initial direct switch trees.
- [archive_probes.py](archive_probes.py) preserves current exact inputs and compact receipts; [validate.py](validate.py) checks original bytes, ownership, schema and proof hashes. Generated disassembly, tables and compiler binaries remain under local `artifacts/`.

Useful generated evidence: [inventory](artifacts/inventory.json), [scope assembly](artifacts/region.s), [related assembly](artifacts/related.s), [original-DOL checks](artifacts/validation.json), [related-body byte checks](artifacts/related-byte-validation.json), [caller PCs](artifacts/external-callers.json), [group closure](artifacts/group-reachability.json), [callback-table users/edges](artifacts/callback-table-edges.json), [symbol-sized data](artifacts/symbol-data.json), [shared-data users](artifacts/shared-data-xrefs.json), [direct strings and referencing PCs](artifacts/scoped-string-xrefs.json), [transitive strings](artifacts/transitive-strings.json), [codegen census](artifacts/codegen-census.json).

The checkout contains inherited tracked changes. They were preserved rather than treated as session edits; the validator compares working-file hashes captured for the remaining documentation phase. No shared research index was edited: the user's narrower write scope overrides the skill's index-update suggestion.

## Observations: event registry, records and complete ownership

The global event registry at **`0x802495CC`** contains **286 four-byte entries**, extent `0x478`. Dispatcher **`fn_80189D78`**, inside the second proposed segment, loads event-pool base/count from context `+0x20/+0x54`, filters flags `+0x8C`, reads selector `+0x200` at **`0x80189DD0/0x80189DFC`**, indexes the registry at **`0x80189DDC/0x80189E08`** and invokes through LR at **`0x80189DE4/0x80189E10`**. The loop advances **0x208 bytes** at `0x80189E18`. Context `+0xA70 & 0x04000000` requires flag mask `0x23`; otherwise mask `3` suffices. The exact dispatcher probe reproduces the complete two-path loop, including pool/count reloads after callbacks.

Independent initializer **`fn_80189C28`** clears **0x4100 bytes = 32 × 0x208**, sets every record's signed marker `+0xCF` to -1, and walks 16-byte input descriptors through `fn_8019CEA4`. External reset **`fn_8019CF9C`** clears a single 0x208-byte record and restores the same -1 marker. Repeated scene fields are bytes `+0x90..+0x93`, short counters around `+0x9C`, float timers beginning `+0xA4` and linked pointers from `+0xD8`. Those overlaps do not make every actor or effect an event record.

There are **23 registry entries** into the first segment, and one default callback in services:

| Selectors (hex) | Scoped callback starts |
| --- | --- |
| F3 | `0x80185120` |
| FD / FE / FF | `0x80180900` / `0x80180AA0` / `0x80180AD8` |
| 102 / 104 / 105 / 106 | `0x80180030` / `0x80180B10` / `0x80180B14` / `0x80183AA4` |
| 107 / 108 / 109 / 10A / 10B / 10C | `0x801841C8` / `0x801841E0` / `0x80184218` / `0x80184250` / `0x80185230` / `0x80185470` |
| 10D / 10E / 10F / 110 / 111 | `0x801857CC` / `0x801880E0` / `0x80188138` / `0x80188264` / `0x8018827C` |
| 112 / 113 / 114 / 11D | `0x801882A4` / `0x801885D0` / `0x801885E8` / `0x80188B5C` |
| 000 (second segment) | `0x80189BDC`, default audio/next-destination handler |

Event selectors are recovered registration identities, not stage numbers. Their text order differs from numeric order. In the first segment, all **53 functions** are explained by those registry roots, direct helper edges, measured callback tables and the separate externally used status helper **`fn_80185454`**. Its callers at **`0x800342FC/0x80039578`** are the only direct entries into that segment from outside it. This is strong callback-cluster cohesion. Services' **83 functions** are all explained by outside/first-segment callers, initialized callback pointers and local direct/static-table closure; none is classified solely from adjacency.

Keep measured pools distinct:

| Context base/count | Stride | Observation |
| --- | ---: | --- |
| `+0x20/+0x54` | `0x208` | event records and registry selector `+0x200` |
| `+0x04/+0x38` | `0x1270` | primary gameplay actors |
| `+0x08/+0x3C` | `0xA88` | secondary actors/objects |
| `+0x0C/+0x40` | `0x7C8` | entity lookup pool |
| `+0x10/+0x44` | `0x388` | effect pool |

`fn_80184040` also cleans the context `+0/+0x34`, **0xFA8-stride** pool. Shared context pointer **`0x803381B0`** and actor storage **`0x802C6280`** recur across both groups. The supplied compiler-probe headers are partial views, not production ABI recovery.

## Observations: scene and menu events, 0x80180030..0x80188D68

### Scene controller families and substantial handlers

**Event 102**, `fn_80180030` (1,592 bytes), has eight `+0x91` phases, lazily creates four type-B3 actors at links `+0xD8..+0xE4`, consumes progression/spatial-trigger masks and invokes the 664-byte `fn_80180668`. The helper selects a link using short `+0x1A0`, advances five `+0x92` subphases, configures camera/actor actions for modes 1/2 and restores the parent phase. Fixed vectors are referenced through **`0x8020C56C/0x8020C578`**. Spatial helpers `fn_80193028/0x80192EDC` lie outside scope and were traced; no menu identity is inferred from this handler's position.

**Event FD**, `0x80180900`, has nested timed camera phases and counters 60/120. **FE/FF/108/109** are observed condition-table wrappers, not guessed library wrappers: e.g. FE at **`0x80180AC4`** passes count 28 and tables **`0x80248EF0/0x80248E10`** to `fn_8018D1FC`; mode and group semantics are verified in the callee. Empty callbacks and one-step flags retain contextual game disposition without acting as compiler probes.

**Event 105**, full **4,456-byte `fn_80180B14`**, runs **35 major states**: `0..25`, `100..107`, `110` (decimal). It increments two timers, handles skip input, drives linked actors/actions and schedules **22 directly referenced resource tables (51 rows)** at **`0x802490A4..0x802492E4`**, with resources `0x424..0x456`. Actual scheduling PCs include **`0x80180CCC`** (one row) and **`0x80180D30`** (nine rows). Completion at **`0x80181C20..0x80181C4C`** enables existing **event 106** through `fn_8018B500`; this does not allocate or directly call that callback.

The parallel **4,528-byte `fn_80181C7C`** was inspected in full. While major state is below 100, it runs **29 `+0x91` phases**, suppresses entity IDs C..11/20..27/30, calls five actor setup helpers at **`0x80181F64..0x80181F84`**, initializes **voice bank 3 at `0x80182010`**, and sequences camera/fade/action/particle phases. The full 1,024-byte `fn_801832C0` creates **seven type-E0 actors** in links `+0xE8..+0x100`, some sharing animation table **`0x80249054`**. `fn_801836C0` sets/clears their flag 4. `fn_80183830` delays 120 iterations before spawning a type-DB trio, then updates transforms. These local helpers have concrete controller callers rather than independent library evidence.

**Event 106**, `fn_80183AA4`, deliberately uses the first context event record when calling the **1,388-byte `fn_80183AD4`**. That 16-subphase flow uses result/presentation API `fn_80113124`, audio/fades, persistent context `+0xD4` bits and difficulty byte `+0xF1`, then requests destination bytes 0/4 and resets the record. “Result/unlock presentation” is reconstructed from this control/data behavior; exact unlock assets and episode identity are unresolved.

Full **3,792-byte `fn_80184250`**, **event 10A**, has **17 sparse major states** (`0`, `10..14`, `20..27`, `100`, `101`, `110`). It spawns types **DA/85/EC** plus a selected variant, links and attaches models, stages camera motion and actor actions, emits resources **`0x488/0x489`** through timed display helpers, handles skip/fade paths, restores actors/controls and sets context **`+0xC5C` high bit**. The **272-byte exact `fn_80185120`** is a separate registered event F3 using the shared nine-phase descriptor controller with mode 6, followed by concrete link cleanup and actor restoration. The next 528-byte event 10B sets global delta **`+0x52478 = 0.2f`**, waits for actors/audio/fades and requests destination 6/4.

**Event 10C**, `fn_80185470` (860 bytes), is a trigger-selected type-96 wave handler, with forward/reverse four-position and paired two-position Z arrays, a 60-unit timer and trigger reset. Its helpers clear/test the high five context `+0xA90` bits. They connect to external gameplay callers, not an SDK input implementation.

### Menu, save and presentation callbacks

Event **10D** at **`0x801857CC`** indexes global **`0x80249360`** by event `+0x90`; entries are **`0x80185804/0x801858D0/0x8018657C/0x80186AE0/0x801878B8`**. The initializer clears **0x294 bytes at `0x8030BAE0`** and chooses one of the four substantial menu bodies from stage/session fields. The bodies share text/effect APIs, UI scratch, selection/input state and transition requests.

Full **3,244-byte `fn_801858D0`** has 16 phases. It builds **SAVE / NEXT EPISODE**, later **POWER UP / PLAY!**, creates/animates two type-C6 presentation actors, changes selected items from input masks at `0x8026E958`, animates text/effects, releases UI handles and requests destination 8. The 1,380-byte `fn_8018657C` and 1,940-byte `fn_801878B8` have five phases each, sharing power-up/continue/save presentation. The **2,904-byte `fn_80186AE0`** has ten phases, including a real difficulty-selection screen and confirmation path. State entries and defaults are saved in the dispatch survey; exact localized game UI behavior is not inferred solely from English labels.

Direct strings are attached to actual referring instructions, not merely adjacent data:

| Literal address | Text | Example reference PC/function |
| --- | --- | --- |
| `0x8020C9F8` | SAVE | `0x80185AF0`, `0x80186CE0`, `0x80187A10` |
| `0x8020CA00` | NEXT EPISODE | `0x80185B28/0x80185B30`, `fn_801858D0` |
| `0x8020CA1C` | POWER UP | `0x8018607C`, `0x80186674`, `0x80187A2C` |
| `0x8020CA28` | PLAY! | `0x8018609C/0x801860A0`, `fn_801858D0` |
| `0x8020CA98` / `0x8020CAA8` | JOE MUST GO ON / YOU MUST GO ON | `0x801866B8/0x801866E0`, also 86AE0/878B8 |
| `0x8020CB08` | SELECT DIFFICULTY | `0x801871C8/0x801871E0`, `fn_80186AE0` |
| `0x8020CB1C` / `0x8020CB24` | @-RATED / # @-RATED | `0x80187210/0x8018724C`, `fn_80186AE0` |

The last two strings contain literal symbol placeholders; their exact rendered glyphs/named difficulty levels are not recovered. The **264-byte exact `fn_801877B0`** corroborates this family: its three caller sites at **`0x80187208/0x80187528/0x80187568`** select/rotate UI resources **`0x32F..0x331`**, fully initialize XYZ, write scale/variant/flags and return the resulting effect pointer. It includes mixed float/integer arguments, branching and SDA/global/literal relocations.

**Useful recovered field relationship:** in difficulty phase 4 the handler displays the label at `0x8020CB08`; phase 5 adjusts event selection byte `+0x92` from up/down input. Confirmation at **`0x80187314..0x80187320`** loads that byte, adds 1 and stores it to **`(*(context**)0x803381B0)+0xF1`**. A zero existing value bypasses the later selection path at `0x801871A8..0x801871C0`. This directly supports naming `+0xF1` a **difficulty setting**, improving the earlier generic “mode selector” hypothesis. It does not establish all enum labels or every meaning of value 0. Consumer **`0x8018D3A4..0x8018D3D8`** groups values 1, 2/3 and 0 against condition masks `0x4000`, `0x8000`, `0x2000`. [The exact instruction chain](artifacts/difficulty-identification.json) is preserved.

Event **10F** dispatches through **`0x802493A4`** to UI preparation and the two-phase `fn_801881A8`, using card UI service `fn_8011828C`. The latter's own reference at **`0x801189B8/0x801189C0`** reaches **`data/cardtex.dat` at `0x80204968`**; that is transitive card evidence, not this region's source filename. Other nearby simple callbacks are registered flag/phase placeholders. Event 112 manipulates actor/node/camera state gated by input; “debug/preview” is a purpose hypothesis. Event 114 initializes a multi-actor ensemble with attachments, and event 11D uses **`0x80249598`** for a three-phase shared-actor movement/fade/restore sequence. Its last helper `fn_80188C68` ends exactly at the proposed internal boundary.

## Observations: shared services, 0x80188D68..0x8018F740

### Shared scenes, event update and actor control

`fn_80188D68` and the 232-byte `fn_80188D90` are reused through external state tables/direct calls; they advance shared scene phases and wait for the shared actor to be grounded. The **1,632-byte `fn_80188E78`** has nine subphases selected at `+0x92`, seven **64-byte descriptors at `0x802493AC`**, voice mapping **`0x8024956C`**, actor links and camera/node/alpha updates. It is used by numerous independent event controllers including first-segment event F3. `fn_801894D8` restores actor/control flags. The full **1,004-byte `fn_80189580`** handles five subphases, actor placement variants, type-6 spawning, completion bits and fade/restore. These are common scene services, not unexplained residual event roots.

`fn_8018996C` selects a two-byte presentation pair from **56-byte rows at `0x802230B8`** and stores actor `+0x2B4/+0x2AC`, with `+0x2BF` enable. Four neighboring wrappers implement fixed or timed/random selection. “Facial/expression” would be a stronger asset interpretation; the report's names use presentation channels instead. This is why the initial provisional cut near `0x8018996C` was moved earlier to the end of the actual registered callback cluster.

**`fn_80189D1C`** is called from frame-loop sites **`0x800D8DC8/0x800D9050`**. It updates spatial trigger bits, the timed-resource scheduler, actor trigger flags and event activation, invokes the proved dispatcher, then finalizes an update. Trigger helpers **`0x80189E50/0x80189EAC/0x80189FC4/0x8018A114`** use **0x60-byte volume descriptors**, actor positions and MSB-first bitsets; actor-list queries reserve up to 128 pointer entries. Exact geometric shape names remain unresolved. `fn_8018A190` activates records whose signed `+0xCF` marker names a set trigger.

Full **752-byte `fn_8018A344`** prepares scripted scenes by coordinating actor/control/input/camera/audio/effect services and flag masks; **588-byte `fn_8018A744`** restores them, clears captions and resets global timing. Their actor-placement/restoration helpers preserve integer mode arguments even when one body does not read them. Skip helpers `0x8018AC50/0x8018ADAC/0x8018AE80` choose input words **`0x8026E954/0x8026E958`**, check bit `0x10`, enforce major/nested phase thresholds and route to phase 100/fades. `fn_8018AF60` waits for voice completion and releases a fade handle.

`fn_8018A220` issues a stage transition after a frame-pumped fade wait, writing pending `+0xC97`, destination `+0x158/+0x159` and optional position floats. `fn_8018B500` only enables/disables **existing** records by selector `+0x200`. Other shared helpers process actor-retirement masks, progression unlocks and global scene flags. The [function map](function-map.md) records each individual disposition.

### Spawn conditions and actor entrance motion

`fn_8018B6EC` reads **14 × 40-byte variant rows at `0x80249A44`**, applies actor position offsets, variant byte `+0x105E` and a randomized lane for variant 6. `fn_8018B828` combines those adjustments with relative-position flags. Actor update **`fn_8018B868`**, called from `0x8009F9F4`, uses a row's first byte to index **three handlers at `0x80249C74`**: `0x8018BD1C`, `0x8018C108`, `0x8018C62C`. Their full 1,004/1,316/1,020-byte bodies implement different entrance trajectories using delta `+0x52484`, action/type switches, ground/region tests and common completion **`fn_8018B92C`**. These are gameplay motion controllers rather than polymorphic methods.

Full **548-byte `fn_8018D1FC`** walks **12-byte conditions** and parallel **8-byte count/pointer groups**, checks consumed MSB-first bits at event `+0xD4`, prerequisite trigger/progression flags and difficulty, then invokes one of three callbacks copied from **`0x8020CDD8`**. Actual callback call PC is **`0x8018D3FC`**. There are **84 direct call sites from 62 functions** across many event cohorts, including FE/FF/108/109 in this region. This shared use argues against putting it into one neighboring scene's original-file claim.

- **`fn_8018CA28`**, 272 bytes: group count at `+2`, pointer at `+4`, **0x2C-byte actor rows**, signed-short loop and mode 0 primary/mode 1 secondary allocation, then consumed bit.
- **`fn_8018CB38`**, 460 bytes: linked active-type cap, trigger gate and optional actor modifier before the same descriptor loop.
- Full **`fn_8018CD04`**, 1,272 bytes: spatial proximity/trigger combinations, active-count limits, float timer, random/sequential descriptor selection, per-group short counters and consumed bits.

Examples of actual tables include FE's **28 conditions at `0x80248EF0`** and **28 groups at `0x80248E10`**. They are spawn conditions/groups, distinct from 12-byte timed-resource rows passed to `fn_801920D0`. Generic interpolation `fn_8018D474` (112 bytes) remains a game helper by callers/context, without a separate library identity claim.

### Persistent actor, contact and particle effects

Helpers `0x8018D4E4..0x8018D764` spawn owner-associated actors, copy path/vector fields and mark nearby actors by distance/volume tests. Full **492-byte `fn_8018DAB8`** starts a persistent actor status with **three node-attached effects**, flag `+0x178 & 0x100`, sound handles and timers; `fn_8018DD1C` stops it. Full **612-byte `fn_8018DE0C`** updates cooldown/timers, refreshes audio, emits periodic particles, invokes interaction descriptors and cleans up after timeout. Exact effect identities such as fire/smoke are hypotheses until the resource assets are inspected.

The **188-byte exact `fn_8018E070`** covers resource-array selection **`0x126/0x129` at `0x8020CE5C`**, allocation, mixed argument configuration, float motion write and a context-PRNG-dependent flip bit. Its caller at **`0x8018DFBC`** supplies an actor node position and measured variant. Companion `fn_8018E12C` emits resource `0x128` with a Y offset. Full **776-byte `fn_8018E1F4`** chooses among three 56-byte descriptors, looks up type C5, copies a node position and calls category-dependent interaction constructors, storing the owner at result `+0x34`.

The **1,468-byte `fn_8018E65C`** was inspected in full. It compares actor positions/current and previous contact heights against either a named-region plane or context **`+0x52424`**, detects crossing direction, sets actor flags and emits timed resource/audio variants through `0x8018F08C/0x8018F10C/0x8018F408/0x8018F4B8`. This directly supports a **surface/contact effect** responsibility; water/splash semantics are plausible but unproved. `fn_8018ECA4` separately manages a plane-dependent sound handle/timers and calls `fn_8018EDEC` with resource candidates `0x8239/0x823A`.

Full **672-byte `fn_8018EDEC`** and **764-byte `fn_8018F10C`** use random angles, matrix/vector APIs, camera-space tests and resource allocation to configure particle velocities, positions and orientation flags. The latter iterates a two-ring burst count. Their calls to outside math/SDK matrix code (`0x801C85D8/0x801C8A50/0x801C8C84/0x801C8CA8`) are dependencies, not evidence that these application-specific callers are SDK implementations.

Finally **`fn_8018F640`** is a shared sequence router with seven direct external callers. Progression bits can short-circuit it; `+0x91` states 0/1/2 call **`fn_8018F740/0x80190690/0x801908C8`** at **`0x8018F6B8/0x8018F6D4/0x8018F700`**. Success resets `+0x92` and advances the phase. The last path forwards original **r7 into r4**, an ABI detail that a future lift must recover from callers, even though the neighboring phase does not consume it. The next region's report corroborates all three phase bodies. Keeping this one-function interface in services avoids creating another speculative tiny source unit.

## Boundaries, alternatives and retained data

**Left supplied edge `0x80180030`:** preceding `fn_8017FE64` is a complete 460-byte FB/FC helper returning at **`0x8018002C`**. Event 102 begins independently at registry **`0x802499D4`**, with its own four actor links/controller. The wider scene cohort spans the left edge, so this is compatible text ownership rather than proof of a historical object boundary.

**Internal proposed edge `0x80188D68`:** event 11D's last local phase `fn_80188C68` ends at this address. The next 40-byte helper is used in **external tables `0x802438D0/0x8024558C`**, then `fn_80188D90` has several outside callers/table references and `fn_80188E78` is a common descriptor scene. Direct/table closure explains all 53 preceding functions from 23 event roots plus one status API. There are **68 direct sites from that cluster into the following services** and no direct calls from services back into the first segment. The status API has two separate external gameplay callers; a source dependency is expected across responsibility units. No data/path/link-map proof establishes an original source-file boundary here.

A later cut at **`0x8018996C`** was considered because presentation-pair helpers precede event initialization/dispatch. It would incorrectly keep five widely shared scene helpers with the registered callback cohort. An earlier menu-specific cut at **`0x801857CC`** would separate only the central menu family, leaving later event callbacks and shared helpers to require extra groups; no source/compiler evidence justifies that finer fragmentation. Likewise a third unit at **`0x8018F640`** would be a single interface function whose controller continues outside scope. Two coarse units preserve useful responsibility boundaries with independently representative proofs.

**Right supplied edge `0x8018F740`:** the next 3,920-byte body is the first phase of the preceding router. It is already owned by `game/scripted_actor_sequence_tail`; the proposal neither reuses that existing unit name nor extends beyond scope. The edge explicitly bisects a larger responsibility at a **function boundary**, not a function body. Any later merger requires separate history/source-preserving migration.

**Data stays where it is.** Existing anonymous `.rodata [0x8020C56C,0x8020D06C)` contains scene vectors/literals, menu strings and later effect/spawn constants, including local spawn callback table `0x8020CDD8`. Data ownership does not follow the proposed text cut. `main_data .data` retains the broad registry `0x802495CC`, scene/voice descriptors `0x802493AC/0x8024956C`, menu tables `0x80249360/0x8024939C/0x802493A4`, motion descriptors `0x80249A44/0x80249C74`, timed-resource schedules and spawn conditions/groups. `main_data` also retains shared context/actor/UI storage. Several constants have multiple users. These are ownership hypotheses/annotations only; there are **no data assignments** in the application plan.

## Language/compiler evidence and exact probes

**Observations:** 115 scoped bodies have stack frames, all multiples of eight; 74 use float load/store instructions. Large handlers use `stwu`-first frames, grouped `stmw/lmw` and r9/r10/r11 temporaries, consistent with the pinned ProDG game lane. All seven indirect-call functions have concrete **global/static indexed callback tables**: `857CC/880E0/88138/88B5C/89D78/B868/D1FC`. No scoped per-instance vtable/constructor/destructor/RTTI/exception pattern, paired-single assembly body, SDK banner/driver identity, runtime implementation family or middleware provenance was established. Nine direct strings are game UI text, not source paths. External `memset_like`, audio, math and SDK calls do not transfer their compiler/language classification to callers.

**Classification inference:** both responsibilities are compatible with game C. C++ could express procedural callbacks too, so absence of class machinery does not prove the historical language. Readiness combines measured compiler compatibility, positive gameplay behavior, inspected large functions and complete function relationships. It is not inferred from a small setter, an anonymous container name or one easy match.

| Function | Proposed segment | Reproduced behavior | Exact bytes | Current experiment |
| --- | --- | --- | ---: | --- |
| `fn_80185120` | scene/menu | fallthrough scene-state/skip/wait/link cleanup/restoration | 272 | `24f66d212f23482f86e7e72e625d6121` |
| `fn_801877B0` | scene/menu | rotating menu resource, fully initialized XYZ, integer/float configuration and effect pointer return | 264 | `ff1ddd0a95454ed2942b4f8ed80aff5a` |
| `fn_80189D78` | services | pool loop, two flag predicates, indirect callback and reloads | 216 | `f2127b55850e46cda479c34056dca158` |
| `fn_8018E070` | services | literal resource array, allocation/configuration, float write and PRNG flag branch | 188 | `3336936049e747819ab1b9d390e20382` |

Every receipt records equal expected/actual sizes, **zero mismatched bytes**, equal SHA256s, source/header/notes hashes, compiler **prodg**, version **3.9.3**, flags **`["-c","-O3"]`** and unchanged original/tool input hashes. Expected and relocated actual bytes also equal the original DOL extent. Sources are standalone at `scratch/unknown/game_or_lib_1_2_0/<function>.c/.h`; no `init`, promotion, inline asm, operand masking, expected-byte patching or alternate compiler flags were used. Ordinary supported literal and symbol relocations remain active. These measurements show compatibility, not unique identification of the historical compiler release.

The header of the primary scene probe was rechecked with `fn_8018ADAC`'s integer return declaration corrected; its ignored return does not justify a wrong shared prototype. Menu and particle headers use measured prefix layouts; they are not permission to overwrite complete common types. The initial menu resource probe differed until the third branch's independent variant assignment matched the original live-range shape. Earlier differences remain scratch experiments rather than admission evidence.

An exploratory **148-byte `fn_8018804C`** match is **excluded** from these proofs: original caller explicitly initializes X/Y only, while allocator **`0x800C52AC`** copies the third float to effect `+0x48`. The simple C spelling propagates an indeterminate float. The 264-byte menu probe initializes all three coordinates and supplies the clean corroboration instead. This original-source semantic issue needs investigation for that function's eventual lift; it does not suggest another compiler or make the entire menu family unsupported.

Reproduce only from this isolated workspace, with existing installed tools:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_0 fn_80185120
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_0 fn_801877B0
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_0 fn_80189D78
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_0 fn_8018E070
python3 research/regions/unknown_game_or_lib_1_2_0-49a11a06/validate.py
```

## Admission steps, limits and specific next work

Both segments are proposed **`factory_ready: true`** with medium confidence. Each has a representative exact probe substantially over 32 bytes and complementary nontrivial evidence from another subfamily. There is no required C++/SDK/runtime/middleware adapter indicated for these scoped bodies. This is eligibility for independent review, not promotion of probes or a claim that large functions already match.

The reviewer should challenge the broad services grouping, verify the `0x80188D68` caller/table boundary and recompile both primary and supplemental proofs. Only the harness may change text ownership, keep data ownership, generate new supported INCLUDE_ASM C/snippets, preserve symbol identities/source/replacement/task history, perform baseline/changed full native DOL comparisons plus original checksum checks, and sync inventory after canonical claims are idle.

| Part | Specific unresolved work before/during lifting |
| --- | --- |
| Scene controllers 102/FD/105/106/10A/10B/10C | Identify actor/resource assets, decode timed dialogue/caption rows, recover cross-callee prototypes and exact field unions; use saved 35/29/17-state surveys for the largest bodies. Resolve result/unlock meanings without assigning a character or original filename from selector values. |
| Menus 10D..10F and later presentation callbacks | Recover UI scratch/text/effect types, card service ABI, rendered difficulty glyphs/enum labels, allocation guarantees and original third-coordinate behavior in `fn_8018804C`. Trace controller/input semantics and assets to distinguish episode results, continue variants and preview/debug purpose. |
| Shared scenes/event/control services | Recover seven 64-byte descriptor meanings, complete actor/event field distinctions, trigger geometry and presentation-pair assets. Preserve callback ABI, ignored mode slots and post-call pool reload behavior. The event-0 default is a registry service, not an unexplained remainder. |
| Spawn/motion services | Decode 12-byte conditions, 8-byte groups, 0x2C actor rows and 40-byte entrance variants against assets; preserve signed-byte/short loops, MSB-first bits, difficulty masks, random/sequential selection and cross-caller mode semantics. |
| Persistent/contact/particle services and sequence interface | Identify attached effect/status and plane/splash resources before naming fire/water; recover matrix/vector and mixed numeric argument ABI. Trace the final router's r7 argument and larger controller across the existing next unit through a separate migration if needed. |

Uncertain semantic names do not imply unidentified code ownership or a compiler mismatch. If later evidence establishes an unsupported language/ABI within a member, keep it as an explicit hold/remainder under a separate reviewed revision rather than changing the compiler pin. No original source-file identity or data transfer is claimed.

Both the local schema/coverage/probe checks in [coverage.json](coverage.json) and the real read-only `harness.regions.validate_plan` check in [harness-plan-validation.json](harness-plan-validation.json) pass for all 136 functions. Full-game relink verification remains pending the authorized harness application workflow. Exactly one rare reusable finding was appended through the authorized journal helper to `/work/DECOMP_JOURNAL.md`: the directly evidenced difficulty byte `+0xF1`. [Entry](journal-entry.json) and [append receipt](journal-append.json) preserve its evidence and enum/build applicability limits. Routine compiler successes were not added to the shared journal.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 136,
  "new_units": [
    "game/stage_scene_menu_events",
    "game/stage_event_services"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_1_2_0-49a11a06/report.md",
  "usage": {
    "input_tokens": 15361458,
    "cached_input_tokens": 14515072,
    "cache_write_input_tokens": 0,
    "output_tokens": 56786,
    "reasoning_output_tokens": 16894
  }
}
