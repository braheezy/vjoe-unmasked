# Identification: `unknown/game_systems_2`

Research session: 2026-10-07 PDT / 2026-10-08 UTC.

## Decision

This container combines a general entity lookup helper, the upgrade shop UI,
and the beginning of the game's audio AUX effect controller. Give these three
responsibilities separate names. These are reconstructed labels, not recovered
original filenames.

| Proposed unit | `.text` start inclusive | `.text` end exclusive | Functions | Bytes | Responsibility / confidence |
| --- | --- | --- | ---: | ---: | --- |
| `game/entity_lookup` | `0x8011C894` | `0x8011C8E8` | 1 | `0x54` | Find an active entity by ID; high behavior confidence, uncertain original file ownership |
| `game/upgrade_shop` | `0x8011C8E8` | `0x8011FD08` | 17 | `0x3420` | Catalog, selection, purchase confirmation, upgrade effects, currency and count display; high responsibility confidence |
| `audio/aux_effects_front` | `0x8011FD08` | `0x8012005C` | 4 | `0x354` | Initialize and change effects on AUX A/B; high responsibility confidence, deliberately partial audio unit |

The 22 functions occupy exactly `0x37C8` bytes. Every proposed boundary is an
actual function start, and the three ranges cover the original text scope
without gaps or overlaps. The concrete replacement stanza is
[game_systems_2.splits.txt](game_systems_2.splits.txt).

**Status: game sections applied; audio division remains proposed.**

On 2026-10-09 PDT, `game/entity_lookup` (1 function) and
`game/upgrade_shop` (17 functions) were applied to the canonical splits and
scaffolded under `src/game/` and `asm/nonmatchings/game/`. The 18 functions
were admitted to the factory queue using the pinned ProDG 3.9.3 `-O3` game C
baseline. This is a working compiler hypothesis, not new proof of the original
compiler. No functions were promoted to matched C by this operation.

The four audio functions and their `.rodata` remain in the unscaffolded
`unknown/game_systems_2` remainder pending complete audio boundaries and
compiler classification. The full native DOL comparison passed both before
and after applying the game split. Existing replacements and task histories
were preserved; the former unknown container had no source or task history
to migrate. Application waited for the running batch's coordinator lock.

The guarded application script is
[apply_game_units.py](game_systems_2/artifacts/apply_game_units.py).
Its local result receipt is `build/GVJE08/harness/game-units-promotion.json`.

## Inputs and method

- Original `out/P-GVJE/sys/main.dol`, SHA1
  `d146bb1d3ee33a3350a5c22117f64b65cd19296d`, read and checked in the VM.
- Current `config/GVJE08/splits.txt`, `symbols.txt`, and `research.md`.
- Existing split assembly and objects for `unknown/game_systems_2` and its
  neighbors, read without regenerating the split.
- All generated text functions were scanned for direct calls, symbolic
  relocatable references, and shared globals. Original DOL data sections were
  also scanned for aligned pointers to the 22 function entry points.
- All 22 functions received a disposition. The three large handlers and the
  catalog/scroll helpers were inspected for control flow, inputs, writes, and
  callees; functions immediately before/after proposed boundaries were inspected.
- Ghidra discovery returned no running instances, so no Ghidra-derived names or
  decompiler output were used.

The symbolic scan records assembly reference sites, including both halves of
address construction. It is not an exhaustive dynamic call graph: computed
addresses, indirect calls, and runtime-built tables need separate inspection.
The two shop callback tables and audio string pointer tables were decoded from
the original DOL to address that limitation for this decision.

Artifacts:

- [Complete function inventory](game_systems_2/artifacts/functions.csv)
- [Instructions, calls, references, and neighbor inventory](game_systems_2/artifacts/inventory.json)
- [Original region assembly](game_systems_2/artifacts/region.s)
- [Relevant callee and boundary assembly](game_systems_2/artifacts/related.s)
- [Original table bytes](game_systems_2/artifacts/tables.json)
- [Static function pointer uses](game_systems_2/artifacts/function-pointer-xrefs.json)
- [Reproducible assembly/DOL analysis](game_systems_2/artifacts/analyze.py)

Run the analysis in `/work` with
`python3 research/regions/game_systems_2/artifacts/analyze.py`. It reads the
existing build inputs and writes only these research artifacts.

The large `inventory.json`, assembly dumps, and compiler byte outputs are local
generated evidence ignored by Git. Regenerate them with the analysis and compiler
probe scripts when inspecting the report. Reports, split proposals, scripts,
probe C sources, and compact findings/provenance remain suitable to commit.

## 1. Entity lookup helper

`fn_8011C894` loads the context pointer at `0x803381B0`. It takes an entity
array from context offset `0x0C` and a count from `0x40`, scans records of
stride `0x7C8`, requires `(flags_at_0x8C & 3) == 3`, and compares the
halfword at `0x7B8` to the requested ID. It returns the matching record or NULL.
The source-shaped interpretation is saved in
[entity_lookup_probe.c](game_systems_2/artifacts/entity_lookup_probe.c).

There are 26 distinct direct caller functions, spread across gameplay and
large scene handlers. Examples are call sites `0x80074F98` in `fn_80074E68`,
`0x80114F2C` in `fn_80114B88`, and `0x8013C718` in `fn_8013C228`. This broad
use supports a general lookup helper, rather than a shop-specific operation.

Immediately preceding `fn_8011C75C` (`0x8011C75C..0x8011C894`) updates entity
flags and fields using gameplay state, including global inputs at context
offsets `0xA8C`, `0xA9C`, and `0x1DF8`. It contains no shop catalog or AUX
effect references. The lookup could ultimately belong with that earlier
entity service region. The one-function unit is an explicit disposition of
the current scope's small leftover, not a claim that its original source file
contained one function.

## 2. Upgrade shop

### Entry points and lifecycle

`fn_8011C8E8` uses byte `0x90` of its object to dispatch through the table at
`0x8023B7EC`. The actual table words are:

1. `0x8011C920`: initialize catalog and UI.
2. `0x8011D2D8`: dispatch the active shop state, then update currency display.
3. `0x8011D328`: exit transition / cleanup.

The second table, at `0x8023B7F8`, contains `0x8011D378`, `0x8011D850`, and
the empty `0x8011E478` callback. `fn_8011D2D8` indexes it with byte `0x91`.
The shop's public entry point itself appears as a static pointer at
`0x80249A20`. The lack of direct `bl` callers for these dispatch targets does
not make them unused code.

### Catalog, controller input, and purchases

`fn_8011C920` initializes 16 runtime records of stride `0x10` at `0x802D93B8`
(`0x8011C960..0x8011C984`). It then copies 13 rows of six halfwords from
`0x80204EC8`, advancing the input by `0x0C` and the runtime record by `0x10`
(`0x8011C9A4..0x8011C9E4`). Additional source rows customize runtime slot 6
according to the gameplay byte at context offset `0xF0`. This is a compact
menu catalog backed by UI resource IDs, not a library data-processing routine.

The initializer changes catalog resource IDs according to existing upgrade
flags (`0xF4`), spawns many UI objects through `fn_800C5228`, initializes health
and count displays, and advances its lifecycle byte. The external spawn helper
stores resource IDs at object offsets `0x222/0x224` and display order at `0x226`;
its paired removal helper is `fn_8019CAC0`.

`fn_8011D378` reads controller state at `0x8026E940`, handles selection and
exit, and changes the visible catalog window. Examples include confirmation
at `0x8011D3F4`, eligibility evaluation at `0x8011D430`, and selection movement
around `0x8011D514` and `0x8011D710`.

`fn_8011D850` is a purchase/confirmation state machine. It spawns two choice
objects, changes the selected choice with controller input, invokes the price
helper at `0x8011DA18`, and applies the selected upgrade in the switch beginning
at `0x8011DDB8`. Cases increase stock counts, set gameplay upgrade flags,
increase a health-like capacity, or increase a two-digit extra-life-like count.
The exact marketing names of individual upgrades are not recovered.

`fn_8011FADC` makes the purchase interpretation decisive. It checks the current
currency at context offset `0xF8` against explicit prices and writes the charge
to `0x802C6280 + 0x28E8`. Fixed prices include 1000, 1500, 2000, 5000, 8000,
10000, 20000, and 30000. Two tier tables are directly referenced:

- At `0x8011FC70`, table `0x80204F88`: `3, 5, 10, 15, 20, 30, 50, 100, 150, 200`,
  scaled by 1000.
- At `0x8011FCB8`, table `0x80204F94`: `10, 30, 50, 100, 200`, scaled by 100.

`fn_8011F920` separately evaluates availability from existing flags and count
limits. `fn_8011F584` consumes the pending charge in chunks of up to 1000,
subtracts it from the current currency, and redraws up to six decimal digits.
Its digit loop divides by ten and uses resource IDs `0x7F + digit`
(`0x8011F714..0x8011F7C8`); display is capped at 999999. `fn_8011F7FC` redraws
a two-digit count, capped at 99, using the same decimal glyph convention.

### Cohesion and boundaries

The catalog, two callback tables, shared selection bytes `0xCC..0xCE`, and
shop display arrays `0x802D9380/0x802D939C` tie the 17 functions together.
There is no corresponding relationship between the entity lookup and these
shop-specific tables.

The currency display helper has one external direct caller at `0x801880CC`
in `fn_8018804C`, besides its shop callers. It is therefore reused outside the
shop. That is a reason to avoid claiming exact original file boundaries, not
enough evidence to split it into a separate HUD unit now.

Do not use the broadly shared globals `0x803381B0`, `0x802C6280`, or controller
state `0x8026E940` as standalone proof of unit ownership. The first appears in
1987 functions in this assembly scan. The decision rests on the private
catalog/callback relationships and the purchase control flow.

## 3. Audio AUX effects

`fn_8011FD08` zeros two `0x6A8`-byte records at `0x802D9664`, stores bus indices
0 and 1 in their halfwords at offset `0x02`, and initializes effect type at
offset `0x04`. Its direct caller is the sound initialization code at
`0x80122548` in `fn_801224C8`.

`fn_8011FD58` selects a record by `bus * 0x6A8`, replaces or updates its effect,
tracks flags/type/allocation size, and reports failure using the string
`SND EFX is not executed !! : %d` at `0x80205220` (loaded at
`0x8011FE10..0x8011FE18`, printed at `0x8011FE20`).

It prints bus and effect names through two original pointer tables:

- `0x80337830` points to `AUX A -> ` at `0x802051A8` and `AUX B -> ` at
  `0x802051B4`; table lookup at `0x8011FE68..0x8011FE78`.
- `0x8023B804` points to OFF, REV HI, REV STD, CHORUS, DELAY, REV DPL2, STOP,
  and ERROR strings in `0x802051C0..0x80205220`; lookup at
  `0x8011FE88..0x8011FE98`.

This traces the labels to actual code, rather than inferring ownership from
adjacent string storage. `fn_8011FED4` disables the bus callback and frees the
active effect. `fn_8011FF98` installs a buffer-clearing callback and transitions
to the STOP state. Neither shares the shop's catalog or menu state.

### SDK comparison and continuation past the old boundary

The called setters `fn_801D3F18` and `fn_801D3F24` each store the callback from
`r3` and context from `r4` in their own small-data globals, then return. Their
behavior agrees with `AXRegisterAuxACallback` and `AXRegisterAuxBCallback` in
the primary [dolsdk2001 AXAux implementation](https://github.com/doldecomp/dolsdk2001/blob/master/src/ax/AXAux.c)
and [AX header](https://github.com/doldecomp/dolsdk2001/blob/master/include/dolphin/ax.h).
This is a supported API identity inference. It does not establish the SDK's
exact release, or prove instruction equality to that older reference project.
Retrieval provenance is in [sdk-reference.json](game_systems_2/artifacts/sdk-reference.json).

The existing `0x8012005C` split falls **inside this same audio responsibility**:

| Function beyond this session's scope | Observed behavior |
| --- | --- |
| `fn_8012005C` | Effect-specific create/init and AUX callback registration; reverb, chorus, delay, DPL2 choices |
| `fn_801201AC` | Update parameters for an already active effect |
| `fn_8012024C` | Effect-specific shutdown/free |
| `fn_801202D4` | Clear three audio buffers, each `0x280` bytes; callback installed by `fn_8011FF98` |

`fn_8012032C` starts a sound request wrapper, and the following `fn_8012034C`
looks up sound request records and emits request-number diagnostics. A coherent
follow-up audio unit would extend `0x8011FD08..0x8012032C`, covering eight
functions, with the DPL2 diagnostic at `0x8020525C` also considered for data
ownership. This session's narrow fragment retains exact coverage of the
requested container and names it `aux_effects_front` to make that partial
boundary explicit. Applying the extended alternative requires also reviewing
and remapping the beginning of `redhot/snd_seq2`.

## Complete function disposition

Names below are descriptive research roles, not canonical symbol renames.

| Function | Size | Proposed unit | Observed role |
| --- | ---: | --- | --- |
| `fn_8011C894` | `0x54` | entity lookup | Scan active entity records by ID |
| `fn_8011C8E8` | `0x38` | upgrade shop | Lifecycle callback dispatcher |
| `fn_8011C920` | `0x9B8` | upgrade shop | Initialize catalog, UI, currency/count displays |
| `fn_8011D2D8` | `0x50` | upgrade shop | State dispatch and currency refresh |
| `fn_8011D328` | `0x50` | upgrade shop | Exit transition and object cleanup |
| `fn_8011D378` | `0x4D8` | upgrade shop | Selection/input/navigation state machine |
| `fn_8011D850` | `0xC28` | upgrade shop | Purchase confirmation and upgrade application |
| `fn_8011E478` | `0x4` | upgrade shop | Empty state callback |
| `fn_8011E47C` | `0x54C` | upgrade shop | Rebuild visible catalog window |
| `fn_8011E9C8` | `0x268` | upgrade shop | Animate catalog window advancing |
| `fn_8011EC30` | `0x2D8` | upgrade shop | Animate catalog window retreating |
| `fn_8011EF08` | `0x400` | upgrade shop | Refresh visible catalog after transition/purchase |
| `fn_8011F308` | `0xC4` | upgrade shop | Update selection/cursor display object |
| `fn_8011F3CC` | `0x1B8` | upgrade shop | Select item/status message resource |
| `fn_8011F584` | `0x278` | upgrade shop | Animate payment and redraw currency digits |
| `fn_8011F7FC` | `0x124` | upgrade shop | Redraw two-digit count |
| `fn_8011F920` | `0x1BC` | upgrade shop | Item eligibility / already-owned checks |
| `fn_8011FADC` | `0x22C` | upgrade shop | Price, affordability, and pending charge |
| `fn_8011FD08` | `0x50` | AUX effects front | Reset both effect state records |
| `fn_8011FD58` | `0x17C` | AUX effects front | Select/replace/update effect and diagnostics |
| `fn_8011FED4` | `0xC4` | AUX effects front | Disable callback and shut down current effect |
| `fn_8011FF98` | `0xC4` | AUX effects front | Install silence callback / STOP state |

## Data ownership

| Section / range | Proposed ownership | Evidence |
| --- | --- | --- |
| `.rodata 0x80204EC8..0x802051A8` | `game/upgrade_shop` | Catalog, tier tables, positions/animation constants; direct reference scan found no users outside this region |
| `.rodata 0x802051A8..0x8020525C` | `audio/aux_effects_front` | Actual AUX/effect string pointer tables and direct format-string references |
| `.data 0x8023B7EC..0x8023B804` | Leave in `main_data` in this narrow proposal | The two decoded shop callback tables are known, but carving the common data unit is a separate ownership edit |
| `.data 0x8023B804..0x8023B824` | Leave in `main_data` | Effect-name pointer table, decoded above |
| `.sdata 0x80337830..0x80337838` | Leave in `main_data` | AUX A/B label pointers |
| `.bss` at `0x802D9380`, `0x802D939C`, `0x802D93B8`, `0x802D9664` | Leave in `main_data` | Known shop arrays / AUX work records; exact neighboring object boundaries need a separate data pass |

The apparent ASCII `?333` at `0x802050E4` is a float's byte pattern used by
`lfs`, not a debug string. The artifact's printable-byte scan includes it, but
it was rejected as string evidence. No embedded source path was recovered in
this portion, so no proposed unit claims an original filename.

## Compiler and language evidence

Game C remains pinned to ProDG 3.9.3 with `-c -O3`. Eight-byte call frames,
`stmw/lmw` saves, and `r9/r11` address temporaries are compatible with the
already matched game C code. They are supporting
fingerprints, not a release identification.

The split assembly's `@sda21(r0)` operands are relocation placeholders, not
proof that the original code used `r0` as its data base. The linked bytes use
the ordinary SDA base register (for example, `r13` in the lookup's initial
load and in the two SDK callback setters).

Two isolated C probes used the actual pinned compiler and ordinary relocation
materialization, with no promotion:

| Function | Original bytes | Candidate bytes | Result |
| --- | ---: | ---: | --- |
| `fn_8011C894` | 84 | 80 | DIFF |
| `fn_8011FD08` | 80 | 92 | DIFF |

The candidates preserve useful inferred layouts, but neither establishes exact
compiler matching. Saved source, expected/actual bytes, and detailed outcomes
are in [compiler-probes.json](game_systems_2/artifacts/compiler-probes.json).
Reproduce in the VM with
`python3 research/regions/game_systems_2/artifacts/compiler_probe.py`.
These differences are not evidence to switch compiler versions. No original
C/C++ language or exact ProDG release is proved for the newly labeled units.

## Alternatives and next decisive work

- **One entity-control block:** rejected by the purchase data flow, menu
  callback tables, and unrelated AUX state. The earlier coarse label hid three
  responsibilities.
- **One shop/HUD unit split into many helpers:** deferred. The scroll, message,
  purchase, and digit helpers share private state and callback relationships;
  smaller source-file claims would be speculative.
- **Fold lookup into shop:** rejected. Its widespread callers and complete
  absence of shop private state support a general entity service. Reconsider
  merging it with a named preceding entity unit once that region is identified.
- **Treat all of `snd_seq2` as one original file:** unsupported for this boundary.
  The AUX control chain continues through the first four functions of that
  existing container. Inspect the broader sound region before applying the
  suggested eight-function audio extent.
- **Original upgrade names and currency branding:** recover resource IDs
  through the UI asset/catalog data. The current decision needs only the
  observed prices, upgrade flags, and purchase behavior.

For later application, take the factory coordinator lock after active work
finishes, preserve existing decompiled C and function history, replace only
the affected split ownership, scaffold the newly named game C portions without
overwriting source, and require the full native DOL comparison. The report and
split fragment are ready for that separate operation.
