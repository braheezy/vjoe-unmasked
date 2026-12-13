# Region identification and factory admission proposal

Propose two game C compatible text units covering **all 125 functions and 58,872 bytes** of `unknown/game_or_lib_0_1_2`. Five independently reconstructed ordinary C probes reproduce **980 original linked bytes** with unchanged **ProDG 3.9.3 `-c -O3`**. Both segments have qualifying representative probes and supporting inspection of larger handlers. Admission is proposed for independent review; splits and probes have **not been applied or promoted**.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Confidence | Disposition / primary probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/stage_event_05e_tail` | `0x80152B30` | `0x80153E44` | 3 | 4,884 | medium | `game_c`, factory ready; `fn_80153DAC`, exact 152 bytes |
| `game/stage_actor_environment_events` | `0x80153E44` | `0x80161128` | 122 | 53,988 | medium | `game_c`, factory ready; `fn_8015FDF4`, exact 272 bytes |

Names are **reconstructed responsibilities**, not recovered filenames. Event selectors and callback addresses are measured table contents. Scene names, actor character identities, original file boundaries and original source language remain unresolved. Confidence is medium because gameplay relationships and C-lane compatibility are supported, while source-file identity is not. No unexplained remainder is required after the complete function/table survey.

The structured decision is [proposal.json](proposal.json); [proposal.splits.txt](proposal.splits.txt) changes proposed `.text` ownership only. The [complete function map](function-map.md) gives every extent, responsibility, observation and original instruction evidence. [responsibility-map.json](artifacts/responsibility-map.json) adds precise call/data addresses for every row.

## Scope, inputs and provenance

The supplied scope is `.text [0x80152B30,0x80161128)`, size `0xE5F8`. Its numbered container is an ownership range, not evidence of an original compilation unit. All 125 symbol extents are contiguous. Every saved scoped instruction byte agrees with `out/P-GVJE/sys/main.dol`, SHA-1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. The related-body census checks 246 bodies in total: these 125 and 121 outside bodies traced as callers, services and neighbors. See [inventory.json](artifacts/inventory.json), [region.s](artifacts/region.s), [related.s](artifacts/related.s), [validation.json](artifacts/validation.json) and [related-byte-validation.json](artifacts/related-byte-validation.json).

Inputs were original split assembly under `build/GVJE08/asm/`, authoritative `config/GVJE08/` symbols/splits, and the original DOL. No Ghidra program was available. Anonymous labels were treated as addresses rather than identities. [analyze.py](analyze.py), [inspect.py](inspect.py), [skim.py](skim.py) and [map_functions.py](map_functions.py) preserve the local analysis. The raw initial `referenced-data.json` scanner can mistake float bytes for short ASCII; conclusions below use symbol extents and the corrected string inventory.

Read AGENTS.md, the identification skill, [research.md](../../../docs/research.md), the compiler configuration and the latest canonical journal through `python3 tools/decomp_journal.py show`. Relevant prior work was the [event-system report](../unknown_game_or_lib_1_2_1-62dccd43/report.md) and [audio report](../unknown_game_or_lib_0_0_0-0c784749/report.md). They helped locate common event/actor/audio services; their compiler claims were not transplanted into this region. Scoped layouts, tables and bytes were checked afresh. Journal guidance about caller-supplied unused arguments and cross-owner constants was relevant. No rare generally reusable journal addition was warranted.

## Observations: registration, records and callers

Callback registry **`0x802495CC`** contains 286 four-byte entries (`0x478` bytes). **52 entries point directly to scoped function starts**, for selectors **`0x5d`, `0x5f..0x90`, and `0x9e`**. Selector `0x5e` points to the outside parent at `0x80152800`. These are event selectors, not stage numbers or recovered source-file identifiers.

External dispatcher **`fn_80189D78`** reads pool/count at context `+0x20/+0x54`, checks record flags `+0x8c`, indexes the registry using word **`+0x200`**, and invokes the callback. Registry-load pairs are at **`0x80189DD0/0x80189DDC`** and **`0x80189DFC/0x80189E08`**; iteration advances by **`0x208`** at **`0x80189E18`**. Independently, **`fn_8019CF9C`** clears `0x208` bytes and sets byte `+0xcf` to `-1`. This is stronger evidence than pointer adjacency alone.

Scoped bodies repeatedly use record bytes `+0x90..+0x93`, short counters `+0x9c/+0x9e/+0x1a0`, floats beginning at `+0xa4`, and linked actor pointers beginning at `+0xd8`. Global tables are indexed by state: `fn_80153E44` uses **`0x80241CEC`**, `fn_80156024` invokes four callbacks at **`0x80241D08`**, and `fn_80156808` invokes five at **`0x80241D18`**. These selection rules identify static procedural dispatch, not an instance's virtual-method table.

Game context pointer **`0x803381B0`** and shared actor storage **`0x802C6280`** recur throughout. Actor iteration uses context `+4/+0x38`, stride **`0x1270`**; another pool uses context `+8/+0x3c`, stride **`0xa88`**. Neither is the `0x208` event record. The auto-inferred extent of label `0x802C6280` does not define a complete actor. Probe headers intentionally contain only measured fields or a required stride, not proposed common production types.

Direct-call/static-table closure from registry roots, together with the proved `0x5e` tail relationship, accounts for **all 125 functions**. [event-reachability.json](artifacts/event-reachability.json) records all internal edges and an empty unexplained list. [callers.json](artifacts/callers.json) has 52 direct sites into the scope, including seven external sites from three callers: **`fn_8015202C`** uses actor counter `fn_80154844`; **`fn_80152800`** uses `fn_80153DAC`; **`fn_80172C68`** uses emitters `fn_8015E410/fn_8015E5D8`. There are 100 static pointer sites into scoped functions, all at function starts. External users support shared gameplay responsibilities without implying one original source file.

## Observations: representative handlers throughout the scope

Every function has an explicit observation and disposition in the full map. These larger/control examples support classification beyond the five exact probes.

| Addresses / size | Observed control and data evidence |
| --- | --- |
| **`0x80152B30`**, 3,876; **`0x80153A54`**, 856 | First body has 18 `+0x91` phases (`0..17`), linked actor/node transforms, actor types `8/0xbe`, resource waits, camera-vector calls, timers, effect pointer `+0x158`, and skip/completion paths. Second has six phases, audio/resource polling and camera/fade calls, then context `+0xc97=1`, `+0x158` from `+0xc8c`, and `+0x159` from `+0xc8d+1`. Destination identity is unknown. |
| **`0x80154008`**, 688; **`0x801542B8`**, 1,184 | Event `0x5d` selects actor waves using context **`+0xf1`** and tables `0x80241C54..0x80241CD0`, counts/filters actors, updates counters and invokes spawn variants. Spawn helper compares `9/10/15/16/0xae/0xbe` and calls `fn_8009F3C4/fn_8009F4E8`. `+0xf1` is a measured mode selector; difficulty identity is unproved. |
| **`0x80154E90`**, 1,244; **`0x801553B0`**, 788; **`0x801556C4`**, 684 | Nested interactions, linked `+0xd8/+0xdc/+0xe0`, timers, state bytes, persistent context `+0x120 & 0x4000`, camera-like channels and fade/effect lifecycle. Related `0x80155970` builds an actor list and adjusts motion/attachment transforms. |
| **`0x80155B7C..0x80156BC0`** | Event `0x61` copies two callbacks from **`0x802093D0`**, handles cancellation/four linked actors, and initializes four type `0x3e` actors plus `0x41/0x42`. Four processors at `0x80241D08` handle trigger/flag pairs. Event `0x62` uses five processors at `0x80241D18` plus an actor-pool pass; variants compare shared Z, type `0x42` variants `0xf..0x12`, and indexed context bits. |
| **`0x80157400`**, 612; **`0x80157664`**, 604; **`0x801578C0`**, 2,044 | Event `0x68` coordinates linked actors, node transforms, a large `+0x92` switch, local descriptor/group arrays, mode/pool gates, waits and presentation transitions. Later callbacks `0x801580BC` (event `0x66`, 1,176) and `0x80158554` (event `0x67`, 1,340) stage multi-actor interactions and timed effects. Numeric event order differs from text order. |
| **`0x80158AD8`**, 168; **`0x80159458..0x8015ACC0`** | Event `0x6a` selects two sets of 24 condition/group pairs. Event `0x6e` uses **`0x802438AC`** and nested **`0x802438B8`**, pointing to `0x80159A3C/0x8015A0D4/0x8015A3F8/0x8015A6E8/0x8015A8AC` and external common phases. Four camera presets lie at `0x8015988C..0x801599D0`. The 1,688-byte `0x80159A3C` has sparse substates, linked actor actions, counters and timed resource data **`0x8024381C`**. |
| **`0x8015AEB8`**, 1,836; **`0x8015BFFC`**, 1,372 | Event `0x72` uses persistence/environment flags at context `+0x124/+0x144`, actor spawns/attachments and common presentation control. Event `0x75` has states `0..7/100..102`, resource/actor introduction, animation/camera/fade and cleanup. |
| **`0x8015C60C/0x8015C6A4/0x8015C7A4`**; **`0x8015D0F0/0x8015D1C0`** | Stateful environment channels update timers, call double math helper **`func_801B5398`**, and write context outputs. Exact periodic probe uses float `0.01` and approximately `2π`, double divisors `5/20`. Later bodies manage game flags, handles, matrix/display/effect setup; exact handle identities remain unresolved. |
| **`0x8015DE80`**, 444; **`0x8015E03C`**, 980; **`0x8015E410/0x8015E5D8`**, 456/708 | Timed two-position emissions, activity/visibility checks over actor pointers, and effect/audio requests. Emitters use context PRNG **`fn_8019D630`** (mutates short `+0xc2`) and effect pool services **`fn_800C513C/fn_800C52FC`**; external gameplay callers also use them. |
| **`0x8015E910`**, 5,348; **`0x8015FDF4`**, 272; **`0x8015FF04`**, 4,644 | Events `0x8d/0x8e/0x8f` have sparse state switches, linked actors, resource/audio schedules, camera/actions and reset paths. `0x8015E910` uses **`0x80244148/0x80244160`**; `0x8015FF04` has six links `+0xd8..+0xec`, timers, transition helper `fn_80190B90`, periodic math and schedule **`0x80244184`**. Both complete large bodies were inspected, not extrapolated from the cleanup probe. |

### Spawn descriptors versus timed resource schedules

Tracing **`fn_8018D1FC`** corrected the initial possibility that its arrays were all timed commands. It walks **12-byte conditions** and **8-byte count/pointer groups**, examines prerequisites/flags and MSB-first consumed bits in event `+0xd4`, and selects a processor through condition `+0xa`. Table **`0x8020CDD8`** contains **`fn_8018CA28/fn_8018CB38/fn_8018CD04`**. The first two consume group short `+2`/pointer `+4`, walk **`0x2c`-byte actor descriptors**, and call `fn_8009F350` or `fn_800F4758`. First group **`0x80242AAC`** has count 42 and pointer **`0x80241D44`**; subsequent one-element groups point to rows separated by `0x2c`.

These arrays support a spawn-condition responsibility. Separate arrays passed to `fn_801920D0` in long phases remain resource/audio schedules; complete asset meanings are unresolved. [tables.json](artifacts/tables.json) preserves table bytes, owners and referencing PCs.

## Strings and data ownership

No direct genuine source-path, assertion, SDK banner or other identifying string was found among **955 referenced symbol objects**, after checking extents and printable content. [direct-strings.json](artifacts/direct-strings.json) is empty. Float/vector bytes spelling short printable sequences were rejected. This limits filename/library identification; it is not proof that indirect resource references could never lead to a string.

Transitive strings are separate evidence. External effect allocator **`fn_800C513C`** loads **`0x80200890`** at **`0x800C51F8/0x800C5200`**: `NO PULL ESP ==> ID[%x] ANM[%x]\n`. It supports the calling emitters' pool/effect interpretation, not their source name. External audio helpers use `bgm/stage0?.sbb` at `0x80206510` and `voice/st0?_xa.sbb` at `0x80206520`; these templates do not identify a particular stage. Referencing instructions are recorded in [transitive-strings.json](artifacts/transitive-strings.json).

Scoped float/vector literals occupy portions of **`0x80209098..0x8020A24C`**, within existing `.rodata` owner **`unknown/game_or_lib_0_1_rodata`** (`0x80207E00..0x8020A250`), which also serves earlier text. Registry, state/condition/group and resource tables retain **`main_data`** ownership. External callback table `0x8020CDD8` has a different existing `.rodata` owner. Context pointer `0x803381B0` is `.sbss`; shared actor storage `0x802C6280` is `.bss`; both remain owned by `main_data`. These describe current splits, not recovered original declarations. [referenced-symbols.json](artifacts/referenced-symbols.json) preserves file-backed extents/owners/bytes/xrefs; [shared-data-xrefs.json](artifacts/shared-data-xrefs.json) shows external sharing. **No data split is proposed.**

## Boundaries and alternatives

**Left `0x80152B30`:** supplied boundary inside event `0x5e`. Outside parent [fn_80152800](artifacts/functions/fn_80152800.s) is registered at **`0x80249744`**, and uses **`0x80240C84 = [0x80152858,0x80152B30,0x8015297C,0x80153A54]`**. Parent call **`0x80152820`** reaches `fn_80153DAC` while main state is at most one. Outside initializer/phase `0x80152858/0x8015297C` were also inspected/byte-checked. All three opening scoped functions belong to that controller. `tail` means text tail, not chronological phase order. Earlier phases remain outside this proposal.

**Internal `0x80153E44`:** the clamp ends exactly here; the next function is independently registered as **event `0x5d`** at **`0x80249740`** and uses **`0x80241CEC = [0x80153E7C,0x80154008]`**. It begins a new registered actor-wave family after the proved `0x5e` tail. Both sides were inspected. This is a responsibility boundary, not an established original file boundary.

**Right `0x80161128`:** `fn_8015FF04` ends at the supplied exclusive bound. Outside neighbor [fn_80161128](artifacts/functions/fn_80161128.s), registered as **event `0x91`** at **`0x80249810`**, has a 2,064-byte body inspected/checked against the DOL. It continues the event ecosystem. This edge follows task scope, not evidence of a new library or original file. No function is bisected.

Possible finer cuts at `0x80158A94` (spawn-descriptor family), `0x80159458` (nested sequence), or `0x8015E910` (long presentation callback) separate recognizable event responsibilities, but lack source-file evidence. Event order is not text order, and camera/actor/descriptor/emitter helpers cross callback families. A file per registry entry would imply unsupported source organization. Keeping the 122-function second group coarse is more defensible. One group for the entire interval was considered; isolating the outside-parent `0x5e` tail makes that scope limitation explicit.

## Compiler/language measurements and limits

**Measured:** all five standalone C candidates compile and relocate exactly to original linked instructions with the unchanged pin. Final receipts report zero mismatched bytes and identical expected/actual SHA-256. These use ordinary C control flow, measured fields, external relocations and float/double operations, without inline assembly or promotion.

| Probe | Bytes | Relevant coverage | Final experiment / archived receipt |
| --- | ---: | --- | --- |
| `fn_80153DAC` | 152 | Two lookups, pointer preserved across calls, flag gate, two float comparisons/margin updates; primary tail probe | `3adab3db0f3345559d5a10832154bd16`; [receipt](probes/fn_80153DAC/result.json) |
| `fn_80154844` | 132 | Signed-short loop/count, unsigned count comparison, stride `0x1270`, activity bit and five kind exclusions | `be4a9dc48d124a97815c9020f970fa26`; [receipt](probes/fn_80154844/result.json) |
| `fn_80158AD8` | 168 | Two-state controller, flag gate, reset, relocated condition/group arguments; corrected header interpretation and fresh recheck | `ceee4c8ee83044138c028f439184e092`; [receipt](probes/fn_80158AD8/result.json) |
| `fn_8015C6A4` | 256 | State/timer wrap, two gates, float-to-double math call, double division, narrowed output, pointer preservation | `152f468d70804d01ac801dc2df2bc043`; [receipt](probes/fn_8015C6A4/result.json) |
| `fn_8015FDF4` | 272 | Sparse `0/1/100/101/110` switch/fallthrough, preparation/waits, two actor releases, positional restore/reset; primary second-unit probe | `cf9dce141bc345b6812dce43f5359f74`; [receipt](probes/fn_8015FDF4/result.json) |

Sources, headers, notes, compared binaries and compiled objects are archived under [probes/](probes/). Reproduction inputs remain at `scratch/unknown/game_or_lib_0_1_2/<function>.c` and `.h`, created directly because no source scaffold exists. From this workspace:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_0_1_2 fn_80153DAC
python3 tools/decomp_function.py try unknown/game_or_lib_0_1_2 fn_80154844
python3 tools/decomp_function.py try unknown/game_or_lib_0_1_2 fn_80158AD8
python3 tools/decomp_function.py try unknown/game_or_lib_0_1_2 fn_8015C6A4
python3 tools/decomp_function.py try unknown/game_or_lib_0_1_2 fn_8015FDF4
```

Preliminary failures remain in scratch experiments. Capturing shared pointers before external calls reproduced saved-register behavior/scheduling in the clamp, periodic output and cleanup probes. This explains these source shapes, not a new flag or unique historical compiler identification. The caller-supplied unused argument to `fn_80153DAC` is retained; so is the second integer argument to `fn_8018AB50`, unused in the inspected callee. Probe names such as `player` are convenient hypotheses; field offsets/access widths and instruction bytes are measured. Full interprocedural headers need review before production matching.

**Supporting observations:** census finds 90 context-pointer users, 39 shared-actor users, 80 float bodies and 16 indirect-dispatch functions; stack frames are eight-byte aligned. Five empty callbacks and tiny setters/initializers receive contextual classification only, never compiler-probe status. [codegen-census.json](artifacts/codegen-census.json) records this. Larger handlers across the scope use the same procedural records and gameplay services as the probes.

**Classification hypothesis:** both segments are compatible with the supported game C lane. Static state dispatch, actor-pool loops, persistence/progression and application-specific resource/effect handling support gameplay rather than runtime/SDK/middleware implementations. No inspected body exhibits a per-instance vtable, recognizable RTTI/exception machinery or a runtime/SDK implementation identity. External math/memory/matrix/audio/allocation calls do not classify callers as libraries. Anonymous names limit negative evidence; ordinary C can also reproduce C++ source shapes. Exact probes establish compatibility, not the original language or unique compiler release. Admission rests on complete event relationships, complementary measurements and large-handler inspection, not one setter or empty function.

## Admission plan, unresolved work and verification

Each proposed segment has an exact member probe over 32 bytes, supporting language/compiler evidence and representative larger-body inspection. `factory_ready: true` means **proposed eligibility**, not completed admission or exact matches for the other functions.

| Segment | Specific remaining work |
| --- | --- |
| `game/stage_event_05e_tail` | Trace selector loading/assets to recover the complete `0x5e` scene and relate the outside parent/earlier phases without changing ownership here. Recover complete actor/event layouts and cross-caller prototypes. The two long phases need normal matching/exact checks; the clamp does not establish that they will match easily. Any later merge/rename requires evidence and a separate migration task. |
| `game/stage_actor_environment_events` | Identify mode `+0xf1`, resources, actor variants, progression flags and output channels. Decode spawn conditions/groups and resource schedules against assets; trace selector assignment rather than treating events as stages. Review shared partial layouts and ABIs, especially unused arguments. Obtain file/path/object evidence before finer splits. Sparse state machines/local descriptor arrays/interleaved helpers remain fresh matching work. |

No region-wide C++/SDK/runtime adapter is indicated by inspected evidence. Contrary reviewer evidence should retain affected text as unsupported and trigger investigation, not change the pin or force admission.

The independent harness/reviewer should recompile primary probes **`fn_80153DAC`** and **`fn_8015FDF4`**, assess corroborating receipts and larger bodies, and review names/boundaries. Approved application must wait for canonical work to be idle; preserve symbols, source edits, replacements and task history; change only text ownership; keep data owners; generate supported INCLUDE_ASM scaffolds; validate exact ownership/coverage; pass existing and changed native full-DOL comparisons and original checksum; then sync inventory. Existing C/history cannot be overwritten by this workflow.

[plan-validation.json](artifacts/plan-validation.json) reports **pass** for schema-equivalent checks, all canonical extents/original bytes, exact ascending coverage, unique names, probe membership/minimum sizes, five source/header/oracle hashes and exact receipts, event relationship coverage, related byte checks, fixed pin, and text-only fragment agreement. The 748 inherited tracked-file hashes were unchanged from the recorded session snapshot; preexisting workspace changes were preserved. Repeat with `python3 research/regions/unknown_game_or_lib_0_1_2-99179c79/validate.py`.

This session wrote only its supplied research directory and original-unit probe scratch. No canonical source/symbol/split/manifest/compiler/tool/harness/oracle/queue/shared-build edit, Ninja/full build, download, commit, nested agent or promotion ran. Full native DOL verification belongs to reviewed harness application and is **not claimed** for unapplied splits. The skill's normal research-index update was omitted because the task explicitly restricts edits to the supplied research directory and probe scratch.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 125,
  "new_units": [
    "game/stage_event_05e_tail",
    "game/stage_actor_environment_events"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_0_1_2-99179c79/report.md",
  "usage": {
    "input_tokens": 5907068,
    "cached_input_tokens": 5608064,
    "cache_write_input_tokens": 0,
    "output_tokens": 62004,
    "reasoning_output_tokens": 20805
  }
}
