# Region identification and factory admission proposal

Propose **one reconstructed game C unit**, `game/stage_scene_events_054_05e`, covering all **31 functions / 15,740 bytes (`0x3D7C`)** in `.text [0x8014EDB4,0x80152B30)`. Five fresh standalone ordinary C probes reproduce **1,220 original linked bytes** with the unchanged **ProDG 3.9.3 `-c -O3`** configuration. Complete callback/direct-call relationships explain every function. The proposed unit is factory ready **subject to independent review and recompilation**; no split or source has been applied or probe promoted.

| Unit | Start inclusive | End exclusive | Functions | Category / confidence | Admission proof |
| --- | --- | --- | ---: | --- | --- |
| `game/stage_scene_events_054_05e` | `0x8014EDB4` | `0x80152B30` | 31 | `game_c`, medium | Primary `fn_801500D0`: 236 exact bytes; four corroborating probes: 984 bytes |

The name describes a **selector envelope and reconstructed responsibility**, not a recovered filename, scene or original compilation unit. Scoped roots are events `0x55..0x5c` and `0x5e`; event `0x54` begins before this scope, event `0x5e` continues after it, and **event `0x5d` belongs to the following region**. There is no claim that every selector in the numerical envelope lies wholly here. No finer file boundary or unsupported remainder is established by the inspected evidence.

Deliverables: [proposal.json](proposal.json), text-only [proposal.splits.txt](proposal.splits.txt), and [complete function map](function-map.md). The map supplies a reconstructed function label, extent, event membership, observation, evidence PCs and disposition for every original symbol. Canonical symbols remain unchanged.

## Scope, inputs and previous research

The supplied function list agrees with the authoritative symbol map: exactly 31 contiguous extents, beginning with the 4,432-byte `fn_8014EDB4` and ending with the 436-byte `fn_8015297C`. Every scoped assembly instruction was checked against original DOL bytes, SHA1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. The original split object and assembly are `build/GVJE08/{obj,asm}/unknown/game_or_lib_0_1_1.{o,s}`. Another **80 related caller/callee/neighbor bodies** were saved and checked against the DOL. Byte validation is broader than the set of bodies inspected semantically; it does not claim full recovery of every external service.

Read AGENTS.md, research.md, the identification skill, compiler configuration and latest canonical journal using `python3 tools/decomp_journal.py show`. Relevant previous reports were:

- [Preceding event bank](../unknown_game_or_lib_0_1_0-cec1742f/report.md): supplied the event `0x54` table and left continuation lead.
- [Following event bank](../unknown_game_or_lib_0_1_2-99179c79/report.md): supplied the event `0x5e` front/tail relationship and actor-count helper lead.
- [Stage-flow helpers](../unknown_game_or_lib_1_2_1-62dccd43/report.md): contextualizes common transition and resource-schedule services.
- [Audio controls](../unknown_game_or_lib_0_0_0-0c784749/report.md): contextualizes stage BGM/voice wrappers; their paths were checked separately here.

Their observations directed fresh checks, and their compiler claims were not inherited as proof for this region. Journal entries on caller-supplied unused arguments, external literal owners and labeled work pools were relevant. No rare new general finding warranted a journal append. No Ghidra database or decompiler identities were used.

[analyze.py](analyze.py) reads the active split assembly inventory and DOL, generating extent/call/data inventories and exact byte checks. [relations.py](relations.py) resolves typed symbols, table entries, actual data/string references and outside callers. [closure.py](closure.py) completes the registered-family graph across the task edges, without absorbing unrelated shared services. [map_functions.py](map_functions.py) preserves the reconstructed names and observations. Generated large tables/disassembly remain local `artifacts/`; the reports, generators, probe C/H/notes and compact receipts are the durable research inputs.

## Observations: event registry, records and incoming calls

The game event registry at **`0x802495CC`** has `0x478` bytes / 286 four-byte slots. The outside dispatcher **`fn_80189D78`** loads context pool/count at `+0x20/+0x54` (`0x80189D8C/0x80189D90`), checks event flags at `+0x8c`, reads selector word **`+0x200`** at **`0x80189DD0`** or **`0x80189DFC`**, loads the indexed callback at **`0x80189DDC`** or **`0x80189E08`**, and calls it with the event in r3. The loop advances by **`0x208`** at **`0x80189E18`**. Common reset **`fn_8019CF9C`** independently clears `0x208` bytes and sets byte `+0xcf=-1` at `0x8019CFBC..0x8019CFCC`.

This establishes the event interpretation independently of table adjacency. Scoped bodies use main state byte `+0x90`, substates `+0x91/+0x92/+0x93`, short counters at `+0x9c/+0xa2/+0x1a0`, float channels beginning `+0xa4`, and actor links at `+0xd8/+0xdc`.

| Event selector | Registry slot | Root | Scoped closure count | Responsibility |
| --- | --- | --- | ---: | --- |
| `0x54` | `0x8024971C` | outside `0x8014E988` | 2 | Active actor/camera sequence tail and spawn/effect helper |
| `0x55` | `0x80249720` | `0x801501BC` | 4 | Actor setup, seven-position effects, actor/environment triggers |
| `0x56` | `0x80249724` | `0x8015144C` | 1 | Common progression gate, launches event `0x58` |
| `0x57` | `0x80249728` | `0x801500D0` | 1 | Sparse preparation/wait/actor-release/reset sequence |
| `0x58` | `0x8024972C` | `0x8015078C` | 6 | Actor/camera/audio choreography and randomized motion |
| `0x59` | `0x80249730` | `0x80151538` | 1 | Empty registered callback |
| `0x5a` | `0x80249734` | `0x8015153C` | 4 | SCR matrix translation and context camera/channel updates |
| `0x5b` | `0x80249738` | `0x8015184C` | 5 | Shared actor movement, camera/SCR updates and persistent completion |
| `0x5c` | `0x8024973C` | `0x80151FF4` | 4 | Actor introduction, transformed motion/audio and event `0x5e` launch |
| `0x5e` | `0x80249744` | `0x80152800` | 3 | Front of actor setup/choreography/handoff controller |

[Complete event closure](artifacts/complete-event-closure.json) accounts for **all 31 functions with no unexplained member**. The scoped-root-only graph intentionally leaves the two event `0x54` functions outside its 29-function closure; the complete graph explicitly adds their original outside parent. Event numeric order differs from text order: event `0x57` precedes `0x55` in text; `0x56` follows `0x58`; `0x5d` is outside. This argues against a source-file split per successive selector.

All **six scoped indirect calls** use fixed global state tables selected by byte `+0x90`, not an instance-loaded virtual-method table:

| Referencing root / address-load PCs | Table / ordered callback addresses |
| --- | --- |
| `0x801501BC`, `0x801501CC/0x801501D0` | `0x80240C4C`: `0x801501F4`, `0x80150380`, `0x80150360` |
| `0x8015078C`, `0x8015079C/0x801507A0` | `0x80240C58`: `0x801507C4`, `0x80150A70`, `0x80150A6C` |
| `0x8015153C`, `0x8015154C/0x80151550` | `0x80240C64`: `0x80151574`, `0x8015158C` |
| `0x8015184C`, `0x80151874/0x80151878` | `0x80240C6C`: `0x8015189C`, `0x80151A70`, `0x80151974` |
| `0x80151FF4`, `0x80152004/0x80152008` | `0x80240C78`: `0x8015202C`, `0x801523A4`, `0x80152220` |
| `0x80152800`, `0x80152828/0x8015282C` | `0x80240C84`: `0x80152858`, outside `0x80152B30`, `0x8015297C`, outside `0x80153A54` |

The full assembly scan found **21 direct call sites into this scope**, all internal helper calls, plus **26 initialized-data pointers**, all pointing to function starts. The latter include nine registry entries, sixteen scoped state-table pointers and the outside event `0x54` table slot. No direct external call is needed for the registry callbacks to run. This does not exclude dynamically created references; it describes static recovered relationships.

## Observations: larger handlers and supporting functions

Every function is mapped in [function-map.md](function-map.md); the following bodies were inspected beyond the exact probes.

**Event `0x54`, `0x8014EDB4` / 4,432 bytes.** The complete body dispatches 29 `+0x91` substates `0..0x1c`; common skip helper `fn_8018AC50` at **`0x8014EE60`** selects final substate `0x1c`. It loads linked actors `+0xd8/+0xdc`, shared actor base `0x802C6280`, and the context's light-pool pointer `+0x18`. States change actor actions/flags, camera vectors and channels, fade/effect state, short cue countdown `+0xa2`, and light-pool first-record `+0x18`.

At **`0x8014F000/0x8014F008`** it forms schedule **`0x80240B68`**, passes count **19** and mode zero to `fn_801920D0` at **`0x8014F010`**. The data object's **228 bytes** agree with 19 twelve-byte records. The initializer stores mode, count and table at context `+0x524f0/+0x524fc/+0x52500`; associated processing is a resource/audio schedule, not a recovered scene name. Later helper call **`0x8014F720`** reaches exact-probed `fn_8014FF04`, which spawns kind `0xbd` and four paired node-linked effects. Completion at **`0x8014FEDC..0x8014FEE8`** selects main state 2 for the outside cleanup callback. The left-boundary relationship is functional, not merely adjacent text.

**Event `0x55`, `0x801501F4` / 364 and `0x80150380` / 1,036 bytes.** Initialization spawns kind `0x56` into `+0xd8`, gates on context `+0x11c & 0x8000`, and for signed context `+0xf1 > 1` introduces two additional kind `0x86` actors. The journal's separately proved difficulty identity for context `+0xf1` supports this interpretation; this region alone establishes the tested byte and values, not difficulty labels. The update copies arrays **`0x80208D5C` / 44 bytes** and **`0x80208D88` / 84 bytes** at **`0x801503A0/0x801503B8`** and **`0x80150408/0x8015040C`**. A signed-short loop at **`0x801504FC..0x80150530`** emits seven effects from the latter vector array. Later phases monitor the linked actor, reuse outside spawner **`fn_8014CF18` at `0x80150604`**, and scan context actor pool `+4/+0x38` with stride **`0x1270`** at **`0x8015062C`** before setting actor-specific trigger/effect fields. The reset thunk `0x80150360` is contextual only.

**Event `0x58`, `0x801507C4` / 680 and `0x80150A70` / 1,888 bytes.** Setup waits on audio, configures multiple actor types, shared actor state and camera vectors, and spawns a kind-8 actor. At **`0x801509E4..0x80150A38`** it branches on context character selector `+0x160` values `0/6/7/8` to choose actor masks. The journal independently maps those menu codes to JOE/SILVIA/BLUE/ALASTOR; it does not identify this spawned actor or the scene.

The active body has nine `+0x91` phases `0..8`, runtime double math at **`0x80150B58`**, movement/camera/fade phases and timers. State 7 runs **seven rounds of five spawns** (`0xaa..0xae`) at **`0x80150F64..0x801510B0`**; each nonnull result passes through `fn_801513AC`, whose randomization matches 160 bytes exactly. State 8 updates shared/linked motion through helper **`fn_801511D0` at `0x80151178`**, then writes transition fields `+0xc97/+0x158/+0x159`. `fn_801511D0` scans **OM_WORK**, context `+8/+0x3c`, stride **`0xa88`**, initializes random velocities for active kinds `0xaa..0xae` and integrates/clamps vectors through SDK helpers. The named pool identity comes from the journal's original allocation tags; it is distinct from EM_WORK and the event records.

**Event `0x56`, `0x8015144C` / 236 bytes.** Two main states wait for an actor, run common transition helper `fn_80190A04` at **`0x801514B4`**, test completion byte `+0xc97`, set `+0xa8c & 0x04000000`, issue a fade request and launch selector **`0x58`** at **`0x80151514..0x80151520`**. It is separately registered, rather than an unreferenced helper accidentally adjacent to event `0x58`.

**Events `0x5a/0x5b`, `0x8015158C` / 592 and `0x80151A70` / 1,300 bytes.** Both walk **SCR_WORK**, context `+0xc/+0x40`, stride **`0x7c8`**. Short kind `+0x7b8` values `0xd..0x17` and `0x3b..0x3d` choose rate multipliers. Seven call sites in each controller use their matching normalized translation helpers `0x801517DC/0x80151F84`. The exact-probed first helper sets object flag `+0x178 & 0x10`, accumulates rate times context `+0x52484` into float `+0xa4`, wraps once at **1.0**, and calls **`0x801C86F8`** on matrix `+0x27c` with `(timer,0,1)`. The inspected 52-byte external callee stores translation components at `+0xc/+0x1c/+0x2c` and an identity diagonal, including paired-single stores. That SDK implementation is a dependency, not a reason to classify its game callers as SDK code.

The first controller also applies context gates and quadratic camera/channel interpolation. The second has six substates `0..5`, skip handling, shared actor travel, timed camera clamps and decreasing matrix rate before main-state handoff. Root `0x8015184C` resets on context `+0x120` sign bit; teardown **`0x80151974`** sets that bit after positioning/restoration and audio completion. Its entire 252-byte state machine independently matches C. A texture/UV-animation interpretation of the normalized translation is plausible, but unproved without tracing matrix consumers; the assigned names retain only SCR matrix translation.

**Event `0x5c`, `0x8015202C` / 500, `0x80152220` / 388 and `0x801523A4` / 1,116 bytes.** Setup waits for outside actor counter **`fn_80154844` at `0x80152070`**, advances a timer using global step, spawns kind `0xbe`, records `+0xd8`, and prepares shared/linked actor state and audio. The active body has eight substates and a parallel `+0x92` audio state machine. It combines input skip, position-relative camera presets, audio cue **`0x801524DC`**, acceleration/clamp, context effect flags and local vector/matrix transforms through **`0x80152708/0x80152718`**. Teardown looks up kind `0x61`, adjusts positions/flags and launches event **`0x5e` at `0x8015232C`**; audio completion/reset differs according to `+0x92`. This direct event handoff supports keeping the adjoining `0x5e` front in the same coarse bank.

**Event `0x5e` front, `0x80152800/0x80152858/0x8015297C`.** The parent calls outside clamp `fn_80153DAC` at **`0x80152820`** when main state is at most 1, then dispatches through `0x80240C84`. Setup looks up kind `0xbe`, waits for readiness, configures kind `0xbe/8`, shared action/flags and transforms, then sets main state 1 at **`0x80152964`**. The 436-byte teardown/handoff looks up kinds `8/0xbe/0x61`, releases one actor, restores camera/context state, sets context `+0x120 & 0x40000000` at **`0x80152AA4..0x80152AAC`**, copies shared actor position to the found kind-`0x61` actor and sets main state 3 via **`0x80152B18`**. Its next phase is outside this scope, so no complete event or destination identity is claimed.

## Strings, constants and data ownership

There are **303 distinct referenced noncode symbol objects**: **294 `.rodata`**, seven `.data`, one `.bss`, one `.sbss`. The `.rodata` objects retain existing owner **`unknown/game_or_lib_0_1_rodata`**, whose full range `0x80207E00..0x8020A250` serves adjacent text too. Registry, state tables and the schedule are `main_data`; shared actor storage `0x802C6280` is `.bss` and context pointer storage `0x803381B0` is `.sbss`, also `main_data`. These are current split owners, not recovered original declarations.

There is **no direct genuine identity string** among the referenced symbol extents after checking NUL termination, printable content and float/double metadata. [string-inventory.json](artifacts/string-inventory.json) is empty. In particular, no original source path, assertion or SDK/vendor banner attributes a scoped body. Float bytes resembling short ASCII are insufficient evidence.

Transitive string references are distinct and useful:

- Effect allocators `0x800C503C` and `0x800C513C` load **`0x80200890`**, `NO PULL ESP ==> ID[%x] ANM[%x]`, at **`0x800C510C/0x800C5114`** and **`0x800C51F8/0x800C5200`**. This supports the effect-pool responsibility, not a scoped source filename.
- BGM helper `0x8012A0E4` references **`bgm/stage0?.sbb` at `0x80206510`** through **`0x8012A124/0x8012A12C/0x8012A130`**. Voice helper `0x8012A368` references **`voice/st0?_xa.sbb` at `0x80206520`** through **`0x8012A38C/0x8012A394/0x8012A398`**. These templates do not identify a particular stage or scene.

[referenced-symbols.json](artifacts/referenced-symbols.json) preserves extents, owners, exact file-backed bytes/hashes and referencing PCs. [tables.json](artifacts/tables.json), [boundary-tables.json](artifacts/boundary-tables.json), [shared-data-xrefs.json](artifacts/shared-data-xrefs.json) and [transitive-strings.json](artifacts/transitive-strings.json) retain the underlying relationships. Original literals include shared vectors, float/double conversions, angular constants and the normalized matrix period. Exact probe relocation uses the existing cross-owner literal mapper and compares every linked instruction byte. **No data split is proposed**, including for the resource schedule or callback tables.

## Boundaries and alternatives

**Start `0x8014EDB4`: supplied ownership boundary within event `0x54`.** Outside root `0x8014E988` materializes **`0x80240B5C` at `0x8014E9C0/0x8014E9C4`**. The table is `[0x8014E9E8,0x8014EDB4,0x8014EBE0]`, so the outside setup/cleanup sandwich the scoped active phase logically. The immediately preceding 468-byte `fn_8014EBE0` ends exactly at the start and uses vector **`0x80208B4C`**, also loaded by the first scoped handler. Setup/cleanup and root were inspected/byte-checked, as was the complete first handler. This is not an original file or subsystem boundary; the plan respects the task limit and existing earlier scaffold/history.

**End `0x80152B30`: supplied ownership boundary within event `0x5e`.** The scoped parent table `0x80240C84` points at **`0x80240C88`** to the immediately following **3,876-byte `fn_80152B30`**, and at **`0x80240C90`** to **856-byte `fn_80153A54`**. Parent call `0x80152820` reaches outside 152-byte clamp `0x80153DAC`. Their original instructions were checked, and setup/phase/cleanup relationships were examined. The following active phase has 18 substates and linked actor/resource/camera/effect operations; its continuation has audio/fade/progression behavior. The final scoped `fn_8015297C` ends exactly at the task bound and selects main state 3, reaching the outside continuation. No function is bisected, and no following text is absorbed.

**One coarse group.** Possible cuts at `0x801500D0` (end of event `0x54`'s local text tail), `0x8015153C` (SCR family) or `0x80152800` (event `0x5e` parent) would separate recognizable responsibilities. However, none recovers an original source boundary or changes the supported compiler disposition. The normalized matrix helpers are duplicated across two families, common layouts/services pervade the bank, and event `0x5c` explicitly launches `0x5e`. The 31-function scope is small enough to keep coherent. Three edge/interior pieces, or one file per event, would add ownership fragmentation without stronger source evidence. A later merge with existing adjacent named units would require separate migration of source/history and is outside this task.

## Compiler/language measurements and limits

Five independently reconstructed standalone C/H candidates were written directly under **`scratch/unknown/game_or_lib_0_1_1/`**, without `init`, because no source scaffold exists. Each ordinary `try` compiled using the shared pin, relocated references with the unchanged oracle and compared all linked bytes with original assembly. Final fresh rechecks followed final source/header/notes edits. No inline assembly, fixed registers, byte arrays, masked differences, flag override or promotion was used.

| Function | Exact bytes | Nontrivial evidence | Final experiment / compact receipt |
| --- | ---: | --- | --- |
| **`fn_801500D0`** | **236** | Sparse `0/1/100/101` switch/fallthrough, waits, context flag, two actor releases and reset | `2e414b18a66f4996b8ca20f6bde62aa8`; [receipt](probes/fn_801500D0/result.json) |
| `fn_8014FF04` | 460 | Eight integer/four float spawn ABI; four nullable effect allocations, paired flags and mixed-width stores | `3e3991118d964010a6e296ae98349492`; [receipt](probes/fn_8014FF04/result.json) |
| `fn_801513AC` | 160 | Three PRNG calls, coordinate FMA, angular conversion/division, saved float register and scale stores | `daaf4294af4048f490dfc5b8610f6d1b`; [receipt](probes/fn_801513AC/result.json) |
| `fn_801517DC` | 112 | Flag update, context-scaled FMA, wrap comparison/subtraction and matrix call | `6609fc422fb644c78aadc59c9075ca4b`; [receipt](probes/fn_801517DC/result.json) |
| `fn_80151974` | 252 | Two-state fallthrough, coordinate setup, several shared masks, audio waits and persistent completion/reset | `d2b4b28de7964809a4bfe0213baf5cee`; [receipt](probes/fn_80151974/result.json) |
| **Total** | **1,220** | Every probe exceeds the 32-byte minimum; none is an empty callback or simple setter | [probe-summary.json](probe-summary.json) |

Reproduce from this workspace:

```sh
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_1 fn_801500D0
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_1 fn_8014FF04
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_1 fn_801513AC
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_1 fn_801517DC
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_1 fn_80151974
```

[probes/](probes/) preserves the exact C/H/notes and compact receipts, including original-input/source hashes and expected/actual SHA256. Full compiler objects and comparison binaries remain in original-unit scratch experiments. [archive_probes.py](archive_probes.py) validates equality, pin, sizes, current source/header/notes and oracle/input hashes before archiving. Preliminary DIFF experiments remain in scratch: the first motion helper differed only in three independent scale-store offsets; the first effect candidate omitted the fourth allocation. Both were corrected by reading the complete body and source ordering, without changing the compiler. A preliminary matrix draft's presumed angle units were corrected from original constants **before** its first compilation. No failed result is offered as exact evidence.

ABI was checked on both sides where needed. The effect spawner saves all eight integer and four float inputs in its prologue. PRNG `0x8019D704` and dependency `0x8019D630` consume no input argument registers, returning float and updating the context seed. Seven original callers to `0x801517DC` pass object r3/rate f1; external matrix callee stores its three float inputs. Cleanup calls retain event plus integer arguments even when a callee body ignores the event. Scratch headers encode measured partial layouts, **not complete shared production types**; actor, effect, SCR and event layouts must remain distinct when preparing common headers.

Supporting census: **20 context-pointer users**, **11 shared-actor users**, **19 bodies with floating-point instructions**, and six static global dispatch sites. Larger handlers show the same small eight-aligned frames, `stmw/lmw` saves, r9/r11 temporaries, byte/short state and floating-point scheduling as the exact probes. Empty `0x80150A6C/0x80151538`, 24-byte initializer `0x80151574`, reset thunk `0x80150360` and generic dispatch wrappers are contextual members, not standalone compiler-family proof.

**Classification hypothesis:** all scoped text is compatible with the supported procedural game C lane. Application-specific event/actor/effect/camera/resource orchestration, full table membership, complete large-body survey and complementary exact C probes support it. No inspected function exhibits an instance vtable, constructor/destructor/EH/RTTI chain or recognizable standalone SDK/runtime/middleware implementation requiring another adapter. SDK matrix/vector, runtime math/memory and audio-service calls are dependencies. Absence of C++ metadata alone would not prove C, and ordinary C can reproduce procedural C++ shapes. The measured result establishes lane compatibility, not a uniquely identified historical compiler release or proof of every original source language.

## Admission disposition and unresolved work

The single segment is proposed **`factory_ready: true`**, `category: game_c`, confidence **medium**, primary probe **`fn_801500D0`**. There is no unexplained unsupported remainder after the full survey. This is eligibility for future matching, not a claim that the other 26 functions are decompiled or easy to match.

| Part of the bank | Specific remaining research / matching step |
| --- | --- |
| Event `0x54` tail | Trace selector creation and 19-entry schedule `0x80240B68` into assets to recover scene/resource identities; reconcile outside setup/cleanup declarations without changing their source/history here. The 4,432-byte active handler still needs ordinary matching. |
| Events `0x55..0x58` | Recover actor/effect descriptors and common typed headers; keep registry selectors separate from numerically equal actor kinds. Match the signed-short loops, repeated local arrays, mixed float/double choreography and pool transforms with fixed flags. Trace progression bytes before assigning destinations. |
| Events `0x59..0x5b` | Establish matrix consumers to test the UV/texture-scroll hypothesis; recover SCR record kind meanings and camera channels. Do not infer complete structs from repeated state offsets. Maintain normalized period 1.0 and observed input float ABI. |
| Events `0x5c/0x5e` front | Decode actor/resource/camera relationships and the explicit `0x5c -> 0x5e` launch. Preserve outside clamp/active/continuation signatures and independently owned tail. Exact scene/character/asset identities and full event lifecycle remain unresolved. |
| Entire unit | Original filename/file boundaries are unknown. Common types must compose with existing source and ABIs; every future replacement needs its own exact scratch/promoted/unit checks. Contrary language/library evidence should defer the affected text and prompt fresh research, not switch flags or force admission. |

The independent reviewer should recompile the primary probe, consider all corroborating probes and the larger handlers, and assess the coarse name/bounds. Approved harness application must wait for coordinator/dedicated claims, preserve symbols/source/replacements/history, change only `.text` ownership, retain data owners, generate supported INCLUDE_ASM scaffolding, validate exact function ownership/coverage, pass existing and changed full native DOL comparisons and the original checksum, then sync factory inventory. Existing C/history must not be regenerated over.

## Verification and scope compliance

[validate.py](validate.py) checks the actual harness `validate_plan`, strict schema fields/types/enums, current canonical function extents, original linked bytes, contiguous exact coverage, unique unused unit name, text-only fragment agreement, all event memberships, saved related byte checks, probe membership/minimum size, all five exact source/header/notes/input hashes, and unchanged inherited tracked files and compiler pin. [validation.json](artifacts/validation.json), [related-byte-validation.json](artifacts/related-byte-validation.json) and [plan-validation.json](artifacts/plan-validation.json) preserve receipts.

Validation **passed**: exact coverage of 31 functions / 15,740 bytes; five exact probes / 1,220 bytes; all event memberships explained; 80 related body byte checks; actual harness plan validation and text fragment agreement; **4,640 inherited tracked-file hashes unchanged**, including the compiler pin. Local Markdown links were also checked.

Run:

```sh
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_game_or_lib_0_1_1-98af5546/validate.py
```

The report and split are **proposed only**. This session wrote only this supplied research directory and original-unit probe scratch. No canonical source/symbol/split/manifest/compiler/tool/oracle/queue/shared-build change, Ninja/full build, download, commit, nested agent or promotion was performed. The skill's usual shared index update was omitted because this task explicitly forbids edits outside the session directory/probe scratch. No journal entry was needed. **A native full-DOL build for the unapplied split is not claimed**; that verification belongs to guarded harness application after independent review.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 31,
  "new_units": [
    "game/stage_scene_events_054_05e"
  ],
  "unprepared_functions": 0,
  "timings_seconds": {
    "starting": 0.226,
    "researching region": 1298.925,
    "checking compiler compatibility": 12.887,
    "reviewing region proposal": 197.979,
    "waiting to prepare factory units": 276.031
  },
  "report": "research/regions/unknown_game_or_lib_0_1_1-98af5546/report.md",
  "usage": {
    "input_tokens": 5836985,
    "cached_input_tokens": 5612672,
    "cache_write_input_tokens": 0,
    "output_tokens": 42753,
    "reasoning_output_tokens": 11038
  }
}
