# Player, stage, save interface and SCR services

Session `fe874a92`, 2026-10-25. **Identification and factory preparation proposal; independent review/application pending.**

All **177 functions / 80,964 bytes (`0x13C44`)** in `unknown/game_systems_1`, `.text [0x80108C50,0x8011C894)`, are assigned to five reconstructed responsibility groups. Propose all five for the pinned **ProDG 3.9.3 `-c -O3` game C lane**. Seven ordinary standalone C probes reproduce **1,004 linked bytes exactly**. The full function/reference inventory, all indirect-call consumers, and substantial original handlers support this classification beyond the probes. No unsupported island is evidenced within these bounds. Original filenames and detailed resource/field meanings remain unrecovered.

| Proposed unit | Inclusive start | Exclusive end | Functions | Bytes | Confidence | Primary exact probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/player_actions_tail` | `0x80108C50` | `0x801100B8` | 57 | 29,800 | medium | `fn_8010AF28`, 216 bytes |
| `game/stage_progression_support` | `0x801100B8` | `0x8011828C` | 88 | 33,236 | medium | `fn_80117E48`, 108 bytes |
| `game/save_load_menu` | `0x8011828C` | `0x8011B2FC` | 20 | 12,400 | high | `fn_8011930C`, 148 bytes |
| `game/menu_widgets` | `0x8011B2FC` | `0x8011B954` | 8 | 1,624 | high | `fn_8011B2FC`, 88 bytes |
| `game/scr_scene` | `0x8011B954` | `0x8011C894` | 4 | 3,904 | high | `fn_8011C75C`, 312 bytes |

Confidence concerns the observed responsibility and coarse ownership, not recovered translation units or exclusive identification of a historical compiler release. Every group has `category: game_c`, `factory_ready: true` **as a proposal**, subject to fresh harness recompilation and independent assessment. Empty callbacks inherit an evidenced table family; they are not compiler probes. No anonymous remainder is needed for this coarse language/responsibility disposition, although narrower identities remain unresolved.

Deliverables: [proposal.json](proposal.json), [text-only split fragment](proposal.splits.txt), [complete 177-row function map](function-map.md), [compiler receipts](compiler-probes.json), and [coverage validation](coverage.json). The report/proposal were checkpointed during research before consolidation.

## Inputs, prior research and method

Read AGENTS.md, research.md, the identification skill, current splits/symbols/compiler configuration, and the latest canonical journal through `python3 tools/decomp_journal.py show`. Relevant prior evidence:

- [Player-actions front](../unknown_game_systems_0-34d66079/report.md): its paired action bank crosses this supplied left edge. Existing source/history stay outside this proposal.
- [Entity/shop container](../game_systems_2.md): `fn_8011C894` is an established 0x7C8-stride pool lookup whose relationship to this preceding code was open.
- [Earlier save/card service](../unknown_pre_main_00_0-e80021a7/report.md): shared card context `0x80338100`, ten 0x400-byte slots, checksums/shadows and dialog services `0x80009384/0x80009728`.
- Journal allocation evidence: context `+0x0C` is tagged **SCR_WORK**; `+0x08` is OM_WORK, `+0x10` ESP_WORK and `+0x30` ETASK_WORK. Shared record offsets alone do not identify pools.

Primary evidence is the original DOL, generated split assembly/ELF inputs and authoritative symbols. Original DOL SHA1: **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. Every scoped instruction byte and 17 selected external bodies was checked against DOL memory. No Ghidra connection, remote decompiler, downloaded reference source or guessed demangling was used. Generated `.file "game_systems_1"` metadata is not original-file evidence.

[`analyze.py`](analyze.py) maps all extents, calls, symbolic address-construction PCs, data previews and aligned pointers. [`evidence.py`](evidence.py) decodes dispatch/resource tables, direct strings and copied text arrays, checks neighboring/callee bodies, and audits indirect calls. [`survey.py`](survey.py) writes individual dispositions and a **47-entry survey of bodies at least 512 bytes**, preserving call/state/store highlights. Full scoped bodies are regenerated under `artifacts/functions/`.

Useful generated evidence: [inventory](artifacts/inventory.json), [callers](artifacts/callers.json), [tables](artifacts/tables.json), [stage registry](artifacts/stage-registry.json), [stage resources](artifacts/stage-resources.json), [string xrefs](artifacts/string-xrefs.json), [copied labels](artifacts/copied-text-arrays.json), [indirect audit](artifacts/indirect-call-audit.json), [large handlers](artifacts/large-handler-survey.json), and [cross-boundary calls](artifacts/cross-boundary-calls.json). These bulk artifacts are generated local output; generators, reports, probe text and compact receipts are durable deliverables.

Static scans do not establish complete dynamic reachability. Two address-construction halves can produce two xref rows for one use. Pointer-like data words are associations until consumers establish their role. All scoped indirect consumers were inspected separately. Printable float bits such as `?fff` are not text evidence.

## 1. Player action continuation and support

**Observations.** The **36-entry selector/runner arrays `0x80226908/0x80226998`** are consumed at **`0x8010DF30..0x8010DF68`**, using player byte **+0x91**. Selection executes first, then the runner for the resulting action. Scoped runners cover slots **0x18..0x22**. Slot 0x18 pairs outside selector **`fn_80108AD4`** with scoped **`fn_80108C50`**, proving that the supplied left edge is inside the bank.

Representative large handlers were inspected:

| Body | Bytes | Concrete evidence |
| --- | ---: | --- |
| `0x80108C50` | 2,096 | Substates +0x92; animations 0x63..0x68; action-bit calls at 0x80108DBC/0x801093D0; contact submission; OM spawn/link at 0x80109078..90; common state setters. |
| `0x8010A748` | 2,016 | Action 0x1E runner; player-kind/difficulty gates, animation/contact setup, effects and sounds. Coordinate conversion and camera-relative angle smoothing at 0x8010AC60..0x8010AC88. |
| `0x8010D424` | 1,940 | Global player tick forms 0x802C6280; uses frame scaling and the eight-entry lifecycle table 0x802268E8 at 0x8010D850; updates movement and contact descriptors. |
| `0x8010DFD4` | 2,040 | Lifecycle 3 animation/meter/context sequence, effects, and state changes. |
| `0x8010EDCC` | 2,092 | Builds/replaces HUD nodes, bars/icons and counters. 0x8010F238..0x8010F2DC reads context +0xF2 and creates decimal glyph resources 0x7F + digit. |

Lifecycle 1 consumes the paired bank; lifecycle 2 consumes the **nine-entry secondary bank `0x80226A28` at `0x8010DFC0`**. All five indirect sites use fixed global tables, including lifecycle 7's table at `0x80226A4C`. Nearby HUD helpers and symmetric linked-effect families **`0x8010F878..0x801100B8`** remain with player support; earlier player actions call those effects. Some helpers, especially `fn_8010EC3C`, also have non-player callers, so this is not claimed as a closed original file.

**Exact compiler evidence.** `fn_8010AF28` reproduces **216 bytes**: context **+0xAA4/+0xF4/+0xA70/+0xFE**, player mode **+0x10E4**, input **`0x8026E954 & 0x400`** and packed-state gates; float accumulation at **+0x1108** using context **+0x52484**; **30.0f** threshold; transition to action **1/0x1F**. Thirteen selectors in established `player_actions_front` call it, plus scoped `fn_8010B58C`. This is substantive branch/float/call code.

**Interpretation/limits.** `player_actions_tail` describes the continuing procedural bank plus lifecycle/HUD/effect support, not recovered move names or filenames. Recover action identities from animation/contact assets, the full player layout and all shared-helper callers. The extra bitset candidate **`fn_8010F73C` remains DIFF**, 316 bytes with 47 differing bytes; preserved source-shape work is excluded from admission proof. An unmatched source shape is not compiler-switch evidence.

## 2. Stage progression, recovery and resources

**Observations.** **`0x801100B8`** starts an embedded-flow lifecycle dispatcher through **`0x80227620`**; `fn_80112758` passes context record **+0x164**. **`fn_80110140` (1,248 bytes)** combines loss/recovery conditions, player animation, timers, camera/effect requests and a positive/zero context +0xF2 branch. Choice handlers **`0x80110668/0x80110920`** consume controller input and shared UI nodes. Their precise rendered labels remain unrecovered. Another embedded flow at **+0x36C** uses `fn_80111EE0/11F18/121DC`; the external frame manager calls their combined stepper **`fn_801126EC` at `0x800D8D94`**.

Actor-state policy is also present. **`fn_801123EC`** gates calls on context flags; its targets select stage/room descriptors at **`0x8022767C`**, scan context **+0x04/count +0x38**, stride **0x1270**, inspect per-actor **+0xA14** bitmaps, and invoke common state/animation services. Its supplemental **68-byte exact C** covers both independent gates/calls and the context reload. External call **`0x80189D64`** consumes no argument.

The **3,116-byte `fn_80113124`** presents progression/results. It copies **RESULT (`0x8020421C`), KIDS (`0x80204224`), ADULTS (`0x8020422C`), `@-RATED` (`0x80204234`), `#@-RATED` (`0x8020423C`)** into local arrays at **`0x80113148..0x80113278`**, then passes local strings to glyph creation. These are actual copied labels despite raw-word symbol annotations. Difficulty/character tables and completion tests control presentation/flags. Preserve literal `@/#` glyph placeholders; rendered labels are not invented. The **2,568-byte `fn_80114120`** animates stage tallies, numeric/text draws and currency **context +0xF8** updates. External calls: **`0x80183C74 -> 0x80113124`**, **`0x801919C8 -> 0x80114120`**.

The later stage setup bank is selected by signed context bytes **+0xC8C/+0xC8D** at **`0x801181CC..0x801181F8`**:

| Table | Actual consumer | Role established from instructions |
| --- | --- | --- |
| `0x8023AC74`, 70 words | `0x801181B4` | Fixed 10-by-7 setup callbacks; 41 non-null slots, including explicit empty callbacks. |
| `0x8023AD8C`, 70 words | `0x80118170..0x801181A0` | Event descriptors passed to separate fn_80189C28; these are not function pointers. |
| `0x8023AEA4`, 70 words | `0x80117F20`, `0x80118124`, lookups | 40 non-null resource descriptors with three count/source pairs and filename/resource fields. |

Setup bodies **`0x80114B88` (972 bytes), `0x8011612C` (2,256), `0x80117268` (1,328)** concretely spawn/configure actors and OM objects, coordinates, links, game flags and sounds. Initialization callers establish setup hooks; no instance-vtable or asserted per-frame-table identity is used.

The resource table leads to **40 concrete `data/st*.dat` paths**. For raw stage/room 0/0, descriptor **`0x80228CA4`** has **33 actor / 42 OM / 5 third-family** records and `data/st000.dat`. **`fn_80117F20`** loads descriptor filename +0x18 at `0x80117F84`, may replace its character digit, loads through `fn_8000ACA4`, and resolves file offsets. Format **`core/st%1d%1d%1dmes.eff` (`0x8020494C`)** is referenced at **`0x801180B4/C0`** with character/stage/room arguments. **`fn_8011710C`** directly references `data/eme6.dat`, `eme3.dat`, `eme7.dat` at **`0x80117148/50`, `0x80117198/A0`, `0x801171DC/E4`**. These are observed load chains, not adjacent-string ownership guesses.

`fn_80117934` materializes **0x18-byte runtime records from 0x20-byte packed descriptors**; `fn_80117C3C` initializes three lists and applies character-specific ID remaps. Primary **`fn_80117E48` exactly matches 108 bytes**: stage/room count from descriptor +8, OM list at context **+0xCAC**, ID halfword +0 comparison, pointer +0x14 return or NULL. Adjacent lookups cover the other two lists. `fn_8011825C/274` resolve/replace offsets relative to context **+0xA5C**.

**Interpretation/limits.** Keep one deliberately coarse progression/recovery, actor-policy and stage setup/resource group. A finer boundary at **0x80114B88** is plausible but would not recover an original translation unit. Every function retains its distinct role in the complete map. The two exact probes cover different subfamilies; large handlers and all four global-table indirect sites corroborate procedural C compatibility. Recover choice labels, progression award enums, descriptor types, the third resource family and complete loader ABI. Raw stage/room indices do not recover episode names. No additional compiler/worker adapter is evidenced as necessary.

## 3. Save/load interface and progress snapshots

**Observations.** The first body switches to **card context `0x80338100`** and menu state **`0x8033822C`**. Large handlers **`fn_8011828C` (2,356 bytes)** and **`fn_80118BC0` (1,868)** initialize/select/validate ten **0x400-byte slots**, call shared checksum/shadow/card services, process controller/dialog results and draw slots. Integration callers: in-game **`0x80188204 -> 0x8011828C`**, title-side **`0x801A0CE0 -> 0x80118BC0`**.

Both load **`data/cardtex.dat` (`0x80204968`)**: construction at **`0x801189B8/C0` / `0x80118CEC/F4`**, loader calls **`0x801189CC` / `0x80118D00`**. `fn_801193A0` confirms slot changes, recomputes checksums, copies a **0x2800 primary** slot to its **0x5400 shadow**, and starts a card write at **`0x8011954C`**. `fn_8011960C` passes **`VIEWTIFULJOEUSA` (`0x802049A8`)** via **`0x801196C4/C8`** into the SDK operation at **`0x801196D4`**; confirmation/request/result behavior supports game-file deletion. `fn_80119984` implements two-stage card-format confirmation/request/poll handling.

`fn_80119B94` builds game metadata: **VIEWTIFUL JOE (`0x802049B8`)** at **`0x80119E6C/70`**, calendar comment **`%d/%d/%04d %02d:%02d:%02d` (`0x802049C8`)** at **`0x80119EA0/B0`**, plus image data. The **2,680-byte `fn_8011A884`** draws a slot, converts its timestamp/calendar, formats date/time using **`0x80204A2C/3C`** at **`0x8011AAB0/B8`, `0x8011AB0C/14`**, and calls shared glyph/widget operations. **`0x80204A48` is binary resource IDs, not text.**

Progress snapshots also belong here: **`fn_8011A15C/244`** copy context **+0xE0 (0x24 bytes), +0x14C (0x18), +0x730 (0x318), +0x104** into **`0x802D8C20/0x802D8FD0`**. **`fn_8011A328/468`** restore them and reset gameplay/collection state. Recovery cleanup `0x80111C98` calls the second restore; this shared API relationship is retained.

**Exact compiler evidence.** `fn_8011930C` matches **148 bytes** of dialog-result branches, status/channel stores, cancel input and sound/menu transitions. Its result ABI is supported by the inspected lower dialog service. `fn_80129D10` uses the existing/int-return sound signature; a void-return guess was an earlier four-byte scheduling DIFF, not the final proof.

**Interpretation/limits.** These are application save/load and serialized/checkpoint progress services around separate SDK and established `game/save_card_service` callees. Game filenames/assets, slot layouts, menu lifecycle and controller policy distinguish the application from SDK implementations. None of the 20 functions has indirect instance dispatch. Recover dialog/result enums, metadata/save-version fields and snapshot contracts; compose declarations with the earlier save and recovery services. Individual replacements still need exact checks.

## 4. Shared menu widgets and glyph groups

All eight bodies were inspected. They implement **15-entry pointer groups**, scaling, wave/placement animation, color/visibility policy, resource glyph creation and tag-based ESP/UI cleanup. **`fn_8011B2FC` matches 88 bytes** of conditional node removal and pointer clearing; supplemental **`fn_8011B354` matches 64 bytes**, including resource **0x34C** multiplier **1.5 (`0x3FC00000` at `0x80204B90`)**.

The **424-byte `fn_8011B394`** applies wave or coordinate placement modes. **`fn_8011B53C/B5E0`** set fields **+0xA8..+0xB4**, visibility policy and optionally draw-order halfword **+0x226**. **`fn_8011B688`, 500 bytes**, iterates text, handles spaces/special glyphs, looks up metrics, creates nodes through `fn_800C5228`, and advances its internal coordinate cursor. **`fn_8011B87C`** scans **45 eight-byte glyph records at `0x8023AFCC`**. A deliberate public return contract for the text helper is not established here.

Final **`fn_8011B8BC`** scans active ESP/UI entries at context **+0x10/count +0x44**, stride **0x388**, checks signed tag **+0xC9**, and removes matches. Title/progression/card callers establish broad use; title-side load alone invokes group cleanup six times at **`0x801A0CFC..0x801A0D38`**, then tag cleanup at **`0x801A0D4C`**. These are game resource services, with no font/runtime implementation or object-vtable calls.

**Remaining work.** Recover complete widget/ESP and glyph metric types, capacities, animation/color enums and text-helper ABI. Resource/glyph IDs do not by themselves recover rendered marketing text. Two exact C probes and the other six inspected procedural bodies support admission.

## 5. SCR scene/pool setup and update

All four complete bodies were inspected. **`fn_8011B954`** selects stage/room scene properties, initializes camera/route auxiliaries, clears context **+0x0C/count +0x40**, stride **0x7C8**, at **`0x8011BA94..0x8011BAAC`**, resolves relative scene data and reserves model workspace. This independently agrees with the journal-backed **SCR_WORK** allocation tag; its expansion/original filename are not recovered.

The **1,472-byte `fn_8011BCA8`** instantiates **0x14-byte placement entries**, resolves model/material data, converts placement coordinates, links records, derives policy bits and stores scene ID **+0x7B8 at `0x8011C1E0`**. The **1,268-byte `fn_8011C268`** scans that pool, checks active flags, updates context scale **+0x1DF8**, applies camera-facing/distance/opacity policies, builds transforms and conditionally updates models. Separate math/matrix implementations remain external.

**`fn_8011C75C` exactly matches 312 bytes**: packed-word **+0x278 -> +0x274** copy, context/record mode branches, flag **4** policy, original byte **+0x27B** scaled into **+0x277**, and policy return. Calls occur at **`0x8011C458` / `0x8011C708`**. The positive threshold is **2^-23 (`0x34000000`) at `0x80204EB0`**, not zero; another is **1.0 at `0x80204EC0`**. Color/alpha and visibility interpretations are supported by surrounding update behavior, while full original field/enum declarations remain unrecovered.

The already owned neighbor **`fn_8011C894`** uses the same pool/count/stride, active flags **+0x8C** and ID **+0x7B8**. This resolves the prior report's open relationship: it looks up this SCR scene pool. It does not authorize migrating existing `game/entity_lookup` source/history.

**Remaining work.** Recover placement/material tags, full SCR layout, visibility/opacity modes and model-service prototypes. A future original-file reconstruction might include the neighboring lookup but requires separate migration scope. These four functions have supported pinned-C admission without that migration.

## Boundaries and alternatives

Every range is start-inclusive/end-exclusive at canonical function starts. Both sides of each boundary were inspected.

| Boundary | Evidence and limit |
| --- | --- |
| **0x80108C50**, supplied start | Selector 0x80108AD4 ends here and pairs with the new runner at action 0x18. Imposed edge inside a player bank. |
| **0x801100B8** | Last symmetric player-linked effect helper returns at 0x801100B4; next dispatches a separate embedded recovery-flow record at context +0x164 through 0x80227620. Shared player references remain explicit service relationships. |
| **0x8011828C** | File-offset setter returns at 0x80118288; next immediately uses distinct card context/menu state and begins a large save UI handler. Independent stage-resource and card-asset chains justify the division. |
| **0x8011B2FC** | Slot renderer returns at 0x8011B2F8; next begins generic 15-pointer cleanup followed by shared widget/glyph APIs. Broad external callers support shared ownership; no original-file claim. |
| **0x8011B954** | ESP/UI tag cleanup returns at 0x8011B950; next selects packed scene data and initializes the distinct SCR pool/model resources. |
| **0x8011C894**, supplied end | Flags/color helper returns at 0x8011C890; next existing lookup uses the same SCR pool. This is a scope edge within a larger responsibility. |

External lifecycle initialization corroborates the relationships: **`0x800D9894 -> SCR init`**, **`0x800D98A0 -> stage resources`**, **`0x800D98A4/A8 -> player hooks/init`**, **`0x800D99C0 -> stage setup dispatcher`**. The frame manager invokes player update at **`0x800D8E58/8C/94`** and SCR update at **`0x800D8F94`**. Cross-calls are preserved, not hidden to imply isolated files.

Finer action/stage splits would largely reflect registry slots rather than source provenance. Splits at 0x80113124 or 0x80114B88 are plausible future organization, not required for this coarse admission plan. Merging widgets into save UI would obscure their independent reuse. Five groups balance these observations. No original source filename was recovered; SCR_WORK is a recovered allocation tag, and labels/filenames are literal bytes.

## Compiler evidence and reproduction

| Exact function | Bytes | Purpose | Final experiment |
| --- | ---: | --- | --- |
| `fn_8010AF28` | 216 | Player primary: gates, float timing, transition call | `85090bfcebd04c8d9067fef9e332ed11` |
| `fn_80117E48` | 108 | Stage primary: signed indices, descriptor and ID scan | `b83fab82232043f7ab13f986699f0f42` |
| `fn_801123EC` | 68 | Stage supplement: two actor-policy gates/calls | `764e4e7904c24a2098317c3fb8c79263` |
| `fn_8011930C` | 148 | Save primary: dialog/status/input and calls | `ad6f0ac95698483983c866daf3f0a682` |
| `fn_8011B2FC` | 88 | Widget primary: conditional removal/clear loop | `0c8d40e5352742dc86b21aebd786d928` |
| `fn_8011B354` | 64 | Widget supplement: branches and float scaling | `66acb90a95ee43f5bfc3a872dbbc6bb7` |
| `fn_8011C75C` | 312 | SCR primary: flags, branches, conversions, packed-byte policy | `d359ce60d0884c589d6a6676f1b58b24` |

All final candidates have zero differing linked bytes at original size. C/headers/notes and compact result receipts are under [probes/](probes/); [compiler-probes.json](compiler-probes.json) includes source/header/target/compiler/configuration hashes. Probes were written directly to `scratch/unknown/game_systems_1/`; no missing-source init, promotion, inline assembly, instruction arrays, register directives, comparison masking, compiler changes or downloads were used.

All **128 LR-saving bodies allocate stack first**: 40 player, 62 stage, 19 save, four widget, three SCR. Frames are eight-aligned. **137 mtlr instructions** account for 128 restorations and **nine audited blrl sites**; no bctr/bctrl or paired-single island was found. Fixed tables, concrete record layouts and substantial application policy corroborate C compatibility. These fingerprints do not prove historical C versus procedural C++ or a unique ProDG release. No observed virtual-dispatch/constructor/exception family requires a C++ lane here; SDK/runtime callees retain separate classifications.

Two exploratory candidates remain explicitly **DIFF** under `unmatched/`: `fn_8010F73C` (316 bytes, 47 differing bytes) and `fn_80110B7C` (116 bytes, 34 differing bytes). They are excluded from exact totals. Detailed attempt history stays in scratch/generated records; ordinary scheduling/register-allocation work remains for those functions.

Reproduce with installed tools and original inputs:

```sh
python3 research/regions/unknown_game_systems_1-fe874a92/analyze.py
python3 research/regions/unknown_game_systems_1-fe874a92/evidence.py
python3 research/regions/unknown_game_systems_1-fe874a92/survey.py
python3 research/regions/unknown_game_systems_1-fe874a92/prepare_probes.py
python3 tools/decomp_function.py try unknown/game_systems_1 fn_8010AF28
python3 tools/decomp_function.py try unknown/game_systems_1 fn_80117E48
python3 tools/decomp_function.py try unknown/game_systems_1 fn_801123EC
python3 tools/decomp_function.py try unknown/game_systems_1 fn_8011930C
python3 tools/decomp_function.py try unknown/game_systems_1 fn_8011B2FC
python3 tools/decomp_function.py try unknown/game_systems_1 fn_8011B354
python3 tools/decomp_function.py try unknown/game_systems_1 fn_8011C75C
python3 research/regions/unknown_game_systems_1-fe874a92/archive_probes.py
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_game_systems_1-fe874a92/validate.py
```

## Data ownership and application conditions

Original **`.rodata [0x8020354C,0x80204EC8)` stays with `unknown/game_systems_1`**. Tables, snapshots, globals and literals retain existing owners. References suggest responsibilities, not exclusive original data ownership. The fragment contains only text; the read-only harness preview retains every non-text section line. Nearby mvpl_sub.c/snd_seq2.cpp paths have external users and establish neither filename nor language here.

[coverage.json](coverage.json) records schema/harness validation, unique names, exact canonical extents and gap-free coverage, original-DOL agreement, text-only preview, current source/header receipts and unchanged oracle/configuration input hashes. **No Ninja/full build was run and no split applied.** The harness must independently recompile primary probes, review the evidence, wait for idle canonical work, preserve source/history/symbol identities, and pass baseline/changed native DOL comparisons plus original checksum before factory inventory application. Unexpected existing ownership/history requires separate migration.

Only this supplied session directory and standalone scratch were intentionally edited. Pre-existing unrelated workspace changes were left alone. The global research index was not edited under the explicit scope restriction. The journal was read but not appended: the allocation/ABI clues used here were already documented, and no rare new reusable finding warranted a canonical append.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 177,
  "new_units": [
    "game/player_actions_tail",
    "game/stage_progression_support",
    "game/save_load_menu",
    "game/menu_widgets",
    "game/scr_scene"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_systems_1-fe874a92/report.md",
  "usage": {
    "input_tokens": 13029540,
    "cached_input_tokens": 12678784,
    "cache_write_input_tokens": 0,
    "output_tokens": 66146,
    "reasoning_output_tokens": 22709
  }
}
