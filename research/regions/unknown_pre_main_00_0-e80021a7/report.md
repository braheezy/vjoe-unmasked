# unknown/pre_main_00_0: game services and common actor actions

Session `e80021a7`, 2026-10-16 local / 2026-10-17 UTC. Standalone identification and factory preparation using the project skill. **Proposed, not applied.**

All **149 functions / 63,940 bytes (0xF9C4)** in `.text [0x80003480,0x80012E44)` are accounted for by five reconstructed responsibilities. Recommend all five for independent review and the pinned game C lane. **Eleven fresh ordinary C probes reproduce 1,520 distinct instruction bytes exactly** with ProDG 3.9.3 `-c -O3`. Every group has its own nontrivial primary probe; no empty callback or tiny setter supplies admission proof.

These are **new responsibility names**, not recovered filenames. The numbered container is not an original translation unit. Confidence concerns the proposed coarse grouping and lane compatibility; historical source-file boundaries and many field/actor identities remain unknown. No anonymous remainder is needed for this coarse disposition: there is no observed unsupported assembly, library implementation island or object-vtable family inside the scope. That does not establish every historical source-language choice or guarantee every future C candidate will match.

| Proposed unit | Inclusive start | Exclusive end | Functions | Bytes | Confidence | Primary exact C probe |
|---|---|---|---:|---:|---|---|
| `game/camera_and_stage_coordinates` | `0x80003480` | `0x80007A40` | 41 | 17,856 | medium | [`fn_800036E8`](probes/fn_800036E8/fn_800036E8.c), 204 bytes |
| `game/save_card_service` | `0x80007A40` | `0x80009AB4` | 32 | 8,308 | high | [`fn_80008AAC`](probes/fn_80008AAC/fn_80008AAC.c), 132 bytes |
| `game/primitive_and_overlay_render` | `0x80009AB4` | `0x8000A898` | 11 | 3,556 | medium | [`fn_8000A3F0`](probes/fn_8000A3F0/fn_8000A3F0.c), 348 bytes |
| `game/disc_loader_and_loading_display` | `0x8000A898` | `0x8000C4E0` | 34 | 7,240 | medium | [`fn_8000B844`](probes/fn_8000B844/fn_8000B844.c), 116 bytes |
| `game/actor_common_actions_front` | `0x8000C4E0` | `0x80012E44` | 31 | 26,980 | medium | [`fn_80011488`](probes/fn_80011488/fn_80011488.c), 156 bytes |

## Inputs, prior work and reproducibility

Read `AGENTS.md`, `research.md`, `.agents/skills/identify-decomp-region/SKILL.md`, current splits/symbols/compiler configuration, and the latest canonical journal through `python3 tools/decomp_journal.py show`. The [neighboring common-action/controller report](../unknown_pre_main_00_1-475c6856/report.md) supplied leads for the actor registry and right-edge continuation; this session independently re-read their original consumers and the scoped tables. Relevant cross-checks include the [model/render report](../unknown_game_or_lib_2_0-2e78ecab/report.md), [screen-effect continuation](../unknown_game_or_lib_2_1-d3b90561/report.md), [ESP/debug text report](../unknown_pre_main_06-92a803b8/report.md), and [local SDK comparison](../../sdk/mkdd-comparison/README.md).

Primary inputs are the original DOL, `build/GVJE08/asm/unknown/pre_main_00_0.s`, its split ELF object, and neighboring original split assembly/data objects. DOL SHA1 is `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. No Ghidra connection, remote decompiler, internet identification or unverified demangled names were used. Generated `.file "pre_main_00_0"` text is scaffold metadata. The nearby `aram.c` path at `0x801F6BA0`, preceding this unit's data, has no scoped reference establishing a filename here.

The [complete 149-row function map](function-map.md) gives exclusive ends, sizes, ownership and reconstructed responsibilities. Its [machine-readable version](artifacts/functions-annotated.json) includes original instruction hashes, calls and table positions. [`analyze.py`](analyze.py) verifies gap-free coverage and every original function byte against the linked DOL; see [original-input validation](artifacts/validation.json), [full scoped disassembly](artifacts/region.s), [inventory](artifacts/inventory.json), [whole-game call graph](artifacts/call-graph.json), [incoming calls](artifacts/callers.json) and [shared data xrefs](artifacts/shared-data-xrefs.json).

[`evidence.py`](evidence.py) preserves original neighboring/callee bodies, [typed table observations](artifacts/tables.json), [main-data relocations](artifacts/table-relocations.json), [primitive-table relocations](artifacts/primitive-table-relocations.json), [direct string xrefs](artifacts/strings-xrefs.json), [indirect font-string xrefs](artifacts/font-strings-xrefs.json), and the [indirect-call audit](artifacts/language-audit.json). Raw word scanning also finds pointer-looking values such as `0x800080FF` and `0x80010200`; these are not treated as function identities or boundaries. Actual symbol relocations, valid function starts and consumers support the tables used here.

## Camera and stage coordinates: observations

`0x80003480..0x80005DB0` contains camera reset, modes, scripted frames, projection/view construction, shake and smoothing. `lbl_803381B0` is the shared game-context pointer. Eye/target vectors recur at context **+0x19E8/+0x1AB8**, projection at **+0x1A18** and view matrix at **+0x1A58**. `fn_80003FEC` (460 bytes) calls the main update at `0x80004024`, constructs projection at `0x800040E0`, submits it at `0x800040F0`, rotates the up vector, applies shake at `0x80004198`, and builds the final look-at view at `0x8000419C`. `fn_800041B8` adds the shake vectors and calls the separate look-at routine at `0x80004200`.

`fn_80004214` is a **3,556-byte** camera handler, not a generic math primitive. It reads the selected target at context **+0x1DCC**, updates mode/transition bytes **+0x2448..+0x244B**, mixes camera parameters, applies target/player state and stage wrapping, calls the coordinate converter at **0x8000472C**, and tracks eye/target through `fn_800059C8` at **0x80004F0C/0x80004F24** and related paths. `fn_80003BD4` (1,048 bytes) iterates camera constraints from context **+0x1DE4**, using **0x2C stride**, target coordinates and game flags.

`fn_800036E8` observes sequence flags/cursor/clip/mode at **+0x1CA0/+0x1CA4/+0x1CA8/+0x1CAC**. It selects **0x20-byte frames after a 0x10-byte header**, calls the six-float camera setter at **0x8000374C**, converts degrees using exact float constants **pi at 0x801F6C00** and **180 at 0x801F6C04**, advances the cursor and stops at the clip count. The exact **204-byte primary probe** covers this sequence, floating-point argument ABI, arithmetic and branches.

The four **0x44-byte shake records at +0x1CBC** connect `fn_80005378` allocation, `fn_80005490/0x800054D8` clearing and the **780-byte** `fn_80005530`. The latter chooses an active record, advances/folds timing, randomizes a displacement, transforms it and writes eye/target offsets. `fn_800059C8` (708 bytes) handles horizontal/vertical damped tracking with speed limiting and orientation correction.

The later routines are **stage-route coordinate support**, not a separate inferred terrain/collision library. `fn_80006A60` (824 bytes) consumes context **+0xC90 route samples**, interpolates positions/orientation and normalizes coordinates using **+0xC9C period**. `fn_800067D0` (656 bytes) builds optional position/rotation/offset outputs through that shared representation and matrix/vector services. `fn_80006DD8` / `fn_80007034` build route sample sequences with **0x1C-byte waypoint records** and **0x10-byte samples**; `fn_80007464` (724 bytes) interpolates from neighbor vectors and sample counts. `fn_80005DB0` applies conversion to selected actor-like objects and enabled **0x388-byte records**.

`fn_80007738` visits the player record `0x802C6280` and selected stage actors, calling the wrap helpers. The **132-byte exact** `fn_8000783C` updates position Z and a nullable paired vector using context **+0xA8C bit 0x40000000** and **+0xC9C period**. `fn_80007970`, immediately before the proposed end, computes a periodic signed difference with bounded loops. Supplemental **64-byte exact** `fn_80006D98` is a branch-bearing absolute-distance attenuation computation, not a setter.

**Interpretation/disposition.** Keep all 41 functions as `game/camera_and_stage_coordinates`. Camera setup and the broadly shared coordinate utilities are tightly connected through camera consumers, route/period state and ordinary game context. Coordinate queries have many external gameplay users; such reuse does not establish a separate original library/file boundary. The small object-configuring helper `fn_8000583C` is retained in this coarse service neighborhood; its exact historical affiliation is weaker than the overall game C classification. Naming original camera/route files or splitting at `0x80005DB0` would exceed the evidence.

**Remaining work.** Recover complete route headers, waypoint/sample layouts, the 0x388-byte record type and camera parameter meanings. Trace all `fn_8000583C` consumers before a finer ownership claim. Preserve the six-float camera ABI and original float widths while matching larger handlers; three exact probes support admission, not blanket function replacement.

## Save/card service: observations

The sharp transition at **0x80007A40** introduces `lbl_80338100`, a distinct **0x6C-byte card context** initialized by `fn_80009194`. Three wrappers set operation codes **2/1/3** at context **+0x08** and run `fn_80007B0C` (1,196 bytes). It mounts/checks a channel, opens/creates the application save, reads/writes it, updates card status and maps results. Game ID **`VIEWTIFULJOEUSA` at 0x801F6E38** is directly referenced at **0x80007C20/0x80007C24**, **0x80007D60/0x80007D70**, **0x80008448/0x8000844C** and **0x80008D78/0x80008D80**. These are actual instruction xrefs, not string adjacency.

The only scoped indirect call in this group is **0x80008250**, loading a function from the **14-entry global state table 0x8020E4A0** indexed by the context state byte. ELF relocations identify its callbacks. `fn_80008360` (836 bytes) repeats mount/open/read steps, handles shadow recovery and applies loaded game option flags. `fn_800091D4` probes both channels and records compatibility, including sector-size comparison **0x2000**. Calls target separate SDK code, for example **0x801E3620**, **0x801E4E8C** and **0x801E5044**; local donor candidates support CARD mount/write/delete descriptions, without making those SDK implementations part of this proposed unit.

`fn_80008058` establishes save magic **0x19711019**, the common **0x400-byte block at buffer +0x2400** and its shadow **+0x5000**, plus **ten 0x400-byte slots at +0x2800** and their shadows **+0x5400**. `fn_80009080` computes XOR checksums with seed **0x20030528**, reproducing all **64 bytes** exactly. `fn_80008E1C` / `fn_80008F38` validate primary/shadow blocks, restore valid copies and print diagnostics. Direct instruction pairs **0x80008EEC/0x80008EF0** reference `common:shadow_backup!` at **0x801F6E48**; **0x80009000/0x80009004** reference the indexed counterpart at **0x801F6E60**.

`fn_80009384` (932 bytes) builds game UI resources from **32 0x10-byte dialog records at 0x8020E4D8**, slot/game-selection state and resource IDs. `fn_80009728` (852 bytes) handles controller navigation/confirmation/cancellation, sounds and dialog results. The **132-byte primary exact `fn_80008AAC`** combines availability checks with this dialog API and state transitions; its ordinary C implementation proves more than the easy checksum alone. The final `fn_80009A7C` creates one fixed UI resource through the same helper.

**Interpretation/disposition.** `game/save_card_service` is game-specific save/load/recovery and user interaction around the SDK. The game identifier, save layout, context, controls, resources and static state machine distinguish it from an imported SDK card module. Both exact probes and larger original handlers support the pinned C lane. State-table callbacks are not vtable dispatch.

**Remaining work.** Recover meaningful enums for operation/result/dialog states, full persistent save fields/versioning and the SDK card-status structure. Probe source names stay reconstructed. Normal matching should compose the shared context and SDK declarations without changing the compiler profile or treating application wrappers as SDK imports.

## Primitive/overlay renderer: observations

`fn_80009AB4`, `fn_80009B30` and `fn_80009BF4` initialize plain primitive descriptors with type at **+0x14**, vectors beginning **+0x18**, packed colors **+0x48..+0x54**, and attachment/depth fields **+0x5C/+0x60**. Type 0 describes the two-endpoint ribbon path; types 2/3 select later primitive renderers. Their constructor-like shape does not establish a C++ class.

The **four callback pointers at 0x8020DC38** are confirmed by ADDR32 relocations to **0x80009CB8, 0x80009F60, 0x8000A090, 0x8000A1E0**. External **`fn_801A45EC`** copies the table at **0x801A4600..0x801A4644**, iterates **0x74-byte descriptors** at **0x801A467C**, indexes by type at **0x801A47A4..0x801A47B0**, and passes the selected callback into the game draw queue at **0x801A47B4**. This grounds the shared descriptor/renderer membership. The table remains in another unit's `.rodata`.

`fn_80009CB8` (680 bytes) computes camera-facing ribbon corners with vector/angle/matrix routines and emits four colored vertices. `fn_80009F60` (304 bytes) and `fn_8000A090` (336 bytes) emit three/four vertices respectively. Original stores **0x8000A028..0x8000A078** send positions and colors to FIFO **0xCC008000**. These are game wrappers using the shared camera projection/view, not implementations of the called GX library. `fn_8000A76C` / `fn_8000A7F0` emit fixed **512-by-448** overlays; the latter temporarily changes and restores depth-related settings.

The **348-byte primary exact `fn_8000A3F0`** sets projection, color/blend state and the model/view matrix path. Its signatures were checked beyond byte equality: **`fn_800F8B00`** consumes output/model matrix pointers, scale/rotation/translation vector pointers and an integer mode. The probe uses those pointer types, a **4x4 projection at context +0x1A18**, **3x4 view at +0x1A58**, a local 3x4 matrix and an addressable packed color. No numeric pointer-as-integer ABI guess is counted as a finished proof.

**Interpretation/disposition.** Keep 11 functions as `game/primitive_and_overlay_render`. Shared descriptors, queue callbacks, pipelines and context connect the ordinary primitive and overlay paths. No source path, original filename or upstream copied-source identity was recovered. The exact branch/call/matrix probe and inspected vertex emitters support procedural game C.

**Remaining work.** Recover the full descriptor union and queue declarations. A supplemental overlay probe (`fn_8000A76C`) remains **136 versus 132 bytes**: its C address expression emits an extra address-construction instruction compared with the original negative store displacement. Its failed receipt is retained, not counted as proof. Resolve that source/header expression during matching; it does not justify changing the pin. A finer overlay-only split is unnecessary for admission and lacks original-file evidence.

## Disc loader and loading/error display: observations

`fn_8000A898` initializes the application file subsystem and adjacent font/error display. **0x8000A8B8/0x8000A8BC** directly reference the FST diagnostic at **0x801F6ED8**. `fn_8000A99C` (672 bytes) routes transfer flags, queues requests, optionally waits while presenting loading effects and debug status, and aligns returned sizes. Its three wrappers supply distinct flag families **0x101/1**, **0x4101/0x4001**, **0x8101/0x8001**. `fn_8000B4BC` (240 bytes) resolves entries, allocates requests and prints the rendering-filter diagnostic through **0x8000B500/0x8000B504** referencing **0x801F6F14**.

The application owns **0x94-byte request records**, a priority-linked queue and **0x10-byte completion records at 0x802630C0**. The only scoped indirect calls here load global tables: **0x8000B298** uses **0x8020E700** (main-RAM copy or ARAM transfer), and **0x8000B424** uses **0x8020E708** (three request stages). The first is a **transfer-backend table, not a decompressor table**: `fn_8000AD18` calls the separately inspected byte/word copy loop **0x801B89C8**, increments byte progress and flushes cache; `fn_8000ADC4` starts the separate ARAM service with callback `fn_8000AD88`.

The large **640-byte `fn_8000AE90`** opens/interprets a request header and initializes transfer state. **576-byte `fn_8000B110`** reads aligned chunks through staging buffer **0x805C8000**, dispatches a transfer backend and advances remaining/progress fields. The final stage `fn_8000B350` closes the DVD entry and completes the slot. `fn_8000B5AC` inserts by priority; `fn_8000B6C4` cancels pending/active work and waits for asynchronous cancellation. These are application request protocols around external DVD/ARAM/cache services.

The **116-byte exact primary `fn_8000B844`** returns complete/error/pending state, reads the low flag byte from a 32-bit completion word and conditionally copies three output fields. The **84-byte exact `fn_8000AE3C`** is the callback passed into DVD reads at **0x8000AF44 / 0x8000B20C**. It follows the file-info application pointer at **+0x2C**, clears pending **0x20000000**, handles **-3/-2/-1** and checks expected byte count **+0x5C**. Probe volatile fields preserve the original repeated word accesses; this is a representation of observed asynchronous access, not recovery of the original qualifier spelling.

The display helpers are joined by direct calls, not merely nearby placement. `fn_8000A99C` invokes **`fn_8000BA48`** while waiting. That **788-byte** handler creates/advances game loading effects; `fn_8000BE1C` matches **43 five-byte stage-transition records at 0x80213F00**. `fn_8000B8B8` (400 bytes) polls disc status, coordinates game/audio suspension and calls drawing setup at **0x8000B9CC**, then message rendering at **0x8000B9D8**.

**Indirect string evidence.** The **13 message-line descriptors at 0x80213FD8** contain signed counts, continuation fields and ASCII pointers. `fn_8000C078` establishes the table at **0x8000C09C/0x8000C0A8**, loads a text pointer from row+4 at **0x8000C0BC**, calls glyph helper **0x8000C14C at 0x8000C0F8**, and uses the advanced source pointer at **0x8000C0FC**. The rows refer to disc-error/cover/insert-disc text, including **“The Disc Cover is open.” at 0x801F7054** and a line naming the **Viewtiful Joe game disc at 0x801F6FE0**. The actual data-pointer chain is saved; these strings need not appear as direct instruction-symbol xrefs.

Supplemental **92-byte exact `fn_8000C14C`** clears a **0x120-byte glyph image** and calls the external font rasterizer at **0x8000C190**. `fn_8000C1A8` iterates glyph metrics and emits textured FIFO quads; `fn_8000C398` configures one glyph texture/pipeline. Previous model/render research independently uses `fn_8000C14C` for progressive-scan prompt glyphs. These shared SDK-font callers are application display code; no ROM-font implementation is moved into this unit.

**Interpretation/disposition.** The 34-function `game/disc_loader_and_loading_display` is deliberately coarse: request transfer, waiting/loading presentation and disc-error text form an application loading subsystem. Font helpers are shared with other game prompts. Keeping these related services together is more defensible than claiming original DVD/loading/font source files. Three independent exact probes and the inspected larger request/display handlers support the pinned game C lane.

**Remaining work.** Recover complete request/flag/slot enums and reconcile DVD/ARAM callback prototypes. Establish the exact meanings of the three completion fields. Investigate separate loading-effect/font ownership only if a later task needs finer units; ordinary matching can retain the current coarse group. Keep the glyph helper's advanced text-pointer return and SDK implementation boundary intact.

## Common actor actions, front: observations

The **0x8021CFC8 actor callback registry** holds **update `0x8000C4E0` / contact `0x8000C8E4`** pairs. The same pair is registered for selectors **00, 08, 0A, 0F, 14, 4C, 53, 81, C2, C3**; ADDR32 relocations and the whole-data scan agree. Independent original consumers **`fn_8009F5E4`**, **`fn_8009F984`**, **`fn_8009FB28`** select by actor byte **+0x9A**. The main actor loop uses **0x1270 stride**. Kind/subtype **+0x94/+0x95** are separate fields; do not infer a character identity from a registry index.

`fn_8000C4E0` (1,028 bytes) uses context timing/camera state, handles effect references and hitbox/contact setup, and dispatches the **seven-entry major-state table 0x80214040 at 0x8000C69C**. `fn_8000C8E4` (1,504 bytes) snapshots **+0x90..+0x93** to **+0xFA8..+0xFAB**, reads the contact block **+0x5E8**, health **+0xFAC**, contact/actor flags and selects actions/reactions. The inspected state helpers `fn_800FE8C0` / `fn_800FE8D8` establish major/action/substage/variant at **+0x90/+0x91/+0x92/+0x93**.

`fn_8000CEC4` (1,688 bytes) is major-state 0 initialization, branching on actor kinds to set health, scale, collision data, animation, flags and the initial action. `fn_8000D55C` dispatches **49 common actions at 0x8021405C**, with the actual call at **0x8000D700**. This table reaches functions much later in the DOL and the previously researched tail, proving the numbered input boundary is artificial. `fn_800123FC` dispatches reactions at **0x800124DC** through **0x802140FC**: this is the **same nine-entry suffix as common actions 40..48**, not an unrelated vtable.

Large scoped samples support the shared action responsibility:

- **`fn_8000DE04`, 3,080 bytes, action 2:** six-stage animation/movement sequence, actor-kind animation choices, projectile/effect creation **ID 0x119 at 0x8000E268**, active contact windows, sounds, cleanup and state transitions. It passes the next-region helper **`fn_80012E44` at 0x8000E910/0x8000E918** into a common effect-callback service.
- **`fn_8000D71C`, 1,576 bytes, action 0:** target/player and stage checks, staged animation, facing/movement and return/attack decisions through ordinary shared services.
- **`fn_8001171C`, 1,700 bytes, action 26:** animations **0x41/0x42**, common effect callback **0x80012E44** passed at **0x80011824..0x80011860**, linked effect **0x123 at 0x8001193C**, phase-driven motion, sound and final cleanup.
- **`fn_80011DC0`, 1,596 bytes, action 39:** long animation/acceleration/landing sequence using shared movement and float interpolation calls. It stays in the same actor layout and procedural API.

The **156-byte primary exact `fn_80011488`**, action **24** at table entry **0x802140BC**, selects animation **0x44 for kind 8/0x81, otherwise 8**, increments substage and falls through to the common animation tick. The tick service's integer return is verified and ignored here. Supplemental **128-byte exact `fn_80012724`** resets a sound/counter/flag and iterates **32 effect pointers at +0x834**, writes **0.95f from 0x801F74FC to effect +0xC4**, then clears references. The neighboring ESP report independently identifies the equivalent +0xC4 behavior as fade control; the probe uses a neutral field label.

`fn_80012538` sets sound/counter and attached effects for reactions; it has multiple callers in the already researched common-action tail. The final three **32-byte wrappers at 0x80012DE4/0x80012E04/0x80012E24** are major states 4/5/6 ticking shared animation. They are mapped but are **not** compiler admission probes.

**Interpretation/disposition.** Keep 31 functions as `game/actor_common_actions_front`. The shared registry, major/action/reaction tables, actor fields and nontrivial exact probes support procedural game C. The scope ends inside this continuing responsibility; it does not establish an original source-file end. No character name or historical filename is recovered.

**Remaining work.** Recover complete common-actor/contact/effect types and animation/resource identities. Use actual GPR/FPR signatures for shared game callees. Combining this front with the existing `game/actor_common_actions_tail` would require a separate migration preserving its C and factory history; this proposal deliberately owns only the supplied range.

## Boundary audit and alternatives

| Boundary | Last function on left / first on right | Evidence and limit |
|---|---|---|
| `0x80003480` | `.init` ends / `fn_80003480` begins | Supplied start and first DOL text address. Reset helpers connect to the camera group; no original file/entry-point claim follows from section order. |
| `0x80007A40` | `fn_80007970` / `fn_80007A40` | Periodic coordinate-difference math ends; a card-operation wrapper introduces distinct card-context state and the following coherent save/file/dialog service. Strong responsibility transition. |
| `0x80009AB4` | `fn_80009A7C` / `fn_80009AB4` | Card-specific final UI helper ends; primitive descriptor initialization begins and joins the externally consumed renderer table. Shared GX/effect dependencies do not extend card ownership through the renderer. |
| `0x8000A898` | `fn_8000A7F0` / `fn_8000A898` | Fixed overlay draw/state restoration ends; FST/file/font initialization begins a loader with its own requests, callbacks, globals and application callers. |
| `0x8000C4E0` | `fn_8000C398` / `fn_8000C4E0` | Glyph texture/GX setup ends; actor callback-registry entry, 0x1270 actor layout and major/action dispatch begin. Rendering or SDK dependence alone cannot explain the actor state tables. |
| `0x80012E44` | `fn_80012E24` / neighboring `fn_80012E44` | Supplied end only. Common actor actions/effect callbacks continue; exact left ownership ends without moving the existing tail. |

Possible finer cuts at route utilities **0x80005DB0**, overlays **0x8000A76C**, loading effects **0x8000BA48** or shared font helpers **0x8000C078** were considered. They separate sub-responsibilities but do not recover original source files; direct callers, shared state and table relationships support keeping the proposed coarse groups. Conversely, collapsing all 149 functions would hide well-supported camera/card/render/loader/actor transitions. No additional compiler-support boundary is required inside the scope.

## Compiler/language evidence and exact receipts

The observed nonleaf bodies repeatedly use the stwu-first, small aligned frame, saved-register/stmw and later LR-store patterns seen in the exact ProDG probes. Float literals use the existing strict relocation mapper and original referenced data; no operands were masked or copied from expected instructions. These fingerprints support the measured results; they are not an independent compiler-version oracle.

All **six** scoped indirect calls are explained by global arrays: **0x80008250**, **0x8000B298**, **0x8000B424**, **0x8000C69C**, **0x8000D700**, **0x800124DC**. No scoped indirect target is loaded from an object vtable. The scan found no paired-single instruction island in this scope; no inspected constructor/destructor chain, exception/RTTI or vendor banner requires a C++/middleware adapter. Flat records and callback arrays alone do not prove historical C; the supported claim is **procedural game responsibility and compatibility with pinned C**, strengthened by multiple samples across the broad groups.

SDK/cache/font/copy/math bodies are explicitly outside the scoped text. The local SDK comparison includes byte-exact vector-add/subtract/scale and matrix-vector leaves used here, plus pattern-only candidates for other SDK calls. Where source identity/relocations have not been independently verified, SDK-style names in this report describe behavior and remain hypotheses. None of those library candidates supplies admission evidence for our game groups or authorizes an SDK import.

Fresh exact probes and their durable source/headers/notes:

| Function | Bytes | Purpose | Receipt |
|---|---:|---|---|
| [`fn_800036E8`](probes/fn_800036E8/fn_800036E8.c) | 204 | primary | [ordinary try result](probes/fn_800036E8/result.json) |
| [`fn_80006D98`](probes/fn_80006D98/fn_80006D98.c) | 64 | corroborating | [ordinary try result](probes/fn_80006D98/result.json) |
| [`fn_8000783C`](probes/fn_8000783C/fn_8000783C.c) | 132 | corroborating | [ordinary try result](probes/fn_8000783C/result.json) |
| [`fn_80008AAC`](probes/fn_80008AAC/fn_80008AAC.c) | 132 | primary | [ordinary try result](probes/fn_80008AAC/result.json) |
| [`fn_80009080`](probes/fn_80009080/fn_80009080.c) | 64 | corroborating | [ordinary try result](probes/fn_80009080/result.json) |
| [`fn_8000A3F0`](probes/fn_8000A3F0/fn_8000A3F0.c) | 348 | primary | [ordinary try result](probes/fn_8000A3F0/result.json) |
| [`fn_8000AE3C`](probes/fn_8000AE3C/fn_8000AE3C.c) | 84 | corroborating | [ordinary try result](probes/fn_8000AE3C/result.json) |
| [`fn_8000B844`](probes/fn_8000B844/fn_8000B844.c) | 116 | primary | [ordinary try result](probes/fn_8000B844/result.json) |
| [`fn_80011488`](probes/fn_80011488/fn_80011488.c) | 156 | primary | [ordinary try result](probes/fn_80011488/result.json) |
| [`fn_80012724`](probes/fn_80012724/fn_80012724.c) | 128 | corroborating | [ordinary try result](probes/fn_80012724/result.json) |
| [`fn_8000C14C`](probes/fn_8000C14C/fn_8000C14C.c) | 92 | corroborating | [ordinary try result](probes/fn_8000C14C/result.json) |

[`compiler-probes.json`](compiler-probes.json) records current experiment paths, source hashes, compiler/flags, exact byte counts and target/actual SHA256. [`archive_probes.py`](archive_probes.py) checks the current source/header/notes and oracle-input hashes before saving compact receipts. Generated relocated disassembly/raw comparisons remain under `artifacts/probes/`; full experiments remain in `scratch/unknown/pre_main_00_0/<function>/experiments/`. Each primary probe is directly reproducible from this workspace with `python3 tools/decomp_function.py try unknown/pre_main_00_0 <function>`.

Probe partial types model observed layout and ABI, not recovered shared headers. The render probe's matrix/vector pointer types and projection size were checked against callees and recompiled. Callback volatile word accesses follow the original memory operations; original source qualifiers are unknown. Every selected final C/header/notes set received a fresh exact recheck. [All 38 experiments](artifacts/probe-history.json), including unsuccessful intermediate candidates and the extra overlay source-shape difference, remain recorded. No failed result is counted as proof. No flags or compiler settings were changed; no probe was promoted.

## Data ownership, admission plan and verification

The application proposal is **text-only**. Retain original `.rodata [0x801F6BD0,0x801F7560)` under `unknown/pre_main_00_0`. Card, loader, text and actor tables in `.data` remain `main_data`; global context/state/pools remain in their existing BSS/small-data owners. The primitive callback array **0x8020DC38** remains `.rodata` owned by **`unknown/game_or_lib_2_0`**, despite referring to these earlier render functions. Referenced literals, save strings and disc-error text are usage evidence, not instructions to migrate data. This is consistent with the journal's cross-object literal finding.

`factory_ready: true` means **research recommendation for independent review**, not completed admission. All five primary probes exceed 32 bytes and are backed by other functions/language evidence. There is no unsupported remainder to disguise or hold out of the lane; uncertainties listed per group are ordinary type/semantic/matching work, not evidence for assigning a different compiler or adapters. If review rejects a particular grouping or its support, retain the documented evidence and revise that segment's disposition before application.

1. Independently review responsibility boundaries, source/ABI assumptions, compiler pin, primary probes and representative large handlers. Independently recompile each selected primary from its preserved original-unit scratch files.
2. After canonical coordinator/dedicated work is idle, the harness may change only this region's text ownership according to [`proposal.json`](proposal.json) and [`proposal.splits.txt`](proposal.splits.txt). It must retain all data ownership, symbol identities, existing source and task history. The five proposed names are unique and have no pre-existing unrelated unit ownership.
3. The harness creates INCLUDE_ASM sources/snippets for approved new units and checks exact function coverage/ownership. These research probes are evidence; they are not automatically promoted replacements and do not overwrite other units.
4. The harness performs the existing/changed native full-DOL comparisons and original checksum verification, then syncs the factory inventory. Those application/build/queue steps were not run by this research session.

[`validate.py`](validate.py) performs the schema and read-only `harness.regions.validate_plan` check (without opening `scope()` or the task queue), verifies split/JSON/149-function agreement, all original DOL instruction bytes, each current exact probe/input hash, local report links and unchanged tracked files outside this session. [Final validation receipt](artifacts/plan-validation.json) records the results and hashes. [Original-input validation](artifacts/validation.json) verifies all original assembly bytes; **it is not a native rebuild or a claim that 63,940 bytes were compiled from C**. Only 1,520 distinct bytes were compiled in the eleven probes.

Only this supplied research directory and original-unit probe scratch were edited. Canonical source/splits/symbols/manifests/compiler/tool/oracle files, original inputs, installed tools, shared build outputs and queue were left unchanged by this session. No Ninja/full build, download, commit, nested agent or canonical research-index edit was performed. The narrower user scope supersedes the skill's general index-update instruction. No journal entry was added: findings here are region-specific and apply existing ABI/table/literal guidance.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 149,
  "new_units": [
    "game/camera_and_stage_coordinates",
    "game/save_card_service",
    "game/primitive_and_overlay_render",
    "game/disc_loader_and_loading_display",
    "game/actor_common_actions_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_00_0-e80021a7/report.md",
  "usage": {
    "input_tokens": 14453560,
    "cached_input_tokens": 14074880,
    "cache_write_input_tokens": 0,
    "output_tokens": 80135,
    "reasoning_output_tokens": 34873
  }
}
