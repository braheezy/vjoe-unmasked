# Region identification and factory preparation: unknown/game_or_lib_1_1

## Decision

Propose **one reconstructed game C unit**, `game/stage_scene_events_f8_103`, covering exactly `.text [0x8017B1BC,0x80180030)`: **15 functions, 20,084 bytes (0x4E74)**. Recommend admission to pinned **ProDG 3.9.3 `-c -O3`**, subject to independent review and fresh harness recompilation. Three ordinary C probes reproduce **904 relocated instruction bytes exactly**, including the primary 460-byte camera/timer state machine. There is no unexplained or unsupported remainder on the evidence inspected here.

| Unit | Start inclusive | End exclusive | Functions / bytes | Category | Confidence | Disposition |
|---|---|---|---|---|---|---|
| `game/stage_scene_events_f8_103` | `0x8017B1BC` | `0x80180030` | 15 / 20,084 | `game_c` | medium | factory-ready for review; primary probe `fn_8017FE64`, 460 bytes |

This is a **new coarse responsibility name**, not a recovered source filename. `f8_103` records the extreme hexadecimal selectors among the eight measured registrations: **F8, F9, FA, FB, FC, 100, 101, 103**. It does not include every intervening selector. Behavioral and callback identities have strong direct evidence; scene/character names, original translation units and historical compiler release remain unproved. Medium confidence reflects those limits.

The [proposal](proposal.json) and [split fragment](proposal.splits.txt) change **text ownership only**. Existing `.rodata` remains with `unknown/game_or_lib_1_1`; all shared data ownership remains unchanged. This session applied no split, source/symbol rename, replacement, compiler configuration or queue change. No Ninja/full build, tool download, commit or nested agent was performed. Full native DOL verification belongs to the harness application transaction after review.

## Inputs and reproducible evidence

Read `AGENTS.md`, `research.md`, `.agents/skills/identify-decomp-region/SKILL.md`, and the latest canonical journal through `python3 tools/decomp_journal.py show`. Read relevant earlier research before interpreting the scope:

- [game_systems_2](../game_systems_2.md): entity lookup `fn_8011C894` and its separate pool layout.
- [unknown_game_or_lib_0_1_2-99179c79](../unknown_game_or_lib_0_1_2-99179c79/report.md): event registry, dispatcher and 0x208-byte records.
- [unknown_game_or_lib_1_2_1-62dccd43](../unknown_game_or_lib_1_2_1-62dccd43/report.md): common sequence router `fn_8018F640`, stage helpers, compiler proofs, and numbered-container limitations.

These were leads, then checked against current original instructions and DOL. No Ghidra database or inherited decompiler names were used. Primary inputs: `config/GVJE08/{config.yml,splits.txt,symbols.txt,compiler.json}`, original split assembly/object `build/GVJE08/{asm,obj}/unknown/game_or_lib_1_1.{s,o}`, related split assembly, and `out/P-GVJE/sys/main.dol`.

The DOL SHA1 is **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**, matching GVJE08 provenance. All **15 scoped instruction extents** match its bytes with exact coverage. Another **72 saved related functions** also match. The read-only census found 5,778 functions in current generated split inputs. Scoped bodies have **431 direct call sites to 59 distinct targets**, including 20 internal sites. **No direct calls from outside this scope** into its functions were found; the eight external entry points are static callbacks. This census does not exclude unrecovered dynamically constructed pointers or runtime callers.

Durable reports and compact receipts:

- [Complete function map and suggested names](function-map.md), [48-state F8 survey](f8-state-survey.md), [compiler proofs](compiler-probes.json), [probe C/headers/receipts](probes/), [coverage and admission validation](coverage.json).
- Generators: [analyze.py](analyze.py), [evidence.py](evidence.py), [map_functions.py](map_functions.py), [state_survey.py](state_survey.py), [archive_probes.py](archive_probes.py), [validate.py](validate.py).

Generated local evidence, reproducible from those generators:

- [Scope assembly](artifacts/region.s), [inventory](artifacts/inventory.json), [related assembly](artifacts/related.s), [related byte checks](artifacts/related-byte-validation.json).
- [Registry](artifacts/event-registry.json), [callback closure](artifacts/event-reachability.json), [direct caller sites](artifacts/callers.json), [static pointer sites](artifacts/function-pointer-xrefs.json), [call graph](artifacts/call-graph.json).
- [Referenced symbol data and actual PCs](artifacts/symbol-data.json), [shared-data xrefs](artifacts/shared-data-xrefs.json), [timed tables](artifacts/referenced-tables.json), [direct string check](artifacts/scoped-string-xrefs.json), [transitive strings](artifacts/transitive-strings.json).

Generated disassembly, inventories and compiler binaries in `artifacts/` are local output. Scripts, report, proposal, probe C/headers and compact receipts are the intended durable research. The explicit session scope overrides the skill's research-index suggestion, so no shared index was edited. No journal entry was appended: this corroborates existing ABI/literal/source-shape guidance without establishing a rare new reusable finding.

## Observations: entry points, records and complete coverage

Registry **`0x802495CC`** has 286 four-byte entries, extent `0x478`. The eight entries below point directly to scoped function starts:

| Selector | Registry entry | Callback |
|---|---|---|
| `0xF8` | `0x802499AC` | `fn_8017B1BC` |
| `0xF9` | `0x802499B0` | `fn_8017D9D0` |
| `0xFA` | `0x802499B4` | `fn_8017E0C8` |
| `0xFB` | `0x802499B8` | `fn_8017E9D4` |
| `0xFC` | `0x802499BC` | `fn_8017F504` |
| `0x100` | `0x802499CC` | `fn_8017E720` |
| `0x101` | `0x802499D0` | `fn_8017E564` |
| `0x103` | `0x802499D8` | `fn_8017E7F8` |

The table's actual caller is **`fn_80189D78`**. It reads pool/count from context `+0x20/+0x54`, filters record flags `+0x8C`, reads selector `+0x200` at **`0x80189DD0/0x80189DFC`**, indexes the global table at **`0x80189DDC/0x80189E08`**, and invokes through LR at `0x80189DE4/0x80189E10`. Iteration advances **0x208 bytes** at `0x80189E18`. Independently, **`fn_8019CF9C`** clears 0x208 bytes at `0x8019CFB4..0x8019CFC4` and sets byte `+0xCF` to -1. The eight callbacks and direct-call closure explain **all 15 functions**; the closure receipt has an empty unexplained list.

These are explicit global tables indexed by numeric event selectors. None of the 15 scoped bodies contains an indirect call, constructor/destructor, RTTI or exception pattern. No scoped SDK banner, hardware-register driver, runtime algorithm or identified middleware ABI was found. C++ can express procedural callbacks too: the measured conclusion is **compatibility with the supported game C lane**, not proof of original language from absence alone.

Keep these pools distinct when preparing source:

| Pool | Context base / count or selector | Stride / identity evidence |
|---|---|---|
| Event records | `+0x20/+0x54` | `0x208`; selector `+0x200`; state/phase/subphase bytes `+0x90/+0x91/+0x92` |
| Entities in F8 flag helper | `+0x0C/+0x40` | `0x7C8`; `fn_8011C894` checks flags `+0x8C` and ID halfword `+0x7B8` |
| Actors counted/found by F9/FB/FC | `+0x04/+0x38` | `0x1270`; `fn_8009F76C/0x8009F844` check active bit and type byte `+0x94` |
| Secondary actor pool in FB/FC | `+0x08`, indices `+0xC70/+0xC6C` | `0xA88`; common helper accesses each entry's pointer `+0x780` |

The shared context pointer is **`0x803381B0`**. Shared actor storage **`0x802C6280`** includes position floats `+0x184/+0x188/+0x18C`. Common offsets do not make these distinct records interchangeable structs.

## Observations: large handlers and every helper family

### F8: actor, camera and voice scene, 0x8017B1BC..0x8017D9D0

The entire 10,032-byte `fn_8017B1BC` was inspected. Its byte-state switch at `+0x90` has **48 values**: `0..8`, `20..30`, `40..45`, `60..70`, `80..87`, `100`, `101`, `110` (decimal). [The survey](f8-state-survey.md) records every entry, tests, callees and stores, including branches into shared blocks.

Initialization **`0x8017B40C..0x8017B918`** creates seven linked actors at event `+0xE0..+0xF8`, coordinates them with shared actor `0x802C6280`, sets visibility/action flags, attaches nodes via `fn_800EA618`, configures camera through `fn_800050EC/0x80004FF8`, and calls voice setup **`fn_8012A368` at `0x8017B8EC`**. Multiple `fn_8009FEC0` calls select actor IDs and control settings. Later phases repeatedly couple actor actions `fn_800F93A4/0x800E348C`, voice timing `fn_8012A5D0/0x8012A650`, timed descriptors `fn_801920D0`, and short counter `+0x9C`.

Concrete control/data chains:

- **`0x8017BAD4..0x8017BAE4`** passes table `0x80248110`, count 1, flags 0 to `fn_801920D0`, which stores count/table at context `+0x524FC/+0x52500` and clears its cursor/timer. Updater `fn_801920F4` indexes **12-byte rows**, compares start time and sends row words `+8/+4` to `fn_8018B2E8` at **`0x80192178`**. That callee creates an effect/resource through `fn_800C5228` at `0x8018B384`, then stores duration at result `+0x228`. Resource IDs around `0x400` and language-related gating support a **subtitle/caption timing hypothesis**; displayed text and asset identity remain unrecovered.
- **16 directly referenced descriptor objects** occupy `0x80248110..0x802482E4`, **39 rows** in total. At `0x80248110`, the row is `[0,106,0x45D]`; `0x80248134` has five rows. Full words and setup PCs are preserved in the table artifact. Attribution uses references rather than adjacency.
- **`0x8017BE90/0x8017BF20/0x8017D0E0/0x8017D384`** call the only scoped helper `fn_8017D8EC`, preserving ignored first argument `r3` and selecting clear/set through `r4`. It looks up entity IDs **3,4,5,0x31** and changes bit 4 at `+0x8C`. This is the **228-byte exact probe**. The entity layout was checked against its callee and existing entity-lookup source/research.
- `fn_8018ADAC`, called at entry **`0x8017B200`**, checks controller/input state and can force state 100 with a transition. F8 state 100 increments to 101; state 101 calls `fn_8018AF60`. State 110 at **`0x8017D878`** starts a final transition, sets context `+0x15D=4`, restores through `fn_8018A744`, resets the event, and invokes stage setup with argument 6.

**Hypotheses and limits:** voice synchronization, staged actor animation and skip handling support “scripted scene/cinematic.” Character names, stage identity, dialogue meaning and original file are unproved. The final argument 6 does not identify the whole scene. The 10 KB body itself has no exact C match; its disposition combines inspected behavior/codegen with the helper proof and two independent state-machine proofs elsewhere in this group.

### F9/FA/100/101/103: spawn and scene-event callbacks

All five roots and their two local helpers were inspected, including the full **1,412-byte F9** and **1,180-byte FA** bodies. The [function map](function-map.md) accounts for every function and its boundaries.

- **F9, `fn_8017D9D0`:** five-state `+0x90` switch; context `+0x144` mask `0x40000000` cancels at `0x8017DA3C`. It copies vectors `[0,1300,10050]` and `[0,900,7130]` from **`0x8020C340/0x8020C34C`**, spawns type `0xCF`, replenishes after count/type checks, and advances after five successful iterations. Later phases wait for CF disappearance, spawn D0, wait again, spawn D8, and update context `+0xA90` trigger flags.
- **`fn_8017DF54`:** six calls from F9 copy vectors to actor `+0x7AC/+0x7C4` and float `f1` to `+0x9D8`. “Path endpoints” would be a stronger, unproved interpretation of those vectors.
- **`fn_8017DF94`:** called at **`0x8017DE64/0x8017DF3C`**; accumulates event `+0xB0` with context delta `+0x52484`, waits past **180**, and chooses the nearest Z among **`[10700,11700,12700]` at `0x8020C394`** to shared actor `+0x18C`. Its signed-short three-entry loop, type DB spawn and timer reset establish a periodic nearest-lane spawn helper. Raw float bytes resembling short ASCII provide no string evidence.
- **FA, `fn_8017E0C8`:** nested major/phase switches, linked actor `+0xD8` created as type A2, cancellation/completion flags, two camera presets, timed actor-Y motion, sound and final restoration/reset. `fn_800FE8C0` changes bytes `+0x90/+0x91` and resets `+0x92/+0x93` at several transitions; it is a procedural state helper.
- **101, `fn_8017E564`:** finds actor types 89/0C, uses halfword state `+0x1A0`, and calls common sequence router **`fn_8018F640` at `0x8017E5EC`**. That router invokes separately researched phases `0x8018F740/0x80190690/0x801908C8`, proving a relationship across containers. Another path converts signed-short phase `+0x1A4`, multiplies by pi and divides by 180, calls double math helper **`func_801B5398` at `0x8017E684`**, adds its result to actor Y and wraps at 360. Quadrant reduction in the external callee supports a **sine-like hypothesis**; no external-source identity comparison or rename is claimed. Displacement is passed to node update `fn_800E9730` at `0x8017E704`.
- **100, `fn_8017E720`:** prepare, start transition handle, wait. Completion restores controls, sets context `+0xC97=1` and `+0x158/+0x159=6/2`, then increments phase. The entire three-state callback is an **exact 216-byte C probe**.
- **103, `fn_8017E7F8`:** four-phase actor/camera controller, type A2, context `+0x13C` bit `0x8000`, timed shared-actor Z thresholds, restoration and event reset. State and actor flags use ordinary direct accesses throughout.

Numeric callback identities are recovered. Labels such as “scene,” “wave,” “camera preset” and “bobbing” are reconstructed observations/interpretations; no game character or original filename is assigned.

### FB/FC: related actor-motion and wave controllers, 0x8017E9D4..0x80180030

Full **1,828-byte `fn_8017E9D4`** and **1,696-byte `fn_8017F504`** bodies share vector literals **`0x8020C458/0x8020C464`**, respectively `[0,-200,-340]` and `[0,-200,340]`. Both have major states 0..2, nested phases 0..7, links `+0xD8/+0xDC`, staged Z-dependent spawns, camera setup, two calls to `fn_8017FE64` with modes 0/1, and a phase waiting for completion `+0x204`. During phases 1..6 they update two secondary links around the moving actor's Z through `fn_8017FE10`.

- **`fn_8017F0F8`**, only called at **`0x8017F004`**, has halfword state `+0x1A0` through 8, counter `+0x1A2`, active-type caps and modulo-three Z lanes. It progresses through types **C2,0B,0C,0F**, with batches **6,2,2,3**, waits for absence between batches and sets `+0x204=1`. Successful spawns invoke adjustment helper `fn_8018B6EC`.
- **`fn_8017FBA4`**, only called at **`0x8017FAE0`**, spawns type **0D** in modulo-three lanes. Its third iteration branches on signed context byte **`+0xF1 > 1`**, optionally making an extra actor. Three successful primary iterations advance state and set completion. Difficulty variation is a hypothesis for that context byte, not a recovered name.
- **`fn_8017FE10`** uses the 0xA88-stride pool and two indices, null-checks each entry/pointee, and stores `f1/f2` at pointee `+4`. The Z-limit interpretation follows callers passing moving actor Z minus/plus a literal. The pointee's full structure and field meaning remain unresolved.
- **`fn_8017FE64`**, called at **`0x8017EE40/0x8017EF40/0x8017F97C/0x8017FA3C`**, has three subphases at `+0x92`. It sets camera-related floats `[-120,-100,-200,-0.95,250]`, accumulates timer `+0xA4`, adds two extra sequential deltas if context `+0xAA4 & 0x08000000`, waits past 60, selects action **1 or 3** from `r4`, invokes audio helper `fn_80129D10(1,6)`, restores camera and advances parent phase through `fn_800FE8C0`. This entire **460-byte function** is the primary exact C probe.

A real connection crosses those internal families: **`0x8017EFDC`** loads selector **0x101**, and **`0x8017EFE4`** calls `fn_8018B500`. The callee scans existing 0x208-byte event records by selector `+0x200` and sets active bits when `r5` is nonzero. This **enables existing event-101 records**; it does not allocate or directly call them. Both FB/FC eventually test MSB-first context `+0xA90` trigger bits indexed by linked actor byte `+0x95`, tear down camera and reset the event.

## Boundaries and alternatives

**Left edge, `0x8017B1BC`:** preceding 56-byte `fn_8017B184` is independently registered as **F7 at `0x802499A8`**. It passes tables `0x80248104/0x802480FC`, mode 1, variant 1 to `fn_8018D1FC` at `0x8017B1A8`. F8 begins a separate 48-state controller with seven actor links. No direct edge from F7 into scoped bodies was found. This supports callback-group ownership, not an original translation-unit boundary.

**Right edge, `0x80180030`:** this begins **event 102**, registry entry **`0x802499D4`**. Its full 1,592-byte body and 664-byte helper `fn_80180668` were checked. It manages its own four linked type-B3 actors, transitions, flags and spatial-trigger helpers `fn_80193028/0x80192EDC`. It does not continue `fn_8017FE64`, which returns normally at `0x8018002C`. No scoped helper calls from the right neighbor were found. The wider event cluster continues into adjacent containers.

**Why one unit:** plausible internal edges are `0x8017D9D0` after F8 and `0x8017E9D4` before the related FB/FC pair. These are useful family annotations, but source-path, link-map and separately measured toolchain evidence do not establish original files there. Splitting each middle callback would create speculative tiny units. FB also activates event 101 in that middle; 101 delegates to common sequence machinery outside scope. Shared layouts, APIs, literals and registration support one modest 15-function ownership group. Future research may refine it. The old numbered container does not establish one original source file.

## Strings, constants and retained data ownership

No directly referenced diagnostic string, pathname, SDK banner or assertion was found among **241 referenced symbol addresses**. Checks use actual referencing PCs and symbol extents. Three-byte float fragments are excluded as string evidence.

The meaningful transitive path is **`voice/st0?_xa.sbb` at `0x80206520`**, referenced by `fn_8012A368` at **`0x8012A38C/0x8012A394/0x8012A398`**. That callee patches filename digits from context and calls voice/stream APIs. It supports the F8 voice-scene interpretation, without recovering this region's filename/compiler from the sound subsystem.

| Address / current ownership | Observation and ownership hypothesis limits |
|---|---|
| `0x8020C1B8..0x8020C340`, original unknown `.rodata` | F8 camera, timing, conversion and actor-position literals |
| `0x8020C340..0x8020C3B0`, same owner | F9 vectors, lane-Z array and timer/spawn constants |
| `0x8020C3B0..0x8020C458`, same owner | FA/101/103 camera/actor/math literals; event 100 needs no literal table |
| `0x8020C458..0x8020C56C`, same owner | FB/FC shared vectors, Z thresholds and wave/transition constants |
| `0x80248110..0x802482E4`, `main_data .data` | 16 directly referenced timed-resource tables; likely caption/voice-related, assets unexamined |
| `0x802495CC..0x80249A44`, `main_data .data` | shared event registry; eight entries target scoped functions |
| `0x802C6280`, `main_data .bss` | shared actor storage |
| `0x803381B0`, `main_data .sbss` | shared context pointer |

These are reference-based research annotations only. **Retain all data ownership**, including entire original `.rodata [0x8020C1B8,0x8020C56C)` under `unknown/game_or_lib_1_1`. Some constants have multiple users, and registry ownership is broader than this group. JSON and split fragment contain no data assignments.

## Compiler evidence and reproduction

All families have explicit game responsibilities: byte-state callbacks, actor pools/resource types, scene/camera controls, progression bits and voice/timer tables. Supporting codegen includes `stwu`-first prologues, 8-byte-compatible stack frames, r9/r10/r11 temporaries and grouped `stmw/lmw` saves across large handlers. The 0x18-byte F103 and 0x58-byte F8 frames fit that family. Fingerprints alone are insufficient; three fresh nontrivial C matches supply measured compatibility.

| Function | Behavior reproduced | Exact bytes | Current experiment ID |
|---|---|---:|---|
| `fn_8017D8EC` | branching flag set/clear through four entity lookups; ignored r3 retained | 228 | `cbf23c18bb79417aa65ba294e91e032c` |
| `fn_8017E720` | three-state transition start/wait, handle and stage bytes | 216 | `716db3b4f3ba4d2d94e1becc0ad2d3f3` |
| `fn_8017FE64` | three-subphase camera/timer/action sequence, literals, accelerated timer and parent-phase reset | 460 | `afa86d97e171440b8fcbdc92c05e0635` |

Each ordinary `tools/decomp_function.py try` receipt records **prodg**, **3.9.3**, **`["-c","-O3"]`**, equal sizes, **zero differing bytes** and identical target/relocated SHA256s. Expected instructions also equal the DOL. No inline assembly, operand masking, expected-byte patching or alternative flags/compiler were used. These show compatibility, not unique historical compiler identity.

The first FE64 candidate had the correct 460-byte size with 27 different bytes. Natural field order for independent camera stores and passing `++event->phase` in the state-helper call recovered the original schedule/argument evaluation. Earlier mismatches remain in scratch and are not proofs. D8EC was freshly rechecked after replacing an initial misleading event-record label with the known entity layout; the listed receipt is for current source/header. Simple vector-copy DF54 and float-store FE10 were inspected as context, not used as easy compiler probes.

Reproduce from this workspace:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_1_1 fn_8017D8EC
python3 tools/decomp_function.py try unknown/game_or_lib_1_1 fn_8017E720
python3 tools/decomp_function.py try unknown/game_or_lib_1_1 fn_8017FE64
python3 research/regions/unknown_game_or_lib_1_1-a83df1d0/validate.py
```

Current C/headers/notes remain under `scratch/unknown/game_or_lib_1_1/`; no `init` or promotion was used. Copies and compact receipts are in `probes/<function>/`. Binary comparisons remain generated artifacts. Headers are reconstructed partial views except the entity-lookup record. They do not establish complete shared types. Caller/callee evidence supports probe arguments, including mixed register classes and ignored parameters. Called helpers' return values are unused; source-level return types still need recovery before shared declarations are finalized.

External math-runtime and sound calls do not classify these callers as runtime or C++. No scoped library/SDK/middleware provenance is claimed, and no unsupported adapter is required for their proposed game C lane on this evidence.

## Admission plan and specific unresolved work

All **15 functions** have explicit game C dispositions in the function map. The single segment's primary probe is **`fn_8017FE64`**, 460 bytes. Recommend **`factory_ready: true` for independent review**. This proposes admission, without promoting probes or claiming exact source recovery for the large handlers.

The reviewer should recompile all three proofs and challenge the language, grouping and boundary claims against original assembly/xrefs. The harness owns text application, data retention, new INCLUDE_ASM/scaffold generation, exact ownership/history preservation, baseline/changed native DOL comparisons and original-DOL checksum verification, then inventory synchronization while canonical work is idle. No existing source, history or replacement may be overwritten.

Specific next investigations:

1. **F8:** decode the voice bank and timed resource IDs to recover scene/dialogue identity. Recover precise actor/action/resource prototypes before lifting the 10 KB switch, using the 48-state survey and skip path. Keep entity, event and actor pool layouts distinct.
2. **F9:** identify CF/D0/D8/DB assets and inspect consumers of actor `+0x7AC/+0x7C4/+0x9D8` to establish vector meanings. Preserve signed-short lane/index behavior and trigger-bit orientation. A fresh DF94 float/loop C probe would strengthen independent family coverage; after three cross-family proofs and the inspected game context it is not a missing admission prerequisite.
3. **FA/100/101/103:** identify A2 and variants through resource loading, resolve next-stage bytes, and reconcile F101 with the common sequence tail at `0x8018F740`. Confirm the external math helper's source identity separately if naming it.
4. **FB/FC:** identify moving types 20/86 and secondary-pool objects; resolve `+0x780/+4` rather than assuming a complete bounds struct. Trace writers of context `+0xF1` before calling it difficulty. Preserve B500's enable-existing-record behavior and ignored parameter in shared declarations.
5. **Wider ownership:** investigate F7/102 and surrounding cohorts for original module evidence. Refine this coarse unit with a separate migration plan where history/source already exists. Infer no data moves from the text proposal.

Validation is recorded in [coverage.json](coverage.json). Full native relink verification remains pending the harness application workflow.
