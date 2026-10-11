# Identification and factory admission proposal: unknown/game_or_lib_2_0

Completed standalone research for GVJE08 `.text [0x801A3D84,0x801AA000)`: **74 functions, 25,212 bytes**. Propose four C-compatible game/engine portions (72 functions, 25,128 bytes) and one unsupported 84-byte quantized assembly island. Six nontrivial standalone C probes match the original linked instructions exactly under **ProDG 3.9.3 `-c -O3`**. Four serve as the proposed admission probes; two corroborate broader groups. Factory readiness means supported admission evidence submitted for independent review, not an applied split, promoted C function, or proof of every future match.

All five names and the descriptive function labels below are **reconstructed responsibilities**. No original source filename, class name, effect name or language declaration was recovered for this scope. Authoritative `fn_*` symbol identities are retained. The numbered container and existing data ownership are convenient scaffold boundaries, not original compilation units. In particular, screen effects continue into `unknown/game_or_lib_2_1`.

## Decision and exact coverage

| Proposed text owner | Start inclusive–end exclusive | Functions | Bytes | Category / confidence | Disposition |
|---|---|---:|---:|---|---|
| `game/progressive_scan_prompt` | `0x801A3D84`–`0x801A430C` | 3 | 1,416 | game_c / medium | ready for review; fn_801A4044 |
| `game/actor_model_setup` | `0x801A430C`–`0x801A5588` | 17 | 4,732 | game_c / medium | ready for review; fn_801A497C |
| `unknown/quantized_vertex_transform` | `0x801A5588`–`0x801A55DC` | 2 | 84 | unknown / medium | unsupported; retain assembly |
| `game/actor_model_render` | `0x801A55DC`–`0x801A8EF0` | 34 | 14,612 | game_c / medium | ready for review; fn_801A5C4C |
| `game/screen_effects_front` | `0x801A8EF0`–`0x801AA000` | 18 | 4,368 | game_c / medium | ready for review; fn_801A9BEC |

The [proposal JSON](proposal.json) and [text-only split fragment](proposal.splits.txt) cover the original interval once, in ascending order, without cutting any function. Medium confidence reflects uncertainty about historical source-file organization/language, despite strong responsibility evidence and measured C compatibility. The assembly island's machine-level responsibility is clear; its provenance and supported source adapter are not.

No splits, source, symbols, replacement manifests, compiler selection or factory tasks were changed. No Ninja/full build, download, promotion, commit or nested agent was run. Application and the complete native DOL comparison belong to the harness after independent review. The skill requests an index link, but the user's narrower session-only edit scope forbids an edit to `research.md`; all durable evidence is kept here and in local probe scratch. The shared journal was read with `python3 tools/decomp_journal.py show`; no new generally reusable finding justified an append.

## Inputs, method and provenance

Read `AGENTS.md`, `research.md` (selected game C compiler, anonymous containers, old Ghidra coarse classification and data ownership), the identification skill, the latest shared journal, and the earlier `unknown_game_or_lib_1_2_1-62dccd43` region report. No previous detailed report for this interval was found. The older note that `0x801AA000` starts a compact display routine is consistent with the instructions, but does not establish a module boundary.

The evidence source is the **original** `out/P-GVJE/sys/main.dol`, generated `build/GVJE08/asm/*.s`, split object `build/GVJE08/obj/unknown/game_or_lib_2_0.o`, and symbol/split inventory. [Validation](artifacts/validation.json) confirms contiguous extents and every byte of all 74 scoped assembly bodies against DOL SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. [Related-body validation](artifacts/related-byte-validation.json) also checks 306 saved caller, callee and neighbor bodies against the same DOL. No stale decompiler annotations or another platform's names were imported.

[analyze.py](analyze.py) reads all original split assembly, constructs direct-call and relocation-symbol xrefs, scans initialized data for function pointers, and saves the complete scope. It finds 297 direct call sites into the scope, 69 referenced base addresses, and 69 initialized pointers into scoped functions. These are static, instruction/relocation-based findings: computed pointers and arbitrary interior-offset references can escape the scan. [Full inventory](artifacts/inventory.json), [callers](artifacts/callers.json), [call graph](artifacts/call-graph.json), [data xrefs](artifacts/shared-data-xrefs.json) and [pointer xrefs](artifacts/function-pointer-xrefs.json) preserve that distinction. All bodies were inspected, including the 3,168-byte grid handler, 1,844-byte model-material handler, 1,232-byte screen compositor, the other sizeable handlers and both sides of every boundary.

SDK-style names in this report (GX texture, projection, cache, matrix operations) describe observed call behavior and the existing SDK segment ownership; they are not newly recovered symbol names. Calls to `dolphin/gx`, OS/font/cache code, `runtime/msl` float math or matrix support do not make their game-engine callers SDK/runtime code. No upstream library source comparison established a copied SDK implementation inside a proposed C segment.

## Observations: prompt and video-mode selection

`fn_801A3D84` (704 bytes) operates on menu state `lbl_80338244`, signed state/selection bytes, a 900-frame countdown, controller words `0x8026E954/0x8026E958`, and global gate flags. Its startup caller is `fn_8019DCEC` at `0x8019DD40`. It tests VI hardware through `fn_801CF12C` and persisted state through `fn_801C2B28`, prepares glyphs, draws descriptor rows 0/3 for the two choices and rows 6/8 for confirmation, chooses mode object `0x80223360` or `0x8022339C`, persists the selection through `fn_801C2B98`, and invokes VI/GX configuration/waits. The two saved mode records have first words 0 and 2 and the same 512x448 framebuffer dimensions; [raw mode objects](artifacts/render-mode-objects.json) preserve the bytes.

This is specifically a **progressive-scan prompt**, proved by the indirect string xrefs, rather than only by its proximity to menu code. The 10-row descriptor table `[0x8024AACC,0x8024AB1C)` is an 8-byte record of signed count, continuation flag and ASCII pointer. At `0x801A408C` preparation loads the text pointer from row+4; at `0x801A40A0` it loads the count; at `0x801A40C8` it calls `fn_8000C14C` to generate the next font glyph. That callee consumes a character via the font helper and returns the advanced source pointer. There is no compressed asset-file stream here. `fn_801A411C` loads the same counts/continuation and prepared pointers/widths, selects each glyph texture and emits FIFO vertices at `0xCC008000`.

| ASCII address | Exact text | Descriptor rows |
|---|---|---|
| `0x8020DBF0` | `Would you like to display in progressive` | 0, 3 |
| `0x8020DBE4` | `scan mode ?` | 1, 4 |
| `0x8020DBD8` | ` [Yes]  No ` | 2 |
| `0x8020DBCC` | `  Yes  [No]` | 5 |
| `0x8020DBA0` | `Progressive scan mode has been turned on.` | 6 |
| `0x8020DB64` | `Progressive scan mode has been turned off.` | 8 |
| `0x8020DB90` | `Press A BUTTON.` | 7, 9 |

Every count equals the string length. [Decoded descriptors](artifacts/prompt-descriptors.json) preserve the exact row address/count/link/pointer/string. The text is physically owned by preceding `unknown/game_or_lib_1_2_2` rodata, while the current prompt's double conversion constant and approximately 5/6 glyph advance at `0x8020DC20/0x8020DC28` belong to this container. This cross-owner table chain is stronger than raw string adjacency.

The preceding `fn_801A3C94` ends at `0x801A3D84` and updates sprite fields/assets according to an earlier menu state. It does not use this row table or the progressive-scan text. The scope start isolates the three direct prompt routines but does not prove where the encompassing original menu source started.

## Observations: actor/model setup and rendering

### Game-engine integration and shared records

`redhot/main_sub.fn_800E2230` calls culling at `0x800E223C`, dynamic actor submission at `0x800E2264`, and fixed actor submission at `0x800E2268`. Dynamic/fixed actor callbacks are queued through `fn_800D3268`; actor pools use a `0x7C8` stride and packed primitive pools a `0x74` stride. `fn_801A51B4` registers `fn_801A4A6C` at actor+0xC4 (`0x801A5458`), which invokes skinning, lighting and model drawing. This explicitly stored function pointer is a C-compatible engine callback, not a vtable call.

Actor/model setup at `0x801A4FD4/0x801A51B4` creates linked model/joint resources and reuses position +0x60, transform +0x254, render flags, joint next +0x84, parent +0xC8, and per-model work buffers. Callers include `redhot/movie` (`0x800E6E64` calls initialization), other game-system actor setup, and ordinary gameplay units. `fn_801A8D30` has 42 direct call sites across 38 distinct caller functions and spawns/attaches a render entity, storing the relationship at actor+0x774. [Per-function map](artifacts/function-map.json) and [callers](artifacts/callers.json) provide the exact sites.

`fn_801A4B78/0x801A4BD8` relocate packed model/palette offsets with an already-linked guard. These resemble generic resource helpers, but their field formats and immediate callers tie them to the surrounding engine: `0x801A4EF8` aligns and allocates position/normal/index work, `0x801A4D50` parses the same display lists, and `0x801A5484/0x801A8E04` create texture objects from their palette records. No SDK banner, assertion filename or C++ metadata establishes a separate library here.

### Pose, skinning and deformable geometry

`0x801A5810`, `0x801A596C`, `0x801A5A08` reconstruct actor/local/world transforms. The world traversal follows joint+0x84, skips flag 2 at +0xC4, concatenates parent world/local matrices and copies translations to +0xA0. `0x801A55DC` constructs weighted 48-byte matrices using byte percentages divided by 100 and a final remainder weight; it reads palette `0x8030BFA4` and transposes the result via `0x801C9174` to **`0xE0000000 + 48*i`**. This is the actual arithmetic address, not a inferred uncached alias of the BSS palette.

`0x801A6B70` prepares the palette and calls the GQR6/paired-single island for packed positions and normals. At `0x801A6C64..0x801A6C80` it combines the model shift with quantization type 7 for the position pass; at `0x801A6CE4..0x801A6CEC` it sets `0x32073207` for the normal pass. Source records advance eight bytes and destinations six bytes. Calls at `0x801A6CC0/0x801A6D2C` pass the fixed matrix scratch slot. These observations justify naming the island quantized vertex transformation while leaving handwritten versus SDK-derived provenance unresolved.

The entire `fn_801A5F10` (3,168 bytes) uses actor+0x770 deformation configuration, grid dimensions, fixed-point source vertices, attachment rectangles, gravity from game context, collision calls `fn_800DB468/0x800DB65C`, neighbor constraint sweeps, cross products and normalization to generate normals, and final fixed-point output/cache stores. `0x801A5D70` uses eight signed-short neighbor offsets at `0x8020DCE4/0x8020DCF4` and two constraint parameter sets. `0x801A5C4C` computes float length with the inspected `runtime/msl.func_801B5900`, clamps nominal*upper/lower, damps the corrected length and conditionally writes a normalized displacement. The output is unchanged when no constraint fires. `redhot/movie.fn_800E7120` invokes the main grid handler at `0x800E7150`.

**Hypothesis:** this is cloth-like attached mesh simulation. The grid, rest-length constraints, attachment and generated normals are observations; the exact asset, gameplay effect and historical file name require resource/format correlation. A fine split into cloth, culling, material, joint and texture files would claim more than the evidence supports, so these shared actor/model services stay coarse.

### Materials, model display lists and culling

`0x801A723C` (804 bytes) loads model/joint matrices and vertex arrays with 6/6/4-byte strides, chooses each part's material, submits packed display lists, and optionally extrudes positions with `0x801A4E04` before an additional material pass `0x801A7C94`. `0x801A7560` (1,844 bytes) branches on actor flags/material bytes, remaps texture indices, uploads optional indirect fields, configures TEV/texture stages and uses shared context textures. `0x801A6E94` (848 bytes) builds actor/context lighting; `0x801A7E7C/0x801A80F8` build sinusoidal/random tiled two-channel texture fields. `0x801A8B38` is a shared five-way blend/TEV selector also called from other renderers.

`0x801A82D0` (836 bytes) alternates actor/particle culling work using selected volume tests, camera projection and bounds. `0x801A86EC` selects up to two kind-6 axis-aligned volume records containing the camera; `0x801A8898/0x801A8904` select/append indexed volumes; `0x801A8990` stores actor volume indices. The same actor fields are established during setup. These are engine render services tied to game data, not standalone SDK matrix/GX implementations.

`func_801BEF58` is explicitly a cache **store** loop (`dcbst` at `0x801BEF74`), not invalidation. `func_801BEECC` loops with `dcbf` at `0x801BEEE8` and finishes with `sc`. The bodies are saved beside the callers; avoid replacing their identities with an unverified higher-level cache name.

## Observations: screen-effect front and continuation

`fn_801A8EF0` establishes `lbl_80338248 = lbl_803381B0 + 0xDF20` and advances three byte-mode/history/short-timer tracks, copies active bits (+0xA9C) to prior bits (+0xAA0), conditionally adopts requested bits (+0xA98), and clears the per-frame capture flag +0xCE. Engine draw-loop `fn_800D32AC` calls it at `0x800D32BC`. Update/render callers are in the engine frame loop (`0x800D9018`) and draw passes (`0x800D3320/0x800D3340/0x800D3344`), not a library startup path.

Exactly four indirect call sites occur in the entire scoped region: `0x801A9160`, `0x801A91DC`, `0x801A927C`, `0x801A931C`. Each loads a function from a **flat global array of 26 callbacks** indexed by a short integer and filtered by the context's effect bit word. None loads a vtable from an object. [Decoded callback tables](artifacts/effect-callback-tables.json) preserve all 104 slots, including out-of-scope targets and their original owners.

| Pass function | Flat table | Entries | Default callback |
|---|---|---:|---|
| `0x801A910C` | `0x8024AB1C` | 26 | `0x801A9CAC` (empty update) |
| `0x801A9188` | `0x8024AB84` | 26 | `0x801A9CB0` (empty draw) |
| `0x801A9228` | `0x8024ABEC` | 26 | `0x801A9CB0` |
| `0x801A92C8` | `0x8024AC54` | 26 | `0x801A9CB0` |

The last table's slots 0/1/2 are `0x801A9CB4/0x801A9F00/0x801A9F80`; slots 3/4 at `0x8024AC60/0x8024AC64` point to **`0x801AA000/0x801AA0D0` outside scope**. Those neighboring bodies use the same `0x801A9BEC`, `0x801A94E0`, `0x801A9614`, `0x801A9AE4` helpers. Later callback targets include `0x801AA158`, `0x801AA6A4`, `0x801AB704`, `0x801AC350`, `0x801AE348` and others. Thus `0x801AA000` is demonstrably a truncation within this module, not the recovered end of a source file. The `_front` suffix records that limit without claiming ownership beyond the requested range.

The entire `0x801A9614` compositor (1,232 bytes) configures channels, vertex attributes, one/two texture stages, TEV color/alpha choices and optional indirect distortion field from screen state. `0x801A94E0` sets viewport/scissor and orthographic screen projection; `0x801A9AE4` emits a four-vertex strip using command 0x98 and signed-short coordinates. `0x801A9BEC` selects 256x224 or 512x448 capture dimensions, always uses a 512x448 copy source, creates a texture object and cache-stores fixed scratch buffer `0x805C8000`. The history helper `0x801A9398` captures format 4 into state+0x2C / buffer `0x80548000` only if flag CE is zero. `0x801A9400` initializes six 64x64 two-byte fields to 128, three float grids to zero and their working pointer. `0x801A9D14` updates a small tiled noise field from the engine PRNG and effect-edge timer.

**Hypotheses:** effect numbers' visual/gameplay names, mode-byte meanings, temporal buffering and individual callback responsibilities after `0x801AA000` remain unassigned. The coherent screen-copy/texture composition behavior is observed. No C++ object dispatch or external middleware registration is observed.

## Boundary decisions and alternatives

| Boundary | Both sides and decision | Alternatives / limits |
|---|---|---|
| `0x801A3D84` (requested start) | Left `0x801A3C94` is preceding menu sprite-state work; right is self-contained progressive-scan question plus two direct helpers. | Menu integration extends before the request. Do not expand ownership or infer an original prompt file. |
| `0x801A430C` | Left row renderer ends at `0x801A430C`; right begins actor draw-queue collection, followed by actor/model resource setup. Distinct row table/menu state versus engine actor records/callbacks. | Grouping prompt with model rendering solely because both use GX would obscure the direct responsibility change. |
| `0x801A5588` | Left texture-object initializer ends here; right changes to explicit GQR6/paired-single leaf assembly. | This is a **factory support boundary**, not a claim of original file separation. Including it in ready C would need an unsupported adapter claim. |
| `0x801A55DC` | Left quantized transform ends; right returns to ordinary weighted-matrix C arithmetic and engine pose/geometry/render services. | Preserve assembly as callable support. Setup and render may historically be one source file around inline assembly. |
| `0x801A8EF0` | Left `0x801A8E04` remains packed-palette texture initialization; right establishes dedicated screen state and begins the callback/state/compositor sequence. | `0x801A8DE0` resets both draw queue and screen buffers and could be a screen-module opener, but the next texture helper directly follows setup palette formats. Retain these mixed shared helpers in the coarse model segment; no tiny speculative unit. |
| `0x801AA000` (requested end) | Left final-pass effect slot 2 ends here; right slots 3/4 continue the same helper/callback family. | Scope end only. Later research may consolidate the continuation; this plan intentionally does not own it. |

Cross-boundary calls are preserved, not hidden: setup registers `0x801A4A6C`, which calls model-render and screen-capture helpers; model-render skinning calls the excluded assembly island; the shared reset wrapper calls screen initialization; screen materials call the shared blend and state-restore helpers. [Boundary cross-calls](artifacts/boundary-cross-calls.json) enumerate all direct scoped crossings. These links explain using coarse responsibility units without pretending they are independent original compilation units.

## Language/compiler evidence and exact scratch probes

The pinned compiler was read from `config/GVJE08/compiler.json`, not chosen from the region's name. All probes are standalone local C/header files under `scratch/unknown/game_or_lib_2_0/`, created without `init` because the container has no C scaffold. They use normal C structs, loops, integer/float operations and external symbol declarations; no injected assembly, precompiled instructions, oracle modification or alternate flags. Each was run with:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_2_0 fn_801A4044
python3 tools/decomp_function.py try unknown/game_or_lib_2_0 fn_801A497C
python3 tools/decomp_function.py try unknown/game_or_lib_2_0 fn_801A5A08
python3 tools/decomp_function.py try unknown/game_or_lib_2_0 fn_801A5C4C
python3 tools/decomp_function.py try unknown/game_or_lib_2_0 fn_801A910C
python3 tools/decomp_function.py try unknown/game_or_lib_2_0 fn_801A9BEC
```

Saved `try` receipts record compiler/version/flags, source/header/tool/object-input hashes, linked target and actual SHA256, exact sizes and zero mismatched bytes. The comparison applies supported relocations and original literal resolution with no instruction masking. [Probe validation](artifacts/probe-validation.json) additionally establishes that expected and compiled/relocated bytes both equal this report's DOL-verified original instructions. Current scratch C/header/notes equal the exact experiment snapshots; their durable copies and receipts are under [probes](probes/). Compiler outputs and binary scratch receipts remain in scratch rather than being source changes.

| Exact C probe | Bytes | Experiment | Original = compiled/relocated SHA256 |
|---|---:|---|---|
| [fn_801A4044](probes/fn_801A4044/result.json) | 216 | 41aa9ac51671425b9c0ec18096f6c4e9 | `2d5ec427a4547622d9296ca410bf1288cb188f6ee472cf30c88ddb3022db3e1e` |
| [fn_801A497C](probes/fn_801A497C/result.json) | 120 | 08b8d460e0a44e17932293ddadabfbe4 | `4bceb7f113ae4c2e130e8a8c33e359e6510d48ac7347150cf616a75d76cf07c4` |
| [fn_801A5A08](probes/fn_801A5A08/result.json) | 112 | fb1c7705545a49c88e631b3ec8af5d66 | `edd1aa927e6005ce65ec3107b905c74e4a5e8edd28dff5e473a043e4ba49129c` |
| [fn_801A5C4C](probes/fn_801A5C4C/result.json) | 292 | 3192c7c89dfa4edfa9b24bb6ed1ba010 | `439ceccfee7151471552413f91cd08dc3d51a2545ae28a9cae23d15a21b53543` |
| [fn_801A910C](probes/fn_801A910C/result.json) | 124 | 3f1c108602214995803f4556a6eef81a | `fadb972b877d3f326713275503d784228ce7f147b54826bab97e9605d20fee41` |
| [fn_801A9BEC](probes/fn_801A9BEC/result.json) | 192 | 8ef2fa0c01f54707b12003f3d36c1618 | `924f823f2d6d13696e59fa87f383896f8d4bc19303b3f920f4ec6dca8dc8c738` |

The primary model-render probe is the 292-byte float constraint, with the 112-byte joint traversal as corroboration. The primary screen probe is the 192-byte capture helper, corroborated by the 124-byte indirect-callback loop. Prompt preparation is a 216-byte nested glyph loop. Setup's 120-byte probe performs matrix transformation, a depth call, short conversion, signed addition and lower/upper clamps; it is not a setter or empty function. Its callee `0x800D31B8` returns an integer depth, and declaring that return as `int` is necessary to retain the target's short conversion. Probe partial struct layouts are local ABI evidence, not established repository-wide headers.

Beyond these matches, inspected large routines show ordinary control flow, flat POD-like actor/resource records, static global callback tables, direct game-loop callers and heavy sharing of game-context fields. Scoped nonleaf bodies repeatedly use the same stwu-first, saved-register/stmw and later LR-store patterns seen in the exact ProDG probes. The actual GX callee `0x801EBC08`, by contrast, starts with mflr/store-LR before stwu; [saved body](artifacts/fn_801EBC08.txt) illustrates why caller and SDK compiler conclusions are kept separate. Prologues are supporting clues, not a compiler oracle. There are no observed scoped vtable dispatches, constructor/destructor chains, exception/RTTI references or middleware banners. Anonymous fn labels and absence of those features do not prove the original language; the justified claim is **game-engine responsibility and compatibility with the supported C lane**. Exact probes establish compatibility with the pin, not exclusivity to historical version 3.9.3 or every body in a reconstructed group.

The 8-byte GQR setter and 76-byte quantized transform are expressly excluded. Neither a tiny setter nor an empty callback is used to infer a compiler. No C++/SDK/runtime/middleware portion is relabeled ready to enlarge admission.

## Data ownership findings (documentation only)

No `.rodata`, `.data`, `.bss`, `.sdata` or `.sbss` split is proposed. Keep every current data owner, including original `unknown/game_or_lib_2_0` `.rodata [0x8020DC20,0x8020DD8C)`, even if that unit loses its text. Its constants span prompt/model/screen responsibilities; exact ownership migration would require separate evidence and task scope.

Prompt ASCII belongs to the preceding rodata owner, while descriptor/callback arrays are in initialized data and prepared glyph pointers/widths and skin matrix palette occupy BSS. Callback targets extend beyond this scope. Global `0x803381B0` is a shared game-context pointer; `0x80338244` menu state and `0x80338248` screen state are shared small-data globals. Direct reference to a global does not determine the originating text file.

The nearby printable `emd/`, `omd/`, `.pcm`, `.blk` strings at `0x8020DC74/0x8020DC7C/0x8020DC94/0x8020DC9C` have no direct symbol-based instruction xref found in the whole-binary scan. They suggest resource naming only; no function/file name or data migration is based on them. Indirect resource references remain possible. The apparent printable `?UUU` at `0x8020DC28` is **numeric data**, `0x3F555555` loaded by lfs at `0x801A41A0`, not a meaningful string. [Printable scan](artifacts/nearby-strings.json) and [raw referenced data](artifacts/referenced-data.json) preserve both positive and weak evidence.

## Factory preparation, remaining work and admission limits

| Portion | Proposed disposition | Specific next steps / limitations |
|---|---|---|
| Progressive-scan prompt | Admit after independent review and fresh 216-byte probe reproduction. | Recover menu/input/video-state declarations from neighboring code and SDK call layouts; keep cross-owner ASCII/table data; exact-match the 704-byte state machine and 496-byte row renderer individually. No original filename recovered. |
| Actor/model setup | Admit after review and fresh 120-byte probe reproduction. | Define shared actor/joint/model/palette layouts from +0x60/+0x84/+0xC8/+0x250/+0x254 and packed offset guards; validate resource initialization and draw callback declarations per function. Setup/render may be one historical source file. |
| Quantized transform island | **Do not admit.** Retain both original assembly functions. | Compare explicit quantized support against SDK/inline-assembly provenance; establish an authorized supported assembly/intrinsic adapter, including GQR6 state/argument ABI and exact 76-byte transform, before reconsidering. No compiler-selection change follows from this finding. |
| Actor/model render | Admit after review and fresh 292-byte probe reproduction; 112-byte corroboration retained. | Reconstruct skin-weight/palette and deformation config formats, actor/joint types and individual GX parameter prototypes. Correlate resource grid metadata to establish any cloth/effect names. Quantized callees stay external assembly dependencies. Large-body exact matching remains separate work. |
| Screen effects front | Admit after review and fresh 192-byte probe reproduction; 124-byte callback corroboration retained. | Research `unknown/game_or_lib_2_1` with all 104 callback slots and state offsets; map 26 effect bits and mode/timer fields, texture/capture buffers and late effect bodies. Resolve the shared reset wrapper's historical source location only if future evidence justifies a new split. Preserve the explicit partial-module name. |

The harness should preserve existing source/history and data ownership, enforce exact function coverage and name uniqueness, create approved INCLUDE_ASM scaffolds, independently reproduce primary probes, and perform its native whole-DOL verification before queue admission. This session makes no application/build-pass claim. Six fresh exact scratch matches and original-byte checks are the validation performed here. The read-only [proposal validation receipt](artifacts/proposal-validation.json) passes the harness validator, confirms 74-function coverage, unused safe names, eligible exact primary probes and a matching text-only split fragment.

## Complete function map

The table covers all 74 functions, including small leaves and the unsupported remainder. Names are descriptive labels only; the JSON map also records end addresses, proposed ownership and disposition. Full original bodies remain linked for review.

### game/progressive_scan_prompt

| Function | Address | Bytes | Reconstructed responsibility and observations |
|---|---|---:|---|
| [`fn_801A3D84`](artifacts/fn_801A3D84.txt) | `0x801A3D84` | 704 | Progressive-scan prompt state machine: Selection, countdown, input, persistent/video-mode changes; calls preparation and row rendering. |
| [`fn_801A4044`](artifacts/fn_801A4044.txt) | `0x801A4044` | 216 | Prepare prompt glyphs: Ten 8-byte ASCII row descriptors, per-glyph 0x120-byte output and width bytes; exact C probe. |
| [`fn_801A411C`](artifacts/fn_801A411C.txt) | `0x801A411C` | 496 | Draw chained prompt rows: Descriptor count/continuation, glyph texture setup and FIFO vertices; 20-pixel quad width, 24-pixel rows. |

### game/actor_model_setup

| Function | Address | Bytes | Reconstructed responsibility and observations |
|---|---|---:|---|
| [`fn_801A430C`](artifacts/fn_801A430C.txt) | `0x801A430C` | 436 | Submit dynamic actors: Walk engine actor list, visibility/depth filtering, linked-actor adjustment and draw-queue submission. |
| [`fn_801A44C0`](artifacts/fn_801A44C0.txt) | `0x801A44C0` | 300 | Submit fixed actor pool: Context actor pool with 0x7C8 stride, active flags, matrix/depth computation and queued callbacks. |
| [`fn_801A45EC`](artifacts/fn_801A45EC.txt) | `0x801A45EC` | 504 | Submit primitive pool: 0x74-stride pool; average 2/3/4-point positions using count table, select primitive callback and queue. |
| [`fn_801A47E4`](artifacts/fn_801A47E4.txt) | `0x801A47E4` | 288 | Project visibility sample: Camera-relative vector math, projection, screen bounds and context flag gate. |
| [`fn_801A4904`](artifacts/fn_801A4904.txt) | `0x801A4904` | 120 | Offset toward camera: Normalize camera-relative vector, scale by float argument and add to point. |
| [`fn_801A497C`](artifacts/fn_801A497C.txt) | `0x801A497C` | 120 | Linked actor depth adjustment: Linked pointer +0x250, matrix +0x254, projected depth plus signed offset clamped to 0..0x415; exact C. |
| [`fn_801A49F4`](artifacts/fn_801A49F4.txt) | `0x801A49F4` | 120 | Alternate linked actor depth: Same transform/depth/clamp shape with linked pointer at +0x258. |
| [`fn_801A4A6C`](artifacts/fn_801A4A6C.txt) | `0x801A4A6C` | 268 | Actor model draw callback: Branches on actor render flags; optional screen capture, skinning, lighting, model submission, state restore. |
| [`fn_801A4B78`](artifacts/fn_801A4B78.txt) | `0x801A4B78` | 96 | Fix packed model pointers: Base-relative fields at +0,+0xC,+0x10,+0x14,+0x1C,+0x30,+0x34; already-linked guard. |
| [`fn_801A4BD8`](artifacts/fn_801A4BD8.txt) | `0x801A4BD8` | 136 | Fix texture palette pointers: Palette base/count, 8-byte entries, header/image pointer fixup and linked flag. |
| [`fn_801A4C60`](artifacts/fn_801A4C60.txt) | `0x801A4C60` | 240 | Decode primitive vertices: Read packed indexed vertices, shift fixed-point components to float output for up to four points. |
| [`fn_801A4D50`](artifacts/fn_801A4D50.txt) | `0x801A4D50` | 180 | Build display-list index map: Parse primitive opcodes/counts and 6-byte index records into model instance mapping buffer. |
| [`fn_801A4E04`](artifacts/fn_801A4E04.txt) | `0x801A4E04` | 244 | Extrude vertex positions: Add shifted normal components to original positions into 6-byte destination records; cache store/sync. |
| [`fn_801A4EF8`](artifacts/fn_801A4EF8.txt) | `0x801A4EF8` | 220 | Allocate model instance work: Fix model/palette, link instance, allocate aligned position/normal/index buffers and generate index map. |
| [`fn_801A4FD4`](artifacts/fn_801A4FD4.txt) | `0x801A4FD4` | 480 | Initialize actor model fields: Copy definition transforms/metadata/history, identity matrix, optional resource and model/joint setup. |
| [`fn_801A51B4`](artifacts/fn_801A51B4.txt) | `0x801A51B4` | 720 | Build model and joint resources: Resource lookup, linked model/joint allocation, parents, texture objects, matrices, vertex copy and culling assignment. |
| [`fn_801A5484`](artifacts/fn_801A5484.txt) | `0x801A5484` | 260 | Initialize texture objects: Palette lookup, texture headers and LOD parameters; 0x20-byte texture object stride. |

### unknown/quantized_vertex_transform

| Function | Address | Bytes | Reconstructed responsibility and observations |
|---|---|---:|---|
| [`fn_801A5588`](artifacts/fn_801A5588.txt) | `0x801A5588` | 8 | Set GQR6: Exactly mtspr GQR6,r3; blr. Unsupported assembly support. |
| [`fn_801A5590`](artifacts/fn_801A5590.txt) | `0x801A5590` | 76 | Quantized vector transform: Paired-single 4x3 matrix/vector arithmetic, qr6 quantized loads/stores; unsupported assembly support. |

### game/actor_model_render

| Function | Address | Bytes | Reconstructed responsibility and observations |
|---|---|---:|---|
| [`fn_801A55DC`](artifacts/fn_801A55DC.txt) | `0x801A55DC` | 564 | Blend weighted skin matrices: Clear 48-byte matrix, accumulate percentage weights (last weight is remainder), transpose to 0xE0000000+48*i. |
| [`fn_801A5810`](artifacts/fn_801A5810.txt) | `0x801A5810` | 348 | Rebuild actor transform: Wrap angle, rotation/translation/scale construction and optional parent composition. |
| [`fn_801A596C`](artifacts/fn_801A596C.txt) | `0x801A596C` | 156 | Rebuild local joint transforms: Linked joints, skip flag 2, quaternion/local translation/scaling operations. |
| [`fn_801A5A08`](artifacts/fn_801A5A08.txt) | `0x801A5A08` | 112 | Propagate joint world transforms: Concatenate parent world/local matrices and store world translation; exact C corroboration. |
| [`fn_801A5A78`](artifacts/fn_801A5A78.txt) | `0x801A5A78` | 60 | Update pose chain: Sequential actor, local-joint and world-joint updates. |
| [`fn_801A5AB4`](artifacts/fn_801A5AB4.txt) | `0x801A5AB4` | 40 | Count joint chain: Linked +0x84 traversal with signed-short count. |
| [`fn_801A5ADC`](artifacts/fn_801A5ADC.txt) | `0x801A5ADC` | 88 | Find kind-2 ancestor: Follow +0xC8 while kind byte +0x88 is 1; stop after 32 traversals or return kind 2. |
| [`fn_801A5B34`](artifacts/fn_801A5B34.txt) | `0x801A5B34` | 280 | Decode attached deformation point: Fixed-point vertex to float; config transform and actor matrix transform into point array. |
| [`fn_801A5C4C`](artifacts/fn_801A5C4C.txt) | `0x801A5C4C` | 292 | Constrain point distance: Float sqrt, upper/lower length clamp, damping, normalization and conditional point output; exact 292-byte C. |
| [`fn_801A5D70`](artifacts/fn_801A5D70.txt) | `0x801A5D70` | 416 | Constrain grid neighbors: Eight signed-short neighbor offsets, grid bounds, two parameter sets and distance helper. |
| [`fn_801A5F10`](artifacts/fn_801A5F10.txt) | `0x801A5F10` | 3168 | Simulate deformable grid: Initialize rest lengths, attachment/gravity/collision, iterative constraints, normals, fixed-point output and cache stores. |
| [`fn_801A6B70`](artifacts/fn_801A6B70.txt) | `0x801A6B70` | 516 | Skin quantized model vertices: Joint-relative/weighted matrix palette, GQR6 scales, position/normal transforms through excluded helper island. |
| [`fn_801A6D74`](artifacts/fn_801A6D74.txt) | `0x801A6D74` | 288 | Copy initial vertex streams: 8-byte source records to 6-byte position/normal destination records; cache store/sync. |
| [`fn_801A6E94`](artifacts/fn_801A6E94.txt) | `0x801A6E94` | 848 | Set actor lighting: Actor/context light controls, up to two lights and ambient/material/channel setup. |
| [`fn_801A71E4`](artifacts/fn_801A71E4.txt) | `0x801A71E4` | 88 | Set simple material color: Small alternate channel/material setup without the larger light configuration. |
| [`fn_801A723C`](artifacts/fn_801A723C.txt) | `0x801A723C` | 804 | Submit model display lists: Matrices, vertex-array strides, per-part material/display list calls and optional extrusion pass. |
| [`fn_801A7560`](artifacts/fn_801A7560.txt) | `0x801A7560` | 1844 | Configure model materials: Actor/material flags, texture remap, indirect texture, TEV passes and context auxiliary textures; 1,844 bytes. |
| [`fn_801A7C94`](artifacts/fn_801A7C94.txt) | `0x801A7C94` | 368 | Configure extrusion material: Secondary material/texture/color pass used with extruded geometry. |
| [`fn_801A7E04`](artifacts/fn_801A7E04.txt) | `0x801A7E04` | 120 | Restore default draw state: Projection/cull/depth/alpha/blend state shared with screen-effect helpers. |
| [`fn_801A7E7C`](artifacts/fn_801A7E7C.txt) | `0x801A7E7C` | 636 | Build sinusoidal texture field: Two-channel tiled field from wrapped angles/sine; actor buffer +0x154 and size +0x158. |
| [`fn_801A80F8`](artifacts/fn_801A80F8.txt) | `0x801A80F8` | 420 | Build random texture field: PRNG-based bounded two-channel random walk into tiled texture buffer. |
| [`fn_801A829C`](artifacts/fn_801A829C.txt) | `0x801A829C` | 52 | Reset indirect texture stages: Disable indirect stages and restore direct TEV stages. |
| [`fn_801A82D0`](artifacts/fn_801A82D0.txt) | `0x801A82D0` | 836 | Update render culling: Alternating-frame actor/particle tests, selected-volume/camera projection and bounding-radius work. |
| [`fn_801A8614`](artifacts/fn_801A8614.txt) | `0x801A8614` | 216 | Test selected culling volumes: Point tests against context-held axis-aligned boxes. |
| [`fn_801A86EC`](artifacts/fn_801A86EC.txt) | `0x801A86EC` | 428 | Collect camera culling volumes: Scan kind-6 volume records, camera containment, at most two selected entries and mask bookkeeping. |
| [`fn_801A8898`](artifacts/fn_801A8898.txt) | `0x801A8898` | 108 | Select culling volume: Lookup indexed volume and install one selected entry. |
| [`fn_801A8904`](artifacts/fn_801A8904.txt) | `0x801A8904` | 140 | Append culling volume: Lookup indexed volume and append to selected entries. |
| [`fn_801A8990`](artifacts/fn_801A8990.txt) | `0x801A8990` | 300 | Assign actor culling volumes: Actor initial position in kind-6 volume records; store at most two indices and count. |
| [`fn_801A8ABC`](artifacts/fn_801A8ABC.txt) | `0x801A8ABC` | 124 | Set actor bounds: Copy center/extents to +0x324/+0x330 and compute spatial/planar lengths at +0x33C/+0x340. |
| [`fn_801A8B38`](artifacts/fn_801A8B38.txt) | `0x801A8B38` | 504 | Configure blend mode: Five-way color/alpha/TEV selector shared by model, sprite-like primitives and screen compositor. |
| [`fn_801A8D30`](artifacts/fn_801A8D30.txt) | `0x801A8D30` | 120 | Create attached render entity: Spawn type 0xE/resource 0x13, attach, scale and store link +0x774; numerous gameplay callers. |
| [`fn_801A8DA8`](artifacts/fn_801A8DA8.txt) | `0x801A8DA8` | 56 | Release attached render entity: Clear +0x774 and release previous linked entity. |
| [`fn_801A8DE0`](artifacts/fn_801A8DE0.txt) | `0x801A8DE0` | 36 | Reset shared rendering: Reset draw queue then screen-effect buffers; transitional cross-group wrapper. |
| [`fn_801A8E04`](artifacts/fn_801A8E04.txt) | `0x801A8E04` | 236 | Initialize palette texture: Fix palette, first palette texture object and LOD setup; follows model setup helpers. |

### game/screen_effects_front

| Function | Address | Bytes | Reconstructed responsibility and observations |
|---|---|---:|---|
| [`fn_801A8EF0`](artifacts/fn_801A8EF0.txt) | `0x801A8EF0` | 540 | Advance screen-effect state: Establish context+0xDF20 screen state; three mode/time tracks, active/history masks and frame capture flag reset. |
| [`fn_801A910C`](artifacts/fn_801A910C.txt) | `0x801A910C` | 124 | Dispatch screen-effect updates: 26 flat callbacks filtered by context +0xA9C bit mask; exact 124-byte C corroboration. |
| [`fn_801A9188`](artifacts/fn_801A9188.txt) | `0x801A9188` | 160 | Dispatch screen-effect pass 1: 26 callbacks at 0x8024AB84, then restore projection/cull/indirect state. |
| [`fn_801A9228`](artifacts/fn_801A9228.txt) | `0x801A9228` | 160 | Dispatch screen-effect pass 2: 26 callbacks at 0x8024ABEC, then restore projection/cull/indirect state. |
| [`fn_801A92C8`](artifacts/fn_801A92C8.txt) | `0x801A92C8` | 164 | Dispatch screen-effect pass 3: 26 callbacks at 0x8024AC54, state restore and capture/history helper. |
| [`fn_801A936C`](artifacts/fn_801A936C.txt) | `0x801A936C` | 44 | Clear requested effects: Single-word requested-effect mask at context +0xA98 set to zero using a short loop. |
| [`fn_801A9398`](artifacts/fn_801A9398.txt) | `0x801A9398` | 104 | Snapshot effect history/frame: Copy mode bytes D0/D6/DC to D1/D7/DD; if CE is zero capture format 4 into state+0x2C, buffer 0x80548000. |
| [`fn_801A9400`](artifacts/fn_801A9400.txt) | `0x801A9400` | 224 | Initialize distortion buffers: Six 4,096-texel two-byte fields biased to 128, three 64x64 float grids cleared and working-grid pointer installed. |
| [`fn_801A94E0`](artifacts/fn_801A94E0.txt) | `0x801A94E0` | 308 | Set screen draw projection: Default draw state, viewport/scissor, orthographic matrix, identity matrix and cull setting. |
| [`fn_801A9614`](artifacts/fn_801A9614.txt) | `0x801A9614` | 1232 | Configure screen compositor: GX vertex/channel/TEV/texture setup, optional indirect field and one/two texture stages; 1,232 bytes. |
| [`fn_801A9AE4`](artifacts/fn_801A9AE4.txt) | `0x801A9AE4` | 264 | Emit screen quad: GX triangle-strip command 0x98 and four signed-short position/texture-coordinate vertices; CF chooses attribute shape. |
| [`fn_801A9BEC`](artifacts/fn_801A9BEC.txt) | `0x801A9BEC` | 192 | Capture framebuffer texture: 512x448 copy source, optional 256x224 destination, texture-object init and fixed-buffer cache store; exact 192-byte C. |
| [`fn_801A9CAC`](artifacts/fn_801A9CAC.txt) | `0x801A9CAC` | 4 | Empty effect update: One blr; default update callback. Not compiler evidence. |
| [`fn_801A9CB0`](artifacts/fn_801A9CB0.txt) | `0x801A9CB0` | 4 | Empty effect draw: One blr; default draw callback. Not compiler evidence. |
| [`fn_801A9CB4`](artifacts/fn_801A9CB4.txt) | `0x801A9CB4` | 96 | Draw basic screen effect: Screen setup/compositor and full 512x448 quad; callback slot 0 in final pass. |
| [`fn_801A9D14`](artifacts/fn_801A9D14.txt) | `0x801A9D14` | 492 | Update small noise effect: Active-bit edge timer, 16x16 tiled two-byte noise field with bounded random perturbations around 128. |
| [`fn_801A9F00`](artifacts/fn_801A9F00.txt) | `0x801A9F00` | 128 | Draw noise effect: Set field pointer/size, compositor parameters and full-screen quad; final-pass slot 1. |
| [`fn_801A9F80`](artifacts/fn_801A9F80.txt) | `0x801A9F80` | 128 | Draw captured screen effect: Capture, configure screen compositor, full-screen quad and game draw-state helper; final-pass slot 2. |

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 72,
  "new_units": [
    "game/progressive_scan_prompt",
    "game/actor_model_setup",
    "game/actor_model_render",
    "game/screen_effects_front"
  ],
  "unprepared_functions": 2,
  "report": "research/regions/unknown_game_or_lib_2_0-2e78ecab/report.md",
  "usage": {
    "input_tokens": 4119489,
    "cached_input_tokens": 3754368,
    "cache_write_input_tokens": 0,
    "output_tokens": 39595,
    "reasoning_output_tokens": 9762
  }
}
