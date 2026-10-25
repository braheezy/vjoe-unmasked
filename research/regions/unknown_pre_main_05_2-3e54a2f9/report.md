# unknown/pre_main_05_2: identification and factory preparation

Session **3e54a2f9**, 2026-10-16 PDT / 2026-10-17 UTC. **Proposed, not applied.**
The requested `.text [0x800B1524,0x800C0264)` contains **191 functions / 60,736 bytes (0xED40)**. Three reconstructed actor-controller groups cover it exactly. Each has a representative exact ordinary-C probe under unchanged **ProDG 3.9.3 `-c -O3`**; eleven probes reproduce **2,100 distinct original linked bytes**. Recommend all three for independent game C factory admission review.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Primary exact probe | Disposition |
|---|---|---|---:|---:|---|---|
| `game/actor_controller_a9_tail` | `0x800B1524` | `0x800B5BF0` | 26 | 18,124 | `fn_800B2618`, 276 bytes | game C compatible; ready recommendation; medium confidence |
| `game/actor_controllers_ad_be` | `0x800B5BF0` | `0x800BAE20` | 83 | 21,040 | `fn_800B8EF4`, 428 bytes | game C compatible; ready recommendation; medium confidence |
| `game/actor_controllers_c1_db_front` | `0x800BAE20` | `0x800C0264` | 82 | 21,572 | `fn_800BF258`, 292 bytes | game C compatible; ready recommendation; medium confidence |

The application plan is [proposal.json](proposal.json), with its [text-only split fragment](proposal.splits.txt). The complete ascending [191-row function map](function-map.md) includes every end address, byte extent, family, observed registry/table slot and reconstructed responsibility. No anonymous text remainder is needed on present compatibility evidence. Character/asset identities, historical source language, original file organization and many field meanings remain unresolved. None of the names claims an original filename.

## Inputs, previous research and limits

Read first: `AGENTS.md`, `research.md` including mixed-toolchain evidence and selected compiler, the identification skill, current config/splits/symbols, and latest canonical journal through `python3 tools/decomp_journal.py show`. Relevant prior reports: [A9 front and neighboring controllers](../unknown_pre_main_05_1-45ff391b/report.md), [DB continuation and later systems](../unknown_pre_main_06-92a803b8/report.md), and [actor registry/ABI study](../unknown_pre_main_00_1-475c6856/report.md). Their table/layout findings were independently checked here. Their probes do not count as this session's compiler evidence.

Primary inputs are `build/GVJE08/asm/unknown/pre_main_05_2.s`, its split ELF, whole-game original split assembly, authoritative symbol/split maps, and `out/P-GVJE/sys/main.dol`, SHA1 **d146bb1d3ee33a3350a5c22117f64b65cd19296d**. Every scoped assembly body equals the original DOL and every extent agrees with the canonical symbol map. [coverage.json](coverage.json) records the checks. This validates original inputs; it does not claim that all 60,736 bytes have been compiled from C.

The whole-game scan deduplicates **125** superseded nonzero assembly entries by address, verifies duplicate bodies agree, and prefers current split ownership. It excludes a zero-size runtime alias sharing a gap's address. This avoids counting retained anonymous files twice. The scoped inventory is unambiguous. See [analyze.py](analyze.py) and [superseded-input metadata](artifacts/superseded-assembly.json).

Static scans record **697 distinct symbol-bearing referenced addresses**, **220 aligned data words targeting scoped function starts**, and **52 incoming direct call sites**: 28 internal and 24 external. All **30 scoped indirect calls** were traced: 29 fixed global actor-state dispatches and one explicit callback argument. No indirect tail branch (`bctr`) occurs in scope. Scans can miss computed pointers, aggregate-relative strings/resources and dynamic callback paths. No Ghidra program, donor, web identity lookup, decompiler guess or runtime trace was used. External library/SDK callees retain their own classifications.

All session writes are confined to this supplied research directory and `scratch/unknown/pre_main_05_2/`. No canonical source, splits/symbols, manifest, compiler pin, oracle/tools, original input, shared build file or queue was edited. No promotion, Ninja/full build, download, commit or nested agent ran. The skill's generic index-update advice is superseded by the explicit edit restriction. No journal entry was added: typed-array/ABI lessons reuse existing entries, and no rare new general rule was established.

## Observations: actor interface and language evidence

**0x8009F5FC** reads selector byte **+0x9A**, **0x8009F60C** scales it by eight, and **0x8009F618** calls the first word in registry **0x8021CFC8**. Engine loops **0x8009F984/0x8009FB28** and response-body behavior support operational update/contact labels. Major/action/substage bytes are **+0x90/+0x91/+0x92/+0x93**; transition helpers **0x800FE8C0/0x800FE8D8** explicitly write them. Kind **+0x94**, subtype **+0x95**, and selector **+0x9A** are distinct fields even when observed numbers coincide.

Shared layout includes position **+0x60..+0x68**, orientation **+0x6C..+0x74**, scales **+0x78..+0x80**, model **+0x84**, flags **+0x8C/+0x7A8**, contact record **+0x5E8**, health **+0xFAC**, linked arrays and attachment **+0x250**. Context pointer **0x803381B0** provides suspension **+0x52430**, frame snapshot **+0x52478**, float frame factor **+0x52484**, and freeze bit **+0xA80 & 0x2000**. Actor **+0x15B** is a per-record gate. Engine iteration independently supplies **0x1270 actor stride**. **0x802C6280** is a shared target/player-like record; no character identity is recovered.

Static arrays are indexed by state bytes, loaded with `lwzx`, and invoked through `mtlr`/`blrl`. The exception is **0x800B3348**, whose target is argument **r4**, copied to r10 at **0x800B3314**. Caller **0x800B2EBC** supplies **0x8003B2D8** at **0x800B2FFC/0x800B3004**, then invokes the helper at **0x800B300C**. This is a passed callback, not an object-vtable load. See [all indirect windows](artifacts/indirect-sites.json).

Substantial bodies across the scope manipulate explicit states, health/contact, linked actors, ESPs, motion, timers and audio. Numeric template-copy loops and conversion biases have concrete gameplay consumers. No scoped RTTI/EH/object-vtable or SDK implementation was observed. Positive procedural/layout evidence, consistent codegen patterns and eleven exact ordinary-C reproductions support **game C compatibility**, not proof of an exact historical compiler release or exclusion of all possible C++ syntax. **38 empty callbacks**, **seven 12-byte setters**, short removal leaves and **32-byte forwarding wrapper 0x800BC82C** are not compiler-family evidence.

## Group 1: A9 tail and helpers

**Observed membership.** Registry **0x8021D510/0x8021D514** points to preceding **0x800AD3DC/0x800AD870**. Earlier update references major table **0x8021E36C** at **0x800AD55C/0x800AD560** and **0x800AD808/0x800AD80C**. Entries 2..6 are scoped **0x800B44E4/0x800B5784/0x800B58AC/0x800B58AC/0x800B575C**. Earlier action wrapper **0x800ADB88** references **41-entry 0x8021E3D8** at **0x800ADB9C/0x800ADBA4**. Entry 10, word **0x8021E400**, points to scope-start **0x800B1524**. Entry 11 is primary probe **0x800B2618**. Reused external common action at entry 21 retains external ownership. Special major-2 wrapper **0x800B44E4** references eight-action **0x8021E524** at **0x800B4550/0x800B4558**, dispatching at **0x800B4588**.

**Large bodies.** **0x800B1524 (4,340 bytes)** implements substages 0..9, subtype choices, frame-scaled timers, bone/matrix/vector operations, terrain/effect queries and repeated ESP allocation. It synchronizes linked **+0x1068**, including linked counter **+0x9B4**. Calls to preceding A9 helpers **0x800B0E1C/0x800B0FD0** include **0x800B1944/0x800B1A54** and six other sites. **0x800B2854 (1,640)** combines target-relative heading, randomized counters, alpha changes, state choices and ring release at **0x800B2A0C**. **0x800B2EBC (1,088)** drives alternate animation/contact and calls ring trigger **0x800B32FC** with an explicit callback.

**0x800B32FC (188)** gates by context/counter, invokes the passed callback with actor and id **0x34F**, sets **+0x1041/+0x1050** and allocates ESP **0x34E**. **0x800B33B8 (592)** visits **32 links at +0x8B4**, reuses or creates ESP 0x34F, computes angle sectors and matrix-derived radial motion, then resets ring fields and plays sound. **0x800B3608 (104)** releases those links. **0x800B3670/0x800B38EC (636/832)** combine animation, visibility ramps, ring release and child requests. **0x800B3DB8 (1,836)** has eleven substages with fade/animation/camera and patterned children through earlier **0x800B10A8**, then volumes/list cleanup. Special actions **0x800B46A4..0x800B53D0** share reaction counters, staged animation/motion and death-versus-recovery routing. **0x800B5784 (296)** releases actors **+0x1074/+0x1078**, advances a fade/countdown and marks removal.

**Helpers justify the right edge.** **0x800B58F4 (272)** is called by A9 initializer at **0x800ADB24** and creates model/resource **0x49/0x4A** attachments. **0x800B5A04 (384)** spawns kind **0xA0/0xA1**, uses an angle table and reciprocal **+0x106C** links; its five callers are earlier A9 actions, including **0x800AF7EC/0x800AF7FC**. Predicate **0x800B5B84 (108)** is called by A9 update at **0x800AD420**. **0x800B58B0** follows context **+0xC78** and next **+0x784**, marking active kind 0xA2 actors for removal. These actual relationships support retaining helpers through **0x800B5BF0**.

**Compiler and disposition.** Primary **0x800B2618** reproduces **276/276 bytes**: animation 4, motion flags **+0x7E7/+0x7E8**, orientation-sensitive flag choice, frame-scaled float ramp **+0x7EC**, fallthrough and transition (1,1). Constants **0x801FF8CC..0x801FF8D8** are pi/2, 9, 0 and approximately 1.4. List/flag helper **0x800B58B0** adds **68 exact bytes**. Larger-body and table inspection corroborate both. Recommend all 26 functions as game C compatible. A common external 32-byte wrapper **0x80029EE8 at 0x80029EF4** forwards to **0x800B2EBC**; reuse does not establish another boundary.

**Next work.** Recover A9 resource/placement identity and complete actor/contact types; reconcile explicit callbacks and mixed spawn ABI with the existing front. Two saved nonexact probes need source-shape work, not a compiler switch. No character/boss name is recovered.

## Group 2: AD through BE

These nine registry/state domains are deliberately aggregated, not asserted to be one historical file.

| Family | Scoped interval | Functions | Registry pair | Major / nested tables |
|---|---|---:|---|---|
| AD | `0x800B5BF0..0x800B5EC8` | 9 | `0x8021D530` | `0x8021E6B4` |
| AE | `0x800B5EC8..0x800B7144` | 14 | `0x8021D538` | `0x8021E6D0 / 0x8021E6EC / 0x8021E6FC` |
| AF | `0x800B7144..0x800B774C` | 7 | `0x8021D540` | `0x8021E7E4` |
| B0 | `0x800B774C..0x800B818C` | 9 | `0x8021D548` | first seven callbacks at `0x8021E800` |
| B8 | `0x800B818C..0x800B8318` | 7 | `0x8021D588` | `0x8021E9DC` |
| BA | `0x800B8318..0x800B85DC` | 7 | `0x8021D598` | `0x8021E9F8` |
| BC | `0x800B85DC..0x800B8BBC` | 9 | `0x8021D5A8` | `0x8021EA14` |
| BD | `0x800B8BBC..0x800B8EF4` | 4 | `0x8021D5B0` | `0x8021EB10` |
| BE | `0x800B8EF4..0x800BAE20` | 17 | `0x8021D5B8` | `0x8021EB54 / 0x8021EB70 / 0x8021EB84` |

**Representative observations.** AD **0x800B5D00** transforms an attachment into world position and detaches; **0x800B5D68** selects a context-gated event/ESP path, target-state helper, audio/camera and removal. Exact **176-byte update 0x800B5BF0** includes gating/freeze, static dispatch and removal.

AE **0x800B6068 (488)** installs model/contact state, randomized health and difficulty adjustments, then requests a **0xBC** child and attaches it. Exact **0x800B6010 (88)** scales damage by 100 and selects death at zero health. **0x800B6588 (892)** chooses direction/variant-specific reactions and recovery/death. **0x800B693C (1,424)** performs randomized model/ESP **0xE2..0xE5** fragmentation and detach/removal. Shared external action **0x80052DE0** in AE's table remains outside scope.

AF **0x800B7490 (664)** submits several contact templates, selects audio by mode, changes angle, then scans up to **128** candidates from **0x800EA708**. Matching **+0x30C/+0x314** links and reference-height tests cause height/depth adjustments. “Surface-linked carrying” is interpretation, not a recovered actor identity. B0 **0x800B7A80 (560)** terminates by timeout, height or target distance; otherwise it smooths heading and integrates transformed velocity. **0x800B7CB0 (760)** chooses a response angle by action, resets target/color fields and creates ESP **0x29F**. Exact B0 response **0x800B7880 (136)** maps contact masks **0x880/0x40/0x10** to actions 7/6/5/4.

B8's small family uses shared model initialization and cleanup. BA **0x800B844C (220)** copies a 56-byte contact template and submits three offset volumes when target state is **0x010Dxxxx**; **0x800B8534 (156)** creates a death effect and marks removal. BC **0x800B8940 (624)** stages detach, random motion/scalars, ESP allocation, audio/camera and removal. BD **0x800B8C54 (456)** increases scales and copies its contact descriptor twice with opposite offsets before cleanup. These are actor clients of engine services, not implementations of those services.

BE **0x800B93E4 (2,520)** has six substages of target-relative turning, sinusoidal vertical movement, difficulty-dependent children and matrix-position spawn helper **0x800BA6A8**. **0x800B9DBC (2,208)** is a related movement/child action. **0x800BA894 (1,404)** creates nine attached effects, emits randomized ESPs while descending/turning, then performs audio/event and removal. Large handlers were inspected with their small wrappers and table memberships.

**Compiler and disposition.** Exact **0x800B8EF4 (428 bytes)** includes frame snapshot, height clamp, target-controlled visibility, freeze/static dispatch, removal and **eight** contact descriptor submissions. AD update, AE response and B0 response add **400 exact bytes** elsewhere in the aggregate. This positive evidence supports all 83 functions as game C compatible, with medium confidence. No original filenames are recovered.

**Next work.** Recover resources and complete actor/contact/model types, AF surface semantics and B0/BE vector/float ABIs. The original **0x8021E800** symbol spans 84 bytes, but only its first seven words are callbacks: its numeric tail must not be invented into a 21-method vtable. Finer family splits need stronger source evidence.

## Group 3: C1 through DB front, including EA alias

| Family | Scoped interval | Functions | Registry pair(s) | Major / nested tables |
|---|---|---:|---|---|
| C1 | `0x800BAE20..0x800BB554` | 6 | `0x8021D5D0` | `0x8021EF7C` |
| C4 | `0x800BB554..0x800BBC98` | 6 | `0x8021D5E8` | `0x8021EFD0` |
| C5 | `0x800BBC98..0x800BBE04` | 6 | `0x8021D5F0` | `0x8021EFEC` |
| C6 | `0x800BBE04..0x800BC05C` | 6 | `0x8021D5F8` | `0x8021F008 / 0x8021F010` |
| C7 | `0x800BC05C..0x800BCFB8` | 13 | `0x8021D600` | `0x8021F01C / 0x8021F038` |
| C8-CD | `0x800BCFB8..0x800BD5AC` | 9 | `0x8021D608..0x8021D630` | `0x8021F120 / 0x8021F13C` |
| CE / EA | `0x800BD5AC..0x800BD89C` | 10 | `0x8021D638 / 0x8021D718` | `0x8021F1E8 / 0x8021F204` |
| CF / D0 / D8 | `0x800BD89C..0x800BEC4C` | 11 | `0x8021D640 / 0x8021D648 / 0x8021D688` | `0x8021F20C` |
| D9 | `0x800BEC4C..0x800BF258` | 6 | `0x8021D690` | `0x8021F21C` |
| DB front | `0x800BF258..0x800C0264` | 9 | `0x8021D6A0` | `0x8021F264 / 0x8021F280` |

**Periodic/contact actors.** Exact C1 update **0x800BAE20 (180)** snapshots frame factor **0x80338178**, gates fixed state dispatch, and calls lifetime/contact services. **0x800BAF44 (1,472)** drives a four-stage ramp; subtype selects a directed geometry or target-linked geometry query, periodic ESP creation and amplitude-scaled audio. C4 **0x800BB654 (1,336)** sequences ESP **0x245/0x246/0x247**, stores five effect links and submits contact volumes at their moving positions. **0x800BBBD4 (192)** fades/terminates those effects, clears links and removes the actor. C5 has shared model/lifetime handling and an empty ordinary update state. C6 uses subtype-selected animations: exact **0x800BBE50 (112)** applies flag masks, health=1 and action selection.

C7 **0x800BC304 (1,164)** cycles flags and several timers, calls local randomized burst helper **0x800BCC98**, and copies/scales three contact descriptors according to context mode. C8-CD share primary **0x800BCFB8**, with kind-dependent descriptors and movement. **0x800BD1F8 (708)** handles timed motion, contact and vector/terrain smoothing. CE and EA share the same callback. Their **0x800BD6F8/0x800BD7F0 (248/140)** test attachment/parent action and substage, then increase/decrease alpha **+0x277** with the frame factor. Conversion sequences belong to this visual logic, not a runtime subregion.

**Composite actors.** **0x800BD998 (1,072)** copies numeric layout arrays **0x80200148/0x80200184/0x802001E4/0x80200244**. Kind CF/D0/D8 selects **5/8 ordinary children** and **1/2/3 selector-F9 links**, stored at **+0x1060** with counts **+0x9BA/+0x9B6**. It sets health 3,000 and randomized cycling delay. **0x800BDF2C (732)** visits children, counts destruction bits, advances group state, and calls **0x800BE208 (200)** to cycle three flags. **0x800BE2D0 (872)** handles child contact/damage, recognizes kind DB, spawns flashes/ESPs, derives parent-relative position and updates destruction bits/contact. **0x800BE950 (764)** selects death ESP ranges by kind, tracks four effects and child positions, then removes the group.

Exact **0x800BD89C (248)** dispatches the major state, then cleans two child groups on removal. Its signed-short loops, typed embedded pointer array and two geometry releases per secondary child reproduce every byte. The final probe reserves the measured 0x1270 actor extent; it does not invent a one-element array bound. The source shape follows the existing typed-array/short-index journal lesson. External releases **0x8019C5C0/0x8019CBF4** and cleanup **0x800A402C** were traced without transferring ownership.

**D9 and DB.** D9 **0x800BEDA0 (904)** uses subtype-directed motion, periodically calls ESP helper **0x800BF128**, and submits **ten swept contact volumes**. Exact **0x800BEC4C (96)** performs fixed dispatch and removal/model-effect cleanup. **0x800BF234 (36)** clears a reciprocal link and marks removal. DB exact update **0x800BF258 (292)** dispatches **0x8021F264 at 0x800BF2BC**, includes freeze/gate handling and six contact descriptors. **0x800BF720 (1,708)** chooses a kind-6/FF target, tracks it with normalized 3D vectors, calls response helpers, and changes color/cyclic flags. **0x800BFF0C (856)** performs indexed delay, target-relative line initialization, velocity/contact submission and timeout. It ends exactly at **0x800C0264**. Major-table entry 2 at **0x8021F26C** points to neighboring **0x800C0264**, and entries 3..6 continue through **0x800C04BC**.

**Compiler/disposition and next work.** Five exact probes cover C1 update, C6 initialization, composite dispatch/loops/cleanup, D9 update and DB update/contact: **928 bytes**. Substantive bodies across the aggregate corroborate game C compatibility for all 82 functions. Recover full child/geometry/contact/placement types and mixed spawn/response ABIs during matching. Correlate CF/D0/D8 layouts and DB parameters with resources before assigning object names. EA's shared alias is included despite being outside the unit name's shorthand selector interval. DB ownership remains partial at the supplied edge.

## Boundary decisions and alternatives

- **0x800B1524, supplied left edge:** preceding helper **0x800B1444** ends here. The right function is A9 action 10; both sides belong to continuing A9 responsibility. This is a valid function/container edge, not source-file evidence. `tail` complements the existing A9 front.
- **0x800B5BF0:** left **0x800B5B84** is A9's directly called update predicate and ends here; the preceding helpers have concrete A9 callers. Right **0x800B5BF0** is independently registered AD primary with closed major table **0x8021E6B4**. This is a strong controller-responsibility boundary.
- **0x800BAE20:** left **0x800BAE1C** is BE's final empty major callback and ends here. BE's major/action/death arrays remain on the left. Right **0x800BAE20** is C1 primary, with new state table **0x8021EF7C** and frame-factor global **0x80338178**; its large body drives distinct geometry/effect ramp behavior. This is a defensible coarse organizational cut between closed families, not proof of an original object-file edge.
- **0x800C0264, supplied right edge:** previous **0x800BFF0C** ends here; the next function is DB major state 2 in the same observed family. `front` records continuation into existing `game/actor_controllers_db_fa_tail`.

There are **no direct calls between the three newly proposed segments** in the deduplicated scan. Shared engine services and indirect registrations connect them; absence of calls alone is not source-file proof. The 24 external incoming sites comprise **23 A9-front calls and one common forwarder**. A9 tail calls back to the existing front remain documented. [Cross-boundary PCs](artifacts/cross-boundary-calls.json) preserve all service dependencies.

One broad game-code unit would hide A9's clear tail distinction; twenty per-controller files would overstate historical source knowledge. AD through DB could remain one larger aggregate. The proposed C1 cut chooses a complete registry/state-family edge and keeps the late aggregates comparable in scope. All internal families are documented for later refinement. Neither supplied outer boundary moves, and existing source/history is not merged or overwritten.

## Strings, constants and retained data ownership

There are **no directly symbol-referenced printable strings of at least eight characters** in scoped objects examined by [evidence.py](evidence.py). Known paths were checked by actual referencing PCs: `main.c` at **0x80201CF8**, `main_sub.c` at **0x80201D30**, `movie.c` at **0x80201F70**, `mvpl_sub.c` at **0x80202104**, and `snd_seq2.cpp` at **0x80205440** have no scoped user. The `aram.c` string at **0x801F6BA0** has no direct symbol-bearing code user in this scan. None supplies a filename for this region. Numeric bit patterns resembling short text are not naming evidence. Indirect string/aggregate access remains possible.

Constants include angle/pi wraps, frame-scaled motion, float ramps, coordinates/colors and integer/float conversion biases. State arrays and 56-byte contact templates are distinguished even where one scaffold symbol spans both. Composite initializer copies and repeated local contact-template copies have explicit gameplay consumers, rather than unexplained constructor/library signatures. Proposed function responsibility labels in [function-map.md](function-map.md) are reconstructed and do not rename canonical symbols.

**No data split is proposed.** Existing `.rodata [0x801FF85C,0x80200544)` stays with `unknown/pre_main_05_2`. Registry/state tables stay in `main_data .data [0x8020E4A0,0x8024B010)`. Target storage **0x802C6280** remains in `main_data .bss`, and context pointer **0x803381B0** in `main_data .sbss`. Numeric pools might historically have controller-local ownership; current evidence does not justify moving them. Existing cross-object literal relocation support retains addresses for text-only splits.

## Exact probes, reproduction and factory gate

Standalone scratch `.c/.h` files were written directly, without initializing absent source. Every probe used `python3 tools/decomp_function.py try unknown/pre_main_05_2 <function>` from this workspace with the fixed configuration. All compiled/relocated bytes were compared to original linked instructions. No relocation masking, expected-byte substitution, inline assembly, forced registers, changed flags or promotion was used.

| Function | Family | Exact bytes | Preserved C and ordinary receipt |
|---|---|---:|---|
| `fn_800B2618` | A9 | 276 | [C](probes/fn_800B2618/fn_800B2618.c), [receipt](probes/fn_800B2618/result.json) |
| `fn_800B58B0` | A9 | 68 | [C](probes/fn_800B58B0/fn_800B58B0.c), [receipt](probes/fn_800B58B0/result.json) |
| `fn_800B5BF0` | AD | 176 | [C](probes/fn_800B5BF0/fn_800B5BF0.c), [receipt](probes/fn_800B5BF0/result.json) |
| `fn_800B6010` | AE | 88 | [C](probes/fn_800B6010/fn_800B6010.c), [receipt](probes/fn_800B6010/result.json) |
| `fn_800B7880` | B0 | 136 | [C](probes/fn_800B7880/fn_800B7880.c), [receipt](probes/fn_800B7880/result.json) |
| `fn_800B8EF4` | BE | 428 | [C](probes/fn_800B8EF4/fn_800B8EF4.c), [receipt](probes/fn_800B8EF4/result.json) |
| `fn_800BAE20` | C1 | 180 | [C](probes/fn_800BAE20/fn_800BAE20.c), [receipt](probes/fn_800BAE20/result.json) |
| `fn_800BBE50` | C6 | 112 | [C](probes/fn_800BBE50/fn_800BBE50.c), [receipt](probes/fn_800BBE50/result.json) |
| `fn_800BD89C` | CF/D0/D8 | 248 | [C](probes/fn_800BD89C/fn_800BD89C.c), [receipt](probes/fn_800BD89C/result.json) |
| `fn_800BEC4C` | D9 | 96 | [C](probes/fn_800BEC4C/fn_800BEC4C.c), [receipt](probes/fn_800BEC4C/result.json) |
| `fn_800BF258` | DB | 292 | [C](probes/fn_800BF258/fn_800BF258.c), [receipt](probes/fn_800BF258/result.json) |

Headers and notes sit beside each C file. [compiler-probes.json](compiler-probes.json) links ordinary experiment paths, archived inputs, input hashes and matching linked hashes. Exact source/header files equal their successful experiment snapshots; expected/actual binaries equal original DOL ranges. Notes may contain post-experiment explanations and are not compiler inputs. Validation checks all recorded tool/config/original-object hashes against current files.

ABI checks matter beyond equality: **0x800DD9A0** returns a contact pointer (also consumed by AF at **0x800B74F4**), **0x800A3EB0** returns a byte-sized integer value although these callers ignore it, and **0x800A28EC** callers explicitly pass r4=0 even though the callee body ignores it. Final headers retain those observed interfaces. Child-group loops use a typed array and signed-short index supported by original `extsh`. Scratch declarations are research types, not canonical complete type definitions.

Two exploratory candidates remain excluded from compiler proof: **0x800B3608** compiles to **108 versus 104 bytes**; **0x800B44E4** has the original **188-byte size with 22 differing bytes**. Current inputs/receipts are in [unmatched-probes](unmatched-probes/). Next experiments are loop/register/reset-store shape for the first and context/table/index evaluation order for the second. These are normal matching questions, not evidence of another compiler. `prepare_probes.py` records initial experiment setup; archived final probes are authoritative.

For fresh reviewer reproduction, copy an archived `.c/.h` into `scratch/unknown/pre_main_05_2/` in the review workspace and run the ordinary `try` command above, retaining original ownership until application. Regenerate local analysis with `analyze.py`, `evidence.py`, and `map_functions.py`; run `validate.py` for read-only plan/probe checks. It writes only this session's coverage receipt. Generated `artifacts/` inventories/disassembly are local outputs; generators, this report, final probes and compact receipts preserve the durable evidence.

**Admission status:** all three `factory_ready: true` values are supported research recommendations. Independent review must assess boundaries, compiler/language inference and primary probes, and independently recompile them. The harness must check current ownership and idle claims/history, preserve existing A9-front/DB-tail source and tasks, retain all data ownership, scaffold only approved new text, verify coverage and the complete native DOL/original checksum, then synchronize inventory. No application/full-build step was performed here. No compiler change, symbol rename, unsupported-language adapter or existing-source migration is authorized by this proposal.

Final read-only validation **passed**: 191 canonical function extents, all original bytes and SHA1, exact ordered partition, proposal/fragment/map agreement, unused unit names, eleven exact current source/header pairs and **2,100 matching linked bytes**, unchanged pin and recorded probe inputs. See [coverage.json](coverage.json) and [validate.py](validate.py).

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 191,
  "new_units": [
    "game/actor_controller_a9_tail",
    "game/actor_controllers_ad_be",
    "game/actor_controllers_c1_db_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_pre_main_05_2-3e54a2f9/report.md",
  "usage": {
    "input_tokens": 8730234,
    "cached_input_tokens": 8386048,
    "cache_write_input_tokens": 0,
    "output_tokens": 61703,
    "reasoning_output_tokens": 16976
  }
}
