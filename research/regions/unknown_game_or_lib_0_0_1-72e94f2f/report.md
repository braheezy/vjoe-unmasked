# Game audio control tail and stage scene events 0x01–0x26

Session `72e94f2f`, 2026-10-25. **Research and factory preparation proposal only; independent recompilation, review and application remain pending.**

Two reconstructed responsibility units cover the entire supplied `.text [0x80129E1C,0x8013C228)`: **172 functions and 74,764 bytes (`0x1240C`)**. Both have sufficient game C evidence to propose admission to the unchanged **ProDG 3.9.3 `-c -O3`** lane. Five ordinary C probes match **848 original linked bytes** without operand masking. No unsupported text remainder is needed by the observed classification. Original filenames, exact historical compiler release and scene identities remain unresolved.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Confidence | Factory admission probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/stage_audio_controls_tail` | `0x80129E1C` | `0x8012A98C` | 24 | 2,928 (`0xB70`) | medium | `fn_8012A898`, 244 exact bytes; supplementary `fn_8012A688`, 136 |
| `game/stage_scene_events_001_026` | `0x8012A98C` | `0x8013C228` | 148 | 71,836 (`0x1189C`) | medium | `fn_8012DB98`, 236 exact bytes; supplementary `fn_8013A550`, 104 and `fn_8013B644`, 128 |

The useful names are newly assigned responsibilities. Registry selectors and literal paths are recovered observations; none establishes an original source filename. `tail` records that the audio responsibility starts earlier, in the existing prepared `game/stage_audio_controls_front`. Its source/history is outside this session's ownership.

Deliverables are this report, [proposal.json](proposal.json), and the **text-only** [proposal.splits.txt](proposal.splits.txt). The original anonymous unit retains its existing data ownership when the harness applies text ownership after review.

## Scope, provenance and previous research

Read the project identification skill, AGENTS.md, [research.md](../../../docs/research.md), compiler pin, current split/symbol maps and latest canonical journal through `python3 tools/decomp_journal.py show`. Relevant previous reports were the [adjacent audio services/front](../unknown_game_or_lib_0_0_0-0c784749/report.md), [following events 0x27–0x54](../unknown_game_or_lib_0_1_0-cec1742f/report.md), [later event bank](../unknown_game_or_lib_0_1_2-99179c79/report.md), [stage-flow helpers](../unknown_game_or_lib_1_2_1-62dccd43/report.md), and [labeled game work pools](../unknown_pre_main_07-cd8a8618/report.md). Earlier compiler results inform hypotheses; the probes here were reconstructed and checked afresh in this workspace.

Primary inputs are `build/GVJE08/asm/unknown/game_or_lib_0_0_1.s`, its original split ELF object, authoritative `config/GVJE08/{splits,symbols}.txt`, and `out/P-GVJE/sys/main.dol`. **DOL SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`** agrees with project provenance. Every scoped instruction's emitted bytes and all 172 exact extents were compared with that DOL. The related-input check covers another 624 caller/callee/neighbor bodies. The active-split census contains 5,646 bodies; stale generated units outside current ownership were excluded. No Ghidra database, external decompiler names, downloaded tools or donor assumptions were used.

The earlier numbered container is an inventory boundary, not an established original object. The investigation covered every function through registry/table/direct-call relationships, instruction summaries, large handlers, boundary neighbors and explicit descriptive aliases. [map_functions.py](map_functions.py) preserves 132 individually reconstructed aliases plus instruction-checked dispatchers, initializers and empty callbacks; it generates the [complete function map](artifacts/function-map.md) with extents, responsibilities and assembly links. Exact direct call/reference PCs are retained in [responsibility-map.json](artifacts/responsibility-map.json).

This session writes only its supplied research directory and `scratch/unknown/game_or_lib_0_0_1/` probes. Existing workspace edits were inherited and preserved. No source, symbol, manifest, split, compiler, queue, tool/oracle or shared-build edit, promotion, full build, download, commit or nested agent was performed. A mid-session read-only tracked-file snapshot and final comparison document preservation from that snapshot; earlier actions also wrote only the permitted directories. The user limits supersede the skill's general research-index update instruction, so no shared index was edited. No new journal entry was warranted: the useful ABI, typed-record and ordering cautions repeat existing guidance.

## Observations: game audio controls

### Positional requests and handle guards

The 632-byte **`fn_80129E1C`** uses game context **`0x803381B0`**, sound control **`0x802D95C0`**, actor flags `+0x8C/+0x174`, sound-group byte `+0x795`, and position `+0x19C`. PCs `0x80129E4C..0x80129E80` gate on context `+0x574` bit `0x08000000`, actor sound suppression, active-state bits and request flags. It chooses direct position or matrix-transformed position (`0x80129EF8..0x80129F04`), compares with listener coordinates **context `+0x19E8/+0x19EC/+0x19F0`**, computes distance through the single-precision root helper, derives attenuation/pan and shared sound override fields, and requests through `fn_8012032C`. The full direct-call census finds **812 sites** into this function, including one local guarded wrapper. This is a widely used game-facing positional request API.

`fn_8012A688` is a five-argument guarded API: caller-owned handle, sound selector, actor, request flags and test flags. At `0x8012A6B8` it polls an existing handle; `0x8012A6CC..0x8012A6DC` sign-extends actor `+0x795`, narrows to unsigned 16 bits and optionally queries group/entry existence; `0x8012A6E8..0x8012A6F8` requests positional playback and stores the result. The exact 136-byte C probe preserves these operations. Original caller **`fn_80066788` at `0x800667CC..0x800667E0`** sets all five argument registers, including actor `r5`, request flags `r6` and test flags `r7`. Another caller at `0x800860A0..0x800860B8` supplies request flags 5. There are 23 observed direct call sites. The callees `801206C8` and `801207B0` return integer statuses after interrupt-protected request/voice lookups; the probe does not replace their implementations.

`fn_8012A710` parallels that guard for the earlier nonpositional request `80129D10`, retaining an unused `r6` argument position before flags in `r7`. `fn_8012A78C` releases/clears a handle. `fn_8012A7CC` polls and updates an existing positional request's gain using the attenuation helper, an integer multiplier and signed-short conversion, with an additional game flag able to force zero gain. These shared handles and external gameplay callers make a generic SDK/runtime or sound-driver identity unsuitable for this group.

### Stage and character stream control

The two recovered paths have actual code references, rather than merely lying near these functions in `.rodata`:

| Literal | Address | Referencing PCs | Concrete use |
| --- | --- | --- | --- |
| `bgm/stage0?.sbb` | `0x80206510` | `0x8012A124/0x8012A12C/0x8012A130` | `8012A0E4` copies to `0x8030BA80`, writes stage `context+0xC8C + '0'` at path byte `+0xA` (`0x8012A160..168`), creates stream at `0x8012A16C`, starts mode 3 at `0x8012A180`. |
| `voice/st0?_xa.sbb` | `0x80206520` | `0x8012A38C/0x8012A394/0x8012A398` | `8012A368` copies the path, substitutes stage at `+9` and character-selection code `context+0x160` at `+8` (`0x8012A3D0..3E4`), then creates/configures/starts the stream. |

The BGM functions use indexed handles at **context `+0x52434`** and current/previous ID halfwords at **`+0x5243C/+0x52440`**. `8012A1C0` requests stop, `8012A200` polls/reaps, and the 136-byte `8012A260` requests stop then yields through `800E3330(1)` until completion. ID-guard wrappers occupy `8012A4FC..8012A5D0`. The voice handle is **`+0x52444`**. In the 272-byte `8012A368`, configuration calls at `0x8012A404/418` precede a yield loop testing status bit 2 or -1 at `0x8012A434..444`; mode 2 follows at `0x8012A460`. Stop/reap are `8012A478/4B0`.

`8012A5D0` converts a float to integer ticks with literal **60.0 at `0x80206540`**, subtracting 20 except for stage word `0x05050000`, and stores **context `+0x52504`**. Clear, zero-test and positive decrement follow. The character-code and difficulty names used here follow already documented UI/store evidence from the canonical journal, not offset coincidence. They do not define complete enums or object types.

### Attenuation compiler probe and supporting ABI

**`fn_8012A898` matches all 244 linked bytes.** It has independent near/far thresholds **500 and 1500** (`0x80206554/558`), optional doubling (`flag 0x80`) and multiplication by **4** (`0x100`, literal `0x8020655C`). Flag `0x20` selects XZ squared distance via `800E90EC`; the other branch uses XYZ squared distance via `800E90A4`. Both call `func_801B5900`. The latter's original body stores/decodes a 32-bit float exponent/mantissa, computes a root and reconstructs a single-precision result; `float(float)` is supported by its instructions, not just a convenient probe declaration. `800E90EC` reads vector offsets 0/8; `800E90A4` reads 0/4/8 and returns the sum of squared differences in `f1`.

The gain is 1 below the near threshold, linearly decreases between thresholds, and is 0 at/above the far threshold. The exact probe exercises three preserved floating registers, flag branches, numeric comparisons/division, external game-data address formation, multiple calls and literal relocation. It is substantially more diagnostic than a forwarding thunk. Its final source binds the actor pointer before the scalar initializers and orders independent range updates to reproduce original scheduling; earlier 98-byte and 2-byte differences are in scratch history, not claimed as matches.

**Inference / limits:** application game C compatible with the pinned lane is well supported. The literals recover asset-path spelling and control responsibility; they do not recover source files or prove the exact historical ProDG version. The float helper and matrix/SDK calls are external dependencies, not reasons to label their game callers runtime or SDK code.

## Observations: stage scene/event bank

### Registry and record identity

Original registry **`0x802495CC`** entries **`0x01..0x26`**, at **`0x802495D0..0x80249664`**, point to 38 scoped roots. The engine **`fn_80189D78`** uses context pointer fields **`+0x20`** (pool) and **`+0x54`** (count), advances records by **`0x208`**, gates their active flags at **`+0x8C`**, and dispatches by selector **`+0x200`**. Table base is formed at **`0x80189DAC/DB0`**; indirect calls are **`0x80189DE4`** and **`0x80189E10`**. The separately evidenced allocation label for context `+0x20` is **SCE_WORK**. The per-frame service `80189D1C` calls this dispatcher at `0x80189D60`.

These event records are distinct from actors. Both can have bytes near `+0x90`, but actor helper `8013B9D0` indexes **actor `+0x91`**, while most event roots dispatch **event `+0x90`**. The exact `8013A550` probe walks a separate context `+0xC78` actor chain with next pointer `+0x784`. No actor-array stride is inferred from that partial list-node type.

All **148** event-bank bodies have one scoped registry-family association through direct calls, fixed global tables, or an explicit function-address association. Nine audio helpers are also reached from these families; 15 other audio functions have external gameplay consumers instead. Thus the broader artifact's 157 reached functions and 15 unassociated audio functions do **not** mean any event-bank text is unexplained. The event bank has **zero observed incoming direct calls from outside itself**; external entry is supplied by the central registry. This excludes neither computed/runtime calls nor unaligned pointers.

All **27 scoped indirect-call sites** were traced to **27 fixed global pointer tables** with actual load/reference PCs. They include ordinary state tables, **`0x8023D5AC`** (three spawn-initialization methods `8018CA28/CB38/CD04`), **`0x8023E540`** (actor phases) and **`0x8023E54C`** (actor subphases). The count is a verification of observed static dispatch, not an assumption that any indirect call is C or a virtual method. No instance-vtable load, constructor/destructor family, RTTI identity or exception machinery was observed in this bank.

### Representative large handlers and coherent families

The full family table below accounts for every event body. The largest and contrasting examples were inspected beyond the easier compiler probes:

- **Event `0x02`: `8012AF20`, 4,224 bytes.** A sparse byte `+0x92` switch reaches phases through `0x1B`; nested `+0x93` phases handle audio stop/poll/start. `8012BFA0` runs beside it and spawns/updates three linked actors through `8012C1F8`. Explicit actor spawns at `0x8012B21C/258`, audio polling/voice start at `0x8012B360/370`, timed-resource scheduler call at `0x8012B384`, and later camera/fade/effect/action phases demonstrate content choreography. Schedule **`0x8023C074`** is **168 bytes = 14 entries of 12 bytes** passed with its count; entries contain cue/resource parameters rather than code pointers.
- **Events `0x06/0x07`: `8012D4B4` (1,016) and `8012E5C4` (1,928).** These route parallel camera, actor action, resource and linked-actor processors using bytes `CE/CD/CC/92` plus independent audio phases. The first calls **D8AC/DE08/DB98/DC84 at `0x8012D670/678/680/688`**. Event 7's actor processor **`8012F444` (3,876)** includes character-variant selection through `80192A6C`, signed timers, actor-pool scans, timed action/fade/camera changes and effects. Event 7 uses schedule **`0x8023C144`**, 60 bytes = five 12-byte cue entries. Its camera and resource processors remain coupled to actor progress.
- **Event `0x08`: `80131090`, 2,588 bytes.** Ten `+0x91` phases coordinate a linked D8 actor, camera channels, object flags and timed nonlinear movement. The 1,276-byte helper **`80131AAC`** creates 60 randomized effects, selecting motion axes and calling game PRNG functions repeatedly. These are application effects, despite matrix/math-library dependencies.
- **Spawn events `0x10/0x11/0x1F/0x20`.** `80132E60` calls `8018D1FC` with count **29**, group array **`0x8023D368` (232 = 29×8)** and conditions **`0x8023D450` (348 = 29×12)** at `0x80132E8C`. It then selects event D4 bits using observed difficulty `+0xF1`. `801384E0` repeats the pattern for count **25**, arrays **`0x8023E314` (200)** and **`0x8023E3DC` (300)**, call `0x8013850C`. These dimensions derive from count/size and inspected callee use; original struct names remain unknown. Single-group wrappers use option 1. Their presence among cinematic-looking controllers is a reason to keep the name broad: scene/event content, not exclusively cinematics.
- **Middle events `0x13..0x1C`.** `801332D0` (1,652) coordinates actor/camera phases and local shared-actor/randomized-breakup helpers. `801354F4` (972) controls camera phases, and is called twice at different stages by its parent `801353CC`. `80135B94` (1,352) and `801360DC` (688) react to multiple linked actors and their flag/short conditions. **`80136510` (1,160)** repeats the parallel camera/action/resource/link pattern with its own actors, flags and setup routines; its 236-byte action processor `80136CD0` mirrors the independently matched early `8012DB98`. `80137918` (1,844) combines actor motion/alpha, transformed effects, audio waits and completion flags.
- **Event `0x21`: `80138644` plus its noncontiguous helper set.** The parent calls five processors at **`0x801387C8/D0/D8/E0/E8`**. **`801389C4` (2,260)** handles camera timeline, **`80139440` (1,416)** timed resources/actions, and **`801399C8` (2,316)** secondary actors/effects/motion. At **`0x8013A010`**, the latter calls exact linked-list probe `8013A550`, which changes actor kind `0x10` to state 6 and invokes `8013B9D0` if signed flags `+0x7A8` are nonnegative. That actor router and subrouter reach helpers through `0x8013C030`. Other registered events and event `0x25`'s text lie inside this responsibility span. A per-event contiguous split would sever this family.
- **Event `0x26`: `8013C06C`, 444 bytes.** It creates presentation effect `0x4BC` at `0x8013C0FC`, accumulates/clamps an event timer, checks input mask `0x1F00` or timeout, requests and waits for a fade, cleans up and resets its own record. It is separately registered at `0x80249664`; it does not call the next event `8013C228`.

Two apparent anomalies were retained explicitly. **`8013AC74`** copies 11 literal bytes from `0x80207158` to local stack and returns; its address is formed at **`0x80139E2C/34`** and passed at **`0x80139E44`** to **`8013ACAC`, an empty `blr` stub**. This establishes family association, not an executing callback installation. **`80133FF4`** initializes two halfword buffers with nested signed-short loops and index `2*outer + 6*inner`; the observed extents/overlap do not justify a guessed original multidimensional-array declaration.

**Hypotheses / naming limits:** these are stage scene scripts and shared scene actor callbacks, plausibly including cinematic, encounter, environment and transition content. Specific scenes, actors, resources, original filenames and every flag meaning remain unknown. Registry membership, action/camera/spawn calls and record responsibilities are observations; narrative labels would be speculation.

## Boundaries, alternatives and data ownership

**Left `0x80129E1C`: inherited partial-service boundary.** The immediately preceding `80129DC8` uses the same context/sound-control globals and `8012032C` request service, returning at `0x80129E18`. The first scoped function adds positional behavior. The prepared neighboring audio report already marks this continuation. The proposal neither moves nor overwrites its source/task history; combining front and tail requires a separate migration if ever requested.

**Internal `0x8012A98C`: supported responsibility transition.** Left `8012A898` is the exact numerical attenuation helper and returns at `0x8012A988`. Right `8012A98C` loads record `+0x90` and table **`0x8023C060`** at `0x8012A998..A9B0`; its registry entry identifies event **1**, whose setup/update bodies spawn actors and apply stage state. Audio has 1,441 incoming direct sites from 515 distinct external callers; the event bank has none, instead using central registry entry. Calls from events to audio cross this boundary as ordinary service dependencies; audio makes no direct call into the event bank. This is a useful service/content division, not proof of an original object boundary.

**Right `0x8013C228`: inherited but coherent event boundary.** Final `8013C06C` ends at `0x8013C228`; registry slots `0x80249664/668` select independent events `0x26/0x27`. Prior adjacent research establishes the next eight-function sequence and its own exact probes. No scoped direct edge enters that sequence. The scope does not justify extending or reshuffling it.

**Alternatives considered:** one 172-function game unit would obscure the strongly evidenced audio/service-to-content transition. Fine splits for each event, each cue processor, or spawn-only wrappers would imply unsupported original-file precision, fragment the interleaved event `0x21` family and add no different compiler disposition. Two coarse groups preserve clear responsibility while acknowledging common data/layouts and source uncertainty.

**Data is not part of the application plan.** Current anonymous `.rodata [0x802064F0,0x80207E00)` stays with its existing owner, including audio paths and event literals. All 27 referenced callback tables belong to existing **`main_data`**, including `0x8023C060..C180`, `0x8023D5AC..D680` and `0x8023E508..E54C`; they remain there. Spawn arrays and nested descriptors are reference-backed event-content associations, not requested ownership changes. The common context pointer, shared actor storage `0x802C6280`, scratch path `0x8030BA80`, and BSS counter buffers `0x8030BAB0/C8` keep their current owners. Text boundaries need not imply matching data boundaries.

## Language/compiler disposition and factory evidence

The classification rests on complementary observations, not an easy match alone. **21** audio entries and **128** event entries save LR with `stwu; mflr`, alongside direct leaf loops/queries, tiny initializers and two empty callbacks. Larger functions use procedural record state machines, explicit integer/float arguments, ordinary fixed global function tables, primitive field accesses and game-specific resources. Every indirect site has a fixed table explanation. The bank consumes runtime/math/SDK services but does not implement an identified SDK/runtime/middleware algorithm. No C++ ABI dependency was established.

The exact ordinary C probes demonstrate compatibility with the pinned C lane; these findings do not uniquely prove the historical language or compiler release of every original function. Generic empty/12-byte callbacks inherit family classification only. The two broader groups, inspected large bodies and nontrivial probes provide a defensible factory admission hypothesis for independent review.

| Probe | Proposed group | Exact bytes | Distinct evidence exercised |
| --- | --- | ---: | --- |
| `fn_8012A898` | audio tail, **primary** | 244 | Three floating saves, XZ/XYZ calls, flags, range arithmetic, comparisons/division and exact literal/data relocations |
| `fn_8012A688` | audio tail | 136 | Handle polling, signed/narrow actor field, five-argument ABI, guarded requests and saved result |
| `fn_8012DB98` | events, **primary** | 236 | Three-phase switch, three actions, signed-short underflow, resource-phase gate and float store |
| `fn_8013A550` | events | 104 | Linked-actor traversal, type/status gates, callback dispatch and preserved unused argument |
| `fn_8013B644` | events | 128 | Actor lookup/float store, two game-global flag updates, cleanup calls and exact external relocations |

[probe-summary.json](probe-summary.json) is the compact durable compiler/coverage receipt. [probes/](probes/) preserves each successful C/header/notes/result, while original and relocated output binaries remain local under artifacts/scratch. Every retained C/header equals its successful experiment snapshot. No probe was promoted. Partial types express measured field offsets only; do not use their sizes for unknown array traversal or transplant them as canonical declarations. The journal's warning about byte-exact thunks with wrong ABI motivated inspection of numeric callees and original callers here.

To reproduce in this workspace, run the ordinary oracle without changing flags:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_0_0_1 fn_8012A898
python3 tools/decomp_function.py try unknown/game_or_lib_0_0_1 fn_8012DB98
```

The other three saved probes use the same command with their names. Scratch sources are standalone because the original container has no source scaffold. The harness recompiles proposed primary probes under the original unit before review. Per-function matching and coherent shared header recovery are subsequent factory work; admission does not declare all 172 bodies decompiled or guaranteed easy to match.

## Disposition, unresolved work and application checks

Both segments have `category: game_c`, `factory_ready: true`, medium confidence and a primary exact probe larger than 32 bytes. **All 172 functions are proposed for the supported lane; none is hidden in an unsupported remainder.** The confidence reflects reconstructed boundaries/names and finite compiler sampling, not missing coverage.

Specific remaining work:

1. Independently recompile `8012A898` and `8012DB98`, review all five ABI/layout receipts, the fixed-table classification and the two coarse names. If evidence contradicts C-lane compatibility, retain/defer the affected segment explicitly; never switch the pin to fit a mismatch.
2. Recover coherent canonical event/actor/context partial headers during ordinary matching, preserving the distinct `0x208` event and actor layouts, sound handle argument widths and unused argument positions. Resolve the unusual `80133FF4` indexing from callers/neighbor data before assigning an array type.
3. For semantic scene names, follow stage spawn-data selectors and resource schedule IDs into assets. Do not guess characters/scenes from adjacency or selector numbers. Determine whether empty registration stub `8013ACAC` was intentionally disabled before claiming the pointed-to helper executes.
4. Let the harness wait for canonical work to become idle, apply **text ownership only**, retain data and existing source/history, check exact function ownership/coverage, generate supported INCLUDE_ASM scaffold, and require existing/changed full native DOL comparisons plus original checksum before queue synchronization.

No native build was run: that is deliberately reserved for independent harness application under the requested scope. Local checks establish original-byte provenance, exact coverage, unique new names, text-only proposal, all 148 event associations, all 27 fixed-table dispatch sites, unchanged pin, retained exact probe inputs and preservation of inherited tracked files. They do not replace canonical relink verification.

## Reproducible evidence and generators

- [analyze.py](analyze.py): active-split census, complete scoped/related instruction bytes, direct calls, data and static pointer references; [validation.json](artifacts/validation.json).
- [relations.py](relations.py): exact symbol-owned data, callback tables, central registry, related-byte checks and family graph; [event-reachability.json](artifacts/event-reachability.json), [tables.json](artifacts/tables.json), [string-inventory.json](artifacts/string-inventory.json).
- [evidence.py](evidence.py): cross-boundary call/prologue statistics and complete dispatch/family checks; [segment-evidence.json](artifacts/segment-evidence.json), [dispatch-evidence.json](artifacts/dispatch-evidence.json).
- [map_functions.py](map_functions.py): durable reconstructed responsibility names; [function-map.md](artifacts/function-map.md), [responsibility-map.json](artifacts/responsibility-map.json), [region.s](artifacts/region.s), [functions.csv](artifacts/functions.csv).
- [archive_probes.py](archive_probes.py): successful-input/hash preservation; [probe-summary.json](probe-summary.json).
- [write_proposal.py](write_proposal.py), [validate.py](validate.py): proposal generation and local reproducibility checks; [verification.json](verification.json).

Generated artifacts/inventories/disassembly are local outputs; retain generators, this report, the proposal/split fragment, C/headers/notes and compact receipts as durable research. The next table is a compact observed family inventory, not a proposed per-event split.

## Complete event-family inventory

| Selector / registry slot | Entry | Functions | Bytes | Observed reconstructed responsibility |
| --- | --- | ---: | ---: | --- |
| `0x01` / `0x802495d0` | `fn_8012A98C` | 3 | 812 | Two linked actors and persistent stage-state updates |
| `0x02` / `0x802495d4` | `fn_8012ACB8` | 6 | 5,976 | Long actor/camera/resource sequence with three-actor helper |
| `0x03` / `0x802495d8` | `fn_8012C410` | 5 | 1,168 | Actor/camera sequence and destination writes |
| `0x04` / `0x802495dc` | `fn_8012C8A0` | 6 | 2,032 | Actor-triggered camera and four-spawn sequence |
| `0x05` / `0x802495e0` | `fn_8012D090` | 4 | 832 | Persistent context-triggered actor/camera restore |
| `0x06` / `0x802495e4` | `fn_8012D3D0` | 7 | 4,400 | Parallel actor/camera/resource/audio sequence |
| `0x07` / `0x802495e8` | `fn_8012E500` | 8 | 10,264 | Large parallel actor/camera/resource sequence and timed schedule |
| `0x08` / `0x802495ec` | `fn_80130D18` | 3 | 4,752 | Linked actor/camera movement and randomized effect burst |
| `0x09` / `0x802495f0` | `fn_80131FA8` | 1 | 848 | Timed actor/camera setup and spawn |
| `0x0A` / `0x802495f4` | `fn_801322F8` | 1 | 1,128 | Context-selected actor sequence |
| `0x0B` / `0x802495f8` | `fn_80132760` | 1 | 1,136 | Alternate persistent actor sequence |
| `0x0C` / `0x802495fc` | `fn_80132BD0` | 3 | 72 | Initializer plus empty callback |
| `0x0D` / `0x80249600` | `fn_80132C18` | 1 | 72 | Wrapper of common scripted sequence |
| `0x0E` / `0x80249604` | `fn_80132C60` | 1 | 200 | Actor89 proximity/presentation gate |
| `0x0F` / `0x80249608` | `fn_80132D28` | 1 | 156 | Actor8A proximity/presentation gate |
| `0x10` / `0x8024960c` | `fn_80132DC4` | 3 | 292 | 29 spawn-group conditions plus difficulty flags |
| `0x11` / `0x80249610` | `fn_80132EE8` | 3 | 124 | Single spawn-group wrapper |
| `0x12` / `0x80249614` | `fn_80132F64` | 3 | 808 | Persistent environment/actor setup |
| `0x13` / `0x80249618` | `fn_8013328C` | 5 | 3,376 | Multi-actor/camera sequence and breakup effects |
| `0x14` / `0x8024961c` | `fn_80133FBC` | 3 | 728 | Randomized counters and actor-proximity effects |
| `0x15` / `0x80249620` | `fn_80134294` | 6 | 2,052 | Parallel scene and linked actor spawns |
| `0x16` / `0x80249624` | `fn_80134A98` | 6 | 1,152 | Scene completion and destination sequence |
| `0x17` / `0x80249628` | `fn_80134F18` | 6 | 1,136 | Parallel camera/action and random actor movement |
| `0x18` / `0x8024962c` | `fn_80135388` | 6 | 2,060 | Parallel camera/shared/linked actor sequence |
| `0x19` / `0x80249630` | `fn_80135B94` | 1 | 1,352 | Linked-actor condition/camera sequence |
| `0x1A` / `0x80249634` | `fn_801360DC` | 2 | 892 | Four-actor condition/camera sequence |
| `0x1B` / `0x80249638` | `fn_80136458` | 9 | 5,244 | Parallel scene with early setup and linked actors |
| `0x1C` / `0x8024963c` | `fn_801378D4` | 3 | 1,912 | Actor/camera/fade sequence |
| `0x1D` / `0x80249640` | `fn_8013804C` | 5 | 936 | Two periodic spawn processors |
| `0x1E` / `0x80249644` | `fn_801383F4` | 1 | 168 | Actor8F proximity/presentation gate |
| `0x1F` / `0x80249648` | `fn_8013849C` | 3 | 208 | 25 spawn-group conditions plus difficulty flags |
| `0x20` / `0x8024964c` | `fn_8013856C` | 3 | 124 | Single spawn-group wrapper |
| `0x21` / `0x80249650` | `fn_801385E8` | 20 | 11,620 | Parallel timeline and noncontiguous actor callbacks |
| `0x22` / `0x80249654` | `fn_8013ACB0` | 1 | 128 | Actor wait then common stage transition |
| `0x23` / `0x80249658` | `fn_8013AD30` | 1 | 116 | Common stage flow service calls |
| `0x24` / `0x8024965c` | `fn_8013B574` | 4 | 1,116 | Actor/camera/effect sequence with cleanup |
| `0x25` / `0x80249660` | `fn_8013ADA4` | 2 | 2,000 | Actor motion/camera sequence; text precedes selector24 |
| `0x26` / `0x80249664` | `fn_8013C06C` | 1 | 444 | Timed presentation, input/timeout and fade completion |

Counts exclude audio service descendants and include every event-bank function exactly once. Event 0x21 includes the explicit AC74 address association and empty ACAC stub; that association does not prove execution. Detailed original PCs, table targets and member names are in artifacts/event-families.json and the complete function map.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 172,
  "new_units": [
    "game/stage_audio_controls_tail",
    "game/stage_scene_events_001_026"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_0_0_1-72e94f2f/report.md",
  "usage": {
    "input_tokens": 6504792,
    "cached_input_tokens": 6266368,
    "cache_write_input_tokens": 0,
    "output_tokens": 43177,
    "reasoning_output_tokens": 9402
  }
}
