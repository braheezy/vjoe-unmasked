# Three small, identified game-support regions

Status: applied. Native baseline and renamed full DOL comparisons passed; all five function bodies remain byte-identical.

## Decision

These five functions have identifiable game responsibilities. Their earlier
`unknown/` names conflated known responsibility with missing C/inline-assembly
matching support. Move the three text owners into `game/`, retaining their
complete original assembly and existing function symbols. Names describe observed
behavior; none claims a recovered original source filename.

| Previous owner | New owner | Text interval (end exclusive) | Functions | Bytes |
|---|---|---|---:|---:|
| `unknown/quantized_vertex_transform` | `game/quantized_vertex_transform` | `801A5588–801A55DC` | 2 | 84 |
| `unknown/screen_ripple_fastcast` | `game/screen_ripple_fastcast` | `801AA158–801AA610` | 1 | 1,208 |
| `unknown/scripted_entity_layout` | `game/scripted_entity_layout` | `801AF590–801B02AC` | 2 | 3,356 |

All boundaries remain unchanged. No data ownership, compiler profile, symbol,
replacement, or C scaffold changes are necessary. These units remain outside
ordinary C dispatch until their matching prerequisites are met. Discovery is
separate from source coverage: this adds **zero decompiled functions**.

## Evidence and classification

### Model rendering: quantized vertex transform

`fn_801A5588` (8 bytes) writes GQR6 from r3. `fn_801A5590` (76 bytes)
loads twelve floating-point matrix elements, loads a quantized three-component
vector through GQR6, performs paired-single multiply-adds, then quantizes the
three output components through GQR6. Its caller `fn_801A6B70`, in
`game/actor_model_render`, selects position and normal quantization and invokes
this pair at `801A6C80/801A6CC0` and `801A6CEC/801A6D2C` (see [fresh xrefs](xrefs.json)).
The quantization-dependent arithmetic belongs with model-rendering support.

Confidence: high for behavior and game usage; original implementation provenance
(handwritten game helper versus adapted library assembly) is unresolved. Keep a
separate named support unit because folding it into an existing C lane would
hide its unsupported paired-single source requirements. No SDK identity or
compiler change follows merely from these instructions.

Primary prior investigation: [model setup/render report](../unknown_game_or_lib_2_0-2e78ecab/report.md),
including the complete function map and the caller's packed position/normal ABI.
Fresh inspection covers both complete leaf bodies and their original DOL bytes.

### Screen effects: ripple fast-cast updater

`fn_801AA158` is the update callback at `8024AB30`, slot 5 of the table
at `8024AB1C`. It injects an amplitude into a 64-wide float field, alternates
working grids, sums cardinal neighbors, and damps the result. It programs
GQR2–GQR5 at `801AA498/801AA4A4/801AA4B0/801AA4BC`, then uses
`psq_st` at `801AA590` to convert a float to the byte channels of a tiled
screen-distortion texture. `fn_801AA610`, the corresponding draw callback in
`game/screen_effects_tail`, consumes that field. This is game screen-effect
logic, not an unidentified library function.

Confidence: high for responsibility and family; the exact supported source form
of the in-function hardware conversion is unresolved. Preserve the whole
function and its boundary rather than splitting across quantized instructions.

Primary prior investigation: [screen/effects report](../unknown_game_or_lib_2_1-d3b90561/report.md),
callback tables, shared-state offsets and original instruction validation.

### Scripted stage presentation: entity layout

`fn_801AF590` is a four-byte empty hook. `fn_801AF594` (3,352 bytes)
uses selector-indexed resource and vector tables, requests audio, spawns game
entities through `fn_800C5228`, and sets their placement and parameters. Nine
call sites in `game/stage_scene_events_116_11c` invoke it from scene state
machines, including `801934C8`, `801949A0`, `801954EC` and `8019A3AC`.
The empty hook is called directly after the layout routine at `801954F0`.
Neither function occurs in the screen-effect callback tables. Keep this a
separate game unit rather than merging it with neighboring screen effects or MSL.

Confidence: high for game/scene ownership, medium for the coarse descriptive name;
precise resource meanings and original file identity are not recovered. Scalar
C/ProDG is plausible but still lacks a nontrivial exact compiler probe. The
empty hook alone cannot establish the compiler for the 3,352-byte routine.

Two following helpers (`func_801B02AC`, `func_801B02C4`) currently owned by
`runtime/msl` operate on these same game actors. That coarse runtime boundary
needs its own investigation; this three-region naming pass does not silently
move more functions or claim that all neighboring code is MSL.

Primary prior investigation: [entity layout section](../unknown_game_or_lib_2_1-d3b90561/report.md),
with resource tables, complete caller windows and allocator diagnostic provenance.

## Application

`apply.py` applies only these three unit-header renames under the existing
coordinator/source locks. A region-ready marker lets the running factory finish
its current work and yield at its ordinary idle promotion boundary. No active
worker is stopped. Application refuses unexpected source scaffolds or task history,
uses the existing region rollback journal, and requires the native baseline and
renamed full DOL comparison. `validation.json` records the five original-byte
hashes, unchanged compiler/symbol/manifest hashes and final DOL checksum.

Shared anonymous data containers are unchanged. Historical reports retain their
original unit names so earlier receipts and links remain interpretable.
