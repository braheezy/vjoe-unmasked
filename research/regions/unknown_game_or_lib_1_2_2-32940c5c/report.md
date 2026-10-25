# Region identification and factory admission: unknown/game_or_lib_1_2_2

## Decision

Propose three **reconstructed game C responsibilities**, covering all **122 functions and 68,724 bytes (0x10C74)** of `.text [0x80193110,0x801A3D84)`. Six standalone C probes reproduce **908 linked instruction bytes exactly** with pinned **ProDG 3.9.3 `-c -O3`**. All three parts have qualifying representative probes and broader positive gameplay/language evidence. Recommend admission for independent review, with medium confidence in coarse organization. This is preparation, not applied ownership or promoted C.

| Proposed text owner | Start inclusive | End exclusive | Functions | Bytes | Category / confidence | Primary probe |
|---|---|---|---:|---:|---|---|
| `game/stage_scene_events_116_11c` | `0x80193110` | `0x8019BF80` | 52 | 36,464 | game_c / medium | `fn_80194208`, 184-byte exact |
| `game/entity_pool_and_core_utilities` | `0x8019BF80` | `0x8019D9AC` | 49 | 6,700 | game_c / medium | `fn_8019CAC0`, 112-byte exact |
| `game/title_menu_control` | `0x8019D9AC` | `0x801A3D84` | 21 | 25,560 | game_c / medium | `fn_801A3C94`, 240-byte exact |

Every part has `factory_ready: true`; no unsupported remainder is indicated by the inspected evidence. Readiness does not claim that every function already matches or that the historical compiler release/language is uniquely identified. Original source boundaries, scene names and many resource meanings remain unresolved. Unit names and function-role descriptions are **new responsibility labels**. Hex selectors `116..11C`, UI strings and allocator diagnostic words are recovered observations; no original filename is recovered.

The supplied [proposal.json](proposal.json) and [proposal.splits.txt](proposal.splits.txt) assign **text only**. The [complete function map](function-map.md) gives every function's extent, responsibility and disposition. [coverage.json](coverage.json) records exact coverage, original-DOL byte checks, proof checks and the real read-only `harness.regions.validate_plan` result. The harness owns independent recompilation, review, idle-source admission, scaffold generation, original/changed full native DOL comparisons and queue synchronization. No factory inventory changed here.

## Inputs, prior research and method

Read `AGENTS.md`, `research.md`, `.agents/skills/identify-decomp-region/SKILL.md`, current symbol/split/compiler configuration, and the latest canonical journal through `python3 tools/decomp_journal.py show`. Relevant prior research:

- [Left neighbor](../unknown_game_or_lib_1_2_1-62dccd43/report.md): event `0x116` starts before scope; table `0x8024A520` includes `fn_80193110`. The supplied left edge continues an existing controller.
- [Earlier scene/event services](../unknown_game_or_lib_1_2_0-49a11a06/report.md): `0x208`-byte records, selector `+0x200`, registry `0x802495CC`, and independently evidenced difficulty byte `context+0xF1`.
- [Right neighbor](../unknown_game_or_lib_2_0-2e78ecab/report.md): progressive-scan prompt after scope, model/render services, and prompt strings physically owned by this container's `.rodata`.
- [Later entity layout](../unknown_game_or_lib_2_1-d3b90561/report.md): shared layout constructor `fn_801AF594` has scene callers here. Its own missing proof does not disqualify ordinary C callers; language/readiness is not inherited across a call.

Primary evidence is original `out/P-GVJE/sys/main.dol`, generated split assembly/object, and authoritative `config/GVJE08/symbols.txt`. DOL SHA1 is **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. Every scoped body equals its original linked DOL bytes. Saved related caller/callee/neighbor bodies are also byte-validated; counts appear in coverage.json. No Ghidra connection, donor source, external web material or PS2 names were used.

[analyze.py](analyze.py) maps all functions, direct calls, relocation-symbol xrefs and initialized function pointers. It filters by **current canonical text ownership**, excluding superseded anonymous assembly and synthetic gaps: old generated containers remain on disk beside applied units and otherwise duplicate caller counts. [assembly census](artifacts/assembly-census.json) records the filter. Static scans do not enumerate arbitrary computed/interior pointers or every runtime callback. [evidence.py](evidence.py) decodes registration tables, verifies local closure, surveys language/state behavior, and preserves actual text/field chains. Representative large handlers and both sides of each boundary were inspected, with a disposition for every member.

Generated local evidence: [inventory](artifacts/inventory.json), [scope assembly](artifacts/region.s), [related assembly](artifacts/related.s), [callers](artifacts/callers.json), [call graph](artifacts/call-graph.json), [referenced data](artifacts/referenced-data.json), [data users](artifacts/shared-data-xrefs.json), [function pointers](artifacts/function-pointer-xrefs.json), [registration/closure tables](artifacts/registration-tables.json), [state survey](artifacts/state-survey.json), [language survey](artifacts/language-survey.json), and [call/string windows](artifacts/call-and-string-windows.json). Generators, reports, proposals, probe C/headers and compact receipts are durable; large generated artifacts are ignored by repository rules.

## Observations: registered scene events 116 through 11C

### Registration and complete coverage

Outside dispatcher **`fn_80189D78`** loads selector `+0x200` at **`0x80189DD0/0x80189DFC`**, indexes registry **`0x802495CC`**, invokes through LR and advances **0x208 bytes**. The first segment is a registered gameplay callback cohort:

| Selector | Registry slot | Root callback | State table | Slots |
|---|---|---|---|---:|
| `0x116` | `0x80249A24` | `0x8019309C`, outside scope | `0x8024A520` | 8, first two nonzero; scoped continuation `0x80193110` |
| `0x117` | `0x80249A28` | `0x801942C0` | `0x8024A560` | 8, first two nonzero |
| `0x118` | `0x80249A2C` | `0x801953A4` | `0x8024A5A0` | 2 |
| `0x119` | `0x80249A30` | `0x80195CAC` | `0x8024A5A8` | 2 |
| `0x11A` | `0x80249A34` | `0x80197EB8` | `0x8024A5B0` | 2 |
| `0x11B` | `0x80249A38` | `0x8019910C` | `0x8024A5B8` | 2 |
| `0x11C` | `0x80249A3C` | `0x8019A01C` | `0x8024A5C0` | 7 |

The six scoped event indirect calls are **`0x80194300`, `0x801953E4`, `0x80195CD0`, `0x80197EDC`, `0x8019914C`, `0x8019A040`**. Each indexes a fixed global table by record byte `+0x90`, then uses `mtlr/blrl`. None loads a per-instance vtable. Table/direct-call closure, including explicitly materialized callback addresses, accounts for **all 52 functions**. The next registry entry `0x11D` points back to `0x80188B5C`, outside scope.

### Representative large handlers and connected helpers

**Event 116.** The full **1,948-byte `fn_80193110`** has five major phases at `+0x91`: separation/position gates, actor action changes, camera/effects, input interaction, visibility and handoff. It uses shared actor **`0x802C6280`**, context pointer **`0x803381B0`**, resource `0x64`, layout selector 0 at **`0x801934C8`**, and a **0x388-byte effect pool** with LSB-first bits at context **`+0x4C2E0`**. Its final phase activates event `0x117` via `fn_8018B500` at **`0x80193888`**, then clears its own record. The **920-byte `fn_801938AC`** sequences joint/camera tracking: joint-next `+0x84`, node position `+0xA0`, context camera vectors `+0x1AF4/+0x1B00`, short timer and four `+0xCE` phases. `fn_80193C44` periodically emits projected resource `0x9A`. The **1,016-byte `fn_80193E10`** has five `+0x92` phases, controller masks at **`0x8026E940`**, animation gates, timers and sound/fades.

The **184-byte exact `fn_80194208`** initializes input/output/rotation vectors, builds a matrix through `fn_800F89C4`, transforms through `fn_801C8A50`, then adds output to actor floats **`+0x184/+0x188/+0x18C`**. It is reused by event 119 and two earlier event handlers outside scope (`0x80158C94/0x80158EA4`). This supports a coarse group and prevents an exclusive original-file claim.

**Events 117/118.** The **1,580-byte `fn_80194320`** coordinates five phases of proximity, paired actions, camera/effect helpers, actor creation and cleanup. Its **1,092-byte `fn_80194C1C`** is a nested input/action controller; the **836-byte `fn_80195060`** performs a three-phase camera/actor handoff and layout selector 4. Event 118's **760-byte `fn_80195404`** saves context bytes `+0xEC/+0xED` into event floats, invokes layout 1, drives camera/action/effect helpers, restores those bytes and sets completion flags. `fn_80195A98` copies action/timing tables at **`0x8020D3E0/0x8020D3F4`**, uses the game PRNG, and selects actor actions using timers/input. Empty `fn_80195844` is contextual evidence only.

**Event 119.** The **1,024-byte `fn_80195D0C`** uses an actor index at event `+0x1A6`, four outer phases, effect visibility and restoration. The **3,640-byte `fn_8019610C`** has **16 subphases at +0xCE**, selects a **0x1270-byte actor**, copies local vectors and a **32-byte table at `0x8020D430`**, follows joint/camera anchors, invokes layout 2 at **`0x801963D0`**, creates resource **`0x11F`**, filters controller words and selects the **1,220/1,228-byte `fn_80197528/fn_801979EC`** action variants. Animation-frame audio/fades, actor interaction and cleanup are positive application behavior. The **1,472-byte `fn_80196F44`** projects positions through `fn_8019D768`, allocates effects and requests sounds according to mode/input/short counters.

**Events 11A/11B.** The **1,084-byte `fn_80197F40`** drives five phases of actor/camera/effect setup and restoration. Its **1,312-byte `fn_8019874C`** combines input/timers, projected effects and character-dependent voice requests; **1,184-byte `fn_80198C6C`** sequences paired actors with frame triggers. The **1,320-byte `fn_8019916C`** drives proximity, resource **`0x63`**, camera, action and visibility loops. `fn_801999EC` alternates timed resources **`0x14E/0x14F`**. The **824-byte `fn_80199B5C`** explicitly materializes callback **`fn_80199E94`** at **`0x80199C30/38`** and **`0x80199D0C/14`**, passing it to `fn_800A23F8` at **`0x80199C48/0x80199D24`**. The callback walks a signed-byte joint list **`0x8020D5A8`**, attaches effects and sets joint-specific parameters. This is concrete callback registration, not inferred virtual dispatch.

**Event 11C.** Its seven table targets are **`A054, AB3C, A308, AF30, A36C, B58C, A404`** in that order (prefix `0x8019`). The **1,628-byte `fn_8019AF30`** randomly arranges a linked actor group, sequences effects and calls **`fn_8019BEFC`**. That supplemental **132-byte exact probe** scans occupancy bits with a signed-short index and flags active resources **`0x120/0x126`** at effect `+0xD0`. The **2,416-byte `fn_8019B58C`** has **eleven phases**, actor selector 9, four event links at `+0xD8`, input/animation gates, camera channels, context timing `+0x52478` and projected effects. Shared `fn_8019A968` resets controller words, `fn_8019A980` scans three visibility/pool families, and `fn_8019A63C` emits projected effect variants. These all belong to the measured closure.

**Hypothesis/limit:** scripted actor interactions/scenes are supported; exact episodes, narrative roles and visual effect names need asset correlation. A “training” or named-cutscene interpretation would exceed these numeric actions/resources. Positive game behavior, static registration, substantial scalar handlers and complementary exact C proofs support lane compatibility together.

## Observations: entity pools and core utilities

**`fn_8019BF80`** is a shared gameplay marker API: global **`0x803381B4 & 0x04000000`** and context `+0xA80` gate a write to **`context+0x5242C`**. It is outside the preceding scene closure and is called by general gameplay, including `redhot/mvpl_sub` at **`0x800EC648`**. The precise marker meaning is unresolved.

The following functions implement game-managed fixed-record pools:

| Family / observed label | Context pointer / count | Stride | Allocator / release |
|---|---|---:|---|
| MODEL_INFO | `+28 / +5E` | `0x44` | `8019BFA8 / 8019C05C` |
| PARTS | `+24 / +5A` | `0x14C` | `8019C090 / 8019C174` |
| MU / category-2 actor | `+0 / +36` | `0xFA8` | `8019C378 / 8019C444` |
| Primary dynamic actor, category 3 | `+4`, active/free `+C78/+C7C` | `0x1270` | `8019C478 / 8019C5C0` |
| Secondary actor, category 4 | active/free `+C84/+C88` | `0xA88` | `8019C6E8 / 8019C7CC` |
| Render actor, category 5 | `+C / +42` | `0x7C8` | `8019C8AC / 8019C964` |
| ESP / effect | `+10 / +44`, bits `+4C2E0` | `0x388` | `8019C998 / 8019CAC0` |
| Primitive | `+14 / +4A` | `0x74` | `8019CB30 / 8019CBF4` |
| Camera/control helper | `+18 / +4E` | `0x2C` | `8019CC28 / 8019CCCC` |
| Fixed auxiliary | `+1DE4`, 64 entries | `0x2C` | `8019CD00 / 8019CD98` |
| Auxiliary | `+1C / +52` | `0x54` | `8019CDCC / 8019CE70` |
| Registered event | `+20 / +56` | `0x208` | `8019CEA4 / 8019CF9C` |
| Descriptor-driven interaction | `+30 / +66` | `0x120` | `8019CFE4 / 8019D1D4` |

All numeric fields/addresses in this table are hexadecimal. Category bytes come from original `+0x97` writes. Labels such as MODEL_INFO/PARTS/MU/ESP derive from actual diagnostics, not recovered source declarations.

**`fn_8019C228`** releases model/parts/auxiliary state and attachments. The **180-byte `fn_8019C2C4`** collects up to 256 dependent pointers and routes cleanup by category `+0x97` when owner `+0x250` matches. The **296-byte `fn_8019C5C0`** releases 16 audio handles, updates context progression bits and relinks active/free nodes through **`+0x784/+0x788`**. Secondary release **`fn_8019C7CC`**, 224 bytes, similarly handles auxiliary/audio/list cleanup. No C++ destructor or class identity is established by these ordinary ownership operations.

The **296-byte `fn_8019C998`** scans effect occupancy, chooses a free slot or optionally reuses priority byte `+0x24F == 1`. It references **`NO PULL ESP ESP PRI TYPE LOW` at `0x8020D768`** from **`0x8019CA00`**, and **`NO PULL ESP` at `0x8020D788`** from **`0x8019CA9C`**. MODEL_INFO/PARTS/MU diagnostics **`0x8020D730/744/75C`** are referenced at **`0x8019C038/C150/C420`**. These are game resource diagnostics, not SDK banners.

The primary **112-byte exact `fn_8019CAC0`** null-checks a pointer, searches the effect array, clears resource **`+0x222`** and clears the corresponding LSB-first occupancy bit. The **304-byte `fn_8019D4E0`** sets that bit, clears `0x388` bytes, initializes a transform, explicitly installs callback **`fn_800C3C08` at +0x110**, and assigns defaults. The event allocator copies selector `+0x200` and marker `+0xCF`; its release clears `0x208` bytes and writes **-1 at +CF**. The **496-byte interaction allocator `fn_8019CFE4`** indexes descriptor short arrays by the independently identified difficulty byte **context+F1**.

`fn_8019D208..D47C` initialize common/category-specific actor fields, preserving dynamic links/indexes where needed. **`fn_8019D610`** follows joint-next `+0x84`. **`fn_8019D630`** mutates game PRNG halfword **context+C2** through shift/add byte mixing and repetition avoidance; `fn_8019D66C` combines two outputs. `fn_8019D6A4/D704` construct float mantissas for **[0,1) / [-1,1)**, using exact constants **1 at `0x8020D7BC` and 3 at `0x8020D7C0`**. These are game-context utilities, not identified runtime math implementations.

The **316-byte `fn_8019D768`** sets game viewport/scissor/matrices, queries GX state and projects supplied XYZ to three output floats. SDK dependencies do not make this wrapper SDK source. The supplemental **152-byte exact `fn_8019D8A4`** clamps X/Y against unsigned context dimensions **+AC/+B0**, preserving Z. Final helpers save/restore state bytes **+90..93 at +B30..33** and derive a mode from context **+AA4**; the next function starts the title/menu loop.

**Classification inference:** game-specific pools, actor/event/effect lifecycles, broad gameplay callers, PRNG seed and game projection context establish an engine/game responsibility. This is broader than a hypothesized original file. No SDK source signature, standard runtime implementation, middleware identity or class machinery was established inside it. Individual replacements still need fresh exact checks; the exploratory MODEL_INFO allocator candidate remains non-exact and is excluded from proofs.

## Observations: title/menu control

### Entry, dispatch and closure

`redhot/main_or_core` materializes **`fn_8019D9AC`** at **`0x800E1A5C/0x800E1A60`** and passes it to callback switcher `fn_800E3380` at **`0x800E1A64`**. The entry clears **0x294 bytes at `0x8030BAE0`**, installs **`lbl_80338244`**, sets timing and repeatedly updates/pumps frames. **`fn_8019DA00`** indexes the **14-entry global table `0x8024A9DC`** by signed menu byte **+0**, invoking at **`0x8019DA2C`**. Entry/table/direct closure accounts for **all 21 functions**.

| State | Callback | Observed responsibility |
|---:|---|---|
| 0 | `8019DCEC` | progressive-scan prompt, asynchronous data/card.dat load and card/title preparation |
| 1 | `8019DE58` | startup presentation timing/wait and title data load |
| 2 | `8019DF60` | resource completion / presentation handoff |
| 3 | `8019DFFC` | title/logo/background sprite construction |
| 4 | `8019E2AC` | entrance animation and main menu text |
| 5 | `8019E5D8` | main menu input/highlights/confirmation |
| 6 | `8019E9A4` | new-game/difficulty selection and gameplay handoff |
| 7 | `8019FD74` | SLOT A/B selection and save-card transition |
| 8 | `801A0520` | CONFIG. / @-GALLERY selection |
| 9 | `801A0CB8` | save-card service and restoration of previous views |
| 10 | `801A0E98` | character selection, unlock gates and SUPER control |
| 11 | `801A2458` | idle presentation request and return path |
| 12 | `801A256C` | CONFIG. target: controller/audio/persistent setting controls |
| 13 | `801A3430` | @-GALLERY target: resource-driven choices and presentation requests |

Shared **660-byte `fn_8019DA58`** moves up to four background sprites, wraps a **600-tick** counter and interpolates three channels with byte palette **`0x8024AA14`**. The **812-byte `fn_8019E2AC`** creates **0x3C-spaced** text records: `NEW GAME`, `LOAD GAME`, `OPTIONS` at **`0x8020D854/860/86C`**, actual pointer loads **`0x8019E464/E480/E4A4`**. The **884-byte `fn_8019E5D8`** handles directional words **`0x8026E960`**, highlights, confirm **`0x8026E958 & 0x1100`** and state routing. The **88-byte exact `fn_8019E94C`** resets idle on input; above **480 ticks** it enters state 11 and clears counter/phase bytes.

### Large handlers and direct text/field evidence

The **4,808-byte `fn_8019E9A4`** handles new-game/difficulty UI subphases, unlock-dependent layouts, directional navigation, text/sprite animation, confirm/cancel, sound/fades and eventual gameplay callback **`0x800D868C`**, registered at **`0x8019FB20..FB28`**. Text includes **`@-RATED` at `0x8020D8BC`** from **`0x8019EACC/EB7C`**, **`# @-RATED` at `0x8020D8C4`** from **`0x8019EB1C`**, and **`KIDS` at `0x8020D8D0`** from **`0x8019EBC4/EC1C`**. Confirmation **`0x8019FA1C..FA24`** copies menu selection **+6** into context difficulty **+F1**. Literal glyph placeholders do not prove rendered labels or a complete enum.

The **1,964-byte `fn_8019FD74`** references **SLOT A/B at `0x8020D924/92C`** at **`0x8019FDDC/FE00`**, implements two-column navigation, fades and cancel/reconstruction. It enters state 9 after a preparation service/fade wait. The **480-byte `fn_801A0CB8`** calls save-card service **`fn_80118BC0`** at **`0x801A0CE0`**, reconstructs previous title/load screens through repeated existing setup helpers and preserves prior selection/input.

The **1,944-byte `fn_801A0520`** uses **`CONFIG.` at `0x8020D988`** and **`@-GALLERY` at `0x8020D990`**. Selection 0 routes to state 12, otherwise 13 at **`0x801A0B58..B6C`**. The **2,840-byte `fn_801A256C`** and **2,148-byte `fn_801A3430`** have state/input branches, sprite resources, settings changes and audio/presentation calls. The former consults persistent SDK state through `fn_801C2A04` and audio services. Exact meanings of unlabeled graphics-based controls require assets; these functions remain in a single coarse menu responsibility.

The **5,568-byte `fn_801A0E98`** creates character rows and handles availability/navigation/tint/confirmation. The actual label-to-record-to-code chain is:

| Selection +5 | Text/address | Label pointer PC | UI record | Code written to context +15D / +160 |
|---:|---|---|---|---:|
| 0 | JOE, `8020DA18` | `801A0F64` | menu `+12C` | 0, stores `801A20D4/20DC` |
| 1 | SILVIA, `8020DA1C` | `801A0FB8` | `+168` | 6, value `801A2174`, common stores `801A22A4/22AC` |
| 2 | ALASTOR, `8020DA24` | `801A1004` | `+1A4` | 8, value `801A2208`, same stores |
| 3 | BLUE, `8020DA2C` | `801A1054` | `+1E0` | 7, value `801A22A0`, same stores |

Confirmation reloads **selection +5 at `0x801A2034`**, compares at **`0x801A2048/20E4/217C/2210`**, highlights the corresponding record and performs the stores. This directly identifies **the game context's +160 as a character-selection code**, refining earlier variant/costume/difficulty uncertainty. **SUPER at `0x8020DA34`**, referenced at **`0x801A1260`**, uses a separate input/flag path. [The instruction chain](artifacts/character-selection.json) is reproduced by evidence.py. This is a partial value mapping, not a full character enum, original declaration or identity for an unrelated actor's +160 field.

The primary **240-byte exact `fn_801A3C94`** selects resource **39E/39F** from context **+D4 & 4**, reads argument selection **+6**, and updates sprites through **+130/+134/+138**. It writes float channels **255/80** at sprite **+A8/+AC/+B0** and resource **3A0/3A1** at **+224**. Menu callers and values support tint/highlight interpretation; probe RGB names remain reconstructed. Repeated pointer reloads and literal relocations are included in the proof.

## Boundaries, alternatives and retained data

| Boundary | Both sides / justification | Limit |
|---|---|---|
| **80193110**, supplied left | Prior root 8019309C and initializer 80193104 use table 8024A520; scoped first body is its active callback. | Continuation of event 116. Existing `game/stage_event_116_front` and its source/history remain outside this proposal. |
| **8019BF80** | Last scene helper 8019BEFC is reached from event-11C phase 8019AF30. Right is a widely used gameplay marker followed by MODEL_INFO/PARTS/entity APIs. | A cut at BFA8 would strand a shared service with the closed scene cohort. Per-event files add speculative precision and split shared scene helpers. |
| **8019D9AC** | Left 8019D984 derives a gameplay mode. Right is explicitly registered by main/core, initializes separate menu state and owns the menu closure. | A cut at DCEC leaves entry/dispatcher/common animation with pool utilities. |
| **801A3D84**, supplied right | Last scoped helper ends here; next is the researched progressive-scan prompt called from scoped 8019DD40. | The wider menu module continues outside scope. A future merger requires separately authorized migration preserving existing prompt history. |

There are **39 direct scene-to-core call sites**, **no core-to-scene direct calls**, and **33 internal menu direct sites**. There are 73 internal scene sites and 34 internal core sites. General service reuse and the shared scene-motion helper do not imply original file identity. Finer core cuts between actor/pool/PRNG/projection functions were considered; shared context/types and absent historical-file evidence favor one compact group.

**All data ownership stays unchanged.** Existing `.rodata [0x8020D278,0x8020DC20)` mixes scene vectors/constants, pool diagnostics, conversion literals and menu strings. Event tables **8024A520/560/5A0..5DC**, menu table **8024A9DC**, palettes, context and menu storage retain their current data owners. These are research anchors, not proposed data assignments.

Progressive-scan text **8020DB64..8020DC20** is physically in this owner but consumed via descriptors **8024AACC..8024AB1C** by out-of-scope prompt preparation. The right-neighbor report traces the actual descriptor loads at **801A408C/801A40A0**. This adjacency does not identify earlier event/pool text as prompt code. Raw printable runs **`?fffBH` at 8020D46C** and **`@&ff@` at 8020D5BC** are numeric-literal coincidences: consumers use `lfs`. The string census distinguishes addressed starts from raw printable runs, including short labels and printable tails of preceding floats. No source path or SDK/middleware banner was recovered in scope.

## Compiler/language evidence and exact probes

There are **103 stack frames, all multiples of eight**, and **61 functions using floating loads/stores**. Large bodies use `stwu`-first frames, `stmw/lmw`, r9/r10/r11 temporaries, scalar arithmetic and initializer copies consistent with pinned ProDG game C. All **seven scoped indirect calls** are explained by indexed global event/menu tables; explicitly installed callbacks have concrete address provenance. No paired-single/GQR island, constructor/destructor/RTTI/exception sequence, per-instance vtable dispatch, SDK driver family or middleware identity was established among scoped functions.

C++ could express procedural code, so these observations alone do not prove historical C. Positive gameplay/engine/UI behavior, complete relationships, representative large-handler inspection and complementary exact C probes jointly support admission. GX/matrix/runtime/audio callees do not transfer their classification to callers. Measured compatibility does not uniquely identify a historical ProDG release.

| Probe | Group | Exact bytes | Reproduced behavior | Experiment ID |
|---|---|---:|---|---|
| **fn_80194208** | scenes, primary | 184 | initialized vectors, rotation matrix, transform and actor-channel additions | `6252f18d98614a41b2c0d794bafdde6c` |
| fn_8019BEFC | scenes, supplemental | 132 | short-index occupancy/resource scan and retirement flag | `7a6bb12469e444999b477f9eb79e2a28` |
| **fn_8019CAC0** | core, primary | 112 | null guard, pointer search, resource clear and occupancy release | `c85e2bf43e4f46878188db9ffd05d3a3` |
| fn_8019D8A4 | core, supplemental | 152 | four bounds tests and unsigned screen-size conversions | `9396b3dfa4684a5d9d80bd09d8b0ecc5` |
| fn_8019E94C | menu, supplemental | 88 | input reset, idle threshold and state/phase transition | `9bd099250cab425bada15e993b078f05` |
| **fn_801A3C94** | menu, primary | 240 | state/flag branches, sprite pointers/resources and float highlight channels | `b86acb5fa9f14f72a99719db273b6e41` |

All six record equal original/compiled sizes, **zero differing bytes**, equal expected/actual SHA256s and **prodg 3.9.3, flags `["-c","-O3"]`**. Expected/relocated actual bytes also equal original DOL extents. Standalone inputs live at `scratch/unknown/game_or_lib_1_2_2/<function>.c/.h`; no source scaffold existed and `init` was not used. [Compact receipts](compiler-probes.json), [preserved inputs/full receipts](probes/), [tool hashes](tool-provenance.json) and coverage.json preserve the proof. No compiler flags, oracle, symbol/literal relocation behavior, comparison mask or expected instruction operand was changed; no inline assembly or precompiled body was injected.

Layouts are local partial views, not shared-header proposals. Pool probes use the compiler-supported **GNU C zero-length trailing array** for variable occupancy storage, avoiding a fictitious one-element bound; C99 flexible-array spelling is rejected by this pinned compiler. This does not establish true pool capacity. The scene probe initializes every vector coordinate; sprite RGB labels are provisional. The timeout preserves alias-sensitive reloads. Probe ABIs were checked against inspected uses; no forwarding thunk was used to infer an ABI.

An exploratory MODEL_INFO allocator candidate remains non-exact: best saved attempt is 180/180 bytes with 22 differing bytes. It is excluded from proofs and unpromoted. Earlier source-shape differences and the flexible-array compilation failure remain scratch experiments, not reasons to change the compiler pin.

Reproduce primary proofs using existing installed tools:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_2 fn_80194208
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_2 fn_8019CAC0
python3 tools/decomp_function.py try unknown/game_or_lib_1_2_2 fn_801A3C94
```

Supplemental names use the same `try` command. Regenerate evidence/proof preservation and validate without canonical writes:

```sh
python3 research/regions/unknown_game_or_lib_1_2_2-32940c5c/analyze.py
python3 research/regions/unknown_game_or_lib_1_2_2-32940c5c/evidence.py
python3 research/regions/unknown_game_or_lib_1_2_2-32940c5c/map_functions.py
python3 research/regions/unknown_game_or_lib_1_2_2-32940c5c/archive_probes.py
python3 research/regions/unknown_game_or_lib_1_2_2-32940c5c/validate.py
```

## Dispositions and specific next work

| Part | Disposition | Unresolved work before/during lifting |
|---|---|---|
| 52 scene functions | game C, ready for independent admission review | Recover complete event/actor/effect layouts and ABIs, including unused slots; decode action/camera/input tables and assets before assigning scene names. Preserve event 116's existing front history and shared-helper uses. |
| 49 core functions | game C, ready for independent admission review | Establish capacities, category unions, free-list invariants, resource priority and descriptor ownership; recover common prototypes. Clarify marker +5242C/mode flags. Do not turn SDK-dependent projection into an SDK-source identity claim. |
| 21 menu functions | game C, ready for independent admission review | Recover full 0x294-byte menu/UI structures, input and save-card ABI, settings/gallery resources and glyph mapping. Confirm allocation invariants where original code assumes success. Keep measured character codes separate from a guessed full enum. |

No missing C++/SDK/runtime/middleware adapter is indicated for these inspected parts. Later contradictory evidence requires an explicit revised disposition; an easy helper match is never universal proof.

No canonical source, split/symbol file, manifest, compiler pin, tool/oracle, original input, shared build output, queue or task history changed. No Ninja/full build, download, promotion, commit or nested agent was run. The skill's shared-index update is superseded by the user's session-only edit scope, so `research.md` was not edited. Full native DOL relinking is **pending harness application**, not claimed as a session result.

Final local validation **passed**: all 122 original extents, all six current probe source/header hashes and exact byte receipts, 1,071 saved related bodies, text-only split consistency, unique names and the real read-only harness plan check. Independent review and full-DOL application checks remain pending.

The character-menu +160 mapping was appended through the explicitly authorized journal helper to **`/work/DECOMP_JOURNAL.md`**. The [entry](journal-entry.json) and [append receipt](journal-append.json) document its evidence and limits. Routine compiler successes and exploratory differences were not added to the journal.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 122,
  "new_units": [
    "game/stage_scene_events_116_11c",
    "game/entity_pool_and_core_utilities",
    "game/title_menu_control"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_1_2_2-32940c5c/report.md",
  "usage": {
    "input_tokens": 14173938,
    "cached_input_tokens": 13810048,
    "cache_write_input_tokens": 0,
    "output_tokens": 67412,
    "reasoning_output_tokens": 18794
  }
}
