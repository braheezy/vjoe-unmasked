# Region identification and factory admission proposal

Recommend **one reconstructed game C unit**, `game/stage_scene_events_91_f7`, for independent factory admission review. It covers **all 165 functions and 106,644 bytes** of `unknown/game_or_lib_1_0`. Four complementary ordinary-C probes reproduce **964 original linked bytes exactly** with unchanged **ProDG 3.9.3 `-c -O3`**. Complete event-registry, direct-call and static-table closure explains every function; no anonymous remainder is required on the current evidence.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Category / confidence | Factory disposition |
| --- | --- | --- | ---: | ---: | --- | --- |
| `game/stage_scene_events_91_f7` | `0x80161128` | `0x8017B1BC` | 165 | 106,644 (`0x1A094`) | `game_c` / medium | Ready for review; primary exact probe `fn_80169848`, 284 bytes |

The name describes **stage actor, environment and presentation event callbacks**. It is newly assigned, not a recovered filename. `91_f7` denotes the observed hexadecimal registry-selector envelope, not stage numbers, chronological order or a complete consecutive selector set. Selectors **9E and F3 are outside this text range**. Original source language, filenames, scene names and complete resource meanings remain unproved.

The application plan is [proposal.json](proposal.json), with the proposed **text-only** [split fragment](proposal.splits.txt). The [complete function map](function-map.md) gives every extent and reconstructed responsibility. Its [machine-readable evidence](artifacts/responsibility-map.json) preserves actual call/state/data PCs, table entries and a registry-root path for each function. This proposal has **not been applied**, and no probe has been promoted.

## Inputs, method and provenance

Read the identification skill, `AGENTS.md`, [research.md](../../../docs/research.md), the selected compiler configuration and the latest canonical journal with `python3 tools/decomp_journal.py show`. Relevant previous reports were the [left neighbor](../unknown_game_or_lib_0_1_2-99179c79/report.md), [right neighbor](../unknown_game_or_lib_1_1-154e2f83/report.md), [event services](../unknown_game_or_lib_1_2_0-49a11a06/report.md), and [shared stage-flow/effect helpers](../unknown_game_or_lib_1_2_1-62dccd43/report.md). They supplied leads, not compiler proof for this scope. Registry contents, scoped instructions, significant callees and all new probes were checked locally. Journal findings about signed-short induction variables, unused ABI arguments and labeled context pools were relevant.

Primary inputs are the original split assembly/object for `unknown/game_or_lib_1_0`, the authoritative symbol/split files, and `out/P-GVJE/sys/main.dol`, SHA-1 **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. Every scoped function is contiguous with its neighbors, and every saved instruction byte equals the DOL. Another **152 outside bodies** were retained for service/neighbor investigation: **317 bodies / 162,928 bytes total**, all checked against the DOL. This does not mean every outside body was semantically reconstructed. No Ghidra/decompiler names or external source donor were used.

[analyze.py](analyze.py) generates the full extent/call/data census; [evidence.py](evidence.py) adds symbol-sized data, callback tables, reachability and original-byte checks; [focus.py](focus.py) saves selected instruction chains/tables/strings; [map_functions.py](map_functions.py) preserves reviewed responsibility annotations. [read_evidence.py](read_evidence.py) and [skim.py](skim.py) provide local inspection views. Generated disassembly, tables and inventories remain under local `artifacts/`; source/probe inputs and compact receipts are separate.

## Observations: registry and complete functional coverage

**Registry:** `0x802495CC`, size `0x478`, contains **286 four-byte entries**. Exactly **101 entries** point into this scope: selectors **0x91..0xF7 excluding 0x9E and 0xF3**. All targets are existing function starts. The other two targets are `0x8015C7A4` and `0x80185120`; their exclusion is measured rather than an unexplained gap. See [registry](artifacts/event-registry.json) and [boundary slots](artifacts/boundary-registry.json).

**Dispatcher:** outside **`fn_80189D78`** reads context pool/count **`+0x20/+0x54`**, filters record flags **`+0x8C`**, reads selector **`+0x200` at 0x80189DD0 / 0x80189DFC**, loads the registry entry at **`0x80189DDC / 0x80189E08`**, and calls through LR with the record in `r3`. Its loop advances **`0x208` at 0x80189E18**. Reset **`fn_8019CF9C`** independently clears **0x208 bytes** and restores byte `+0xCF=-1`. These are direct layout/dispatch observations, not inferences from adjacent text.

**Closure:** 101 registry roots reach **all 165 scoped functions** through direct calls and **14 referenced static callback tables**. The whole generated-assembly scan finds **58 direct call sites into the scope**, all from scoped callers; it finds no direct outside caller. The initialized-data scan finds **159 function-pointer sites**, all at function starts: 101 registry sites plus 58 other static slots. This is static evidence, not an exhaustive claim about every possible run-time pointer. [Reachability](artifacts/event-reachability.json) records an empty unexplained list and a concrete root-to-function path for every body; [callers](artifacts/callers.json) and [pointer sites](artifacts/function-pointer-xrefs.json) retain addresses.

The callbacks use record state/phase bytes **`+0x90..+0x93`**, short counters near **`+0x9C`**, floats starting at **`+0xA4`**, consumed/completion masks and linked pointers beginning at **`+0xD8`**. Shared context pointer **`0x803381B0`** and shared actor storage **`0x802C6280`** recur throughout. Pool loops distinguish:

| Context base/count | Measured stride | Observed use here |
| --- | ---: | --- |
| `+0x04/+0x38` | `0x1270` | Active gameplay actor scans, including `0x801799C4` |
| `+0x08/+0x3C` | `0xA88` | Secondary object/actor scans and coordinate adjustment |
| `+0x0C/+0x40` | `0x7C8` | Scene records and translation matrices, e.g. `0x8016C3E4` |
| `+0x10/+0x44` | `0x388` | Effect records and ID-filtered coordinate adjustment at `0x80179E30` |
| `+0x20/+0x54` | `0x208` | Event registry records |

The journal's labeled allocation evidence supports EM/OM/SCR/ESP pool terminology; it does not recover original declarations. The bounded list helper **`fn_800EA708`** visits several pools plus the shared actor and stops after filling 256 pointers. This agrees with the **256-pointer stack arrays** and `0x418` frames in the list-processing callbacks.

### Static dispatch rather than observed class dispatch

| Static table | User / measured selection | Scoped entries |
| --- | --- | ---: |
| `0x80244190` | event97 `0x801619FC`, byte `+0x90` | 7 |
| `0x802441AC` | event92 `0x80163728`, byte `+0x90` | 3 |
| `0x80244C4C` | event9A `0x801642E8`, byte `+0x90` | 3 |
| `0x80244C58` | eventA4 `0x8016532C`, byte `+0x90` | 7 |
| `0x8020A958` | eventA3 `0x80166BE4`, copied locally, seven parallel processors | 7 |
| `0x80244C74` | eventA8 `0x80169964`, byte `+0x90` | 4 |
| `0x80244C84` | eventA9 `0x8016A20C`, byte `+0x90` | 3, plus an outside common callback |
| `0x8024555C` | eventB3 `0x8016AAC8`, byte `+0x91` | 3 |
| `0x8024557C` | eventAC `0x8016BA3C`, byte `+0x90` | 3 |
| `0x80245588` | nested router `0x8016BCD0`, byte `+0x91` | 1, plus an outside common callback |
| `0x80245E74` | eventAD `0x8016C08C`, four-iteration processor loop | 4 |
| `0x802466D4` | eventE6 `0x80178A0C`, byte `+0x90` | 8 slots / 6 distinct bodies |
| `0x802466F4` | eventE7 `0x801792DC`, byte `+0x90` | 3 |
| `0x80246700` | eventE8 `0x801798E0`, byte `+0x90` | 2 |

Actual referencing PCs and entries are in [static-callback-tables.json](artifacts/static-callback-tables.json). Table pointers come from static addresses, with record state/index selecting entries. EventA3 calls each unfinished processor with **event plus index** and checks the MSB-first completion mask at `+0x198`; it does not select just one phase. EventE6 deliberately aliases **`fn_8017816C`** in three slots. That body reads major state 3/4/5 to choose links **`+0xF0/+0xF4/+0xF8` at 0x801782A4..0x801782C0**. These are measured procedural patterns; no per-instance virtual-method table was observed.

## Observations: substantial handlers across the whole scope

The following are **reading families, not proposed extra splits**. The complete function map includes every smaller wrapper, empty callback and helper. Long handlers were surveyed through their complete control/call/store traces and focused instruction blocks; asset or scene identities are not inferred from numeric ordering.

| Text interval | Functions | Representative responsibilities and instruction evidence |
| --- | ---: | --- |
| `0x80161128..0x80164BC4` | 30 | `fn_80161128` (2,064 bytes) spawns/attaches actors, transfers saved `+0x124` bits to trigger `+0xA90`, and later updates persistence. Event97's seven phases include **1,652-byte initialization**, multi-actor camera/action phases, randomized selectors and **1,412-byte completion**. Shared reset `0x801636C0` scans 14 linked actors and clears flags. `0x80163150` moves paired actors and issues positional audio. `0x80163C50` chooses actor placements using difficulty byte `+0xF1`. `0x801643C4` drives actors, transformed effects and fade/state completion. |
| `0x80164BC4..0x80168D8C` | 19 | `0x80164BC4` (1,836 bytes) is a sparse resource/actor introduction with saved registers, float motion and camera tracking. EventA4 has seven phases, including **1,832-byte `0x80165CE4`**: linked actors, randomized effect bursts, resource waits, node/vector updates and counters. EventA3's seven concurrent processors build stack-local conditions/groups, branch on difficulty, create waves, run actor/resource/camera phases, release a typeD8 actor linked at `+0xE8`, and set completion bits. These local arrays are ordinary data construction and memset calls, not observed constructors. |
| `0x80168D8C..0x8016C734` | 39 | `0x80168D8C` (2,748 bytes) populates actors/environment using saved flags and difficulty. `0x80169848` is the **exact list-processing probe**. EventA8 uses linked actors, handles and the common sequence router; A9 combines proximity, actor state and node motion. EventB3's nested phases manipulate actors/effects/audio and eventually write pending destination bytes. EventAC uses a skip/subphase router and timed resources/fades. EventAD runs four parallel condition processors. `0x8016C3E4` scans `0x7C8` scene records, selects IDs 10/5B and updates translation matrices; it remains game-specific caller code. |
| `0x8016C734..0x80171460` | 5 | **10,776-byte B8** and **7,820-byte BA** coordinate large sparse state machines. B8 updates a linked actor through double math at **0x8016C7A4..0x8016C808**, stages camera/actions/effects, uses transformed-effect helper `0x801710E8`, and schedules resource tables such as **`0x80245EC4` at 0x8016E900**. Completion enables existing B9 records at **0x8016F084..0x8016F090**, then restores actors/flags and resets. B9 `0x8016F14C` is an exact 272-byte cleanup probe. BA reuses `0x80190B90/0x80190FA4/0x801911D0/0x80191B7C/0x80191DDC`, emits effects via `0x801711C8`, branches on character index at **0x80170E48**, and finishes through `fn_80191928` at **0x801710CC**. |
| `0x80171460..0x801739A8` | 34 | Repeated actor-introduction and stage-transition pairs C2/C3, C8/C9, CE/CF and D4/D5 differ in actors/positions/resources but share procedural preparation, short waits, fade/resource polling and cleanup. Condition/group wrappers and empty callbacks are interspersed. `0x80172C68` calls external emitters **`0x8015E410/0x8015E5D8`** and processes actor lists/flags. `0x801734F0` uses rotation matrices, vector transformation, oscillatory math and a game node update. `0x80173850` propagates environment control over a bounded actor list. |
| `0x801739A8..0x801767F4` | 7 | **3,996-byte DE** and **7,440-byte E0** parallel the earlier long presentation cluster. DE uses character-selected actors through `fn_80192AA0/0x80192C20`, camera/actions and timed resources; at **0x80174844..0x80174850** it enables existing DF records. DF is a separate cleanup callback with the same sparse states as B9 and different coordinates. E0's shared transition calls are at **0x80174C84/0x80174C98**, actor interpolation at **0x80174CE4**, and completion at **0x80176728**. Actors linked at `+0xE0/+0xE4` have color/opacity-like byte updates and motion; the exact rendered scene is unresolved. |
| `0x801767F4..0x8017B1BC` | 31 | E5 spawns/configures typeA6. **3,456-byte EB `0x801768A0`** runs three-actor resource/camera/effect choreography, including several explicit matrix-based motion blocks. E6/E7/E8 have linked actor/attachment families, timed trigger responses and opposing movement/rotation; E6's shared callback demonstrates table-slot aliasing. **856-byte ED `0x801799C4`** derives relative Z displacement and scrolls selected actors, secondary objects, scene matrices and effects; effect helper `0x80179E30` is an **exact nested-loop probe**. **3,748-byte F2 `0x80179FB0`** has seven links `+0xD8..+0xF0`, character-selected resources, timers, actions, fades and cleanup. F1 `0x8017AF3C` uses unsigned PRNG modulo3 to replenish a typeCF actor with vector endpoints. F4 uses shared progression; F5 changes an entity flag; F6/F7 are condition/group wrappers. |

The game-specific nature follows these observed responsibilities and relationships, not the word `game` in the old container. External matrix, audio, memory and math calls do not make their callers SDK/runtime/middleware implementations. For example **`fn_801710E8`** builds X/Y rotation matrices, concatenates and transforms a vector, adds an origin and passes it to a game effect request. Its external callees `0x801C83C4/0x801C8A50/0x801C8C60` contain paired-single matrix/vector implementations. The scoped caller retains ordinary ProDG-style C structure; it does not embed those assembly routines.

The **character-index relationship** is independently visible in outside `fn_80192A6C`: context byte `+0x160` maps 6/7/8 to indices 1/2/3, other observed values to 0. The journal's title-menu evidence anchors this byte to character selection. Difficulty `+0xF1` is likewise already anchored by menu/store evidence, unlike some older reports' tentative “mode” wording. Neither identity recovers original scoped filenames or all actor/resource names.

## Observations: tables, literals and strings

**Condition/group content:** event93 wrapper **`0x80163BE0`** passes count **16**, condition table **`0x80244894` (192 bytes)** and group table **`0x80244814` (128 bytes)** at call **`0x80163C04`**. EventA0 passes count8 and tables **`0x802454E8/0x802454A8`** at **`0x8016A6F4`**. External processor `fn_8018D1FC` indexes **12-byte conditions / 8-byte groups at 0x8018D268..0x8018D278**, checks prerequisites/consumed/difficulty flags, and chooses three callbacks through **`0x8020CDD8`**. The first group at `0x80244814` has count3 and pointer `0x802441B8`; another at `0x802454A8` has count28 and pointer `0x80244C94`. Outside `fn_8018CA28` reads group count/pointer at `+2/+4`, advances descriptors **`0x2C` at 0x8018CAE8** and invokes actor-spawn routines. The third processor additionally implements spatial/count/timer-based wave selection. These arrays are gameplay content, distinct from timed resource schedules.

**Timed resources:** B8 table **`0x80245EC4`** has row **`[0,0x4C,0x402]`**; `0x80245EDC` has three rows, and BA table `0x80246020` carries resources **`0x42A..0x42C`**. E0 table `0x8024667C` has two rows with resources **`0x427/0x428`**. `fn_801920D0` installs table/count/options into context `+0x524F0..+0x52500`. Updater `fn_801920F4` walks **12-byte rows at 0x80192154**, compares their first word with its timer, and passes words **`+8/+4` to fn_8018B2E8 at 0x80192170..0x80192178**. Option bits shift timing by +/-10. Asset names and the complete meanings of the latter two words remain unresolved. [Selected table bytes and referencing PCs](artifacts/selected-tables.json) preserve the distinction.

**Literals:** the early exact spawn probe uses float values **0, 250, -400, 10149, -300, 4** at **`0x8020A2C4..0x8020A2D8`**. The cleanup probe restores **`[0,3000,0]`** using **`0x8020B74C/0x8020B750`**. Other scalar/vector literals feed actor placements, oscillations and camera-like channels. Their addresses/content and access instructions are measured; a coordinate does not establish a location/scene name.

**Strings:** no genuine direct source path, assertion, SDK banner or identifying string was established among **1,639 referenced symbol objects**. Forty-four printable prefixes were rejected because of direct float loads or absence of a demonstrated string consumer. For instance `0x8020A28C` is a floating constant **9051.0**, despite its short printable prefix. The raw broad scanner is retained for completeness, but conclusions use corrected symbol extents and floating-load evidence. See [direct strings](artifacts/direct-strings.json) and [rejected prefixes](artifacts/rejected-ascii.json). This limits direct identification; it does not exclude undiscovered indirect asset strings.

External effect allocator **`fn_800C513C`** references **`NO PULL ESP ==> ID[%x] ANM[%x]`** at **`0x80200890`**, through PCs **`0x800C51F8/0x800C5200`**. It supports the effect interpretation and writes source vector Z into effect `+0x48`. External audio helper **`fn_8012A368`** copies **`voice/st0?_xa.sbb`** from **`0x80206520`** at **`0x8012A38C/0x8012A394`**, replacing template bytes using context stage/character fields. These are **transitive dependency strings**, not scoped source filenames or proof of a specific stage. See [transitive strings](artifacts/transitive-strings.json).

**Data ownership stays unchanged:** 1,520 directly referenced objects lie in the original `.rodata` owner **`unknown/game_or_lib_1_0`, `[0x8020A250,0x8020C1B8)`**; 119 referenced `.data/.bss/.sbss` objects retain `main_data` ownership. The copied callback table at `0x8020A958` is part of that existing rodata. Static state, condition/group and resource tables remain in `main_data`, as do global context/shared actor storage. [Symbol-sized data and owners](artifacts/referenced-symbols.json) and [shared xrefs](artifacts/shared-data-xrefs.json) are evidence, not a proposal to repartition data.

## Boundaries and alternatives

**Left, `0x80161128`:** previous **`fn_8015FF04`**, independently registered as event8F at **`0x80249808`**, ends exactly here. New `fn_80161128` is event91 at **`0x80249810`** and begins its own two-state persistent actor/environment initializer. Both sides were inspected and their saved bytes checked. This is a complete callback edge within the continuing event ecosystem, not a compiler or original translation-unit boundary. Event90 is earlier in text, illustrating non-monotonic ordering.

**Right, `0x8017B1BC`:** final 56-byte **`fn_8017B184`**, eventF7 at **`0x802499A8`**, passes one condition/group pair to `fn_8018D1FC` at **`0x8017B1A8`**, then returns at **`0x8017B1B8`**. Its group **`0x802480FC`** has count0 and a self-pointer placeholder, so no actor population is implied. Outside **`fn_8017B1BC`**, eventF8 at **`0x802499AC`**, starts a separate large controller with its own actor links and state machine. The right-neighbor report studies that family. No function or table-selected local phase is bisected by the supplied exclusive bound.

**Why one unit:** narrower families are real, but they interleave helpers, repeated introduction/completion patterns, static tables and shared services. Event97's helper at `0x801636C0` follows independently registered event98; splitting mechanically by registry callback would separate their demonstrated relationship. The B8/B9/BA and DE/DF/E0 clusters repeat related presentation, cleanup and shared stage-flow patterns. Cuts at `0x8016C734` or `0x801739A8` would isolate recognizable large sequences, but no filename, compile-family discontinuity or original ownership evidence establishes separate files there. The complete cluster is a useful coarse responsibility with one supported factory disposition. Further annotation does not justify speculative split proliferation.

## Compiler/language measurements and limits

All probes were written directly as standalone `.c/.h` files under **`scratch/unknown/game_or_lib_1_0/`**, without `init`, flag changes or promotion. The normal `tools/decomp_function.py try` compiled and relocated each candidate against original linked instructions. Every final receipt reports equal size, equal SHA-256 and **zero mismatched bytes**. No inline assembly, operand masking or expected-byte substitution was used.

| Probe | Bytes | Independent coverage | Final ordinary experiment |
| --- | ---: | --- | --- |
| [fn_80161938](probes/fn_80161938/fn_80161938.c) | 196 | Actor lookup/spawn, mixed integer/float ABI, flags, float decrement/clamp | `e27521b0dde24c6dab6b3c6997eeee7c` |
| **[fn_80169848](probes/fn_80169848/fn_80169848.c)** | **284** | **Primary:** event state, trigger gates, 256-pointer list, signed-short loop, six conditional actor calls | `6191078982cc40bf9b1211674a559095` |
| [fn_8016F14C](probes/fn_8016F14C/fn_8016F14C.c) | 272 | Sparse switch/fallthrough, preparation/waits, linked actor release, positional restore and reset | `d9675c2db3df480aa92adcab87d1fe52` |
| [fn_80179E30](probes/fn_80179E30/fn_80179E30.c) | 212 | Nested signed-short loops, unsigned pool count, LSB-first activity bitmap, stride0x388, ID predicate and float coordinate update | `25395aaad446444b9af5012d173411b3` |

[archive_probes.py](archive_probes.py) preserves the selected final inputs; [compiler-evidence.json](compiler-evidence.json) preserves tool/source hashes and compact receipts; [probes/](probes/) preserves current C, headers, notes and full result JSON. Compared binaries/compiled objects remain in the original scratch experiments. Reproduction from this workspace:

```sh
python3 tools/decomp_function.py try unknown/game_or_lib_1_0 fn_80161938
python3 tools/decomp_function.py try unknown/game_or_lib_1_0 fn_80169848
python3 tools/decomp_function.py try unknown/game_or_lib_1_0 fn_8016F14C
python3 tools/decomp_function.py try unknown/game_or_lib_1_0 fn_80179E30
python3 research/regions/unknown_game_or_lib_1_0-ed17be86/validate.py
```

**ABI observation:** caller **`0x80179B90..0x80179BA0`** passes `r5=7` to `fn_80179E30` although its body ignores `r5`. The final probe retains this unused third integer parameter and was freshly rechecked after that correction. The cleanup probe retains `r4=1` to `fn_8018AB50`, even though that callee does not read it. The actor spawn's eight integer/four float arguments were checked in `fn_8009F3C4`; unused callback record arguments are preserved. Probe structs are explicitly partial local views, not proposed production headers. The late context bitmap uses a GNU C zero-length trailing-array anchor rather than asserting a one-word bound; the pin rejects standard flexible-array syntax, and that exploratory failure remains in scratch. The final corrected header was recompiled exactly.

**Supporting observations:** 88 bodies reference the common context, 36 the shared actor, 96 contain floating operations, and 14 make indirect calls. Every nonzero frame in the census is eight-byte aligned. Eleven four-byte empty callbacks and short constant initializers receive contextual classification only. Larger functions share direct records, short counters, static dispatch and game-specific services with the probes. [Codegen census](artifacts/codegen-census.json) and the saved control traces retain these details.

**Classification hypothesis:** this entire procedural gameplay callback cluster is compatible with the pinned game C lane. No inspected function requires a C++ class/exception/RTTI adapter or implements an identified SDK/runtime/middleware routine. This does **not** prove original C rather than C-compatible C++, uniquely identify the historical compiler release, or establish that every remaining body will match readily. Admission is supported by complete functional coverage, large-handler inspection and four diverse exact probes across the range, not by an empty callback or one setter. Unit/source organization confidence remains medium.

## Admission plan, unresolved work and verification

The scoped disposition is **`game_c`, `factory_ready: true`, medium confidence**, with primary probe **`fn_80169848`**. No unsupported remainder or new compiler adapter is required by the observed scoped code. This is a recommendation for the independent reviewer, not an integration claim.

Remaining work is specific to this unit:

1. **Reproduce and review:** independently recompile the primary probe, inspect the supplemental receipts, challenge the wide coarse grouping and review partial type/ABI views before source matching. Preserve signed-short loops, pool strides and caller-supplied unused arguments. The late bitmap is LSB-first; event consumed/completion masks are MSB-first.
2. **Shared types and ABIs:** reconcile the `0x208` event layout, separate actor/OM/SCR/ESP records, mixed integer/float spawn prototypes and external control APIs with established headers before promoting production candidates. A local exact probe does not authorize incompatible shared declarations.
3. **Large handlers:** prioritize the sparse switch/skip/cleanup structure of B8/BA/DE/E0/F2 and their shared `0x80190B90..0x80191928` helpers. Decode the saved condition/group and timed-resource arrays against actual assets to identify scenes, characters and resource meanings. Numeric selector/actor IDs alone do not supply those names.
4. **Ownership refinement:** retain the whole coherent cluster until source paths, a link map or stronger dependency/toolchain evidence supports narrower original boundaries. Keep rodata/global ownership intact, including the copied seven-callback table. Preserve future task history if a later division is requested.
5. **Application:** only the harness, after independent approval and idle canonical work, may change text ownership, generate new INCLUDE_ASM scaffold/snippets, check exact function ownership, preserve symbols/source/history/manifests, verify baseline and changed native DOL comparisons and original checksum, then sync factory inventory.

The [validation receipt](validation.json) passes the existing harness `validate_plan`, exact ascending coverage, unique new unit name, text-only fragment agreement, probe membership/size, current probe/header/oracle hashes, expected-versus-relocated bytes and original-DOL equality. All four final probes are exact. Full relink verification is **pending harness application**, not performed in this standalone session.

Only this session's research directory and original-unit probe scratch were written. Existing source, symbols, splits, manifest, compiler pin, tool/oracle code, inputs, shared build files and queue were not edited. No Ninja/full build, download, commit or nested agent was run. The user's narrower write scope overrides the skill's shared research-index suggestion. No shared journal entry was appended: these results corroborate existing ABI/loop/pool findings and do not establish a rare new general clue.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 165,
  "new_units": [
    "game/stage_scene_events_91_f7"
  ],
  "unprepared_functions": 0,
  "timings_seconds": {
    "starting": 0.136,
    "researching region": 1408.943,
    "checking compiler compatibility": 11.539,
    "reviewing region proposal": 198.649,
    "waiting to prepare factory units": 191.627
  },
  "report": "research/regions/unknown_game_or_lib_1_0-ed17be86/report.md",
  "usage": {
    "input_tokens": 9708171,
    "cached_input_tokens": 9439744,
    "cache_write_input_tokens": 0,
    "output_tokens": 49239,
    "reasoning_output_tokens": 15881
  }
}
