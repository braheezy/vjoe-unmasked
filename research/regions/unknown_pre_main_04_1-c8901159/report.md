# Identification and factory preparation: unknown/pre_main_04_1

Session `c8901159`, 2026-10-17. **Proposed only; no splits applied or factory tasks created.** All **209 functions / 55,840 bytes (0xDA20)** in `.text [0x8008CB18,0x8009A538)` belong to procedural actor controllers and their local motion, contact, geometry, audio-client and effect helpers. Five reconstructed responsibility groups cover the requested range exactly. Each has a nontrivial exact ordinary-C probe using the unchanged **ProDG 3.9.3 `-c -O3`** lane. Recommend all five for independent admission review.

Nine distinct successful probes reproduce **1,632 bytes**. This is compatibility evidence, not a claim that all scoped instructions have been reconstructed, that every historical source was C, or that the precise historical ProDG version has been recovered. One additional gravity probe remains different and is excluded from readiness evidence. No unsupported subregion was positively identified; no unknown remainder is required at this coarse responsibility/compiler-compatibility resolution. Asset identities, historical files and many detailed field meanings remain unresolved.

## Proposed ownership and disposition

All names are **new reconstructed descriptions**, not recovered source paths or character names. Hexadecimal numbers refer to observed registry selectors; ranges in aggregate names abbreviate the families present, not every integer between them. Confidence is **medium** for each proposed ownership/name/compiler disposition; byte coverage and saved exact comparisons are measured facts.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Disposition |
|---|---|---|---:|---:|---|---|
| `game/actor_controller_76_tail` | `0x8008CB18` | `0x8008DEA0` | 13 | 5,000 | `fn_8008DC48`, 208 bytes | game C compatible; recommend ready |
| `game/stage_actor_controllers_77_7d` | `0x8008DEA0` | `0x80090938` | 45 | 10,904 | `fn_8008E1DC`, 180 bytes | game C compatible; recommend ready |
| `game/actor_controller_7e` | `0x80090938` | `0x80093534` | 19 | 11,260 | `fn_8009348C`, 168 bytes | game C compatible; recommend ready |
| `game/stage_actor_controllers_7f_8f` | `0x80093534` | `0x80099F94` | 126 | 27,232 | `fn_80093534`, 200 bytes | game C compatible; recommend ready |
| `game/actor_controller_91_96_b9_front` | `0x80099F94` | `0x8009A538` | 6 | 1,444 | `fn_8009A450`, 176 bytes | game C compatible; recommend ready |

The application plan is [proposal.json](proposal.json) and its [text-only split fragment](proposal.splits.txt). The complete ascending [function map](function-map.md) records every extent, family, static membership, observed responsibility and direct callee. It includes all **50 four-byte empty callbacks**, **three twelve-byte callbacks**, and **three sixteen-byte callbacks**. These small functions are not used as compiler identification probes. The [22-family survey](families.md) explains internal structure without proposing 22 speculative original files.

## Inputs, prior research and reproducibility

Read before classification: project skill `.agents/skills/identify-decomp-region/SKILL.md`, `AGENTS.md`, `research.md` including selected-compiler and mixed-toolchain findings, current splits/symbols/compiler configuration, and the latest canonical journal using `python3 tools/decomp_journal.py show`.

Relevant earlier work: [the preceding 04_0 report](../unknown_pre_main_04_0-8a32c174/report.md) establishes a continuing selector-76 family across the supplied left edge; [early actor interface research](../unknown_pre_main_00_1-475c6856/report.md) and [later actor/effect research](../unknown_pre_main_06-92a803b8/report.md) supply layout/dispatch hypotheses and methodology. Those findings were checked against current original instructions and tables here; their compiler results are not substituted for this region's probes. No earlier detailed report for this exact range was found.

Primary inputs are `out/P-GVJE/sys/main.dol`, original generated assembly and split ELF object `build/GVJE08/{asm,obj}/unknown/pre_main_04_1.{s,o}`, neighboring original assembly and authoritative configuration. Original DOL SHA1 is **`d146bb1d3ee33a3350a5c22117f64b65cd19296d`**. [analyze.py](analyze.py) verifies every scoped assembly body against linked DOL bytes and checks contiguous complete coverage. Whole-game xrefs follow current split text ownership, excluding 125 stale generated function bodies and one zero-sized runtime alias rather than treating every old `.s` file as current code. This does not remove any scoped body. [Original-input validation](artifacts/validation.json) preserves that check.

[evidence.py](evidence.py) decodes registry pairs, referenced callback objects, source-path users, field accesses and indirect-call windows. [map_functions.py](map_functions.py) generates the exhaustive map, family table and cross-boundary calls. [archive_probes.py](archive_probes.py) preserves successful C/header inputs and compact receipts. [validate.py](validate.py) checks the unapplied plan, authoritative function extents, original probe bytes, current source/header hashes and compiler/oracle inputs. Generated inventories/disassembly live in local `artifacts/`; durable report, generators, compact coverage/compiler receipts and C/header inputs live outside it.

No Ghidra connection, runtime observation, external donor or internet identity source was used. Static symbol-bearing xrefs can miss addresses assembled dynamically or references through aggregate bases. Aligned pointer values are interpreted with their consumers, not assumed to be vtables. Debug/source-path adjacency supplies no identity here.

## Observations: actor interface, tables and calls

The registry starts at **0x8021CFC8**, with two 32-bit callbacks per selector. **0x8009F5FC** loads actor selector **+0x9A**, **0x8009F60C** multiplies by eight, and **0x8009F618** calls the first word. The actor loop **0x8009F984** uses **0x1270-byte record stride** at **0x8009F9A0/0x8009FAB0**, calls the second word at **0x8009FA2C**, and the first at **0x8009FA44**. **0x8009FB80** invokes the second word before common contact service **0x8009FB88**. “Update” and “contact/response” are operational descriptions, not recovered callback names.

Major/action/substage/variant bytes are **+0x90/+0x91/+0x92/+0x93**. State writer **0x800FE8C0** writes major/action and clears substage/variant; **0x800FE8D8** writes all four. The engine saves these fields at **+0xFA8..+0xFAB**, used by scoped response **0x8009A108** to restore prior state. Actor kind **+0x94**, subtype **+0x95**, and registry selector **+0x9A** are separate fields even when initialized to equal kind/selector values. Position **+0x60/+0x64/+0x68**, model pointer **+0x84**, contact block **+0x5E8**, flags **+0x8C/+0x17C/+0x7A8**, signed health-like halfword **+0xFAC**, and linked slots **+0xFE0/+0xFE4/+0x1060** recur.

Shared context pointer **0x803381B0** supplies frame factor **+0x52484**, per-frame copy field **+0x52478**, suspension halfword **+0x52430**, and mode bits **+0xA70/+0xA80/+0xAA4**. Actor byte **+0x15B** gates active/frozen paths. Update functions cache frame factors at **0x80338140/144/148/14C/150/154/158/15C/160**. Shared target/player-like actor record **0x802C6280** supplies relative positions and linked/state data. “Player-like,” “health,” “freeze” and “removal” are interpretations grounded in usage, not original type/field names.

All **30 scoped indirect calls** are positively explained as fixed global major/action-array dispatch; [instruction windows](artifacts/indirect-sites.json) preserve the loads immediately preceding each call. None fetches a method from an actor/model vtable. The [32 callback objects](artifacts/referenced-tables.json) include two preceding selector-76 objects used to establish left continuity. [Registry pairs](artifacts/actor-registry.json) contain **33 selectors whose first or second callback lies in scope**; selector 76's outer callbacks are outside scope, although its state/action children are inside. Alias selectors and shared empty entries mean table count, family count and distinct function count differ.

Direct clients invoke engine services such as **0x800FE8C0/0x800FE8D8** (state), **0x800FE808** (motion), **0x800DD9A0/0x800DD4C4** (template/contact), **0x800C503C/0x800C513C/0x800C52FC** (model-bound/positioned effects), and audio/vector/model services. Calling external SDK/MSL/vector/audio implementations does not transfer those implementations into this region. Positive actor/state responsibilities, fixed dispatch, matching ordinary C and consistent register/frame patterns support the game-C classification. Lack of constructors, RTTI, exceptions and vtables is corroborating negative inspection, not proof that historical sources could not use C++ syntax.

## Group 1 observations: selector-76 continuation

Registry pair **0x8021D378/0x8021D37C** points to preceding **0x8008C3EC/0x8008C4E4**. Major table **0x8021BD4C** contains initializer **0x8008C7F8**, action wrapper **0x8008C8BC**, scoped **0x8008CF78/0x8008DD18**, and empty **0x8008DE94/98/9C**. Action table **0x8021BD68** contains preceding **0x8008C908** and the requested first body **0x8008CB18**. This is direct membership evidence that the supplied left edge cuts a controller; it is not a new original-file boundary.

**0x8008CB18 (1,120 bytes)** branches on +0x92, selects subtype-dependent randomized velocity/timers, integrates gravity/movement, changes scale and transforms position before selecting another state. **0x8008CF78 (252)** clamps height, applies gravity unless context bit 0x2000 is set, resets ground flags and dispatches seven actions through **0x8021BD70** at **0x8008D060**. Its actions **0x8008D074/0x8008D2B8/0x8008D478/0x8008D6FC** combine substage state, lateral acceleration, wrapped angle arithmetic and trigonometric position adjustments; **0x8008D980/0x8008DA90** add shared-target direction/motion and transition logic.

Primary exact **0x8008DC48 (208)** selects a ±20 acceleration value from relative position, advances substage, updates position, applies flag-dependent deceleration from frame factor and transitions when velocity reaches zero. It is a real staged action with float constants/branches/state-call relocation, not an empty callback or setter. **0x8008DD18 (380)** chooses fragment-allocation or visual-effect cleanup, sound and deferred removal. The final three empty major callbacks complete this family.

**Interpretation/disposition:** admit the 13 scoped functions to independent C-lane review. Keep the `tail` name because the current `game/actor_controller_76_front` is outside the editable region. Recover the complete actor/template types and resource/placement identities during matching; merging or renaming the existing front requires separate authorization/workflow.

## Group 2 observations: controllers 77, 78, 79, 7A, 7B and 7D

Registry pairs **0x8021D380/388/390/398/3A0/3B0** and major arrays **0x8021BE6C/BE88/BEA4/BF30/C058/C0E4** explain all 45 functions. There is no scoped update family for selector 7C; the aggregate name does not claim one.

**77:** update **0x8008DEA0** is a major dispatcher/removal check. **0x8008DEFC/0x8008DF48** initialize actor/context flags and wait for a context trigger. **0x8008DFA0 (560)** transforms/detaches a linked pose, changes flags, allocates a fragment path or effect 0x126, emits sound and performs delayed cleanup.

**78/79:** exact **0x8008E1DC (180)** and its analogous **0x8008E504** cache frame factor, gate suspension/actor state, dispatch major callbacks and choose removal versus common physics/contact. **0x8008E2EC (456)** switches actions, tests frame-counter modulo five, emits/configures effects and cycles bits indexed by a halfword. **0x8008E608 (456)** switches translation/substage behavior and derives angular changes from signed random bytes, with a lower angular clamp. These are actor event behaviors, not runtime bit/math primitives.

**7A:** **0x8008E820 (188)** dispatches a four-entry major array; contact sets a 60-frame timer, expiry registers two templates at **0x8021BEC0/0x8021BEF8**. The short callbacks manage flags/state.

**7B:** **0x8008EA0C (384)** spawns and links actor kind 0xB8, copies initial position vectors and sets health/timers. **0x8008EB8C (616)** implements a five-action delay/rotation/reset cycle and contact-template registration. The largest scoped function, **0x8008EE4C (4,528)**, obtains linked/model positions and emits randomized model-relative debris/effects **0x28E..0x294**, with loops, integer-to-float conversions, direction-dependent velocities and final removal. It is a substantive game-specific breakup sequence, despite calls to shared math/effect services. Helpers **0x80090000 (232)** and exact **0x800900E8 (152)** adjust model-relative positions; the latter transforms an offset (-80,+200,0), allocates effect 0x12A and conditionally sets float/flag fields.

**7D:** **0x80090270 (488)** selects child kind 0x9C/0x9D by subtype parity, sets linked motion/flags and initializes parent health. **0x800904C4 (1,136)** emits randomized model-relative effects **0x2E9..0x2EC**, then removes the parent and clears child flags. Its final empty major callback **0x80090934** ends immediately before selector 7E.

**Interpretation/disposition:** recommend the 45-function coarse aggregate for C admission. Exact update and transformed-effect probes corroborate the substantive staged handlers across this interval. Original asset names and whether the six controllers shared source files are unresolved. Recover spawn/model/effect signatures and placement/resource identifiers before fine naming; no unsupported language/SDK portion is evidenced.

## Group 3 observations: controller 7E

Registry **0x8021D3B8/0x8021D3BC** registers update **0x80090938** and response **0x80090AE8**. Major array **0x8021C100** selects initialization, primary action dispatch, response action dispatch, terminal sequence and three empty callbacks. The four-entry primary action array **0x8021C11C** and seven-entry response array **0x8021C12C** explain the large action family, including repeated pointers to the same routine. Repeated table slots are not extra functions/files.

**0x80090938 (432)** copies frame state, handles suspension and height limits, dispatches state, checks/disposes attached effect 0x104 on removal, and copies/scales a contact template before submission. **0x80090AE8 (940)** handles contact/health, timed scale pulses, effect lifetime and response-state selection from mode/contact flags. **0x80090E94 (460)** initializes subtype-dependent animation, templates, health, flags and scale.

**0x8009115C (1,076)** has a four-substage launch/scale-growth/ground-bounce sequence. **0x80091C40 (320)** integrates gravity, clamps ground contact, dispatches response actions and recovers scale. **0x80091D80 (1,120)** detaches a linked transform, conditionally requests the attached effect and repeats ground bounces; **0x800921E0/0x800925B0/0x800929A8/0x80092DA0** are related motion variants using the same fields/interfaces. **0x80093170 (784)** detaches links, disposes the effect, selects fragment/effect cleanup and removes the actor.

Primary exact **0x8009348C (168)** is the actual helper called by initialization and those response bodies. It allocates model-bound effect **0x104**, sets flag 0x2000, float offsets (40,-30), subtype-dependent scalar (20 or 5), byte/halfword fields and stores its actor link. It provides conditional allocation, actor/effect layouts, float literals, calls and relocations as C evidence. The separate gravity/animation-tick experiment **0x80091098** remains **200 compiled versus 196 original bytes**; source scheduling/field aliasing still differs. It is excluded from exact counts and primary proof.

**Interpretation/disposition:** recommend all 19 functions for C admission using the exact helper plus positively explained callers/state families and inspected large handlers. Reconcile full actor/template/animation layouts and resume the gravity source-shape work during matching. A different source shape has not established another compiler or C++ requirement.

## Group 4 observations: controllers 7F through 8F and aliases

The [family table](families.md) covers all 126 functions in **13 update families**: 7F, 80, 82, 84 (aliases DE/DF/E2/E3/E6/E7/E8), 85, 86, 88, 89, 8A (aliases A6/B7), 8B, 8D, 8E and 8F. Shared response **0x800999D0** also serves selector 90, whose update is outside this range. This shared service is retained here rather than pretending selector 90 is wholly scoped.

**7F/80/82:** exact **0x80093534 (200)** combines suspension/state gating, fixed dispatch, removal and contact-template submission. Its 7F family includes aiming/interpolation and a transformed spawning helper **0x80093A64 (588)**. **0x80093E44 (524)** integrates gravity/bounce and floor bounds before dispatch/template submission; **0x800943C4 (280)** decays staged position and returns to major state 1. **0x800944DC (224)** updates state, invokes timed interpolation **0x80094784 (500)**, cleans a linked effect and services contact. These positively anchor the start of this aggregate as actor code.

**84/85:** **0x80094A4C/0x80094D90** are animation-state/contact wrappers; **0x80094B24 (472)** initializes linked child/model records, and **0x80094E48 (104)** initializes animation/resource state. Their small forwarding callbacks preserve explicit membership but are not compiler evidence. Several unrelated selectors reuse 84's update pair, so selector numbers are not source-file counts.

**86:** **0x80095010 (164)** initializes a contact template, timing and two geometry allocations. **0x800950B4 (2,120)** calculates target-relative transformed sweep endpoints, cyclic angles and audio transitions, maintains a **32-vector history** in linked storage, submits two geometry objects through **0x80009AB4/0x80009B30**, positions effects 0x22D/0x296 and updates collision/feedback. The wrapper **0x80094F44** frees both geometry objects on removal. This is an actor client of geometry services, not a geometry SDK implementation.

**88:** **0x80095A80/0x80095BE4** initialize and update subtype flags, health and motion; **0x80095CFC (876)** builds randomized terminal visuals and removes the actor. State resets and small flag callbacks complete the family.

**89:** **0x800961D4 (564)** initializes three linked children at **+0x1060/+0x1064/+0x1068**, state/flags and an effect. **0x8009661C (512)** sequences child state/outcome processing. **0x8009681C (1,008)** handles special negative outcomes and table-selected event descriptors at **0x8021C588**, tests timing and produces feedback/spawned actors. That table uses **0x28-byte records** containing parameters/vectors/scalars/halfwords; its consumer at **0x80096914..0x8009694C** is not virtual dispatch. **0x80096F4C** waits for three child action bytes to become 5, tests the common result and selects the next controller state. Exact **0x8009752C (172)** loads each child's signed-byte entry indexed by its +0xA2 halfword and compares all three, returning a 16-bit common value or -1. Its probe uses a typed three-pointer table and signed-short induction variables, consistent with observed `extsh` increments; its byte-tail view fits the measured 0x1270 actor stride and is not a claim of an original array declaration.

Exact **0x80096594 (136)** sets positioned sound from a signed selector, applies mode/actor gating and calls child completion. **0x80097028/0x800970B0** clear invalid selected child entries and emit transformed feedback effects. Six external direct call sites from **0x8018F740/0x80190690/0x801908C8** use these initiation/result/feedback helpers, tying this local controller into scripted game sequences.

**Cross-group observation:** **0x800975D8 (248)** passes kind 0x7E to spawn helper **0x8009F3C4**, then sets launch velocities, parent links and state. This relationship is checked through the allocation path: **0x8009F430** stores the kind argument in the spawn record, **0x8009F1AC** passes its low byte to **0x8019C478**, and **0x8019C550/0x8019C558** initialize both registry selector +0x9A and kind +0x94. Thus controller 89 really creates clients of the separate 7E family; it does not imply common original source ownership.

**8A/A6/B7:** **0x8009783C (360)** sets templates, a linked actor and movement bounds. **0x800979A4 (2,864)** selects three context/target-dependent sound modes, changes linked rotation, integrates/clamps vertical and lateral motion, emits impact effects and updates linked geometry displacement. It shares actor/state layouts despite its larger body and condition-register saves.

**8B/8D/8E/8F:** **0x800987A0/0x80098880/0x80098984** implement timed visibility and linked alpha fade. **0x80098A4C (396)** gates gravity and state/contact work; **0x80098EF8 (1,032)** performs staged bounce/scale recovery analogous to the 7E actor interface, and **0x80099354 (572)** terminates through fragments/effects. **0x80099700 (372)** applies a target-relative transformed contact template. Exact **0x800998E0 (240)** provides a late independent update/disposal/contact check. Its 8F actions **0x80099AE8/0x80099C78/0x80099D34** lower linked geometry, hold visibility/timing, then raise it while updating rotation/sound. **0x800999D0 (88)** derives a shared actor flag from a contact record for both 8F and external 90.

**Hypothesis and limit:** the three-child equality/outcome machinery in 89 is compatible with a reel or puzzle mechanism, but no scoped text/resource/placement identity establishes that interpretation. Likewise moving-platform/prop/character names for 8A/8F would be speculative. The proposal therefore uses coarse actor-controller labels.

**Disposition/next steps:** recommend all 126 functions for C admission. Four exact probes span update/contact, positioned audio/sequence, typed equality loops and late linked disposal; substantial inspected geometry/motion/outcome handlers and all explained static calls support compatibility beyond one easy match. Reconstruct complete actor/model/geometry types, audio/spawn ABI and resource placement identifiers during matching. Finer divisions require evidence beyond callback adjacency; no unsupported adapter is currently required for the proposed C responsibilities.

## Group 5 observations: 91/96/B9 front

Registry pairs **0x8021D450/0x8021D478/0x8021D590** share update **0x80099F94** and response **0x8009A108**. Major table **0x8021C944** contains scoped initializer **0x8009A2F0**, action dispatcher **0x8009A500**, and later response/terminal callbacks beyond this scope.

**0x80099F94 (372)** maintains a visibility-linked effect, copies frame state, gates suspension/height/state work and performs selector/context cleanup plus contact submission. **0x8009A108 (312)** handles contact/health, restores saved state bytes or emits terminal effects/sound. **0x8009A240 (176)** creates and configures model-bound effect 0x105. **0x8009A2F0 (352)** chooses subtype/context-dependent health, model scalar, attached effects and starting action.

Primary exact **0x8009A450 (176)** chooses effect **0x11C/0x11F** from a variant, allocates it against the actor model, writes scalar/flag fields and conditionally changes two more floats. The match includes the original condition-register preservation around the call, so it is more informative than a setter or argument-transparent forwarding thunk. Final scoped **0x8009A500 (56)** dispatches **0x8021C960**. All ten entries in that action table lie beyond the supplied right edge; the first is exactly **0x8009A538**, whose original staged randomized motion/scale/geometry body was inspected as the right neighbor.

**Interpretation/disposition:** recommend these six functions for C admission. The `front` suffix acknowledges the internal right cut. Inspect the following actions and major callbacks through **0x8009CE7C** before extending ownership or naming assets. Keep the mixed integer/float effect/spawn ABI and complete actor fields explicit during matching.

## Boundary evidence and alternatives

| Boundary | Left-side evidence | Right-side evidence | Decision |
|---|---|---|---|
| `0x8008CB18` supplied start | 0x8008C908 ends here; entry 0 of 0x8021BD68 | 0x8008CB18 is entry 1 of that same array | Retain authorized start and name 76 `tail`; no original-file claim |
| `0x8008DEA0` | Empty 0x8008DE9C completes major table 0x8021BD4C | Registered selector-77 update and new table 0x8021BE6C | Complete 76 tail ends; new coarse controller aggregate begins |
| `0x80090938` | 7D cleanup 0x800904C4 then empty 0x80090934 | Registered 7E update/response, three distinct state/action arrays | Isolate the substantial complete 7E controller |
| `0x80093534` | 7E local effect helper 0x8009348C ends here and has only local controller callers | Registered 7F update, its own table/templates | Complete 7E family ends; following actor aggregate begins |
| `0x80099F94` | Empty 0x80099F90 completes 8F major callbacks after lower/hold/raise actions | Shared 91/96/B9 registry pair and different state arrays | Start a distinct continuing controller front |
| `0x8009A538` supplied end | Scoped 0x8009A500 dispatches 0x8021C960 | First action of that same table starts exactly here | Retain authorized end and name 91/96/B9 `front` |

The five groups intentionally preserve whole statically evidenced controller families inside the requested range. One anonymous “game code” unit would lose the useful outer continuations and large complete 7E unit; splitting all 22 callback families would overstate original source boundaries. Folding 7E into one giant middle group is possible but less useful for its coherent 19-function responsibility. Original files may still span these reconstructed boundaries.

The six external direct helper calls target only the 89 family, while direct calls within proposed groups stay local. The indirect registry and child-spawn relationships are separately traced; direct-call locality alone is not a source-file argument. [Cross-boundary call PCs](artifacts/cross-boundary-calls.json), [incoming direct calls](artifacts/callers.json), callback tables and recorded shared-global users preserve relationships that could challenge a finer split.

## Strings, constants, tables and data ownership

There are **599 distinct symbol-referenced data addresses** in scoped instructions. Strict string extraction finds **zero directly referenced ASCII string objects**. Known embedded RedHot paths were checked against their actual users in [source-path-xrefs.json](artifacts/source-path-xrefs.json): none names a scoped function. No original filename, assertion, SDK banner or middleware identity is claimed from nearby strings. A printable float byte pattern is not counted as a string; aggregate/interior or runtime string references remain a static-analysis limit.

The original `.rodata [0x801FDD44,0x801FE780)` remains owned by `unknown/pre_main_04_1`. Callback arrays/templates in `.data`, shared context/actor pools and small-data frame caches retain their current owners. The selector-76 arrays are before the text container's usual data neighborhood, while selector-91 arrays extend through later action membership; this is another reason not to mirror text bounds into data splits. Literal widths/values are checked against actual load instructions and original object relocations by ordinary `try`; the existing cross-owner literal mapper is used unchanged.

The aligned data-word scan finds 240 words equal to scoped function starts. Two further words at **0x8023D518/0x8023FA14** equal interior instruction address **0x80090200**; these are only raw code-looking values and are not claimed as proven callbacks. Data interpretation is a **use/ownership hypothesis**, not an application request. [Referenced data](artifacts/referenced-data.json), [callback pointer xrefs](artifacts/function-pointer-xrefs.json), [referenced tables](artifacts/referenced-tables.json) and [shared data users](artifacts/shared-data-xrefs.json) retain actual addresses/PCs. The proposed fragment contains `.text` only.

## Compiler probes and admission limits

Standalone `.c/.h` inputs were written directly under `scratch/unknown/pre_main_04_1/`, with no `init`, source scaffold or promotion. Commands were exactly `python3 tools/decomp_function.py try unknown/pre_main_04_1 <function>`, consuming the pinned compiler configuration without overrides. Every exact receipt compares the whole compiled and relocated body against original linked instructions, including branches, call targets, small-data references and mapped float literals. No bytes/operands were masked or copied into the candidate; no inline assembly or forced-register/volatile substitute was used.

| Function | Bytes | Evidence role | Durable inputs/receipt |
|---|---:|---|---|
| `fn_8008DC48` | 208 | 76-tail primary | [C](probes/fn_8008DC48/fn_8008DC48.c), [receipt](probes/fn_8008DC48/result.json) |
| `fn_8008E1DC` | 180 | 77–7D primary | [C](probes/fn_8008E1DC/fn_8008E1DC.c), [receipt](probes/fn_8008E1DC/result.json) |
| `fn_800900E8` | 152 | 7B transformed-effect support | [C](probes/fn_800900E8/fn_800900E8.c), [receipt](probes/fn_800900E8/result.json) |
| `fn_8009348C` | 168 | 7E primary | [C](probes/fn_8009348C/fn_8009348C.c), [receipt](probes/fn_8009348C/result.json) |
| `fn_80093534` | 200 | 7F–8F primary | [C](probes/fn_80093534/fn_80093534.c), [receipt](probes/fn_80093534/result.json) |
| `fn_80096594` | 136 | 89 positioned sound/sequence support | [C](probes/fn_80096594/fn_80096594.c), [receipt](probes/fn_80096594/result.json) |
| `fn_8009752C` | 172 | 89 typed-result-loop support | [C](probes/fn_8009752C/fn_8009752C.c), [receipt](probes/fn_8009752C/result.json) |
| `fn_800998E0` | 240 | late 8F update/disposal support | [C](probes/fn_800998E0/fn_800998E0.c), [receipt](probes/fn_800998E0/result.json) |
| `fn_8009A450` | 176 | 91/96/B9-front primary | [C](probes/fn_8009A450/fn_8009A450.c), [receipt](probes/fn_8009A450/result.json) |

The five primary bodies total **932 bytes**; all nine distinct matches total **1,632 bytes**. [Probe reproduction notes](probes/README.md) describe scratch commands and partial-type/ABI limits. [compiler-probes.json](compiler-probes.json) records experiment paths, compiler/version/flags, sizes, source/header hashes and linked-byte hashes. Current scratch C/header contents equal the successful archived inputs. The unmatched [0x80091098 C/receipt](unmatched-probes/fn_80091098/result.json) is saved separately and is not a factory probe. Earlier source-shape differences (update-load order, early pointer lifetimes, typed table/return form) are in private experiment history; the journal already covers the useful typed-table/short-index principle, so no new journal entry was added.

Admission still requires harness recompilation of each primary probe and independent review of names, boundaries, language evidence and coverage. Application must wait for canonical claims/coordinator work to become idle, preserve data ownership and all existing sources/history/replacements, scaffold only approved text owners, verify the full native DOL and original checksum, then sync tasks. This research has not passed that future full-build/application check. If review rejects a group, retain its exact interval as an explicit unknown remainder with this evidence rather than changing compiler selection.

## Scope compliance and final validation

Edits are confined to this supplied session directory and its standalone probe scratch. Canonical source, splits/symbols, manifest, compiler pin, tools/oracle, original inputs, shared build graph and queues were not edited. No Ninja/full build, promotion, tool download, commit or nested agent ran. The skill's general research-index update is superseded by the user's explicit session-only edit scope; this report and proposal are self-contained. No shared-journal append was warranted.

Read-only final results are in [coverage.json](coverage.json). They validate exact ascending coverage, all authoritative function extents and original bodies, unique proposed names, text-only fragment agreement, complete function-map ownership, and the exact C/header/compiler/byte receipts. These checks concern an unapplied plan and representative probes; they do not replace independent review or the harness's complete relink comparison.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 209,
  "new_units": [
    "game/actor_controller_76_tail",
    "game/stage_actor_controllers_77_7d",
    "game/actor_controller_7e",
    "game/stage_actor_controllers_7f_8f",
    "game/actor_controller_91_96_b9_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_04_1-c8901159/report.md",
  "usage": {
    "input_tokens": 13400041,
    "cached_input_tokens": 13056128,
    "cache_write_input_tokens": 0,
    "output_tokens": 59445,
    "reasoning_output_tokens": 22856
  }
}
