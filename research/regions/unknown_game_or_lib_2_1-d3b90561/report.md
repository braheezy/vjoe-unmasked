# Identification and factory admission proposal: unknown/game_or_lib_2_1

Completed standalone research of GVJE08 `.text [0x801AA000,0x801B02AC)`: **34 functions, 25,260 bytes**. Propose two C-compatible screen-effect portions, containing **31 functions / 20,696 bytes**, and two explicit unsupported remainders, containing **3 functions / 4,564 bytes**. Three standalone C probes match the original linked instructions exactly under pinned **ProDG 3.9.3 `-c -O3`**. Factory readiness here is an evidence-backed admission proposal for independent review, not an applied split, source promotion or guarantee that every function will match quickly.

All four proposed unit names and the descriptive function labels below are **reconstructed responsibilities**. No original source filename, class name, original effect name or language declaration was recovered. Authoritative `fn_*` / `func_*` names remain unchanged. The numbered container's text and data boundaries do not establish original compilation units. The screen family begins before this request, and entity helpers continue after its end.

## Division and scope

| Proposed text owner | Start inclusive–end exclusive | Functions | Bytes | Category / confidence | Disposition |
|---|---|---:|---:|---|---|
| `game/screen_capture_effects_tail` | `0x801AA000`–`0x801AA158` | 2 | 344 | game_c / medium | Ready for review; probe `fn_801AA000` |
| `unknown/screen_ripple_fastcast` | `0x801AA158`–`0x801AA610` | 1 | 1,208 | unknown / medium | Keep assembly; quantized-cast support and exact proof unresolved |
| `game/screen_effects_tail` | `0x801AA610`–`0x801AF590` | 29 | 20,352 | game_c / medium | Ready for review; probe `fn_801AC350`, corroborated by `fn_801AE3D8` |
| `unknown/scripted_entity_layout` | `0x801AF590`–`0x801B02AC` | 2 | 3,356 | unknown / medium | Game C plausible; no qualifying in-segment exact probe |

[Proposal JSON](proposal.json) and [split fragment](proposal.splits.txt) cover the requested text once, in ascending order at actual function starts. [Plan validation](artifacts/plan-validation.json) passes the existing read-only `harness.regions.validate_plan` checks and additionally verifies the fragment against the JSON. Proposed names do not collide with existing units. **Only text ownership is proposed**; all data ownership stays as it is.

No canonical source, split/symbol file, replacement manifest, compiler pin, tool/oracle, original input, queue or shared build file was edited. No `init`, promotion, Ninja/full build, download, commit or nested agent was run. The harness owns application, independent probe recompilation/review and complete native DOL verification. The skill's index-update instruction is superseded by the user's session-only edit scope, so `research.md` was not changed. The latest shared journal was read through `python3 tools/decomp_journal.py show`; no new rare reusable finding justified an append.

## Inputs and evidence limits

Read `AGENTS.md`, `research.md`, `.agents/skills/identify-decomp-region/SKILL.md`, the compiler configuration, symbol/split inventory, the latest shared journal and relevant preceding research. The [immediately preceding report](../unknown_game_or_lib_2_0-2e78ecab/report.md) establishes the screen-state setup, callback dispatchers and capture/compositor helpers before `0x801AA000`. The [earlier actor-region report](../unknown_game_or_lib_1_2_1-62dccd43/report.md) supplies adjacent game-entity context. Those reports guide investigation; this session rechecks the actual referenced instructions and tables.

Primary inputs are original `out/P-GVJE/sys/main.dol`, generated `build/GVJE08/asm/**/*.s`, original split object `build/GVJE08/obj/unknown/game_or_lib_2_1.o`, and current symbol/split maps. [Original-body validation](artifacts/validation.json) verifies contiguous extents and every instruction byte of all 34 scoped functions against DOL SHA1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. [Saved-body validation](artifacts/saved-body-validation.json) checks 103 complete saved scope, caller, callee and neighboring bodies against that DOL. No Ghidra connection, external donor source, PS2 labels or recovered decompiler names were used.

[analyze.py](analyze.py) scans all generated original assembly, builds direct-call/relocation-symbol xrefs and searches initialized data for exact function-entry pointers. [evidence.py](evidence.py) decodes tables and caller windows; [validate.py](validate.py) checks coverage, linked-byte probe receipts and saved original bodies. Outputs include the [complete inventory](artifacts/inventory.json), [assembly](artifacts/region.s), [function extents/callees](artifacts/functions.csv), [callers](artifacts/callers.json), [call graph](artifacts/call-graph.json), [data xrefs](artifacts/shared-data-xrefs.json), [referenced data](artifacts/referenced-data.json), and [function-pointer xrefs](artifacts/function-pointer-xrefs.json). All scoped bodies were inspected, including the 1,288-, 1,976-, 1,184-, 1,576-, 1,336-, 2,508- and 3,352-byte handlers and both sides of every boundary.

Static findings: 19 direct call sites into the scope (10 external, 9 internal), 144 referenced symbol-base addresses, and 35 initialized pointers into scoped functions. All 35 pointers belong to the four flat screen-effect callback tables; 29 distinct scoped functions are table targets. Three screen helpers are called directly instead. There are **no `bctrl` / `blrl` calls inside the scope**. Its callbacks are invoked indirectly by earlier dispatchers. These scans cannot exhaust computed/interior pointers, computed data addresses or indirect asset strings. Absence of object dispatch alone does not prove C; ordinary source structure, game integration and exact C probes support the admission claim together.

SDK-style operation descriptions below describe inspected behavior and existing coarse SDK ownership, not new symbol identities. Calling GX, matrix or runtime math helpers does not make these game callbacks SDK/runtime implementations. No upstream comparison established SDK or middleware provenance for scoped code.

## Observations: the screen-effect family

### Callback provenance and shared state

The earlier initializer `fn_801A8EF0` sets `lbl_80338248` (`0x80338248`) to game context `lbl_803381B0` (`0x803381B0`) plus `0xDF20`. Context words at `+0xA98`, `+0xA9C`, `+0xAA0` hold requested, active and previous effect masks. Scoped handlers test the rising edge as `active & ~previous`, using `0x80000000 >> (index & 31)`, and some clear requested bits when timers expire. Earlier reset/capture helpers initialize the working grids and textures. The callback argument is the signed-short loop index passed in `r3`, not a C++ `this` pointer.

Four 26-entry tables index slots 0–25. The actual dispatch load, `mtlr`, and `blrl` chain was inspected, not inferred from pointer proximity:

| Pass label assigned here | Table | Dispatcher | Indirect call |
|---|---|---|---|
| update | `0x8024AB1C` | `fn_801A910C` | `0x801A9160` |
| draw1 | `0x8024AB84` | `fn_801A9188` | `0x801A91DC` |
| draw2 | `0x8024ABEC` | `fn_801A9228` | `0x801A927C` |
| draw3 | `0x8024AC54` | `fn_801A92C8` | `0x801A931C` |

These pass labels express dispatch order, not recovered original names. [Decoded callback tables](artifacts/effect-callback-tables.json) retain every entry address, target and current owner. [Per-function roles](artifacts/callback-roles.json) and the map below preserve reuse across slots: for example `fn_801AA6A4` updates 7/23, `fn_801AABAC` draws 7/21, `fn_801AB364` draws 7/23, and `fn_801ABBA4` draws 8/24. This reuse and common state favor one coarse effect family over separate speculative effect source files.

The family repeatedly uses the inspected earlier helpers: `0x801A94E0` establishes screen viewport/projection; `0x801A9614` configures capture textures/composition; `0x801A9AE4` emits a screen quad; `0x801A9BEC` captures from a 512x448 source into a texture object, using fixed buffer `0x805C8000` and texture fields such as state `+0x4C`. Large renderers also emit vertices directly to FIFO `0xCC008000`, with GX command `0x98` for strips. `fn_800E2288` is a game wrapper calling GX helper `0x801EC498`; its invocation is retained without treating it as a generic CPU/GPU wait.

### Captured-screen composition and the excluded ripple updater

`fn_801AA000` is final-pass slot 3 (`0x8024AC60`); `fn_801AA0D0` is slot 4 (`0x8024AC64`). Both use screen state `+0x4C`, the fixed capture buffer and the same six helper dependencies. The first captures format 1 at `0x801AA024`, draws a packed `0x808080FF` background, then composites two 512x448 quads with distinct stage/color settings, including a `(2,2)` offset. The second captures format 4 at `0x801AA0F4` and composites a full-screen quad. The 208-byte exact ordinary-C probe establishes compatibility of the nontrivial call/setup sequence; the second function has the same callback, state and ABI template. The preceding report also records exact pinned C matches for the 192-byte capture helper and 124-byte callback dispatcher; these are supporting context, not substitutes for this segment's own probe or fresh recompilations in this session. Visual filter names are unresolved.

`fn_801AA158`, update slot 5 (`0x8024AB30`), sets field size 64 and pointer state `+0xC4 = state+0x21A0`. On an effect edge it takes a supplied position or projects game actor `0x802C6280` plus a linked actor height through `fn_8019D768`, then clamps through `fn_8019D8A4` and injects amplitude 180 into the float grid. Working pointer `+0x181A0` alternates grids at `+0xC1A0` / `+0x101A0`. The sweep at `0x801AA338..0x801AA490` sums available cardinal neighbors, scales by 0.5, subtracts the preceding grid value, damps by 99/100 and applies a threshold. These constants are actually referenced at `0x8020DD98..0x8020DDB0`, rather than selected by their location alone.

The same function then writes GQR2–GQR5 at `0x801AA498`, `0x801AA4A4`, `0x801AA4B0`, `0x801AA4BC` using `0x00040004`, `0x00050005`, `0x00060006`, `0x00070007`. At `0x801AA590`, `psq_st f1,0(r27),1,qr2` converts a float to a byte used for both channels of a tiled distortion texture. This explicit hardware quantization requires source/intrinsic support that these C probes do not establish. Exclude **the entire 1,208-byte function**; an interior split around the instruction sequence would bisect it. Its responsibility is game ripple/distortion, while its source-language implementation and supported adapter are unresolved. `category: unknown` denotes this admission uncertainty, not an observed library identity or evidence of another compiler.

`fn_801AA610`, the draw3 slot-5 partner at `0x8024AC68`, remains ordinary capture/composition C. It consumes the same field pointer/size but has no quantized instructions. Separating updater and drawer is a factory-support boundary inside a coherent family; they continue sharing the original state and callback table.

### Record pools and large renderers

`fn_801AA6A4` (1,288 bytes) projects an emitter, advances modes/timers, and updates records of explicit `0x4C` stride in screen-state pools `+0x181A4` and `+0x395A4`. The stride appears at `0x801AA7CC` / `0x801AAA88`. Records contain short positions/fades, random angles and matrices. The engine PRNG `fn_8019D630` uses context `+0xC2`, shifts/mixes its stored short and returns a byte-range value. This callee was inspected; random record initialization is not inferred from a generic function name.

`fn_801AABAC` (1,976 bytes) uses those matrices to transform screen-relative vectors through matrix helper `0x801C8A50`, configures GX attributes, and submits six vertices per record (`0x801AB044..0x801AB048`). It also composites a captured-screen background and mode-dependent overlays. `fn_801AB364` (928 bytes) renders the secondary pool using four-vertex strips (`0x801AB660..0x801AB664`). Both follow packed game state and indexed records; no object/vtable machinery is observed. Their matrix SDK dependencies remain external.

`fn_801AB704` (1,184 bytes) maintains three `0x4C` pools at `+0x1CDA4`, `+0x219A4`, `+0x265A4`, with 60/60/20 records, direction tied to context `+0x1BF4`, and PRNG respawning when horizontal bounds are exceeded. The corresponding `fn_801ABBA4` / `fn_801ABF58` render six-vertex streaks and four-vertex records. What these resemble visually (wind, rain, speed lines, etc.) is a hypothesis; the horizontal movement, pools, modes and rendering are observations.

`fn_801AE72C` (2,508 bytes) is a separate timed effect in the same family. It initializes timer `+0xFE` on an active edge, changes behavior near 30 and expires near 60, clears requested effect bits, projects the emitter, and initializes/updates up to 60 `0x4C` records at `+0x2FDA4` (`0x801AEABC`). Records combine angle, width/height, rising/falling short intensity, a matrix at `+0x18` and packed color at `+0x48`. Two four-vertex strips per record are submitted at `0x801AEE9C` / `0x801AEFB0`. Full-body inspection establishes ordinary arithmetic, branches, loops, short conversions, direct math/matrix/GX calls and FIFO writes, supporting the broader C classification rather than extrapolating solely from an easy leaf probe.

### Distortion, phase animation and transient overlays

`fn_801AC350` resets/advances short phases `+0xE2/+0xE4`, timer `+0xE6` and toggle `+0xE8` using the engine PRNG. Its 236-byte exact probe includes effect-edge bit selection, conditional reset, signed-short timer underflow, randomness and two update branches. `fn_801AC43C` (1,188 bytes) renders a 10x10 screen mesh from those phases, uses the 256-float periodic table at `0x8024A5DC`, and clamps the outer edges to 0/512/448. `fn_801AD708` also uses that table for timed horizontal bands. Quarter-period samples are approximately 0,1,0,-1 ([decoded lookup](artifacts/periodic-lookup.json)); identifying it as sine-like is supported, while an original table symbol is not recovered.

Other bodies cover matrix-driven full-screen composition (`fn_801AC8E0`), a timed 36-wedge rotated overlay (`fn_801ACA14`, 1,576 bytes), a 16x16 angle-driven tiled field (`fn_801AD170`), 60-frame row jitter (`fn_801AD494`), a history-capture gate (`fn_801ADA18`), and a 16x16 two-channel phase field (`fn_801AF274`). Unlike the excluded ripple updater, their emitted scalar conversions contain no GQR/paired-single instructions. `fn_801AD060` centralizes one-to-four offset captured-screen quad passes and is directly called by five scoped functions.

`fn_801ADAB4` (1,336 bytes), reached by mode wrappers for slots 15/16, combines PRNG jitter, pulse/corner parameters and four diagonal records at `+0x2B1A4`. It selects IDs `0x8130..0x8139` from table `0x8020DF0C` and calls the inspected game entity allocator `fn_800C5228` at `0x801ADC64`. `fn_801ADFEC` (860 bytes) renders the corresponding captures, records and corner tint parameters; the wrapper's mode changes capture format 1/4. The generic update's second argument is not visibly read, even though wrappers pass 0/1. No original visual effect name is established from these numeric IDs.

`fn_801AE3D8` advances four float phases, wraps each above 1 back to 0, adds a difference of context floats `+0x1AD4` and `+0x1ABC` divided by 1000/1500 to two offsets, and clamps a short timer to 180. Constants `0x8020DF40..0x8020DF5C` are exactly 0.002, 0.0001, 0.001, 0.0002, 1, 0, 1000, 1500 in float form. The 312-byte probe matches this complete behavior. Its draw partner `fn_801AE510` scans context records with `0xA88` stride, requires active flag/type 48, obtains a resource and draws two texture-matrix passes. Calling the context-float difference camera-relative scrolling is a reasonable hypothesis; the offsets and arithmetic are the direct observation.

## Observations: entity-layout remainder and neighboring boundary

At `0x801AF590`, the screen-table sequence stops. `fn_801AF590` is a four-byte empty hook, called at `0x801954F0` immediately after `fn_801AF594` at `0x801954EC`. Neither is a screen callback. The 3,352-byte `fn_801AF594` takes a selector, builds two local three-component vectors and copies resource/parameter initializers to the stack, optionally requests audio ID `0x8E` at `0x801AF934`, then spawns and arranges game entities using `fn_800C5228(resource,0x21,position,3)` and the two following actor helpers.

Three seven-entry signed resource tables at `0x8020DFD8`, `0x8020DFF4`, `0x8020E010` contain IDs in ranges `0x92..0xEF`; negative `0x80000000` entries are skipped. Six float arrays at `0x8020E02C`, `0x8020E04C`, `0x8020E06C`, `0x8020E08C`, `0x8020E0AC`, `0x8020E0CC` each copy **eight** words, with values 64,96,128,192,255. The first seven positions align with resource selectors 0..6; an extra 255 entry does not establish another valid resource case. [Decoded tables](artifacts/entity-layout-tables.json) save exact bytes and these limits. Floats are passed to `func_801B02AC`, which null-checks the actor and writes fields `+0xA8/+0xAC/+0xB0`. Tint/color interpretation is a hypothesis from the value range and three-component setter, not an established field name. Position constants at `0x8020E0EC..0x8020E134`, flag variants, and additional explicit resource IDs arrange the entities.

Nine direct sites call `fn_801AF594`, all in existing `unknown/game_or_lib_1_2_2`: `0x801934C8`, `0x801949A0`, `0x801951E0`, `0x801954EC`, `0x801963D0`, `0x80198560`, `0x80199398`, `0x8019A1A4`, `0x8019A3AC`. Their saved full bodies and [call windows](artifacts/external-caller-windows.json) show state-machine entry branches, actors, context flags, sound requests and selector values (including 0,1,4,5,6). Scripted actor/stage presentation integration is supported; precise scene or asset identity is unresolved. This explains the reconstructed `scripted_entity_layout` label without claiming an original source file or particular scene.

The transitive entity allocator supplies additional game provenance: `fn_800C5228` allocates from game pools, loads the resource, writes position `+0x40/+0x44/+0x48`, mode/type/resource fields, and installs `fn_800C37E0` as a callback. On allocation failure, `0x800C52CC/0x800C52D4` reference `0x80200890`, **`NO PULL ESP ==> ID[%x] ANM[%x]\n`**, passed to `debug_printf` at `0x800C52E0`. This is evidence about a game entity callee, not a filename or original identity for this region.

The requested end `0x801B02AC` is the current `runtime/msl` start, but the immediately following `func_801B02AC` (24 bytes) is the actor three-float setter just described. `func_801B02C4` (116 bytes) null-checks an actor and sets actor fields, including `+0x230/+0x234` from positions `+0x40/+0x44` and flag `0x40000`. Numerous calls in `fn_801AF594` target them, including `0x801B01F0/0x801B0204` and the final `0x801B0280`. Thus the entity-helper responsibility continues across this **coarse existing boundary**. This report does not expand scope or move any runtime-owned functions; the first genuine runtime boundary requires separate research.

**Language hypothesis and disposition:** ordinary game C and ProDG are plausible for the remainder: the large function shares direct entity/audio services and similar register-save, initializer-copy and scalar arithmetic patterns. No C++/SDK/middleware identity is observed. However, the only other in-segment function is empty and cannot supply compiler evidence. No qualifying exact match of the large function exists. Keep `factory_ready: false`; borrowing a screen-family probe or matching an out-of-scope setter would not satisfy this segment's admission requirement.

## Strings and retained data ownership

Existing `unknown/game_or_lib_2_1` owns `.rodata [0x8020DD8C,0x8020E4A0)`, far broader than the relevant screen constants and entity tables. [String census and traces](artifacts/string-census.json) find 16 printable runs and **no direct scoped string reference**. [Existing-rodata xrefs](artifacts/existing-rodata-xrefs.json) trace later consumers; selected examples:

| Data | Actual referencing code | Implication / limit |
|---|---|---|
| `0x8020E174`, `-Inf` | `func_801B8DBC`, loads at `0x801B8E70/74` | Later runtime formatting dependency |
| `0x8020E208`, `bug in vfprintf: bad base`, plus digits/null at `0x8020E1B8/E1EC/E1F4` | `func_801B9444`, diagnostic loads `0x801BA308/30C` | Formatting responsibility outside scope; not a screen source-path clue |
| Duplicate diagnostic `0x8020E298` and related strings | `func_801BA95C`, loads `0x801BB6D8/6DC` | Second later formatter; no scope provenance |
| Locale names `0x8020E30C/E314/E31C` | `func_801BBC80` at `0x801BBCE4/E8`, `0x801BBD44/48`, `0x801BBD9C/DA0` | Later locale code, not scoped game callbacks |
| `0x8020E360`, `hvqm4dec 1.5    ` | No direct symbol reference or exact initialized pointer found | Banner adjacency alone does not identify any scoped function as HVQM |

Other data in this owner are referenced by later runtime and SDK functions, including `0x8020E328` from `fn_801C8DA8`, `0x8020E350` from `fn_801CF298`, and `0x8020E374` / `0x8020E38D` from `fn_801F32F8` / `fn_801F673C`. Saved bodies used for these xrefs also pass the original-byte check. Some locale runs have no direct reference in the static scan. No source path was recovered from the region.

Data ownership hypotheses only: `[0x8020DD8C,0x8020DFD8)` contains screen-family literals and the ten-ID overlay table; `[0x8020DFD8,0x8020E138)` contains the entity-layout tables/position constants; later bytes serve several other families. These are research anchors, not proposed data cuts. The global state, callback tables and periodic lookup are shared with earlier screen code. All original `.rodata`, `.data`, small data and BSS owners remain unchanged in the application plan.

## Language/compiler proof and factory preparation

The compiler pin was read, not inferred from the unit name. The three probes are standalone `.c` / `.h` files written directly under `scratch/unknown/game_or_lib_2_1/` because this unit lacks a source scaffold. They contain ordinary C structures, calls and integer/float logic; no injected assembly, precompiled instructions, compiler flag changes, comparison masks or oracle edits. Reproduction commands:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_2_1 fn_801AA000
python3 tools/decomp_function.py try unknown/game_or_lib_2_1 fn_801AC350
python3 tools/decomp_function.py try unknown/game_or_lib_2_1 fn_801AE3D8
```

The scratch `try` tool applied supported relocations and original literal resolution, then compared the complete linked instruction bytes. [Combined receipts](artifacts/compiler-probes.json) retain source/header/notes, tool/config/symbol/object-input hashes, sizes and zero mismatched bytes. [Probe verification](artifacts/probe-validation.json) additionally proves `expected.bin == actual.bin == original DOL`, current scratch and durable sources equal successful experiment snapshots, and all recorded input hashes remain unchanged. Durable C/header/notes/receipts are in [probes](probes/); experiment binaries stay in scratch.

| Probe / role | Bytes | Exact experiment | Original = compiled/relocated SHA256 |
|---|---:|---|---|
| [fn_801AA000](probes/fn_801AA000/result.json), capture composition primary | 208 | `043fb772b6054079882c51d1762f2f7c` | `6ce8911e420b3a85bd2e1200244eb513467b8eb9819142a1528f478dca738e5f` |
| [fn_801AC350](probes/fn_801AC350/result.json), effect-tail primary | 236 | `1a06ed4aa2a54fdea12c6290d411b0a9` | `6942b86385c3ef45779e5395b0fd767206d554fccc0f9d30c10ff4a6a88061da` |
| [fn_801AE3D8](probes/fn_801AE3D8/result.json), effect-tail float corroboration | 312 | `376644a990a24213bd8f3c402fc4654f` | `9cd25504a7a5d802747365e6e750510d878df000203ebd7f7dd7845795d8307c` |

The capture probe exercises two staged compositor/quad calls and differing argument/color setups. The integer probe covers indexed active/previous masks, signed-short state, PRNG output, toggle and conditional updates. The float probe independently covers four additions/wraps, context-float differences/divisions and timer clamping. All exceed 32 bytes and go beyond empty/setter behavior. The five 36-byte wrappers and four-byte hook were not used as admission probes. Two failed same-size source-order attempts for `fn_801AC350` remain in scratch before the successful experiment; only the exact receipt is cited as proof.

[Language structure](artifacts/language-structure.json) records callback roles, float-operation counts, indirect calls and quantized instructions for every function. Large C-proposed bodies use explicit game state, record loops, masks, direct helper calls and scalar/FIFO operations compatible with the probes. They expose no identified class/vtable, RTTI, destructor or exception-handling structure. This combination supports medium-confidence C admission; three exact functions do not establish the historical compiler/language of every instruction or remove the need for per-function exact matching. Calling mixed-toolchain SDK/runtime dependencies remains supported through external declarations, not by compiling those dependencies with ProDG.

## Boundaries and alternatives

| Boundary | Evidence on both sides | Decision and limits |
|---|---|---|
| `0x801AA000`, requested start | Left `fn_801A9F80` is draw3 slot 2; right starts slots 3/4 with the same capture/compositor helpers. | Scope limit in an existing screen family. Do not rename/reuse the already scaffolded `game/screen_effects_front` or infer an original file opener. |
| `0x801AA158` | Left `fn_801AA0D0` ends its ordinary capture/quad callback; right begins grid simulation plus GQR/quantized cast. | Support boundary. Exact prefix evidence does not establish a supported implementation of the quantized updater. |
| `0x801AA610` | Left updater returns at `0x801AA60C`; right is the slot-5 draw callback with the same field but ordinary calls. | Resume supported C at the next complete function. Shared state/table links intentionally cross the split. |
| `0x801AF590` | Left `fn_801AF4E4` finishes slot-22 field composition; right is the empty hook followed by entity layout used by nine state-handler callers. | Responsibility change away from screen-table callbacks; keep hook with the entity routine because their external caller invokes them together. |
| `0x801B02AC`, requested end | Left large entity routine ends at `0x801B02A8`; right and next helper write the same game actor fields used by its calls. | Scope limit, not established runtime boundary. Research the neighboring owner separately. |

One whole screen segment would be semantically coherent but would hide unresolved quantized source support. The two ready portions plus one complete-function island preserve that coherence in the report while respecting admission limits. Finer splits by radial, streak, mesh, overlay and scrolling effect would overstate original source organization; their shared state, helper calls and reused table entries favor the coarse tail. Folding the entity routine into the ready screen tail would confuse distinct callers/data and borrow an out-of-segment compiler proof. Keeping the empty hook as an independent portion would add a speculative boundary without useful evidence.

## Function map and useful reconstructed labels

The map covers every function. Labels are research descriptions, not requested canonical renames. `U`, `D1`, `D2`, `D3` are the decoded pass roles; numbers are callback slots. Direct helpers retain their shared callers. Each original body is saved under `artifacts/<symbol>.txt`.

<!-- FUNCTION_MAP -->

| Symbol and original body | Inclusive start–exclusive end | Bytes | Roles | Reconstructed label and observed responsibility |
|---|---|---:|---|---|
| [fn_801AA000](artifacts/fn_801AA000.txt) | `0x801AA000`–`0x801AA0D0` | 208 | D3:3 | `screen_capture_offset_filter`: Format-1 capture; background and two offset compositor/quad passes; exact 208-byte probe. |
| [fn_801AA0D0](artifacts/fn_801AA0D0.txt) | `0x801AA0D0`–`0x801AA158` | 136 | D3:4 | `screen_capture_single_filter`: Format-4 capture and full-screen composition using the same state/helpers. |
| [fn_801AA158](artifacts/fn_801AA158.txt) | `0x801AA158`–`0x801AA610` | 1,208 | U:5 | `screen_ripple_grid_update`: 64x64 ping-pong float sweep and tiled two-channel output; GQR2..5 / psq_st cast unresolved. |
| [fn_801AA610](artifacts/fn_801AA610.txt) | `0x801AA610`–`0x801AA6A4` | 148 | D3:5 | `screen_ripple_field_draw`: Draw partner consumes 64x64 field at +0x21A0 through capture/composition. |
| [fn_801AA6A4](artifacts/fn_801AA6A4.txt) | `0x801AA6A4`–`0x801AABAC` | 1,288 | U:7, U:23 | `screen_projected_record_update`: Projected emitter; PRNG/angle/matrix and fade updates for 0x4C record pools. |
| [fn_801AABAC](artifacts/fn_801AABAC.txt) | `0x801AABAC`–`0x801AB364` | 1,976 | D1:7, D3:21 | `screen_projected_record_draw`: Primary +0x181A4 pool; six-vertex transformed strips plus captured-screen overlays. |
| [fn_801AB364](artifacts/fn_801AB364.txt) | `0x801AB364`–`0x801AB704` | 928 | D2:7, D3:23 | `screen_secondary_record_draw`: Secondary +0x395A4 pool; transformed four-vertex strips. |
| [fn_801AB704](artifacts/fn_801AB704.txt) | `0x801AB704`–`0x801ABBA4` | 1,184 | U:8, U:25 | `screen_horizontal_record_update`: Three pools +0x1CDA4/+0x219A4/+0x265A4; motion/PRNG respawn and mode counters. |
| [fn_801ABBA4](artifacts/fn_801ABBA4.txt) | `0x801ABBA4`–`0x801ABF58` | 948 | D1:8, D3:24 | `screen_horizontal_streak_draw`: Primary horizontal six-vertex streaks and mode-sensitive full-screen overlay. |
| [fn_801ABF58](artifacts/fn_801ABF58.txt) | `0x801ABF58`–`0x801AC350` | 1,016 | D2:8, D3:25 | `screen_horizontal_layers_draw`: Secondary/tertiary record pools emit four-vertex strips. |
| [fn_801AC350](artifacts/fn_801AC350.txt) | `0x801AC350`–`0x801AC43C` | 236 | U:9 | `screen_mesh_phase_update`: Effect-edge reset, PRNG/timer/toggle and short phase increments; exact 236-byte probe. |
| [fn_801AC43C](artifacts/fn_801AC43C.txt) | `0x801AC43C`–`0x801AC8E0` | 1,188 | D1:9 | `screen_periodic_mesh_draw`: 10x10 screen mesh, periodic lookup 0x8024A5DC, clamped screen edges, offset-capture helper. |
| [fn_801AC8E0](artifacts/fn_801AC8E0.txt) | `0x801AC8E0`–`0x801ACA14` | 308 | D3:10 | `screen_matrix_filter_draw`: Texture matrix composed from scale/translation/rotation; full-screen capture passes. |
| [fn_801ACA14](artifacts/fn_801ACA14.txt) | `0x801ACA14`–`0x801AD03C` | 1,576 | D3:11 | `screen_timed_wedge_draw`: Timed rotated 36-wedge overlay and offset capture passes; requested bit cleared at expiry. |
| [fn_801AD03C](artifacts/fn_801AD03C.txt) | `0x801AD03C`–`0x801AD060` | 36 | D3:12 | `screen_four_offset_draw`: 36-byte wrapper calls shared offset composition with count 4; not a compiler probe. |
| [fn_801AD060](artifacts/fn_801AD060.txt) | `0x801AD060`–`0x801AD170` | 272 | direct helper / caller | `screen_offset_capture_compose`: Direct helper for one-to-four offset captured-screen quad passes; five scoped call sites. |
| [fn_801AD170](artifacts/fn_801AD170.txt) | `0x801AD170`–`0x801AD494` | 804 | D3:13 | `screen_angular_field_draw`: 16x16 angle-driven two-channel field at +0x41A0 and captured-screen composition. |
| [fn_801AD494](artifacts/fn_801AD494.txt) | `0x801AD494`–`0x801AD708` | 628 | D3:17 | `screen_timed_row_jitter_draw`: 60-frame timer, PRNG row offsets and line submissions; expiry clears requested bit. |
| [fn_801AD708](artifacts/fn_801AD708.txt) | `0x801AD708`–`0x801ADA18` | 784 | D3:18 | `screen_timed_band_draw`: 20-frame timer, seven short phase values and periodic-lookup horizontal bands. |
| [fn_801ADA18](artifacts/fn_801ADA18.txt) | `0x801ADA18`–`0x801ADAB4` | 156 | D1:14 | `screen_history_gate_draw`: 60-frame short cycle, capture flag +0xCE and history-texture quad. |
| [fn_801ADAB4](artifacts/fn_801ADAB4.txt) | `0x801ADAB4`–`0x801ADFEC` | 1,336 | direct helper / caller | `screen_overlay_state_update`: Direct shared update: PRNG jitter, IDs 0x8130..39, four diagonal records and pulse/corner fields. |
| [fn_801ADFEC](artifacts/fn_801ADFEC.txt) | `0x801ADFEC`–`0x801AE348` | 860 | direct helper / caller | `screen_overlay_capture_draw`: Direct shared draw: mode selects capture format, diagonal records and corner parameters. |
| [fn_801AE348](artifacts/fn_801AE348.txt) | `0x801AE348`–`0x801AE36C` | 36 | U:15 | `screen_overlay_mode0_update`: 36-byte wrapper supplies shared updater mode 0. |
| [fn_801AE36C](artifacts/fn_801AE36C.txt) | `0x801AE36C`–`0x801AE390` | 36 | D3:15 | `screen_overlay_mode0_draw`: 36-byte wrapper supplies shared drawer mode 0. |
| [fn_801AE390](artifacts/fn_801AE390.txt) | `0x801AE390`–`0x801AE3B4` | 36 | U:16 | `screen_overlay_mode1_update`: 36-byte wrapper supplies shared updater mode 1. |
| [fn_801AE3B4](artifacts/fn_801AE3B4.txt) | `0x801AE3B4`–`0x801AE3D8` | 36 | D3:16 | `screen_overlay_mode1_draw`: 36-byte wrapper supplies shared drawer mode 1. |
| [fn_801AE3D8](artifacts/fn_801AE3D8.txt) | `0x801AE3D8`–`0x801AE510` | 312 | U:19 | `screen_scroll_phase_update`: Four wrapped float phases, context-float delta/divisions and timer clamp; exact 312-byte probe. |
| [fn_801AE510](artifacts/fn_801AE510.txt) | `0x801AE510`–`0x801AE72C` | 540 | D3:19 | `screen_scroll_layers_draw`: Active type-48 context records with 0xA88 stride; two texture-matrix passes. |
| [fn_801AE72C](artifacts/fn_801AE72C.txt) | `0x801AE72C`–`0x801AF0F8` | 2,508 | D1:20 | `screen_timed_projected_records_draw`: Timed 60-record +0x2FDA4 pool; angle/matrix/color initialization and two strips per record. |
| [fn_801AF0F8](artifacts/fn_801AF0F8.txt) | `0x801AF0F8`–`0x801AF274` | 380 | D1:6 | `screen_phase_capture_draw`: Captured screen with global phase 0x80337878 and texture-matrix composition. |
| [fn_801AF274](artifacts/fn_801AF274.txt) | `0x801AF274`–`0x801AF4E4` | 624 | U:22 | `screen_two_phase_field_update`: 16x16 two-channel field +0xA1A0, two short angles with differing increments and trig conversion. |
| [fn_801AF4E4](artifacts/fn_801AF4E4.txt) | `0x801AF4E4`–`0x801AF590` | 172 | D3:22 | `screen_two_phase_field_draw`: Field composition, state-derived packed color and shared three-offset capture helper. |
| [fn_801AF590](artifacts/fn_801AF590.txt) | `0x801AF590`–`0x801AF594` | 4 | direct helper / caller | `scripted_entity_layout_hook`: Four-byte empty hook; external caller invokes it next to the following layout routine. |
| [fn_801AF594](artifacts/fn_801AF594.txt) | `0x801AF594`–`0x801B02AC` | 3,352 | direct helper / caller | `scripted_entity_layout_setup`: Selector-indexed resource/position/actor-parameter arrays, audio request and game entity spawns. |

<!-- END_FUNCTION_MAP -->

## Specific next steps and admission limits

For `game/screen_capture_effects_tail`, independent review should recompile the 208-byte probe and confirm the second callback's compatible call/state structure. Approved factory workers need capture-state field `+0x4C` and the external screen-helper prototypes; the saved probe header supplies a minimal measured starting point. Preserve the index argument even when unused. Original visual filter names remain optional research, not an admission blocker.

For `unknown/screen_ripple_fastcast`, establish the provenance and supported source form of the **in-function** GQR initialization and `psq_st` fast cast under the fixed lane. A future explicit intrinsic/inline-support investigation must prove these instructions and their scheduling exactly, then produce a qualifying exact full-function scratch receipt. A scalar cast substitution is not evidence for this hardware conversion. The excluded function stays callable assembly meanwhile; no compiler change is proposed.

For `game/screen_effects_tail`, independent review should recompile both the 236-byte primary and 312-byte corroborating probes and inspect the saved large record/render bodies. Factory work should reconstruct the shared screen structure conservatively from measured offsets, preserving signed-short fields, `0x4C` record stride, volatile FIFO writes and external math/GX ABI. The padded probe structures establish only their referenced fields; they are not complete shared headers. Every replacement still needs its own exact comparison. No new compiler/profile assignment for dependencies is implied.

For `unknown/scripted_entity_layout`, recover the selector-to-resource/position/three-component-parameter cases of `fn_801AF594`, trace resource IDs to actual asset meanings, and match that nontrivial function in standalone scratch. The empty hook is not eligible compiler evidence, and neighboring setters outside the requested scope cannot serve as this segment's probe. Separately identify how far its helpers extend into the current runtime owner; do not alter that boundary in this application.

Validation completed in this session: exact text coverage and function extents, unused safe unit names, text-only fragment agreement, original instruction checks and three pinned scratch exact matches with unchanged recorded inputs. Full native DOL build/comparison and queue preparation were deliberately not performed in this research workspace; those remain the harness's application gate after independent review. The decision is a completed, defensible admission plan with explicit unsupported remainders.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 31,
  "new_units": [
    "game/screen_capture_effects_tail",
    "game/screen_effects_tail"
  ],
  "unprepared_functions": 3,
  "report": "research/regions/unknown_game_or_lib_2_1-d3b90561/report.md",
  "usage": {
    "input_tokens": 4300588,
    "cached_input_tokens": 3932544,
    "cache_write_input_tokens": 0,
    "output_tokens": 45490,
    "reasoning_output_tokens": 12958
  }
}
