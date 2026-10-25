# Region identification and factory admission proposal

Propose **one reconstructed game C unit**, `game/stage_scene_events_f8_103`, covering exactly `.text [0x8017B1BC,0x80180030)`: **15 functions, 20,084 bytes (0x4E74)**. Three freshly recompiled ordinary C probes reproduce **904 original linked instruction bytes exactly** under pinned **ProDG 3.9.3 `-c -O3`**. Primary admission probe **`fn_8017FE64` is 460 bytes**. Recommend `factory_ready: true` for independent review; no splits or probes were applied or promoted.

| Proposed unit | Start inclusive | End exclusive | Functions / bytes | Category | Confidence | Disposition |
|---|---|---|---:|---|---|---|
| `game/stage_scene_events_f8_103` | `0x8017B1BC` | `0x80180030` | 15 / 20,084 | `game_c` | medium | Proposed pinned-lane admission; primary `fn_8017FE64` |

The name is **newly assigned from observed responsibility**, not a recovered filename. Measured hexadecimal event selectors are **F8, F9, FA, FB, FC, 100, 101, 103**; the suffix records their extremes, not every intervening selector. Callback identities and field operations have direct evidence; scene identities, original types, source-file organization and unique historical compiler release remain unresolved. Medium confidence describes this coarse ownership decision. No unexplained or compiler-uncertain remainder was found.

The [proposal](proposal.json) and [split fragment](proposal.splits.txt) cover text exactly in ascending order. The [function map](function-map.md) gives every extent, disposition and suggested descriptive name. **All current data ownership is retained**, including the original unknown container's `.rodata`.

## Provenance and fresh evidence

Read `AGENTS.md`, `research.md`, the identification skill, current `config/GVJE08/{config.yml,splits.txt,symbols.txt,compiler.json}`, and the latest shared journal with `python3 tools/decomp_journal.py show`. Relevant prior reports were read before interpreting the binary:

- [The earlier report for this exact scope](../unknown_game_or_lib_1_1-a83df1d0/report.md) supplied grouping hypotheses, analysis generators and three saved probe candidates. This session adapted its generators locally, inspected bodies/relationships again, restored the candidates into original-unit scratch and obtained fresh compiler receipts. Historical success claims were not accepted as current byte proofs.
- [Entity lookup](../game_systems_2.md), checked against current `src/game/entity_lookup.c` and original callee instructions, separates the 0x7C8 pool from event/actor records.
- [Earlier stage events](../unknown_game_or_lib_0_1_2-99179c79/report.md) locates the registry/dispatcher; [adjacent event helpers](../unknown_game_or_lib_1_2_1-62dccd43/report.md) traces the external sequence router and timed-resource services.

Primary inputs are existing original split assembly/object `build/GVJE08/{asm,obj}/unknown/game_or_lib_1_1.{s,o}`, related original split assembly, authoritative symbols and `out/P-GVJE/sys/main.dol`. Its SHA1 is **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**, matching GVJE08 provenance. **All 15 scoped extents and 72 saved related-body checks agree with its bytes (65 outside functions and seven overlapping scoped helpers).** No Ghidra database, decompiler names or external source identity was used.

The generated-assembly census covers **5,778 functions**, with **431 scoped direct call sites to 59 distinct targets**, including **20 internal sites**. No outside direct call into this scope was found. Eight aligned initialized-data pointers point to its eight registered callbacks; their local call closure explains all 15 functions. This census does not exclude computed, unaligned or dynamically constructed pointers and does not enumerate every runtime caller.

Durable evidence:

- [Complete function map](function-map.md), [48-state F8 survey](f8-state-survey.md), [compiler proofs](compiler-probes.json), [probe C/headers/notes](probes/), [coverage/plan validation](coverage.json).
- Generators: [analyze.py](analyze.py), [evidence.py](evidence.py), [supplement.py](supplement.py), [state_survey.py](state_survey.py), [map_functions.py](map_functions.py), [archive_probes.py](archive_probes.py), [archive_unmatched.py](archive_unmatched.py), [validate.py](validate.py).
- Generated local [scope assembly](artifacts/region.s), [related assembly](artifacts/related.s), [inventory](artifacts/inventory.json), [related byte checks](artifacts/related-byte-validation.json), [callers](artifacts/callers.json), [callback closure](artifacts/event-reachability.json), [pointer sites](artifacts/function-pointer-xrefs.json), [symbol data with referencing PCs](artifacts/symbol-data.json), [shared-data users](artifacts/shared-data-xrefs.json), [timed-resource rows](artifacts/timed-resource-rows.json) and [codegen census](artifacts/codegen-census.json).

Disassembly, inventories, tables and compiler binaries under `artifacts/` are generated local evidence. Reports, proposals, generators, probe inputs and compact receipts are the durable deliverables. The explicit session scope supersedes the skill's usual shared-index update. No shared research file or journal entry was edited: no rare new reusable finding was established.

## Observations: registry, records and callers

Table **`0x802495CC`** has 286 four-byte entries, extent `0x478`. Dispatcher **`fn_80189D78`** obtains pool/count from context `+0x20/+0x54`, checks flags `+0x8C`, reads selector `+0x200` at **`0x80189DD0/0x80189DFC`**, indexes the registry at **`0x80189DDC/0x80189E08`**, calls through LR at **`0x80189DE4/0x80189E10`** and advances **0x208 bytes** at `0x80189E18`. Its direct caller is `fn_80189D1C` at `0x80189D60`. Independently, `fn_8019CF9C` clears 0x208 bytes at `0x8019CFB4..0x8019CFC4` and writes `+0xCF=-1`.

| Selector | Registry entry | Callback / local family |
|---|---|---|
| `0xF8` | `0x802499AC` | `fn_8017B1BC`, actor/voice/camera scene; helper `fn_8017D8EC` |
| `0xF9` | `0x802499B0` | `fn_8017D9D0`, actor waves; helpers `fn_8017DF54/DF94` |
| `0xFA` | `0x802499B4` | `fn_8017E0C8`, actor/camera sequence |
| `0xFB` | `0x802499B8` | `fn_8017E9D4`, motion/waves; helper `fn_8017F0F8` |
| `0xFC` | `0x802499BC` | `fn_8017F504`, related motion/waves; helper `fn_8017FBA4` |
| `0x100` | `0x802499CC` | `fn_8017E720`, stage transition |
| `0x101` | `0x802499D0` | `fn_8017E564`, vertical actor motion/common sequence |
| `0x103` | `0x802499D8` | `fn_8017E7F8`, actor/camera sequence |

FB/FC also share final helpers `fn_8017FE10/FE64`. None of the 15 scoped bodies contains an indirect call. The entry points are selected by a global table and numeric record selector, not a measured per-instance virtual table.

| Storage | Addressing | Distinct layout evidence |
|---|---|---|
| Event pool | context `+0x20/+0x54` | 0x208 stride, selector `+0x200`, state bytes `+0x90..+0x93` |
| Entity lookup pool | context `+0x0C/+0x40` | 0x7C8 stride, flags `+0x8C`, halfword ID `+0x7B8`; `fn_8011C894` |
| Counted/found actors | context `+4/+0x38` | 0x1270 stride, active mask 1, type byte `+0x94`; `fn_8009F76C/F844` |
| Secondary pool | context `+8`, indices `+0xC70/+0xC6C` | 0xA88 stride, pointer `+0x780`; `fn_8017FE10` |

Context pointer **`0x803381B0`** and shared actor storage **`0x802C6280`** are widely used across the game, not exclusive module identifiers. Within scope, 12 functions reference the context and five reference that actor storage. Similar offsets do not make these pools interchangeable types.

## Observations: large controllers and every helper family

### F8: `[0x8017B1BC,0x8017D9D0)`

The 10,032-byte controller has **48 distinct dispatched byte states**: `0..8`, `20..30`, `40..45`, `60..70`, `80..87`, `100`, `101`, `110` (decimal). The branch tree at `0x8017B208..0x8017B40C` was interpreted for every byte value. All state blocks were structurally surveyed; initialization, middle voice/action phases, entity flag operations, skip and exits were inspected in original instructions. The survey records entries, tests and callees, not recovered C or a complete dynamic state graph.

Initialization **`0x8017B40C..0x8017B918`** creates **seven linked actors at `+0xE0..+0xF8`**, configures actor types/actions/visibility, attaches nodes through `fn_800EA618`, and sets camera-like channels through `fn_800050EC/0x80004FF8`. **`0x8017B8EC` calls voice setup `fn_8012A368(1)`**. Later states couple counter `+0x9C`, actor actions `fn_800F93A4/0x800E348C`, voice start/poll helpers `fn_8012A5D0/A650` and timed-resource scheduling `fn_801920D0`.

At **`0x8017BAD4..0x8017BAE4`**, it passes table **`0x80248110`**, count 1 and flags 0 to the scheduler. **16 referenced tables contain 39 three-word rows**: start, duration and resource ID. The first is `[0,106,0x45D]`; `0x80248134` has five rows. Updater `fn_801920F4` walks 12-byte rows and passes row `+8/+4` to `fn_8018B2E8` at **`0x80192178`**. That callee creates a resource/effect at `0x8018B384` and writes its lifetime at result `+0x228` at `0x8018B3BC`.

**`0x8017BE90/0x8017BF20/0x8017D0E0/0x8017D384`** call the 228-byte helper `fn_8017D8EC`: retain unused `r3`, test `r4==1`, look up entity IDs **3,4,5,0x31** and set/clear **mask `0x4`** at entity `+0x8C`. This is mask 4 (zero-based bit 2), not zero-based bit 4. The helper's whole C body matches exactly. F8 also manipulates the same entity flags inline.

Entry call **`0x8017B200`** reaches `fn_8018ADAC`. Its controller/input test can force state 100 at `0x8018AE58`, clear phase/subphase, start a transition and stop voice playback. F8 state 101 calls `fn_8018AF60`; state 110 at `0x8017D878` starts a transition, writes context `+0x15D=4`, restores through `fn_8018A744`, resets the record and invokes stage setup with argument 6.

**Hypotheses/limits:** synchronized voice, actor choreography and skip handling support “scripted scene.” Timed resources `0x400..0x423/0x45B..0x45D`, language-related gating and lifetimes support a **caption/subtitle hypothesis**; assets were not decoded to prove it. Character names, dialogue, scene identity and filename remain unknown. Argument 6 does not identify the whole scene. The 10 KB controller itself has no exact C replacement.

### F9 and helpers: `[0x8017D9D0,0x8017E0C8)`

The full 1,412-byte F9 controller uses five states, cancellation through context `+0x144 & 0x40000000` at `0x8017DA30..0x8017DA3C`, and actor counts/lookups/spawns. It copies vectors **`[0,1300,10050]` / `[0,900,7130]`** from **`0x8020C340/0x8020C34C`**. It creates/replenishes type CF, then introduces D0 and D8 after absence checks, updating context `+0xA90` trigger bits.

**`fn_8017DF54`, 64 bytes**, called six times, copies two vectors to actor `+0x7AC/+0x7C4` and stores `f1` at `+0x9D8`. “Path endpoints” or “speed” would require tracing consumers; those meanings are not claimed.

**`fn_8017DF94`, 308 bytes**, called at **`0x8017DE64/0x8017DF3C`**, adds context delta `+0x52484` to timer `+0xB0`. After **180**, a signed-short loop chooses the nearest Z from **`[10700,11700,12700]` at `0x8020C394`** to shared actor `+0x18C`, with initial minimum **30000**. It spawns type DB at Y=700/selected Z and resets the timer regardless of spawn success. Callee `fn_8009F3C4` confirms eight integer and four float argument registers. A new DF94 C attempt remains unmatched, and supplies no admission credit.

**Correction to the earlier report:** the F9 count at **`0x8017DD5C..0x8017DD70`** increments whenever state 1 sees exactly one CF actor. Lookup failure and replacement-spawn failure also reach it. “Five successful iterations” was too strong: transition occurs after count >4 without requiring every replacement allocation to succeed.

### FA, 101, 100, 103: `[0x8017E0C8,0x8017E9D4)`

- **FA / `fn_8017E0C8`, 1,180 bytes:** nested state/phase switches create an A2 actor at `0x8017E190`, store link `+0xD8`, check persistent/trigger flags, stage two camera presets at `0x8017E2B8/0x8017E45C`, move actor Y using `+0x188/+0x7B0`, issue audio calls and restore/reset at `0x8017E530..0x8017E54C`. `fn_800FE8C0` writes state/phase and clears subphase bytes; its body has no class dispatch.
- **101 / `fn_8017E564`, 444 bytes:** finds types 89/0C, uses halfword state `+0x1A0`, and calls **`fn_8018F640` at `0x8017E5EC`**. That router selects external phases `0x8018F740/0x80190690/0x801908C8`. A signed-short angle `+0x1A4` is converted, multiplied by pi/divided by 180 before **`func_801B5398` at `0x8017E684`**; its result is added to actor Y, the phase wraps at 360, and a displacement vector reaches node update `fn_800E9730` at `0x8017E704`. Quadrant reduction in the external math routine supports a sine-like hypothesis, not a newly proved runtime symbol identity.
- **100 / `fn_8017E720`, 216 bytes:** three-state prepare/start/wait; transition handle `+0x198`, completion through `fn_800E2A20`, restore through `fn_8018A744`, then context `+0xC97=1`, `+0x158=6`, `+0x159=2` and phase increment. Entire body is an exact C probe.
- **103 / `fn_8017E7F8`, 476 bytes:** four phases, A2 actor, context `+0x13C & 0x8000` completion/cancellation, camera setup, timed shared-actor Z movement, restoration/reset at `0x8017E99C..0x8017E9BC`.

All bodies use the same application-level event ecosystem. Numeric selectors are observed; “scene,” “bobbing,” and “camera” are reconstructed responsibility labels. Exact actor and destination identities remain unresolved.

### FB/FC and shared tail: `[0x8017E9D4,0x80180030)`

The full **1,828-byte FB** and **1,696-byte FC** controllers use major states 0..2, nested phases 0..7, links `+0xD8/+0xDC`, motion-dependent spawns, camera/audio control and completion word `+0x204`. They share vectors **`0x8020C458/0x8020C464 = [0,-200,-340]/[0,-200,340]`**, attachment setup for the 0xA88 pool and both final helpers. Large-body state/flag structure agrees with the ecosystem of the exact helper; scoped virtual calls, constructors, RTTI and exception machinery were not found.

- **`fn_8017F0F8`, 1,036 bytes**, called at `0x8017F004`: halfword state `+0x1A0`, counter `+0x1A2`, actor types **C2/0B/0C/0F**, successful batches **6/2/2/3**, modulo-three Z lanes, active-type caps and absence checks. Successful spawns use adjustment helper `fn_8018B6EC`; final `+0x204=1` is written at `0x8017F4EC`.
- **`fn_8017FBA4`, 620 bytes**, called at `0x8017FAE0`: type **0D** modulo-three lanes. Third primary iteration tests signed context **`+0xF1 >1` at `0x8017FC3C..0x8017FC48`**, optionally spawning a second actor. Three successful primary allocations complete the sequence. Calling `+0xF1` difficulty remains a hypothesis until its writers/assets are traced.
- **`fn_8017FE10`, 84 bytes:** computes two 0xA88-stride entries using indices `+0xC70/+0xC6C`, checks their addresses and pointer `+0x780`, and writes pointee `+4` from `f1/f2`. Callers **`0x8017F02C/0x8017FB08`** pass moving-actor Z minus/plus a literal, supporting a lower/upper Z-limit role. Exact pointee type, field meaning and index validity remain unresolved.
- **`fn_8017FE64`, 460 bytes**, called at **`0x8017EE40/0x8017EF40/0x8017F97C/0x8017FA3C`**: primary exact probe. Three subphases at `+0x92` set camera-related floats **[-120,-100,-200,-0.95,250]**, accumulate timer `+0xA4`, and add two further sequential deltas when context `+0xAA4` has mask `0x08000000`. At >60 it selects actor action 1/3 from `r4`, invokes `fn_80129D10(1,6)`, waits again, restores camera and advances parent phase through `fn_800FE8C0`. C preserves addition order.

FB ties the middle family to the final pair: **`0x8017EFD8` loads selector 0x101** and **`0x8017EFE4` calls `fn_8018B500(0x101,3,1)`**. That helper scans existing 0x208-byte records by selector `+0x200` and ORs active mask 3. It **enables existing event-101 records**, rather than allocating them or directly invoking F101. Both controllers eventually test MSB-first context `+0xA90` bits indexed by linked actor `+0x95`, then release camera/event state.

## Boundaries and alternatives

**Left `0x8017B1BC`:** preceding 56-byte **`fn_8017B184` is F7**, registry entry **`0x802499A8`**. It passes tables `0x80248104/0x802480FC`, mode 1/variant 1 to `fn_8018D1FC` at `0x8017B1A8`, then returns at `0x8017B1B8`. F8 starts its own controller/helper family. No direct edge from F7 into scoped bodies was found. This supports a scope/ownership edge, not a historical translation-unit boundary.

**Right `0x80180030`:** FE64 returns normally at `0x8018002C`. Following **`fn_80180030` is event 102**, entry **`0x802499D4`**. Its full 1,592-byte body and 664-byte helper `fn_80180668` were inspected/byte-checked. It has four type-B3 links, its own phases, transition handles, actor motion and spatial-trigger helpers `fn_80193028/0x80192EDC`. Neither calls scoped helpers. The wider event cluster continues across this numbered-container edge; no library boundary is claimed.

Possible internal family cuts are **`0x8017D9D0`** after F8 and **`0x8017E9D4`** before FB/FC. Both sides were inspected. They are useful annotations, but separate source files or compiler discontinuities are not evidenced. The middle callbacks are small related scene events, and FB explicitly enables event101. One modest 15-function group preserves whole callback/helper families without speculative file fragmentation. Later refinement needs fresh ownership evidence and preservation of any source/task history created by admission.

## Strings, constants and retained data

**No directly referenced diagnostic, pathname, assertion or SDK banner was found among 241 distinct scoped symbolic addresses**, using symbol extents and referencing PCs. Short printable float fragments were rejected. This limits original-file identification; it does not exhaust arbitrary indirect asset decoding or dynamically formed strings.

The transitive string **`voice/st0?_xa.sbb` at `0x80206520`** is referenced by `fn_8012A368` at **`0x8012A38C/0x8012A394/0x8012A398`**. That callee patches filename digits from context and invokes stream/voice APIs. It supports F8 voice behavior without identifying this region's exact scene, filename or language/compiler from an external sound subsystem.

| Address / current owner | Contents and ownership limits |
|---|---|
| `0x8020C1B8..0x8020C340`, original unknown `.rodata` | F8 actor/camera/timing/conversion literals |
| `0x8020C340..0x8020C3B0`, same | F9 vectors, nearest-Z table and timer/spawn constants |
| `0x8020C3B0..0x8020C458`, same | FA/101/103 camera/actor/math literals |
| `0x8020C458..0x8020C56C`, same | FB/FC shared vectors and motion/wave/transition literals |
| `0x80248110..0x802482E4`, `main_data .data` | 16 referenced timed-resource tables; 39 rows |
| `0x802495CC..0x80249A44`, `main_data .data` | shared event registry, eight scoped entries |
| `0x802C6280`, `main_data .bss` | widely shared actor storage; inferred symbol extent is not a type definition |
| `0x803381B0`, `main_data .sbss` | shared context pointer |

These are reference/current-ownership annotations, not recovered original declarations. **Retain `.rodata [0x8020C1B8,0x8020C56C)` with `unknown/game_or_lib_1_1` and all other existing data ownership.** The proposal supplies only text. Later matching may use the already-supported cross-owner literal mapper; no data movement is authorized here.

## Compiler evidence, language and limits

| Fresh ordinary C probe | Bytes | Nontrivial coverage | Current experiment |
|---|---:|---|---|
| `fn_8017D8EC` | 228 | Four lookups in each branch, mask set/clear, ignored first argument retained | `b70cdde139aa42bfb07ae17cacd29729` |
| `fn_8017E720` | 216 | Three-state callback, handle start/poll, context writes and phase increment | `f5882e3c9ce147e3bd4f6ee420dd09e9` |
| **`fn_8017FE64`** | **460** | Camera/timer/action subphases, literals, conditional sequential delta additions and parent-state call | `233206ae47cc4dbd8cbc9879dd694455` |

Every current receipt records **prodg / 3.9.3 / ["-c","-O3"]**, equal expected/actual sizes, **zero differing bytes** and identical SHA256s. Expected linked bytes independently agree with the DOL. Source/header/notes and oracle/config/object hashes are validated. The candidates are restored ordinary C, without inline assembly, operand masking, expected-byte patching or alternative flags. Notes distinguish prior search history from this session's fresh results.

ABI was checked on both sides. D8EC retains ignored `r3` because its four callers supply it; `r4` controls its branch. E720 stores/uses a word-sized handle. FE64 receives event/mode in `r3/r4` and matches parent-state argument setup to the callee. External action/audio returns are unused; final shared return declarations need recovery/reconciliation. Probe structs are partial measured views, not complete shared types.

Large bodies independently show application-specific actor kinds, explicit event states, scalar/aggregate fields, progression/trigger flags, actor pools, camera/audio and resource services. Ten scoped bodies perform floating operations. Stack-bearing functions use `stwu` first, eight-byte-compatible frames, r9/r10/r11 temporaries and grouped register saves where needed; F8 has frame 0x58 and F103 0x18. Fingerprints are supporting evidence, not unique identifiers. The 64-byte copy and 84-byte store helper were inspected as context, not used as qualifying probes.

No inspected scoped body has measured per-instance virtual dispatch, RTTI, exception machinery, SDK banners, hardware-driver responsibilities or identified runtime/middleware provenance. **Absence alone cannot prove original C**: C++ can express procedural callbacks. The conclusion is compatibility with the supported game C lane, based on complementary substantial exact C probes plus inspected large handlers and callback closure. External math/runtime or audio calls do not turn their game callers into libraries/C++.

**Additional DF94 attempt, not an exact proof:** the conventional float/explicit-absolute candidate produces 304 bytes versus 308, with 123 differing bytes. Its compiler retains a sign predicate in CR7 where the original recomputes CR0; floating allocation also differs. A same-size ternary variant measured 18 differing bytes; its ordered-comparison/CR handling still differs, and no exact or behaviorally validated replacement is claimed. A double-zero variant failed literal resolution and was discarded without tooling changes. Sources/receipts remain under [unmatched-probes/fn_8017DF94](unmatched-probes/fn_8017DF94/). No alternative compiler conclusion or admission credit follows from these failures. Recovering the original absolute-value source idiom is a concrete next experiment.

## Reproduction, admission and unresolved work

The original unit has no source scaffold. Probe `.c/.h` files were written/restored directly under `scratch/unknown/game_or_lib_1_1/`; no `init` or promotion ran. Reproduce:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_1_1 fn_8017D8EC
python3 tools/decomp_function.py try unknown/game_or_lib_1_1 fn_8017E720
python3 tools/decomp_function.py try unknown/game_or_lib_1_1 fn_8017FE64
```

Regenerate analysis with this directory's `analyze.py`, `evidence.py`, `supplement.py`, `state_survey.py`, `map_functions.py` in order; then run `archive_probes.py`, `archive_unmatched.py`, `validate.py`. Validation calls the harness's read-only `validate_plan` and checks exact ascending coverage, original bytes, name uniqueness, text-only fragment agreement, callback closure and fresh exact probe/input hashes. [coverage.json](coverage.json) records the result.

Specific remaining work:

1. **F8:** decode voice/resource assets and selector writers to identify the scene. Reconcile actor/action/voice prototypes before lifting the large switch; keep the four pool layouts distinct.
2. **F9:** identify CF/D0/D8/DB assets; trace vector consumers; preserve the corrected count/failure behavior; resolve DF94 absolute-value source shape and exact bytes with the fixed pin.
3. **FA/100/101/103:** identify A2/89/0C and destination bytes; reconcile F101's external sequence router and periodic-math ABI. Any runtime math rename requires separate provenance/source comparison.
4. **FB/FC:** identify type20/86/DC and secondary-pool pointees; trace `+0xF1` writers before calling it difficulty; preserve enable-existing event101 and MSB-first trigger semantics.
5. **Ownership:** inspect wider F7/102 cohorts for source/path/link-map evidence before finer splits/merges. No filename or data move follows from this plan. Preserve future source/history through a separate migration if ownership is refined.

The independent reviewer should freshly recompile all three exact probes, inspect the large bodies, challenge the coarse grouping and distinguish C-lane compatibility from historical-language claims. The harness owns approved application: wait for canonical work/claims to be idle; preserve existing source, symbols, replacements/history; change only text ownership; retain data; generate supported INCLUDE_ASM scaffolds; validate function ownership; pass baseline and changed full-native-DOL comparisons/original checksum; then sync factory inventory. **No completed admission or full relink is claimed here.**

This session wrote only its supplied report directory and original-unit scratch. No canonical source/symbol/split/manifest/compiler/tool/oracle/queue/shared-build edit, Ninja/full build, tool download, commit or nested agent ran. The final scope guard compares 1,634 inherited tracked-file hashes and preserves preexisting work. Full-DOL verification remains the harness's application step.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 15,
  "new_units": [
    "game/stage_scene_events_f8_103"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_1_1-154e2f83/report.md",
  "usage": {
    "input_tokens": 8305149,
    "cached_input_tokens": 8025472,
    "cache_write_input_tokens": 0,
    "output_tokens": 51262,
    "reasoning_output_tokens": 16550
  }
}
