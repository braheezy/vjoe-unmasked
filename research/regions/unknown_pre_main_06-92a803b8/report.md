# unknown/pre_main_06: actor tail, debug text, and ESP effects

Session `92a803b8`, 2026-10-14. **Research and factory preparation only; proposed, not applied.** The exact requested `.text [0x800C0264,0x800CFE14)` contains **227 functions / 64,432 bytes (0xFBB0)**. Three reconstructed responsibility groups cover it without gaps, overlaps, omitted stubs or bisected functions. Each has a nontrivial exact ordinary-C scratch probe under the unchanged **ProDG 3.9.3 `-c -O3`** configuration. Recommend all three for independent factory admission review.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Disposition |
|---|---|---|---:|---:|---|---|
| `game/actor_controllers_db_fa_tail` | `0x800C0264` | `0x800C2610` | 48 | 9,132 | `fn_800C0EBC`, 260 bytes | game C compatible, medium confidence, recommend ready |
| `game/debug_text_format_queue` | `0x800C2610` | `0x800C3358` | 7 | 3,400 | `fn_800C3294`, 196 bytes | game C compatible, medium confidence, recommend ready |
| `game/esp_effects_front` | `0x800C3358` | `0x800CFE14` | 172 | 51,900 | `fn_800C5C84`, 180 bytes | game C compatible, medium confidence, recommend ready |

All unit names are **newly assigned descriptions**, not recovered original filenames. DB/DC/DD/F9/FA are hexadecimal actor registry selectors; `db_fa` abbreviates the grouped DB tail, DC, DD, F9, FA and shared default callbacks, not every selector in that numerical interval. “ESP” and “ANM” are recovered diagnostic vocabulary. Exact asset/character identities, original source boundaries and historical source-language spelling remain unresolved. No unknown text remainder is required at this coarse responsibility/compatibility resolution; this does not make every function matched or every semantic detail identified.

The application plan is [proposal.json](proposal.json) and its [text-only split fragment](proposal.splits.txt). The exhaustive [227-row function map](function-map.md) records every function's extent, proposed owner, reconstructed role, observed static table entries and direct callees. **Ten distinct exact probes cover 1,292 bytes**, not the entire region. `factory_ready` is a research recommendation, subject to harness recompilation and independent review.

## Inputs, method and limits

Read first: project skill, AGENTS.md, research.md and selected compiler/mixed-toolchain evidence; latest canonical journal through `python3 tools/decomp_journal.py show`; current splits, symbols, compiler config; prior [actor ABI/table research](../unknown_pre_main_00_1-475c6856/report.md) and [nearby A5/A7/A8/A9 research](../unknown_pre_main_05_1-45ff391b/report.md). Those prior findings supplied a layout hypothesis, independently checked here. The earlier 04_0 controller work is additional context through these reports. No prior detailed report for this exact range was found.

Primary inputs: original DOL `out/P-GVJE/sys/main.dol`, generated original split assembly and ELF for `unknown/pre_main_06`, neighboring original assembly, authoritative symbol map and compiler configuration. DOL SHA1 is **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. [analyze.py](analyze.py) verifies contiguous full-body coverage and equality of every scoped assembly body to DOL bytes. Final [coverage.json](coverage.json) also checks all authoritative symbol extents and proposal ownership. This is original-input verification, not a full relink result.

Whole-game static scans preserve actual direct-call PCs, symbol-bearing data references, aligned data words pointing to scoped function entries, callback objects and indirect instruction windows. There are **584 distinct directly referenced data addresses**, **352 aligned data words targeting scoped function starts**, and **1,448 incoming direct-call sites** (162 from within scope, 1,286 external). All 41 scoped indirect calls were traced: six actor dispatches and 35 ESP dispatches. They use fixed global arrays or a local copy of a fixed array, not a method fetched from an object's vtable. Scoped dispatches are positively explained; lack of RTTI/EH signatures is supporting negative inspection, not proof that historical code could not use C++ syntax.

No Ghidra connection, external donor, internet identity lookup, runtime trace or guessed demangled symbol was used. Symbol-based scans can miss dynamically assembled addresses, indirect resource/string users and consumer access through another aggregate base. Static callback membership does not recover original source files. Partial probe structs/macros express measured offsets, not canonical type definitions. External SDK/MSL/audio implementations retain their own classifications.

Edits are confined to this session directory and `scratch/unknown/pre_main_06/`; ordinary `try` stores its private experiment products there. No source, split/symbol file, manifest, compiler pin, oracle/tool, original input, shared build output, queue or canonical checkout was changed. No Ninja/full build, promotion, download, commit or nested agent ran. The skill's general index-update guidance is superseded by the explicit session edit restriction. No journal entry was added: the observed static actor/ESP dispatch and probe scheduling lessons do not establish a rare new reusable finding.

## Observations: actor interfaces and left continuation

The actor registry at **0x8021CFC8** has two callback words per selector. Original **0x8009F5FC** loads actor selector **+0x9A**, **0x8009F60C** scales by eight, and **0x8009F618** calls the first entry. The update/contact ordering in **0x8009F984/0x8009FB28** and contact-response bodies establish operational update/response roles. Major/action/substage bytes are **+0x90/+0x91/+0x92/+0x93**. **0x800FE8C0/0x800FE8D8** write these transition fields. Subtype **+0x95** is distinct from selector +0x9A.

The group includes the following observed families, deliberately kept together rather than turned into speculative source files:

| Scoped interval | Functions | Registry/table evidence | Observed responsibility |
|---|---:|---|---|
| `0x800C0264..0x800C04C0` | 5 | DB pair **0x8021D6A0** → preceding **0x800BF258/0x800BF37C**; major table **0x8021F264** | DB major states 2..6; supplied left edge is internal to DB |
| `0x800C04C0..0x800C0EBC` | 8 | DC pair **0x8021D6A8** → **0x800C04C0/0x800C0538**; **0x8021F4C4** | matrix-bound stage actor, cyclic directional volume/contact/effects |
| `0x800C0EBC..0x800C1A14` | 12 | DD pair **0x8021D6B0** → **0x800C0EBC/0x800C0FC0**; major/action **0x8021F4E0/0x8021F4FC** | contact/health, falling/movement, repeated DB spawning, death effects |
| `0x800C1A14..0x800C2344` | 6 | F9 pair **0x8021D790** → **0x800C1A14/0x800C1A8C**; **0x8021F5E8** | linked geometry and target-relative trajectory/history |
| `0x800C2344..0x800C2560` | 9 | FA pair **0x8021D798** → **0x800C2344/0x800C239C**; **0x8021F5F8** | model initialization and mode-gated movement/fade |
| `0x800C2560..0x800C2610` | 8 | **61** registry first words use **0x800C2560**; **87** second words use empty **0x800C25B8**; **0x8021F614** | shared default state dispatcher, setters/empty callbacks and model-update forwarding |

The supplied start **0x800C0264** is major-table entry 2 at **0x8021F26C**, followed by entry 3 **0x800C02B4** at **0x8021F270** and three empty states. Preceding update **0x800BF258** references the table at **0x800BF2A4/0x800BF2A8**, then calls it at **0x800BF2BC**. Its action wrapper **0x800BF468** dispatches **0x8021F280**, including immediately preceding **0x800BFF0C**, which ends exactly at scope start. DB continuity is table evidence, not adjacency. Hence `tail`.

## Actor group: substantive assembly and compiler evidence

**0x800C02B4 (512 bytes)** copies a local effect template, branches on +0x92/+0x93, allocates one of two attached effects, selects audio **0xB3/0x70**, tracks pointer +0xFE0 and applies elapsed-time/response cleanup. Its shared fields/callees join the DB tail to the preceding controller.

**0x800C0560 (1,844)** cycles action +0x91 through timed rise/hold/fall ramps, wraps angles, interprets eight directional subtypes, constructs a swept vector, invokes scoped helper **0x800C0CB8**, scans actor records with **0x1270 stride**, and affects matching kind **0x0D** within directional distance tests. It periodically requests ESP ids **0x3D1/0x37A**, configures them through **0x800C52FC**, randomizes flips and updates audio. **0x800C0CB8 (516)** copies a contact template, chooses subtype-dependent flags, normalizes a direction and iterates **32** radial samples before contact submission. These explicit actor/state/volume operations support gameplay responsibility; external vector/sqrt routines are callees, not owned library code.

**0x800C0EBC (260)** is the primary exact update probe: frame field copy, context suspension and actor gates, fixed major table at **0x800C0F28**, frozen-state handling, signed removal flag, two contact-template registrations, then contact service. **0x800C0FC0 (88)** reacts to contact +0x6EA, applies health update with argument 100 and selects major 3 when +0xFAC reaches zero. **0x800C1288 (952)** integrates gravity with frame factor, clamps to reference height, creates two attached ESPs, and spawns successive selector **0xDB** actors with mixed integer/float ABI and inherited subtype parameters. **0x800C1640 (128)** performs stepped vertical descent and clears a context bit before removal. Its **0x8020068C** literal is bit-exact `0x42F00001` (120.000007629…), not rounded 120.0. **0x800C16F0 (792)** creates a one-shot death effect, four randomized fragments and audio, then sets the removal flag.

**0x800C1B68 (1,988)** is F9's large action body. It tracks a linked actor and player/target record **0x802C6280**, uses nested action/substage switches, ramps and sinusoidal trajectory, audio gating, and a **32-vector history** at linked storage +8. Calls **0x80009AB4/0x80009B30** update two geometry allocations. Exact update **0x800C1A14 (120)** captures link storage at actor +0x78C before dispatch; cleanup disposes its two records and the actor. **0x800C23A0 (180)** requests model **0x42**, scales three axes, updates flags and transitions. **0x800C2454 (236)** performs model/frame movement, mode-gated removal, and alpha decay. **0x800C2560 (88)** is an independently exact shared default dispatcher using the same major-byte interface.

Six exact probes cover DB transition (80), DC update/matrix translation (120), DD update/contact (260), F9 update/linked cleanup (120), FA update/removal (88), and shared defaults (88): **756 bytes**. No empty callback, twelve-byte setter or artificial thunk is counted as compiler proof. Substantial handlers, static arrays, ordinary field arithmetic and consistent ProDG-style register/frame patterns corroborate the primary exact result across the aggregate.

**Interpretation and next steps.** Recommend C-lane admission for all 48 functions. Character/asset identities and whether these controllers originally shared files are unknown. Recover the complete preceding DB family and resource/placement selectors before extending ownership or naming characters; reconcile complete actor/model/geometry types and mixed spawn ABI during matching. These are normal per-function semantic/type tasks, not reasons to change the compiler pin.

## Debug text group: observations and classification

**0x800C2610 (168)** and **0x800C26B8 (184)** are variadic text wrappers, with the observed PowerPC argument-save layout including conditional FPR spills. The first supplies glyph layout values **8/14**; the second accepts explicit layout values. Both update private text state through **0x800C2770 (32)** and call formatter **0x800C2790 (1,860)**.

The formatter compares against `%` at **0x800C27D8**, parses `+`/zero padding, decimal width and precision clamped to six, and supports string, character, signed decimal, upper/lower hex, binary, float and a **custom `%v` four-float vector** conversion. Actual digit strings **`0123456789ABCDEF` at 0x8021F630** and **`0123456789abcdef` at 0x8021F641** are referenced at **0x800C27C4/0x800C27D4**, **0x800C2BDC/0x800C2BE0**; `%v` iterates four float values at **0x800C2DF4..0x800C2E18**. **0x800C2ED4 (704)** uses rounding table **0x8021F658**, clamped float-to-unsigned conversion, decimal digit loops, sign/padding and fractional precision. Its bespoke behavior and own output buffer should be preserved rather than substituted with libc formatting.

**0x800C3294 (196)** is the primary exact probe: it scans **128 slots** in a bank selected by **0x8026468D**, using pointer array **0x80264710**. On a free slot it stores allocation cursor **0x80338184**, emits a seven-byte header, copies text/NUL and advances the cursor. Header bytes contain x/y in low-byte-first order, a style/color byte and the two layout values. The original header fields are in **0x80263680 +0x1000/+0x1002/+0x1004**. The exact C probe includes the loop, stores, string copying and linked global relocations; it is not a tiny setter.

**0x800C3194 (256)** initializes a font texture object **0x80264690**, LOD parameters and scale matrix **0x802646B0** from embedded asset **0x8021F6A0**. Original **0x800E19F0 calls it at 0x800E1A34**, establishing game initialization. Whole-game callers include **193** direct sites to fixed-layout wrapper **0x800C2610** and **16** to explicit-layout wrapper **0x800C26B8**. The ESP validator calls the service at **0x800C4AB4** with diagnostic format arguments.

**Interpretation and limits.** This is a custom game debug-text formatting/queue/font-setup service, not an identified MSL/SDK formatter implementation. Its fixed game state, custom vector format, own queue protocol, startup caller, ProDG variadic patterns and exact nontrivial queue implementation support game C compatibility. No middleware/vendor identity or original filename is recovered. The observed queue symbols have only these direct symbol-bearing users; a complete draw/flush/reset consumer must still be traced through larger aggregate/base accesses or data pointers outside scope. Recover that lifecycle and the full font descriptor/variadic declarations during matching. The group name deliberately says format/queue rather than claiming that all text drawing is contained here.

## ESP group: pool, render/resource core and state families

**Recovered naming anchors.** Validator **0x800C4A34** references **`ESP_NO_DATA %x` at 0x80200800** at **0x800C4A78/0x800C4A80**, **`ESP_NO_ANM %x` at 0x8020082C** at **0x800C4A94/0x800C4A9C**, and **`NO ANM DATA ==> ANM ID[%x]` at 0x80200810** at **0x800C4AB8/0x800C4AC0**. **0x800C4C4C** references the ESP/ANM-id diagnostic at **0x80200854** via **0x800C4C7C/0x800C4C84**. Allocation wrappers **0x800C503C/0x800C513C/0x800C5228** reference **`NO PULL ESP ==> ID[%x] ANM[%x]` at 0x80200890**. These exact code xrefs support ESP animation/effect responsibility; nearby strings alone would not.

**Pool and submission.** **0x800C3358 (24)** compares animation id +0x222 with a request after removing request bit 15. **0x800C3370 (644)** iterates active bits at context **+0x4C2E0**, records from **context +0x10** with **0x388 stride**, and count at **+0x44**. It checks actor attachments, transforms relative positions, chooses depth/layer values, and submits per-record draw callback **+0x110** through **0x800D3268**. Game caller **0x800E2230** invokes it at **0x800E2250**. **0x800C46C4 (468)** walks the same pool and calls fixed type-table **0x80220F40** through **0x800C4794**, indexed by signed type byte **+0xC9**. It then snapshots position/transform histories.

External pool allocator **0x8019C998** independently confirms the same context bitset/stride and returns a record in r3; releaser **0x8019CAC0** searches the pool, clears +0x222 and the active bit. Their implementation ownership remains outside scope. Field callbacks +0x110 are explicit draw callbacks assigned by allocation code (**0x800C52B0** stores renderer **0x800C37E0**); they are not class-vtable evidence.

**Render/resource core.** **0x800C35F4 (492)** resolves relative texture/palette asset offsets, initializes texture objects and reciprocal texture matrices. **0x800C37E0 (1,064)** and **0x800C3C08 (1,412)** draw four-vertex textured quads, interpreting effect scale, atlas origin/size, flip flags, RGBA, projection/layer and attachment matrices. Their writes at **0x800C3B90..0x800C3BE0** and **0x800C4110..0x800C4160** target the GX FIFO at **0xCC008000**. Game-specific records and flags determine the geometry. They call external GX/matrix functions rather than implement a standalone SDK primitive. **0x800C418C (272)** binds texture, optional palette and UV matrix using id-to-slot table **context +0x4D708**, resource records at **+0xA0** with **0x68 stride**. **0x800C45D4 (184)** configures channel state and packs float RGBA; the called external **0x801EB77C** actually reads a color pointer in r4, verified in its body.

**0x800C42C4 (148)** counts down attachment lifetime; **0x800C4358 (636)** detaches while preserving world-space position/orientation, calling vector/matrix and angle routines. **0x800C468C (56)** initializes **0x500** id-map entries to 0xFFFF. **0x800C4898/0x800C490C** walk relative texture/palette records, assign slots and install resources. **0x800C4AE4 (360)** binds an animation descriptor, dimensions, origins, flags, atlas subdivision and frame state. **0x800C4C4C (1,008)** computes atlas coordinates, handles per-frame durations, time factor, reverse animation, loops and completion codes. These functions form a coherent service even though their original types/file arrangement are unresolved.

**Allocation/helpers.** **0x800C503C/0x800C513C/0x800C5228** create attached, positioned and screen/projected ESP records. **0x800C52FC (252)** configures flags, random speed, alpha, scale and lifetime with original mixed GPR/FPR inputs. **0x800C53F8 (56 exact)** visits sixteen actor links, sets each referenced effect's fade factor +0xC4 to **0.95**, and clears the link. **0x800C5430/0x800C54D4/0x800C5588** mark/find active effects by animation id and flags. **0x800C562C** removes resource ids **0x400..0x48F**; **0x800C56C0** removes records whose draw callback is **0x800C3C08**. All share the same pool instead of implying new per-helper modules.

**Fixed callback families.** The **53-entry table at 0x80220F40** contains type callbacks 0..52, with repeated callbacks for some types. **0x800C46F4/0x800C46FC** form its actual reference, **0x800C477C..0x800C4794** performs dispatch. Types **0..40** are scoped; type **41** at word **0x80220FE4** is neighboring **0x800CFE14** and types 42..52 continue through **0x800D2F38**, with shared type-27 callback reused at index 49. Most callbacks then dispatch fixed substate arrays **0x80221014..0x802211D8**, indexed by effect +0xA4/+0xA5. See [decoded tables](artifacts/referenced-tables.json) and the full function map for every slot. **0x800CE558** copies three callbacks from immutable **0x80200F10** to stack and dispatches that copy; its stack-based indirect call is still static procedural dispatch.

The primary exact **0x800C5C84 (180)** is type 1: removal bit, substate array **0x8022101C**, attachment countdown, alpha/RGB threshold checks and pool release. Its larger state **0x800C5D6C (536)** uses frame-scaled vector/matrix motion, power damping, animation advancement and fade-state switching. Representative large bodies elsewhere in the family were inspected:

- **0x800C5940 (760):** position/velocity/acceleration and rotation integration, frame-scaled or per-tick scale/color damping, ground/reference adjustment and sprite completion/restart.
- **0x800C8834 (752):** target-seeking pickup motion with sine offset and distance/time completion, animation-id-selected counter rewards, sounds, player field updates and animation cleanup. This shows the ESP system also hosts gameplay visual pickups.
- **0x800C95D0 (1,176):** pickup/UI feedback updates a counter and creates/reuses digit/indicator ESPs, then scans active records by id/subtype.
- **0x800CA86C (2,596):** reward selector routes sound, health/time-like fields, inventory/status flags and numeric displays, using the same ESP allocation helpers. This is a gameplay helper reached from type-22 actions, not a runtime routine despite division/conversion sequences.
- **0x800CC1F0 (808), 0x800CC518 (908):** numeric overlays use a context record stride **0x120**, major/substage motion, digit-change watchers **0x800CCE00/0x800CCE88/0x800CCF10**, scale/alpha transitions and animation tick. Their helpers extract decimal hundreds/tens/ones from a linked halfword.
- **0x800CE1B4 (932):** variant-dependent staged delay/movement, texture-size/scale expansion, alpha ramp, sound lookup table **0x80221198** and oscillation. That lookup uses halfwords and is not mislabeled a callback array.
- **0x800CEB24 (104 exact):** context mode flags gate visibility/removal, then alpha is multiplied by its fade factor. It independently corroborates C codegen well beyond the primary probe's address.
- **0x800CF8E0 (1,332):** the final scoped type-40 callback calls general tick **0x800C5758** and performs nested staged position/scale interpolation, fade, context termination and linked-state invalidation. Immediately following type-41 callback **0x800CFE14 (1,984)** shares the pool/state fields, spawns linked actors/effects and ends through the same general tick/releaser. The right limit is inside continuing ESP responsibility.

**Interpretation and next steps.** Recommend all 172 scoped functions for game C admission. Table/pool relationships tie rendering, animation, visual pickup/gameplay helpers and numeric overlays together; splitting each visual type would invent historical files. Reconstruct the complete 0x388 record, signed type range, animation descriptor and mixed render/spawn ABIs; inspect later types in `pre_main_07` before extending ownership. Recover asset/resource ids before naming specific visuals or rewards. Rendering probes described below still differ and require normal matching work, but do not establish an unsupported SDK/C++ subregion. Exact C support plus whole-scope procedural evidence supports compatibility, not a proof of exact historical compiler release.

## Boundaries and relationships

- **0x800C0264 supplied left edge:** prior **0x800BFF0C** ends here; both are in the continuing DB controller's table family. It is a valid function/container limit with deliberately partial ownership.
- **0x800C2610:** immediately preceding **0x800C25F0** is the shared actor major-6 model-update wrapper and ends here. The right function begins a variadic font-layout/text-state service with its own buffer, parser, digit strings and queue. Registry membership ends on the left; distinct text-state globals/callers begin on the right. This is a strong responsibility boundary without claiming an original source boundary.
- **0x800C3358:** preceding **0x800C3294** ends with text allocation-cursor update at **0x800C3350** and returns at **0x800C3354**. The right function is an effect animation-id predicate, directly used throughout ESP pool queries/pickups; it belongs with following pool/render code rather than the text service. The two sides have distinct record layouts and globals. This is a strong responsibility boundary.
- **0x800CFE14 supplied right edge:** **0x800CF8E0** ends exactly here; the next function is type-table entry 41, in the same ESP system. `front` records the continuation rather than asserting a new original file.

There are **11 direct call sites between proposed groups**: ten actor calls to ESP allocation/configuration and one ESP diagnostic call to text wrapper **0x800C2610**. Example actor sites are **0x800C0A74/0x800C0B1C** and **0x800C1384/0x800C13EC**; the diagnostic call is **0x800C4AB4**. They are ordinary clients of shared services, supporting the separation rather than ownership of the callers by a service. [Cross-boundary PCs](artifacts/cross-boundary-calls.json) retain both external and proposed-group edges. Shared callbacks/data and indirect paths are separately documented; direct-call counts alone do not establish original files.

Alternatives: one broad “game code” unit would hide clear subsystem changes at the two internal boundaries. Separate DC/DD/F9/FA/default units are possible functional refinements but less useful than retaining this small late-controller aggregate. Splitting ESP core from the many state families is possible, but core helpers, pool layout and the continuing 53-type table support one coarse front; no direct filename evidence justifies a finer source-file claim. Moving either outer boundary or external pool support exceeds scope.

## Strings, constants and frozen data ownership

Seven strict string objects are directly referenced: five ESP/ANM diagnostics and two digit alphabets. [Strict string xrefs](artifacts/scoped-string-xrefs.json) retain exact PCs. Known RedHot source paths were traced to their actual external users in [source-path-xrefs.json](artifacts/source-path-xrefs.json); none directly names a scoped function. No scoped assertion/source-path/SDK-banner identity is claimed. Short printable float bit patterns in raw data dumps are not counted as strings.

The original `.rodata [0x80200544,0x80201014)` remains owned by `unknown/pre_main_06`; all callback/texture/template `.data`, text state/pool `.bss` and small-data globals retain existing ownership. Callback arrays, immutable local dispatch table **0x80200F10**, numeric/rounding pools, matrix constants and font asset refs are evidence about use, not permission to move data. Shared actor DB data crosses the left edge; ESP tables cross the right edge; font and diagnostic services have many external users. **No data split appears in the application fragment.** Existing strict literal relocation support already handles constants remaining in another owner.

## Exact probes, unsuccessful probes and admission requirements

Standalone `.c/.h` files were written directly in `scratch/unknown/pre_main_06/`; no `init` or nonexistent source file was used. Commands were ordinary `python3 tools/decomp_function.py try unknown/pre_main_06 <function>`. No compiler/version/flags override or source promotion occurred. The primary probe bodies are 260, 196 and 180 bytes, respectively, for **636 primary bytes**; supporting probes bring the distinct exact total to **1,292**.

| Function | Bytes | Evidence role | Durable source/receipt |
|---|---:|---|---|
| `fn_800C0264` | 80 | DB tail support | [probe](probes/fn_800C0264/fn_800C0264.c), [receipt](probes/fn_800C0264/result.json) |
| `fn_800C04C0` | 120 | DC support | [probe](probes/fn_800C04C0/fn_800C04C0.c), [receipt](probes/fn_800C04C0/result.json) |
| `fn_800C0EBC` | 260 | actor primary | [probe](probes/fn_800C0EBC/fn_800C0EBC.c), [receipt](probes/fn_800C0EBC/result.json) |
| `fn_800C1A14` | 120 | F9 support | [probe](probes/fn_800C1A14/fn_800C1A14.c), [receipt](probes/fn_800C1A14/result.json) |
| `fn_800C2344` | 88 | FA support | [probe](probes/fn_800C2344/fn_800C2344.c), [receipt](probes/fn_800C2344/result.json) |
| `fn_800C2560` | 88 | shared default support | [probe](probes/fn_800C2560/fn_800C2560.c), [receipt](probes/fn_800C2560/result.json) |
| `fn_800C3294` | 196 | debug-text primary | [probe](probes/fn_800C3294/fn_800C3294.c), [receipt](probes/fn_800C3294/result.json) |
| `fn_800C53F8` | 56 | effect-link cleanup support | [probe](probes/fn_800C53F8/fn_800C53F8.c), [receipt](probes/fn_800C53F8/result.json) |
| `fn_800C5C84` | 180 | ESP primary | [probe](probes/fn_800C5C84/fn_800C5C84.c), [receipt](probes/fn_800C5C84/result.json) |
| `fn_800CEB24` | 104 | late ESP visibility/fade support | [probe](probes/fn_800CEB24/fn_800CEB24.c), [receipt](probes/fn_800CEB24/result.json) |

The durable [compiler-probes.json](compiler-probes.json) records experiment paths, exact linked-byte hashes, source/header hashes, sizes and statuses. Successful result receipts record compiler `prodg`, version `3.9.3`, flags exactly `[-c,-O3]`, zero differing bytes and equal expected/actual hashes. Current scratch and archived source/header inputs equal their successful experiment snapshots. No assembly, forced registers, byte substitution, operand masking, `volatile` optimizer manipulation or altered oracle is used.

Two additional supporting experiments are **not matches** and are excluded from admission probes/totals: **0x800C4898** texture-record traversal compiles to 112 vs 116 bytes; original reloads the id at its call site while candidate carries the earlier load. **0x800C45D4** channel/color packing has the right 184-byte size but 60 differing bytes from scheduling/aggregate allocation. Their current source, notes and failed receipts remain in scratch; the receipt index explicitly marks them unmatched. Future work should recover record/SDK enum/aggregate expression types rather than infer a compiler change. An early C53F8 probe used an incorrect 0.0 literal (strict mapping rejected it); an early CEB24 mask cleared 0x2000 instead of observed 0x1000 (four differing bytes). These were source-reconstruction mistakes corrected using original data/instructions, not tooling findings.

Before admission the harness must recompile all three primary probes, independently review boundaries/language evidence and names, verify exact coverage against unchanged inputs and preserve current data/source/history. It must wait for canonical claims to become idle, scaffold only approved text owners, run its complete native DOL comparison and original checksum check, then sync inventory. This session has **not** applied splits, compiled every function, passed a full DOL build, or created queue tasks. If independent review rejects a group, preserve that exact interval as an explicit unknown remainder with these receipts rather than changing compiler selection or claiming unsupported readiness.

## Reproducibility and final checks

[analyze.py](analyze.py) regenerates the inventory, body comparisons, whole-game static graph and raw data. [evidence.py](evidence.py) decodes registry/tables/strings and records all 41 indirect windows and instruction-field surveys. [map_functions.py](map_functions.py) regenerates the exhaustive map and cross-boundary call PCs. [archive_probes.py](archive_probes.py) preserves successful inputs and compact receipts. [validate.py](validate.py) checks authoritative extents, names, exact proposal/fragment/map agreement, compiler settings, source/header snapshot equality and original linked probe bytes. Generated bulk inventories/disassembly stay under ignored `artifacts/`; generators, report, function map, compact receipts and probe inputs are durable research.

Final read-only validation is recorded in [coverage.json](coverage.json): full 227-function/64,432-byte ownership, three unique proposed names and ten exact probe receipts. Validation of an unapplied plan is separate from the harness's future full-DOL application check.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 227,
  "new_units": [
    "game/actor_controllers_db_fa_tail",
    "game/debug_text_format_queue",
    "game/esp_effects_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_06-92a803b8/report.md",
  "usage": {
    "input_tokens": 6629967,
    "cached_input_tokens": 6314112,
    "cache_write_input_tokens": 0,
    "output_tokens": 39279,
    "reasoning_output_tokens": 9999
  }
}
