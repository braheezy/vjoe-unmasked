# Region identification and factory admission proposal

Propose **two game C compatible text units**, covering **all 151 functions and 76,684 bytes** of `unknown/game_or_lib_0_1_0`. Five independently reconstructed ordinary C probes reproduce **1,396 original linked bytes** with unchanged **ProDG 3.9.3 `-c -O3`**. The complete function/table survey supports admission of both groups for independent review. No split, source replacement or compiler decision was applied.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Confidence | Disposition / primary probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/stage_event_027_sequence` | `0x8013C228` | `0x8013F268` | 8 | 12,352 (`0x3040`) | medium | `game_c`, factory ready; `fn_8013F024`, exact 264 bytes |
| `game/stage_scene_events_028_054_front` | `0x8013F268` | `0x8014EDB4` | 143 | 64,332 (`0xFB4C`) | medium | `game_c`, factory ready; `fn_8014B54C`, exact 196 bytes |

Names are **reconstructed responsibilities**, not recovered filenames. Numbers in the names are hexadecimal registry selectors, not scene numbers. The `front` suffix records that event `0x54` continues beyond scope. Confidence in bytes/registrations is high; confidence in original source organization and scene identity is medium or unresolved. `game_c` means compatible with the supported C lane on the evidence below; original source language and historical compiler release are not uniquely proved.

The application plan is [proposal.json](proposal.json); [proposal.splits.txt](proposal.splits.txt) proposes `.text` ownership only. [function-map.md](function-map.md) gives every function's extent, event relationship, reconstructed responsibility and observation. No unexplained text remainder remains after the measured closure survey.

## Scope, inputs and prior research

The section is `.text [0x8013C228,0x8014EDB4)`, size `0x12B8C`. Authoritative symbols contain exactly the supplied 151 contiguous functions, from `fn_8013C228` (7,956 bytes) through `fn_8014EBE0` (468). The numbered container is not an original compilation unit.

Inputs were original split assembly/objects under `build/GVJE08/`, current `config/GVJE08/` symbols/splits/compiler configuration, and `out/P-GVJE/sys/main.dol`. DOL SHA-1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`** agrees with project provenance. All 76,684 scoped instruction bytes match it. Another **118 related caller/callee/neighbor bodies** were saved and byte-checked, giving 269 checked bodies in the supporting evidence. No Ghidra database or inherited decompiler identities were used.

Read the skill, `AGENTS.md`, [research.md](../../../docs/research.md), compiler pin and latest canonical journal through `python3 tools/decomp_journal.py show`. Relevant previous work was [later callbacks in this bank](../unknown_game_or_lib_0_1_2-99179c79/report.md), [stage-flow/event helpers](../unknown_game_or_lib_1_2_1-62dccd43/report.md), [audio services](../unknown_game_or_lib_0_0_0-0c784749/report.md), and [entity lookup](../game_systems_2.md). Registry/layout/callee relationships were checked afresh; earlier compiler conclusions were not transferred here. The journal's existing UI/store evidence identifies the same game context's byte `+0xF1` as difficulty. Its ABI and cross-owner literal findings informed probes. No rare new reusable journal entry was warranted.

The active-split census excludes obsolete owners and generated runtime gap labels. The corrected symbol-width/type inventory finds **no referenced source paths, debug strings, SDK banners or other candidate strings**. Initial raw `referenced-data.json` previews include printable-looking float bytes; they are not string evidence. No original filename is claimed.

## Observations: registrations, records, calls and tables

**Runtime registration.** Table **`0x802495CC`**, size `0x478`, has 286 four-byte callback slots. Exactly **46** point into scope, for selectors **`0x27..0x54`**. Event `0x3E` is physically earlier at **`0x8013F924`**, between the `0x28` and `0x29` families. Selector order does not establish source-file order.

Dispatcher **`fn_80189D78`** loads event pool/count from context `+0x20/+0x54`, tests record flags `+0x8C`, reads selector word **`+0x200`** at **`0x80189DD0` / `0x80189DFC`**, indexes the registry at **`0x80189DDC` / `0x80189E08`**, and invokes the callback. Iteration advances **`0x208`** at **`0x80189E18`**. Independently, reset helper **`fn_8019CF9C`** clears **`0x208`** bytes at **`0x8019CFBC..0x8019CFC4`** and writes `-1` to byte `+0xCF`. This establishes event records/selectors beyond pointer adjacency.

**Complete relationship coverage.** Direct-call and referenced static-state-table closure from those roots explains **all 151 functions**: exactly eight for event `0x27`, and 143 for the other 45 roots. No scoped direct/static edge crosses `0x8013F268`. This is a measured responsibility relationship, not proof of an original source file.

All **29 indirect calls** are `blrl` sites linked to fixed global state tables selected by event byte `+0x90`. For example, `fn_8013F268` reads the byte at **`0x8013F274`**, materializes **`0x8023E6D8`** at **`0x8013F278/27C`**, loads a pointer at **`0x8013F284`**, and calls at **`0x8013F28C`**. That table holds `0x8013F2A0` and `0x8013F2AC`. No instance-provided virtual-method table is involved. The 29 referenced tables have 76 entries: 75 scoped callbacks and the outside `0x8014EDB4` phase of event `0x54`.

The initialized-data scan finds **122 pointer sites into scoped function starts**: 46 registry slots, 75 state-table entries and one outside reuse. None points inside a scoped function. Outside reuse **`0x80244C90 -> 0x80149430`** lies in four-entry table **`0x80244C84`**, materialized by **`fn_8016A20C` at `0x8016A21C/220`**. This establishes shared gameplay callback use without changing data ownership.

There are **60 direct call sites into scope**, 57 internal and three external:

| External caller / original PC | Target | Relationship |
| --- | --- | --- |
| `fn_80035D78`, **`0x8003604C`**, **`0x8003606C`** | `fn_80148914` | Actor controller reuses positional/randomized effect helper. |
| `fn_80150380`, **`0x80150604`** | `fn_8014CF18` | Later event reuses configured actor-spawn helper. |

**Layouts and dependencies.** Context pointer **`0x803381B0`**, shared actor storage **`0x802C6280`**, event bytes `+0x90..+0x93`, counters `+0x9C..+0xA2/+0x1A0`, timers beginning `+0xA4`, links beginning `+0xD8`, and handles `+0x158/+0x198` recur throughout. These are distinct from actor/control/effect/node layouts. The object lookup `fn_8011C894` uses context `+0x0C/+0x40`, stride `0x7C8`, active flags and ID short `+0x7B8`; its returned record has the `+0x8C` flags modified by first-unit probes. The small inferred dtk label extent at `0x802C6280` does not define a complete actor.

Actor allocation/action calls (`8009F3C4`, `800F47C8`, `800FE8C0`, `800F93A4`), audio (`80129D10`, `80129E1C`, `8012A*`), camera/coordinates (`80004FF8`, `800050EC`), effects (`800C503C/513C/52FC`), game PRNG (`8019D630/6A4/704`) and spawn descriptors (`8018D1FC`) corroborate application responsibilities. Runtime math and SDK matrix/vector calls are dependencies, not implementation identities for the callers. `80005378` fills one of four records using camera vectors/context fields; its exact presentation-effect name is not assumed to be sound.

## Observations: event 0x27 sequence

Slot **`0x80249668`** contains `0x8013C228`. Its seven helper descendants occupy the rest of `[0x8013C228,0x8013F268)` without unrelated bodies. The preceding 444-byte **`fn_8013C06C`** is independently registered as event **`0x26` at `0x80249664`**. It creates a presentation effect, waits on timing/input/fade completion and resets its own event; it does not call this cluster.

The 7,956-byte `fn_8013C228` reads linked actors at `+0xD8/+0xDC/+0xE0/+0xE4`, a camera/context pointer and shared actor storage. Its sparse `+0x90` switch includes states `0`, `0xA`, `0x27`, `0x64`, `0x65`, `0x6E`. Initialization spawns/attaches actors, looks up world objects and sets motion/flag fields. Later phases combine actor actions, camera presets, fades, resource waits and timed effects. Concrete points:

- **`0x8013CC70..0x8013CC80`** passes **32 entries** at **`0x8023E558`** to resource scheduler initializer `fn_801920D0`. The data object is `0x180` bytes, consistent with 12-byte entries traced in prior helper research.
- **`0x8013DAC0`**, **`0x8013DAD0`**, **`0x8013DAE0`** invoke display/effect setup, twelve-position burst and thirty-effect burst at counter values `0x5A`, `0xCD`, `0xFA`.
- **`0x8013E098`** waits on `8018AF60`; **`0x8013E0F8..0x8013E10C`** restores shared state and resets the event.
- The normal tail calls **`fn_8013E13C` at `0x8013E114`** and **`fn_8013F024` at `0x8013E11C`**, establishing cue/toggle helper membership.

The 1,276-byte cue helper `8013E13C` compares **context word `+0x524F8`**, not an event short, with schedule positions including `0x45E`, `0xC14`, `0x21CD`. It also compares event float `+0xA4` with literal cue values, selects resources via `8011825C`, applies them to actors/objects and requests camera/presentation changes/fade. `8013E638` makes 30 explicit `800D2FE4` calls with fixed integer positions and float/short parameters; it does not modify returned effect flags itself. `8013EAD8` invokes local effect constructor `8013EC9C` twelve times. That constructor converts integer positions, allocates an effect and configures flags/short/float parameters. `8013F12C` creates three effects and updates result flags and context/display fields.

Two complementary probes support this cluster. `8013ED90` branches over 13 explicit lookup/flag updates in each arm. `8013F024` combines calls, flag masks, signed-short state, float arithmetic/conversion and a timer-controlled toggle. Neither is an empty callback, setter or argument-transparent thunk.

**Hypothesis / naming limit.** The cluster is a long scripted actor/presentation sequence, plausibly a cinematic or scene transition. Its registry identity and helper membership are observed. The exact scene, character roles, resource names, presentation effects and original file remain unknown; the reconstructed name uses only the measured selector and broad responsibility.

## Observations: event 0x28..0x54 front

The complete map covers all 143 functions. Representative large/control bodies were inspected throughout, beyond the exact probes:

| Families / representative bodies | Original evidence and responsibility |
| --- | --- |
| **`0x28`: `0x8013F2AC`** (1,656); **`0x3E`: `0x8013F924`** (1,212) | Environment channels, persistent context flags and linked actor population. `3E` builds stack descriptors, scans a pool and uses difficulty `+0xF1` to select inputs to `8018D1FC` at `0x8013FD58/DA0`. |
| **`0x29`: `0x8013FF2C`** (1,036), **`0x80140758`** (1,412), **`0x80140CDC`** (1,888) | Router invokes four processors at `0x801400C8/D0/D8/E0`; separate CE/CD/CC/92 phases coordinate camera, shared actor actions, resource/audio waits and D8/DC/E0 actors. Global table `0x8023E6E0` establishes ownership. |
| **`0x2A..0x2D`: `0x80141728`, `0x80141E64`, `0x801422E0`, `0x80142DE0`** | Nested switches, signed countdowns, actor appearance/actions, camera presets and restoration. Exact `80141DB8` spans timer accumulation, context flags and event state changes. Tables `0x8023E6E8..0x8023E708` establish membership. |
| **`0x2E`: `0x801436CC`** (2,116) | Eleven +91 phases, skip handling, resource table `0x8023E720`, camera presets/timers, three-link actor processing, fade/alpha changes, effect helper `801440A0` and motion helper `80143F10`. |
| **`0x2F/0x30`: `0x8014419C`, `0x8014431C`, `0x80144680`** | Parallel transition processors, actor actions, audio/fade waits, next-stage fields and variant-dependent camera placement. Empty `80144318` supplies no compiler proof. |
| **`0x31`: `0x80144E04`** (1,964), **`0x801455B0`**, **`0x8014564C`** (1,044) | Two linked actors and saved vectors, twelve-phase choreography, quadratic trajectory channels using `fmadds`, camera/node transforms and recovery/replacement/audio phases. Table `0x8023E77C` has four callbacks. |
| **`0x32`: `0x80145A60`** (3,584) | Variant/flag-dependent environment setup, many actor spawns/attachments, FC..108 links, actor/object pool passes, matrix/movement changes and persistent trigger gates. Application-specific layouts/services persist through the body. |
| **`0x33..0x37`: `0x80146A8C`, `0x801474B4`, `0x80147AB4`, `0x801480BC`** | Bounds/actor setup and trigger-specific camera/movement/audio completion. `801480BC` (1,232) adds randomized delay, vector distance/runtime-root dependency and positional effects through externally reused `80148914`. |
| **`0x38..0x41`: `0x80148A48`, `0x80148EC8`, `0x80149430`, `0x80149EE8`, `0x8014A134`** | Shared sequence wrapper, multi-actor cinematic phases, variant-selected ending, bitmap actor flags, progression handoff and parallel actor/camera/audio processors. `80149430` is reused by outside table `0x80244C84`; `8014A0CC` is an exact setup probe. |
| **`0x42..0x45`: `0x8014A784`** (1,696), **`0x8014AFA8`, `0x8014B26C/610`, `0x8014BB04`** | Difficulty-selected descriptors, linked actor/node control, skip/fade/camera/audio phases and sequential spawn waves. Exact `8014B54C` handles event `44` completion via node flags +304, two maintenance calls and context A90 mask `30000000`. |
| **`0x46..0x4C`: `0x8014BE5C`, `0x8014C2A8`, `0x8014C634`, `0x8014CAD4`, `0x8014D098`** | Encounter/camera sequences, persistent actor flags, periodic spawning, pool proximity trigger and stack-built groups. `8014D098` (1,196) has four +90 phases, wave-counter thresholds 9/3 and a difficulty-selected later group; those thresholds are not descriptor counts. `8014CF18` is externally reused spawning support. |
| **`0x4D..0x53`: `0x8014D544`, `0x8014DAA8`** (1,716), **`0x8014E15C`** (1,256), **`0x8014E644..0x8014E984`** | Paired actors, camera/interpolation/audio, shared `8018F640` sequence, attachment, random motion and effects. Other callbacks initialize/update descriptor groups: count `0x19` at `0x8014E79C`, one pair in `8014E83C`, persistent actor setup and a no-op. |
| **`0x54`: `0x8014E988`, `0x8014E9E8`, `0x8014EBE0`** | Root checks context 11C bit 8000; setup creates D8 actor, changes shared pointer flags and waits on audio/action readiness. Cleanup restores a vector, releases links, changes actors/resources and persists completion. Active phase lies outside scope. |

High-level names in this table are reconstructed. Flag 4 is an observed object/actor flag; visibility is suggested by some uses, not asserted universally across layouts. Context +160 comparisons are variant related; value 4 is not assigned an invented character name.

## Boundaries and alternatives

**Start `0x8013C228`:** a complete event `0x27` root follows independent event `0x26` ending exactly here. Registration and behavior support a responsibility boundary; no original file boundary is claimed.

**Cut `0x8013F268`:** preceding `fn_8013F12C` belongs only to the first event's local helper closure. The next root is independently event `0x28`, with state table `0x8023E6D8`. No scoped direct/static edge crosses the cut. The first side is a complete eight-function sequence; the second a broad bank of 45 roots. Shared globals/services do not contradict this responsibility grouping.

**End `0x8014EDB4`:** the supplied limit is **inside event `0x54`**. Root `8014E988` materializes table `0x80240B5C` at **`0x8014E9C0/9C4`**:

| State | Pointer site | Target | Proposed ownership |
| --- | --- | --- | --- |
| 0 | `0x80240B5C` | `0x8014E9E8` | scoped setup |
| 1 | `0x80240B60` | `0x8014EDB4` | outside active phase |
| 2 | `0x80240B64` | `0x8014EBE0` | scoped cleanup |

The outside 4,432-byte active phase was inspected and checked against the DOL. It uses the same D8/DC links, shared actor/context, skip helper, long +91 sequence, resource table `0x80240B68`, camera/action/fade phases and vector `0x80208B4C`. Scoped cleanup reads that vector too. The `front` suffix preserves this continuation; no outside text is absorbed.

Alternatives considered:

- One unit for the whole bank would be valid. Separating event `27` is useful because its 12,352-byte complete closure is independent and has its own two substantial probes.
- One unit per selector would imply many tiny/unproved files. Text order differs from selector order, helpers/callbacks have outside users, and no source strings justify dozens of original names. Keep the remainder coarse.
- Existing `.rodata` start `0x80207E00` cannot determine a text cut: **the same `fn_8014564C` loads `0x80207DFC`, `0x80207E00`, `0x80207E04` at `0x801457B4/B8/BC`**.
- Runtime math, audio C++ service and SDK matrix dependencies do not establish unsupported caller identities. All bodies have procedural game-event relationships. No specific C++/SDK/runtime/middleware remainder was found; independent review may defer any concrete counterexample.

## Data ownership: observations, no application changes

The 1,075 distinct referenced symbols comprise 1,020 `.rodata`, 47 `.data`, five `.bss` and three `.sbss` objects/labels. Current owners:

- **400 `.rodata` symbols** belong to `unknown/game_or_lib_0_0_1`, including first-unit literals `0x802072E0..0x80207540`, exact-probe literals `0x80207528/52C` and `0x80207B24`.
- **620** belong to `unknown/game_or_lib_0_1_rodata` (current range `0x80207E00..0x8020A250`); scoped references continue through `0x80208B68`.
- Tables, pools/context pointer storage and actor labels retain `main_data` ownership.

These counts describe distinct addresses, not dynamic access frequency or original ownership. Shared vectors and external `54` linkage warrant future data research; the cross-owner loads inside one handler argue against inventing data boundaries here. [referenced-symbols.json](artifacts/referenced-symbols.json) preserves metadata/extents/bytes/owners and actual referencing PCs; [shared-data-xrefs.json](artifacts/shared-data-xrefs.json) preserves other users. **No data split is proposed.**

## Compiler and language proof

Standalone C/H probes were written directly under `scratch/unknown/game_or_lib_0_1_0/`, without missing-source `init`. All use ordinary C, observed partial layouts and the unchanged pin. No inline asm, forced registers, instruction arrays, masking, tool/oracle edit, promotion or flag override was used. The normal helper compiled, relocated and compared every linked instruction byte.

| Probe | Segment | Exact bytes | Evidence beyond a trivial stub |
| --- | --- | ---: | --- |
| **`fn_8013F024`** | event `27` | **264** | Calls/flag masks, float add/conversion, signed-short toggle and external literals. Primary probe. |
| `fn_8013ED90` | event `27` | **660** | Two nontrivial unrolled lookup/flag paths; corroborates calls, branch, flags and small-frame codegen. |
| `fn_80141DB8` | later bank | **172** | Context-scaled timer, phase control, literal, shared flags and event state reset. |
| `fn_8014A0CC` | later bank | **104** | Scene/resource/shared-actor setup and address preservation across calls. Supplementary, not sole proof for 143 functions. |
| **`fn_8014B54C`** | later bank | **196** | Three states, linked node flags, paired helper calls, shared mask wait/reset. Primary probe. |
| **Total** | both | **1,396** | Every probe exceeds 32 bytes; no empty callback/setter offered as compiler evidence. |

Final fresh rechecks are archived in [probe-summary.json](probe-summary.json) and [probes/](probes/), including C/H/notes and compact receipts. Current inputs and recorded hashes agree. Reproduce:

```sh
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_0 fn_8013F024
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_0 fn_8013ED90
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_0 fn_80141DB8
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_0 fn_8014A0CC
PYTHONDONTWRITEBYTECODE=1 python3 tools/decomp_function.py try unknown/game_or_lib_0_1_0 fn_8014B54C
```

Headers express only measured fields, not complete production structures. Original argument flow was checked: F024 takes the event and uses lookup-record +8C flags; ED90 callers explicitly supply modes; B54C uses actor pointers, node flags, event/int restore and event reset. No argument-transparent cast thunk substitutes for ABI evidence.

Larger bodies consistently show small 8-byte call frames or `stmw/lmw` saves, r9/r11 working-register patterns, signed-short counters/byte states, static callback tables, float literals and procedural game layouts. The survey found no instance vtable, constructor/destructor chain, RTTI/exception machinery or standalone SDK/runtime algorithm requiring a different worker adapter. Absence alone would not prove C; the **combined exact C probes and application-specific architecture support lane compatibility**. They do not establish that every original file was C or uniquely identify the historical compiler release.

Preliminary failures remain feedback. An initial F024 trial used `0.5f`; the literal mapper correctly rejected it because the referenced value is `1.0f`. Pointer lifetime/store order then affected exactness. Supplementary **`fn_80149DF0` remains DIFF**: two trials emitted 176 versus original 180 bytes with a different byte-extension/register pattern. It is not admission proof or promoted; its C/H/notes/experiments remain in scratch. This source-shape issue does not justify changing the pin. No failed result is called exact.

## Dispositions and specific remaining work

Both units are proposed `factory_ready: true`, subject to independent assessment and fresh probe recompilation. All functions have contextual classifications; this does not claim they are already decompiled or guaranteed easy.

| Part | Unresolved work / concrete next step |
| --- | --- |
| Event `27` | Trace event creation selector `27`, actor IDs and resource table `0x8023E558` into stage assets to recover scene/resource identities. Trace effect/display updates before assigning exact names. Retain reconstructed unit name until direct identity evidence. |
| Events `28..53` | Match with the pinned C lane using each static state table and observed layout. Infer descriptor types through `8018CA28/8018D1FC`; do not treat timer thresholds as group counts. Keep actor/control/node/effect/event types distinct. For unmatched `80149DF0`, investigate local byte/index source types and register allocation without flag changes. |
| Event `54` front | A separately scoped investigation of `unknown/game_or_lib_0_1_1` should preserve `0x80240B5C`, outside `0x8014EDB4` and vector `0x80208B4C` as continuation evidence. Do not expand this text plan or overwrite outside source/history. |
| Whole scope | Original filenames, scene/character/resource labels and complete common types remain unresolved. C compatibility does not establish a new C++/SDK/runtime profile. Retain data owners. |

After review, the harness owns application: wait for coordinator/dedicated claims, preserve source/symbols/replacements/history, validate ownership/coverage, change only approved text ranges, create supported INCLUDE_ASM scaffolds, pass existing and changed native DOL comparisons plus original checksum, then sync inventory. Existing C/history cannot be regenerated over. These operations were not run here.

## Evidence bundle and verification

- [Function map](function-map.md), [machine-readable map](artifacts/responsibility-map.json), [scoped assembly](artifacts/region.s), [individual bodies](artifacts/functions/), [related assembly](artifacts/related.s), [scope byte receipt](artifacts/validation.json) and [related byte checks](artifacts/related-byte-validation.json).
- [Registry](artifacts/event-registry.json), [root/closure graph](artifacts/event-reachability.json), [static tables](artifacts/tables.json), [indirect sites](artifacts/indirect-sites.json), [direct callers](artifacts/callers.json) and [outside callback reuse](artifacts/external-callback-tables.json).
- [Typed data](artifacts/referenced-symbols.json), [string inventory](artifacts/string-inventory.json), [shared xrefs](artifacts/shared-data-xrefs.json), [analysis census](artifacts/analysis-summary.json), [probes](probes/), [compact compiler proof](probe-summary.json) and [plan validation](artifacts/plan-validation.json).

Generators [analyze.py](analyze.py), [relations.py](relations.py), [map_functions.py](map_functions.py), [archive_probes.py](archive_probes.py), [write_proposal.py](write_proposal.py) write only this session directory. `inspect.py`/`skim.py` expose original PCs. Large artifact tables/disassembly/binaries are local generated output; durable deliverables are reports, scripts, probe C/H/notes and compact receipts.

[validate.py](validate.py) checks harness-schema required/type/enum/extra-field rules, authoritative symbols, original bytes, ascending exact coverage, unused distinct unit names, text-only fragment agreement, all root closures, no cross-cut edges, primary probe membership/minimum size, exact probe bytes/source/header/notes/oracle hashes, pin and inherited tracked files. Run:

```sh
PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_game_or_lib_0_1_0-cec1742f/validate.py
```

Validation **passed**: 151 functions / 76,684 bytes, five exact probes / 1,396 bytes, 118 related byte checks and **1,634 inherited tracked-file hashes unchanged**. Edits were confined to this supplied research directory and original-unit probe scratch. No canonical source/split/symbol/manifest/compiler/tool/oracle/queue edit, Ninja/full build, tool download, commit, nested agent, promotion or journal append was performed. No full native DOL build is claimed for unapplied splits. The skill's normal shared research-index update was omitted because the task explicitly restricts writes to this directory and probe scratch.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 151,
  "new_units": [
    "game/stage_event_027_sequence",
    "game/stage_scene_events_028_054_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_0_1_0-cec1742f/report.md",
  "usage": {
    "input_tokens": 10433503,
    "cached_input_tokens": 10126848,
    "cache_write_input_tokens": 0,
    "output_tokens": 67210,
    "reasoning_output_tokens": 18669
  }
}
