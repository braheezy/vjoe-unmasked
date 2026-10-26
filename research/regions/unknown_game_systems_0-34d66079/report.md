# Game systems front: identification and factory admission proposal

Session `34d66079`, 2026-10-25. **Research complete; proposal only. Independent review and application are pending.**

The supplied `unknown/game_systems_0` region is `.text [0x800F01F4,0x80108C50)`: **348 complete functions, 100,956 bytes (`0x18A5C`)**. Four reconstructed responsibility groups cover it exactly. All four are proposed for the pinned **ProDG 3.9.3 `-c -O3` game C lane**, supported by eleven exact standalone C probes totaling **1,348 bytes**, a complete function/reference map, and inspection of substantial handlers. No unknown or unsupported remainder is required by the observed code. Unresolved object identities, dormant callbacks and original file boundaries remain explicit below.

These names describe responsibilities; **none is a recovered original filename**. `game_c` means evidenced compatibility with the current procedural C lane. It does not establish a unique historical compiler release or exclude historical procedural C++ spelling. No ownership, symbols, sources, compiler settings or factory tasks were changed.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Confidence | Primary exact probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/om_objects` | `0x800F01F4` | `0x800F89C4` | 240 | 34,768 | medium | `fn_800F3D74`, 164 bytes |
| `game/transform_helpers` | `0x800F89C4` | `0x800F8D34` | 4 | 880 | high | `fn_800F89C4`, 120 bytes |
| `game/pad_input` | `0x800F8D34` | `0x800F93A4` | 3 | 1,648 | medium | `fn_800F9330`, 116 bytes |
| `game/player_actions_front` | `0x800F93A4` | `0x80108C50` | 101 | 63,660 | medium | `fn_80102794`, 148 bytes |

Deliverables: [proposal.json](proposal.json), [text-only split fragment](proposal.splits.txt), [complete function map](function-map.md), [compiler receipts index](compiler-probes.json), and [coverage/validation receipt](coverage.json). The function map assigns every function an extent, owner and observed or explicitly unresolved role. Generated inventories, instruction listings and cross-reference tables live in `artifacts/`; their generators are retained beside this report.

## Inputs, previous research and verification method

Read `.agents/skills/identify-decomp-region/SKILL.md`, AGENTS.md, research.md and the latest canonical journal through `python3 tools/decomp_journal.py show`. The older research.md description “dispatcher/spawn/entity helper code” was only a starting hypothesis. The [previous pool investigation](../unknown_pre_main_07-cd8a8618/report.md) and its reusable journal entry anchor context `+0x08` as the allocation tagged **OM_WORK**; this session independently follows its consumers and record stride. The [later game-systems report](../game_systems_2.md) concerns different entity/shop/audio responsibilities and does not supply a compiler classification for this region.

Analysis uses this build's original DOL, authoritative `config/GVJE08/symbols.txt`, original generated split assembly and split objects. No Ghidra connection was available. Every scoped instruction was checked against DOL SHA1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. Function extents also agree exactly with the authoritative map. Existing and historical generated containers can coexist; the generator deduplicates identical function starts, rejects conflicting scoped extents, and filters stale gap symbols. Calls are decoded from linked branch instructions rather than trusting potentially historical assembly operands.

The assembly survey covers all 348 functions, all direct calls and symbolic data references, all data words pointing into the scope, and every indirect call. A compact survey records all **63 functions of at least 512 bytes**; detailed representative examples follow. Twenty-one external original bodies were also checked against the DOL, including immediate neighbors, the external player dispatcher, OM allocation/initialization helpers, and matrix/PAD callees. The conclusions concern this GameCube build only.

## OM controllers, spawning and pool lifecycle: `0x800F01F4..0x800F89C4`

### Observations

The 256-entry table at **`0x80225CB0..0x802260B0`** is a fixed type registry. `fn_800F4974` indexes it with object byte `+0x9A` at `0x800F4988..0x800F49A0`. `fn_800F4758` does the same immediately after spawning. `fn_800F4AF0` iterates active records, checks low flags at `+0x8C`, calls two game predicates, then dispatches at **`0x800F4B58..0x800F4B6C`** through a registry base loaded earlier at `0x800F4B1C/20`.

The pool at context `+0x08`, count at `+0x3C`, and **stride `0xA88`** occur in removal (`0x800F46CC..0x800F4738`), lookup (`0x800F49B4`, `0x800F4A14`, `0x800F4A80`), tick (`0x800F4B00..0x800F4BBC`) and reset (`0x800F4C34..0x800F4D04`). Reset clears the pool, assigns record indices at `+0x98`, initializes next/previous links at `+0x784/+0x788`, and publishes context active/free heads at `+0xC84/+0xC88`. The external allocator `fn_8019C6E8` consumes those heads, moves records between lists, and stores its selector into both `+0x9A` and `+0x94` at `0x8019C7AC/0x8019C7B4`. These relationships strengthen the OM identity independently of neighboring strings.

`fn_800F4578` gates spawning with context bits at `+0xAF0`, searches **0x18-byte descriptors**, allocates, obtains a resource with `fn_800E2DF8`, initializes via `fn_801A4FD4`, and releases failed allocations. `fn_800F47C8` and `fn_800F48A4` build **0x2C-byte stack descriptors**. The first invokes the initial callback; the second leaves it to the caller. Neither is a C++ constructor: allocation, descriptor filling and fixed-registry dispatch are explicit. `fn_801A4FD4` copies descriptor flags, IDs, position and resource fields into the object layout.

There are **43 distinct scoped registry roots**, including the default root `fn_800F8938`. Representative direct bindings are selectors `0x49/0x4A -> 0x800F01F4`, `0x62 -> 0x800F0C3C`, `0x8D -> 0x800F3BAC`, `0xB9/0xD8 -> 0x800F5604`, `0xC5/0x9E -> 0x800F72D0`, and `0xE9 -> 0x800F8834`. Many IDs alias the same root, and some reuse roots much earlier in text. These are recovered numeric associations, not recovered object names.

All **50 scoped indirect calls** are in this group and resolve to fixed global tables. The audit preserves each actual index/load/call window, including the longer window for the pool tick. No site loads a virtual table from an instance. The fixed arrays contain ordinary state callbacks indexed by bytes such as `+0x90`, or the global type registry indexed by `+0x9A`. The default root uses `0x80226314`; its final 32-byte callback at `0x800F89A4` simply advances the shared animation service. It is not used as compiler-identifying evidence.

### Substantial inspected examples and limits

| Function | Bytes | Observed behavior and evidence |
| --- | ---: | --- |
| `fn_800F05B8` | 948 | Context-scaled float integration/clamping; random offsets and resource IDs; effect creation at `0x800F0848/0x800F08C0`; rotation/vector transform at `0x800F08EC/0x800F0918`; two handle operations at `0x800F093C/44`. Ordinary object/effect behavior, not a library implementation. |
| `fn_800F16B8` | 1,264 | Tests variant byte `+0x95`, parent `+0x250`, opacity `+0x277`; spawns an effect, repeatedly calls the transform helpers and vector service at `0x800F1878..0x800F1A94`, then performs randomization/teardown. |
| `fn_800F56A0` | 1,512 | Branches on ID `0xD8`; allocates multiple children through `fn_800F47C8`, links them to `+0x808/+0x80C/+0x810/+0x814` or related slots, propagates flags/scales, tears down failed composites, and increments `+0x90` at `0x800F5C64..6C`. |
| `fn_800F775C` | 1,220 | Stage/context gating at `0x800F77C4..0x800F77F8`, variant-dependent transforms, sound/stream calls at `0x800F78C8..0x800F79A4`, display/effect operations and event services through `0x800F7BE0`. Its precise object identity is unresolved. |
| `fn_800F3D74` | 164 | Conditional propagation of flags, parameters and scale into three child pointers. Exact C reproduces both short-index loops, the asymmetric null checks and reloads. |

Static direct-call/data associations connect **227 of the 240 functions** to the scoped registry roots. This is a bounded association graph: the generic registry is excluded from transitive family propagation, so spawning a type does not falsely imply ownership of every registered controller.

The other thirteen functions are accounted for explicitly: eight externally callable pool/spawn services (`0x800F46B0`, `4758`, `48A4`, `49B4`, `4A14`, `4A80`, `4AF0`, `4C28`), the parent/child vector snapshot helper **`fn_800F5528`** called by scene code at `0x80180850/0x8018086C`, and four callbacks **`0x800F7C38..0x800F7CAC`** in table **`0x80226234..0x80226244`**. No direct referencing consumer of that last table was found. Its initializer has the same object flags, state byte and game descriptor service as registered OM controllers; three remaining bodies are empty/state-1 callbacks. Their OM-style responsibility and C-compatible forms are observable, while reachability and intended selector remain unresolved. They are not assigned a fabricated registry ID.

**Interpretation:** one coarse OM controller/lifecycle responsibility is defensible. Pool services are embedded between related controllers and called by later scoped controllers and external player actions. Splitting every registry root, or separating the embedded pool routines into an asserted original file, would overstate the evidence. The left edge is a scope limit inside a larger OM bank, not a recovered file start.

**Next work:** recover descriptor/object names from stage resources or original symbols; locate any indirect data consumer of `0x80226234`; reconcile the full `0xA88` layout and external allocation/teardown prototypes before source integration. No new compiler or language adapter is currently evidenced as necessary.

## Transform helpers: `0x800F89C4..0x800F8D34`

The first two 120-byte functions build axis rotations with arguments `'x'/'y'/'z'` to `fn_801C85D8`, use a **0x30-byte local matrix**, and concatenate through `fn_801C83C4`. Their observed call order is Z/Y/X and Y/X/Z respectively; no unverified Euler convention name is imposed. `fn_800F8AB4` builds and concatenates a scale matrix. **All three match exact standalone C**, totaling 316 bytes.

The **564-byte `fn_800F8B00`** initializes three matrices at `0x800F8B30/40/48`, conditionally applies translation, axis rotation and scale, selects a composition branch by its final integer argument at `0x800F8BE8`, and copies a 0x30-byte result using ordinary word-copy loops at `0x800F8C2C..68` or `0x800F8CE0..1C`. The alternate branch resets selected matrix elements with literal **1.0/0.0** at `0x80202D74/78` before concatenation. The exact meaning of that alternate mode remains a hypothesis; its conditional matrix operations are directly observed.

Callers include object/effect code, collision services (`0x800DB614/0x800DE5F0` for the composer), and model rendering (`0x801A58E0`, `0x801A5908`, `0x801A5944`, `0x801A5C14`). This shared utility use supports a separate responsibility. The actual matrix primitives are external, in the Dolphin range; the concat/scale callees contain paired-single instructions and the rotation callee has a different stack/LR pattern. The local [MKDD comparison](../../sdk/mkdd-comparison/functions.jsonl) records a relocation-pattern `PSMTXRotRad` candidate at `0x801C85D8`, not a promoted identity or exact SDK-release proof. These four scoped helpers are supported C wrappers/composition policy, not an attempt to admit the external SDK assembly or its compiler profile.

**Next work:** recover the composer's alternate-mode semantics and public argument types from all rendering/collision callers. Check full composition C separately if it becomes a matching target; three exact neighbors establish lane compatibility alongside its inspected procedural body, not a claim that its 564 bytes already match.

## Pad input and motor policy: `0x800F8D34..0x800F93A4`

`fn_800F8D34` calls three external pad primitives and initializes small-data globals **`0x80338220/24/28` to 20/4/0**. No later direct users of those three globals were found, so their purpose is not named as a recovered repeat configuration. The function's 72-byte exact C match is corroboration rather than the sole admission basis.

The **1,460-byte `fn_800F8D7C`** calls the external read/clamp operations at **`0x800F8D94/0x800F8D9C`**. It scans four raw **12-byte records** at **`0x802C6074`**, builds channel/error masks, handles reset requests at `0x800F8DFC..0x800F8E18`, and produces four **0x3C-byte normalized records** at **`0x8026EC20`**. It expands button/analog conditions using thresholds **30 and 50**, generates press/release masks by XOR/AND at **`0x800F9194..0x800F91C0`**, and maintains 24 signed byte counters in the repeat loop at **`0x800F91C4..0x800F922C`** (threshold 10, followed by subtracting 2 before subsequent increments). It copies each record into a **0xB8-byte game input record** at **`0x8026E940`**, and context `+0xA80` bit `0x1000` suppresses selected inputs at **`0x800F92D0..0x800F92FC`**.

`fn_800F9330` is called conditionally from the poller at **`0x800F9318`**. It gates on global `0x803381B4` bit `0x04000000`, signed context `+0xA80`, and a countdown at context **`+0x5242C`**; it passes channel 0 and command 1/0 to `fn_801D03F4`. Its **116-byte exact C match** includes decrement/test/store and both calls. External callee inspection supports the motor-control interpretation, without renaming the SDK primitive canonically.

Startup calls initialization at **`0x800E19C8`**. Poll callers include the loading screen (`0x8000B9C8`), main loop (`0x800E16D8`) and main-sub helper (`0x800E4BFC`). The game-specific normalized records, analog-to-button policy, repeat logic and context suppression distinguish this application layer from SDK pad implementation.

**Next work:** reconcile raw/normalized/game record declarations, motor API signatures and the meaning of the initialized but unobserved globals. Recover desired repeat/threshold names from original source provenance; no such names are claimed here.

## Player support and action front: `0x800F93A4..0x80108C50`

This span combines shared state/animation utilities, player interaction/status/history support, and the front of a paired action bank. The common four state bytes are **`+0x90..+0x93`**. `fn_800FE8C0` writes major/secondary state and zeros the lower substates; `fn_800FE8D8` writes all four. These helpers have many non-player callers, so their presence is not used alone to identify the enclosing span. Input-driven large action callbacks and player-specific offsets provide the stronger connection.

The out-of-scope dispatcher **`fn_8010DF1C`** loads two **36-entry arrays** at **`0x80226908`** and **`0x80226998`**, indexing both with actor byte **`+0x91`**. Actual loads/calls are **`0x8010DF30..0x8010DF48`** and **`0x8010DF4C..0x8010DF68`**, followed by history maintenance. One pass chooses transitions; the second executes the resulting action. This selector/runner terminology is reconstructed from the observed order, not recovered symbol names.

The scope contains both sides of indices **`0x00..0x17`**, selector **`0x18`**, and aliases at index `0x23` to scoped functions. Examples: `0x08 -> fn_80102794/fn_80102828`; `0x10 -> fn_80105108/fn_801053C0`; `0x17 -> fn_80107F64/fn_8010836C`. Index `0x18` is **`fn_80108AD4/fn_80108C50`**, crossing the supplied end. Thus the right edge deliberately keeps an incomplete action bank; it is not an original module boundary. [player-action-pairs.json](artifacts/player-action-pairs.json) preserves every slot and its scoped/external status.

| Inspected example | Bytes | Concrete observations |
| --- | ---: | --- |
| `fn_800F947C` | 808 | Classifies a byte through `fn_800FEA9C`, handles persistent collection flags, selects effects/resources and cues. The classifier accesses context `+0xA68/+0xA6C`; precise item labels remain unresolved. |
| `fn_800FB054` | 3,152 | Iterates contact-related records starting at actor `+0x5E8`, updates chain counters `+0x10D6/+0x10DC`, calls resource/reward and effect helpers, then selects actor states via `fn_800FE8C0/8D8`. It is substantial procedural interaction code, with no instance virtual calls. |
| `fn_800FBEAC` | 1,720 | Per-frame status/timer updates; emits effects, updates audio handles and follows context and player flags. Its final path calls `fn_800FB054`. |
| `fn_800FC6E8` | 3,824 | Handles context/player conditions, input at `0x8026E940`, meter-related `+0x112A` and context `+0xE0`, effect/object spawning and animation responses. Repeated field updates and calls are enumerated in the large-handler survey. The exact damage/meter enum semantics are not asserted. |
| `fn_800FD5D8` / `fn_800FD6DC` | 260 / 348 | Initialize and shift **60 records, stride 0x64**, starting at actor `+0x112C`. Copy the 0x40-byte animation record at `+0xCC`, add pose fields, then replicate/shift. The shifter uses absolute scratch **`0x805C8000`**. The initializer matches exact C; the shifter is inspected, not claimed matched. |
| `fn_800FDAE8` | 1,692 | Context/player gates, meter/timer checks and repeated snapshot application through `fn_800FD90C`; consistent with game history/playback support. Precise gameplay labels need further evidence. |
| `fn_801003F0` | 2,424 | Action `0x03` runner. Branches on `+0x92`, chooses facing from `0x8026E954`, updates chain fields, animation, effects and contact descriptors. |
| `fn_801053C0` | 2,372 | Action `0x10` runner with substates 0..9, animation-driven transitions, object/effect lifetime, transformed movement and contact setup. |
| `fn_8010836C` | 1,896 | Action `0x17` runner. Animation/state setup at `0x801083C8..0x80108408`; effects, transforms and deferred OM spawning through `fn_800F48A4` later in the body. |

Additional identity anchors are the pending-currency transfer at **`0x800FA4BC..0x800FA4CC`** (actor `+0x28E8` into context `+0xF8`), and difficulty-sensitive deduction in `fn_800FC564` using context **`+0xF1`**, whose difficulty identity is independently documented in the journal. The ending selector also branches on context character code `+0x160` at `0x80108C00/1C`; the prior character-selection journal entry supports interpreting that context field, not arbitrary object fields with the same offset.

Exact probes cover an input/state selector (`fn_80102794`, 148 bytes), facing/input/substate logic (`fn_80105DDC`, 104 bytes), and the structural history initializer (`fn_800FD5D8`, 260 bytes). Together with the shared data layout, paired registry and inspected large callbacks, these support proposed admission of the 101 functions. There is no positive evidence for an embedded C++, SDK, runtime or middleware island.

**Next work:** recover the complete player layout, animation/contact descriptor types and action labels; reconcile the common state utilities' ABI with non-player callers; investigate the continuing bank in `unknown/game_systems_1` under a separate scope. Do not move existing neighboring source or history as part of this proposal.

## Boundary decisions and alternatives

- **`0x800F01F4`, supplied start:** `fn_800F01F0` immediately before it is an empty OM-style callback; preceding `fn_800EFD2C` has state/position/sound logic and calls `fn_800FE8C0` at `0x800F01B8`. The new first function is another type/state-table dispatcher, not evidence of an original file start. Preserve the scope and existing `redhot/mvpl_sub` ownership. A future wider OM-bank identification could reconcile that continuation separately.
- **`0x800F89C4`:** the final default callback returns at `0x800F89C0`; the next function starts an independent matrix utility series with broad collision/rendering callers. Keeping it in the OM bank is possible for a coarse container, but obscures its separate shared responsibility. No original filename boundary is claimed.
- **`0x800F8D34`:** the transform composer returns at `0x800F8D30`. The next function initializes pad services, and the following two form one coherent poll/motor layer. Distinct data layouts and startup/frame callers support this responsibility boundary.
- **`0x800F93A4`:** motor policy returns at `0x800F93A0`; the next function selects animation resource `+0x168` and calls `fn_800E348C`, followed by player interaction/status/history and action callbacks. Including the 84-byte animation bridge with player support is supported by its actor/resource fields and callers from player and scene code; it has no input-normalization work.
- **`0x80108C50`, supplied end:** selector `fn_80108AD4` returns at `0x80108C4C`; the next function is its paired action `0x18` runner and shares state, input and animation fields. Extending to a complete player file requires separate research/application scope.

A finer split around the embedded OM pool functions or between player support and action arrays is possible, but shared layout, generic helpers, aliases and cross-calls do not establish original translation units. Four groups provide useful factory responsibilities without presenting speculative original files. There are **39 OM-to-player-group calls** (mostly common state/movement utilities), **11 player-to-OM spawn calls**, ten OM-to-transform calls and three player-to-transform calls. These are expected service relationships, explicitly preserved in [cross-boundary-calls.json](artifacts/cross-boundary-calls.json); they do not justify pretending the responsibilities are isolated.

## Compiler evidence and admission limits

| Exact function | Bytes | Purpose | Final experiment |
| --- | ---: | --- | --- |
| `fn_800F0CD8` | 88 | OM conditional position and byte state | `10741dd908074574b1eca84695c45d71` |
| `fn_800F3D74` | 164 | **OM primary**, loops and child state/scale propagation | `38070dadf6eb4930a73e583d8c00961e` |
| `fn_800F66B4` | 80 | OM call, halfword initialization, state/float stores | `63d9d09551994416b922f5a4e9a99ccc` |
| `fn_800F89C4` | 120 | **Transform primary**, Z/Y/X composition | `39361cba93d1456ba87aa007f89f6d54` |
| `fn_800F8A3C` | 120 | Y/X/Z composition | `ed01fdc34a4c43d8b7795880fdf0198f` |
| `fn_800F8AB4` | 76 | Scale concatenation | `997e9db8ad59442b975267dc4f1bf106` |
| `fn_800F8D34` | 72 | Pad initialization and globals | `3e6363ffff4f460d885238c33a3d41df` |
| `fn_800F9330` | 116 | **Pad primary**, conditional motor countdown | `a36e86a8de0f4f52ad7689cf066c7313` |
| `fn_800FD5D8` | 260 | Player history struct copies and loop | `11007195727b405d81f29be4b64f39bf` |
| `fn_80102794` | 148 | **Player primary**, input-driven calls and state checks | `0a4a26aae84c41cd8d00adf5a10caff3` |
| `fn_80105DDC` | 104 | Player facing/input and substate update | `8028ca9ddbfa43268b07c01ea9bfbe24` |

Every listed candidate has zero differing linked bytes at its full original size. Sources, headers, notes, result JSON, hashes and executable/configuration hashes are saved under [probes/](probes/) and [compiler-probes.json](compiler-probes.json). They use ordinary standalone C, partial inferred layouts and explicit external declarations. No inline assembly, instruction arrays, compiler changes, register directives or masked comparisons were used. The history candidate uses the valid commuted array expression `i[player->history]` to retain original integer-add operand order; it is a source-shape probe, not canonical source style.

All **217 LR-saving functions** across the scope start with stack allocation before LR saving: 132 OM, four transform, three pad and 78 player functions. Frames are eight-aligned; substantial handlers use the established game pattern of grouped register saves and r9/r10/r11 temporaries. These fingerprints supplement the exact C checks. Fixed state callbacks, concrete record layouts and absence of observed constructors/exception machinery support procedural classification; absence alone would not prove historical C. External SDK/runtime callees retain their own classifications and compiler settings.

Two exploratory candidates remain **DIFF**, explicitly outside the admission proof: `fn_800F49B4` (lookup source/lifetime/loop-hoisting shape) and `fn_800FE664` (two redundant byte-truncation instructions remain unmatched). Their current source and receipts are preserved under [unmatched/](unmatched/). Neither is promoted or called an exact result. Earlier differences in successful probes are retained in `artifacts/probe-attempts.json`; final source/header hashes agree with their successful receipts. Changes were limited to measured literals, ordinary store/control-flow/source shape and external symbol storage declarations. Array views prevent falsely modeling large-data interior labels as small scalar SDA objects.

Reproduction, without a full build:

```sh
python3 research/regions/unknown_game_systems_0-34d66079/analyze.py
python3 research/regions/unknown_game_systems_0-34d66079/evidence.py
python3 research/regions/unknown_game_systems_0-34d66079/survey.py
python3 research/regions/unknown_game_systems_0-34d66079/prepare_probes.py
python3 tools/decomp_function.py try unknown/game_systems_0 fn_800F3D74
python3 tools/decomp_function.py try unknown/game_systems_0 fn_800F89C4
python3 tools/decomp_function.py try unknown/game_systems_0 fn_800F9330
python3 tools/decomp_function.py try unknown/game_systems_0 fn_80102794
python3 research/regions/unknown_game_systems_0-34d66079/archive_probes.py
python3 research/regions/unknown_game_systems_0-34d66079/validate.py
```

The probes were written directly under `scratch/unknown/game_systems_0/`; missing-source `init` and promotion were not used. The harness must independently recompile the proposed primary probes before review.

## Strings, constants and data ownership

No scoped symbolic reference targets an authoritative `data:string` symbol. The apparent ASCII fragments such as `?fff` in generic byte previews are **float bits**, not names or diagnostics. Nearby `D:/NGC/redhot/prog/mvpl_sub.c` and later `snd_seq2.cpp` strings have their own external users; neither assigns an original filename/language to this scope. The source-path xref evidence is saved in [string-xrefs.json](artifacts/string-xrefs.json).

Measured literals include **650.0 at `0x80202744`**, **500.0 at `0x80202748`**, **1.0 at `0x80202B58`**, the composer's **1.0/0.0 at `0x80202D74/78`**, and facing **pi/0 at `0x802033A4/A8`**. They are confirmed by direct loads and exact probes, not selected from adjacent string/table proximity. Packed contact/spawn/animation descriptors occur among the data references; raw previews are not declarations of complete ownership.

The original `.rodata [0x802026B8,0x8020354C)` remains with **`unknown/game_systems_0`**. Registry/state tables in `.data`, pad/player globals in BSS, small-data globals and absolute history scratch retain existing ownership. The proposal and fragment contain **text ownership only**. In-memory harness split preview confirms every existing non-text section line is retained unchanged. No proposed data split is hidden in this plan.

## Final disposition and application conditions

Propose all **348 functions** for the four game C groups above, subject to independent assessment of the evidence and fresh primary-probe recompilation. There is no evidence-supported need for a C++, SDK, runtime or middleware adapter within these exact spans. Dormant OM callbacks and incomplete player/OM bank boundaries retain explicit research limits; they do not receive invented object/source names.

[coverage.json](coverage.json) records passing schema and read-only harness validation, unique names, exact canonical function extents, full gap-free coverage, original-DOL agreement, text-only split preview and eleven current exact receipts. **No Ninja/full native build was run**, as required for this isolated research session. Full baseline/changed native DOL comparisons and the original checksum are the harness's application responsibility, after independent review and canonical work becoming idle. Existing source, replacements, symbol identity and task history must be preserved; any unexpected existing ownership/history requires separate migration work.

Only this session's research directory and standalone probe scratch were intentionally written. The shared journal was read but not appended: no rare new reusable finding beyond the already documented pool and source-shape clues warranted a canonical entry. The global research index was left unchanged under the explicit edit restriction; relevant earlier reports are linked here.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 348,
  "new_units": [
    "game/om_objects",
    "game/transform_helpers",
    "game/pad_input",
    "game/player_actions_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_systems_0-34d66079/report.md",
  "usage": {
    "input_tokens": 9658305,
    "cached_input_tokens": 9418624,
    "cache_write_input_tokens": 0,
    "output_tokens": 51168,
    "reasoning_output_tokens": 15819
  }
}
