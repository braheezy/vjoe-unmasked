# Audio streaming, sound debugger and stage audio controls

Session `0c784749`, 2026-10-10 PDT / 2026-10-11 UTC. **Research and factory admission proposal only, awaiting independent recompilation and review.**

The supplied `unknown/game_or_lib_0_0_0` container holds application audio services, a sound inspector/editor, and the front of stage/game audio control. Three reconstructed responsibility groups cover `.text [0x8012426C,0x80129E1C)` exactly: **114 functions, 23,472 bytes**. Each group has a nontrivial exact ordinary C probe with the unchanged ProDG 3.9.3 `-c -O3` configuration, corroborated by other functions. Propose admission of all 114 functions; no unsupported text remainder is required by the observed classification. This is C-lane compatibility evidence, not proof that every original file was C or that the original compiler release is uniquely identified.

| Proposed unit | Start inclusive | End exclusive | Functions | Bytes | Responsibility / confidence | Admission probe |
| --- | --- | --- | ---: | ---: | --- | --- |
| `audio/stream_and_sound_support` | `0x8012426C` | `0x80126BCC` | 78 | 10,592 (`0x2960`) | Four-slot DVD/ARAM/AX streaming and interleaved sound registry/request/bank services; medium coarse-boundary confidence | `fn_8012587C`, 136 exact bytes |
| `audio/sound_debugger_body` | `0x80126BCC` | `0x801298D8` | 28 | 11,532 (`0x2D0C`) | Typed parameter editing and sound/stream/MIDI/wavetable/ADSR/AUX/master-volume rendering; high responsibility confidence | `fn_8012927C`, 264 exact bytes |
| `game/stage_audio_controls_front` | `0x801298D8` | `0x80129E1C` | 8 | 1,348 (`0x544`) | Audio startup, stage asset loading, effect presets and gameplay request routing; high responsibility confidence | `fn_801298D8`, 172 exact bytes |

Every name is newly assigned, not a recovered original filename. `body` acknowledges the debugger initializer interleaved in the first group. `front` acknowledges game audio functions continuing beyond the supplied right boundary. The first group also starts inside an existing stream service. The numbered original container is not treated as an original compilation unit.

Deliverables: [proposal.json](proposal.json), text-only [proposal.splits.txt](proposal.splits.txt), and this report. The [complete function map](function-map.md) gives all 114 original symbols, extents, reconstructed aliases, responsibilities and original-instruction links; its machine-readable counterpart is [function-dispositions.json](artifacts/function-dispositions.json).

## Inputs, previous research and scope limits

Read AGENTS.md, research.md, the identification skill, compiler configuration, split/symbol files and the latest shared journal through `python3 tools/decomp_journal.py show`. The prior [AUX effect front report](../unknown_game_systems_2-d821ca77/report.md), [earlier sound-container observations](../game_systems_2.md), and research.md's source-path and toolchain findings informed this investigation. The AUX report already establishes the shared bus record stride `0x6A8`, callback/effect selection, and callers in the present region. Its exact probes do not substitute for this session's own probes.

Inputs are the original DOL, existing split assembly and linked split object. Original DOL SHA1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. All scoped assembly instructions were independently checked against their original linked DOL bytes; [validation.json](artifacts/validation.json) records exact coverage. Analysis used original assembly/bytes, not Ghidra names or decompiler output.

This session edits only its research directory and isolated probe scratch. No split application, source/manifest/symbol changes, compiler selection, queue writes, builds, tool downloads, commits or nested agents were performed. Installed tools and original split inputs were read. The harness owns canonical application and full native DOL verification after independent review; this report does not claim those checks passed. No journal entry was added: the useful ABI and layout cautions here are specific instances of existing guidance.

## Observations: streaming and shared sound support

### Four slots and seven states

`fn_80124354` loads records at `0x802EACE4` at `0x80124394/0x8012439C`, iterates four entries of stride `0x14C`, skips inactive flags, calls DVD health and control processing at `0x801243B8/0x801243C0`, then dispatches by signed byte +9 through `0x8023B854` (base references `0x80124398/0x801243A0`, indirect call `0x801243DC`). Dirty voice updates follow at `0x801243E4`. Sound frame tick `fn_8012267C` calls this entry at `0x80122698`; that outer tick runs among sound update/interrupt-control operations.

Original handler pointers and independently referenced diagnostic labels agree on seven stream states:

| State | Label from `0x8023BFE8` | Handler | Observed action |
| ---: | --- | --- | --- |
| 0 | WAIT | `0x80124408` | Poll halt/cancel |
| 1 | READY | `0x80124434` | Prepare transfers or cancel |
| 2 | PLAY | `0x801244B0` | Fade/cursor/refill/error processing |
| 3 | NO READ | `0x8012453C` | Final playback/voice-state monitoring |
| 4 | CLOSE | `0x801245A4` | Wait for in-flight work, close file and release voices |
| 5 | IDLE | `0x80124408` | Poll halt/cancel; separate reaper clears finished slots |
| 6 | ERROR | `0x80124604` | Restore saved state/resume/refill |

The diagnostic renderer loads the label table at `0x801282F8/0x801282FC`, and uses it at `0x8012836C`; `0x80337848` is **seven byte colors**, loaded at `0x80128368`, not a pointer table. [tables.json](artifacts/tables.json) preserves original bytes, pointers and labels. Labels are recovered data; descriptive handler aliases are reconstructed.

### Asynchronous transfer and voice handlers

`fn_80124A30` (232 bytes) consumes queued reads, uses the embedded file at stream +`0xD0`, main-memory buffer +`0x14`, buffer size +`0x68`, position +`0x58`, and file base +`0x54`. It loads callback `fn_80124C60` at `0x80124A80/0x80124A98` and calls the DVD-like asynchronous read at `0x80124AB0`. It marks active byte +`0x96`, advances position, and chooses end-of-read versus looping from flags +`0x1C`.

`fn_80124B18` (328 bytes) queues ARAM transfers through `fn_801D3414` at `0x80124BBC/0x80124BE8/0x80124C18`. Requests are embedded at +`0x10C`/+`0x12C`, ARAM bases at +`0x6C`/+`0x70`, DMA slot index +`0x9E`, size +`0x60`. In the two-transfer branch, the first request has NULL completion callback and the second has `fn_80124CEC`; the single-transfer branch installs that callback on the first request. Callback loads occur at `0x80124BC4/0x80124BCC` and `0x80124BF4/0x80124BFC`. Both completion handlers scan the same four stream records by embedded object identity, then update active/queued/index fields. This is an application buffering layer consuming DVD/ARQ services.

`fn_80125390` (696 bytes) constructs AX address/ADPCM/SRC descriptors and configures left and optional right voices. Literal loads at `0x801253AC..0x801253CC` identify 32,000 Hz, scale 65,536 and double 2^31 at `0x802054C0/C4/C8`; the 2^31 branch handles unsigned float-to-integer conversion. Voice setup calls repeat at `0x80125500..0x80125540` and `0x801255E8..0x80125628`. `fn_80125648` claims application records and AX voices at priority 31, retaining incoming r4 channel index and four separate failure diagnostics at `0x802054D0/F4/0x80205518/3C`. `fn_80125724` initializes mixing/fades and starts voices; `fn_80125D74` applies dirty attenuation/pan/AUX settings.

The representative exact `fn_8012587C` probe covers volume recomputation, left/right running-state tests, attenuation and voice-state calls, and the mono flag gate. It is neither an empty function nor a setter. Hardware voice state at +`0x146` is corroborated by the local callee `fn_801D5E34`, which writes that halfword and synchronization flags. The public [doldecomp AX header](https://raw.githubusercontent.com/doldecomp/dolsdk2001/master/include/dolphin/ax.h), checked 2026-10-11, places AXPB.state at +`0x0E` inside AXVPB.pb at +`0x138`, and exposes consistent allocation/free/state APIs. API names are inferred from behavior/layout; no exact SDK version or compiler is claimed. [SDK provenance and limits](artifacts/sdk-reference.json) records this comparison.

### Interleaved shared services

From `0x80125E6C`, the code uses sound control `0x802D95C0` for pause/resume flags, six master-volume halfwords +`0x2E..0x38`, attenuation conversion and a sound-local PRNG. The forward table at `0x8023B870` contains 128 signed entries; inverse lookup `fn_80125FB0` also prints a concrete volume error when no threshold is found.

`fn_80126138` clears `0x860` bytes at `0x8030B220`, sets debugger defaults, clears 32 and four list slots and caches the silent ARAM location. Its caller is sound startup `fn_801224C8` at `0x8012255C`. This is a debugger initializer embedded among support services, so contiguous text ownership cannot put every debugger-related function in the debugger body without speculative fine fragmentation.

`fn_801261E4` initializes 64 voice records at `0x802DB7B4`, stride `0x20`. Type 1 denotes ordinary synth ownership, type 2 MIDI ownership and type 3 streaming ownership in the inspected callers/initializers; these are reconstructed meanings of observed tags. `fn_801263E4` (424 bytes) first searches a bounded range for free records, then finds minimum signed priority and greatest age among ties, checks request/type/busy flags and releases an owner at `0x80126570` before reuse. Its incoming r4 priority matters even though one wrapper forwards it without otherwise inspecting it. `fn_801265D4` exactly matches C for a typed 64-record bank/entry scan.

`fn_80126740` clears two banks of 64 request records at `0x802DA3B4`, stride `0x28`; subsequent functions apply overrides and search the active buffer. `fn_801269BC` and `fn_80126A00` register packed sound/stream banks with relative offsets in `0x20`/`0x10` registry records at `0x802DDEB4`/`0x802DE2B4`. Link resolution uses high four bank bits/low twelve entry bits and `0x18`-byte sound entries. `fn_80126B14` follows wavetable patch/region/articulation structures to derive volume/pan. Registration is called from stage/main code, including `0x800E0D54`, `0x800E1584`, `0x80117AFC`, and scoped `0x80129B34`. Volume lookup has 16 call sites in ten functions, including the out-of-scope positional sound code.

These dependencies justify retaining one broad streaming/shared-support group. The streams, registry, bank/request services and debugger reset could have separate original files; that remains a hypothesis.

## Observations: sound debugger body

The body begins with typed callbacks `0x80126BCC..0x80126DE8`, pointed to by the initialized table `0x8023BCE0`. They edit scalar byte/short values, packed fields and masks from descriptor type, selection state and input masks. `fn_80126D80` exactly matches 104 bytes of C including type-derived mask generation and a key-gated halfword XOR. `fn_80126DEC`, `fn_80126EA4`, and `fn_8012702C` implement short wrap and float/integer parameter stepping. Descriptor records are 24 bytes; effect-specific ranges start at `0x8023BCF4`, `0x8023BD84`, `0x8023BDFC`, `0x8023BE44`, and `0x8023BF1C`. Their original bytes are preserved without inventing an original descriptor typedef.

All major renderers were inspected, beyond the easier probes:

| Function / bytes | Decisive observed behavior and actual string reference sites |
| --- | --- |
| `0x8012733C` / 1,336 | Full sound-entry view. PATCH at `0x80205610` loaded `0x80127388/90`; priority, AUX, pan, pitch, linked request, DLS/synth/AX volume and pan outputs through game text service |
| `0x80127874` / 744 | MIDI request/player view, stream/sequence position, tempo, playback and fade state; player lookup and fallback shared MIDI records |
| `0x80127C14` / 1,540 | Stream ring/transfer/cursor inspection. DVD E/S at `0x80205904` loaded `0x80127CFC/0x80127D04`; DMA NIE at `0x80205934` loaded `0x80127D64/6C`; four-slot state view at `0x80128170` |
| `0x801283A4` / 1,440 | Sixteen-channel MIDI matrix. TRACK at `0x80205AD0` loaded `0x801283D0/D8`; CH_VOL at `0x80205B00` loaded `0x80128464/6C`; NOTE ON, priority, program, express, pitch, modulate, hold and AUX fields |
| `0x80128944` / 1,012 | WTREGION at `0x80205B98` loaded `0x8012895C/64`; WTART at `0x80205C44` loaded `0x80128AE4/EC`; WTSAMPLE at `0x80205CDC` loaded `0x80128C28/30`; ADSR and ADPCM/length details |
| `0x80128FBC` / 704 | AUX record stride `0x6A8`, effect names from `0x8023C030`, EXECUTED/CHANGING/STOPPED states, allocation count and routing; callback dispatch at `0x801291B4` |
| `0x8012975C` / 380 | Six sound-control volume selectors and current selection arrow |

`fn_800C2610`/`fn_800C26B8` are the shared variadic formatting/text services. The scoped code passes coordinates, colors and format strings to them. `fn_80128FBC` dispatches through `0x8023C048`: NULL for OFF, then `0x8012927C`, `0x80129384`, `0x80129468`, `0x80129504`, `0x80129678`. The exact 264-byte admission probe at `0x8012927C` reads six high-reverb float fields at +`0x1D4..0x1E8`, preserves the unused first callback argument, passes float varargs with the appropriate CR marker, and prints at successive y offsets. Its float loads, register scheduling, callback ABI, external data relocations and six calls are all compared without masking.

The initialized page table at `0x8023BFC4` contains sound page, streaming page, AUX twice, and master-volume page callbacks. There are **no observed direct external callers** into this proposed debugger body; every incoming direct edge from outside is absent in the complete assembly scan. No initialized data pointer to the page/editor tables was recovered by the extra pointer-chain scan. Internal render dispatch is established, but top-level consumer/reachability is unresolved. A dormant release/debug feature is a hypothesis, not a demonstrated fact; computed/interior references and runtime-installed dispatch are not excluded. Preserve original code and tables regardless.

Actual I.S.S.(SIT) / Stream(RIT) routing labels at `0x80206080/98/B0/C8` are loaded at `0x801291C8/CC`, `0x801291F0/F4`, `0x8012921C/20`, `0x80129244/48`. They support sound-resource terminology. They do not recover a vendor, middleware implementation, or filename. The responsibility is an application sound inspector/editor; vendor attribution remains unknown.

## Observations: stage/game audio controls front

`fn_801298D8` is called from startup `fn_800E1758` at `0x800E19CC`. It initializes AR/ARQ-like SDK services and the sound subsystem, assigns stream bases `0xD00000`, `0xD10000`, `0xD20000`, `0xD30000` through calls at `0x80129904/10/1C/28`, and sets all six volume selectors to 120. Its 172-byte ordinary C reconstruction matches exactly.

The 472-byte `fn_80129984` makes stage asset loading concrete. It patches a stage-dependent character into path buffers, calls loaders, advances the game's arena pointers with 32-byte alignment and registers banks. These are actual references, not attribution from nearby strings:

| Original path | String address | Base/low references | Loader / registration call |
| --- | --- | --- | --- |
| `bgm/stage0?.bkr` | `0x802064A0` | `0x80129994/0x8012999C` | `0x801299E0` / `0x801299F8` |
| `voice/st0?_xa.bkr` | `0x802064B0` | `0x80129A00/0x80129A04` | `0x80129A60` / `0x80129A78` |
| `se/st0?.pcm` | `0x802064C4` | `0x80129A80/0x80129A84` | `0x80129AD0` |
| `se/st0?.blk` | `0x802064D0` | `0x80129AD8/0x80129ADC` | `0x80129B1C` / `0x80129B34` |

`fn_80129B5C/0x80129B94` reset/select effects using game state and four cached halfwords. `fn_80129C20` writes three-channel bus-A delay fields then selects bus 0/type 4 at `0x80129C84`; `fn_80129C9C` writes bus-B standard-reverb fields then selects bus 1/type 2 at `0x80129CFC`. The prior AUX report independently confirms these relationships.

`fn_80129D10` has **652 direct call sites from 274 distinct functions**. For example, gameplay caller `fn_8001887C` invokes it at `0x80018928/0x800189AC`. It gates on game context +`0x574` bit `0x08000000`, remaps bank-0 entries <=81 by +200 under context +`0xAA4` bit `0x40000000`, and adjusts AUX override bytes using game/actor flags before requesting through `fn_8012032C` at `0x80129DB4`. The additional exact 84-byte `fn_80129DC8` probe covers the same gate with special mode/override settings. Concrete game callers/globals, asset formats and effect setup establish this group's application role.

## Boundary reasoning and alternatives

**Supplied left `0x8012426C`: inherited partial-service boundary.** The preceding `fn_80124248` calls stream control `fn_80124178` with mode 3. Earlier `fn_8012419C` uses the same four `0x14C` records, shared sound flags and per-stream dirty/control fields. The first three scoped functions perform stream request queries. Stream responsibility demonstrably crosses the left scope limit; do not infer a source-file start or extend the proposal outside authorized bounds.

**Internal `0x80126BCC`: support-to-editor boundary.** The left function `fn_80126B14` derives wavetable volume/pan and returns at `0x80126BC8`; its caller includes widely used volume lookup `fn_80126AC0`. The next function handles descriptor types and input masks to edit fields; the following callbacks form `0x8023BCE0`. This is a useful coarse responsibility boundary. Shared records and debug reset `0x80126138` on the left are acknowledged cross-boundary dependencies, not evidence of an original file split.

**Internal `0x801298D8`: renderer-to-game-control boundary.** The left master-volume renderer ends at `0x801298D4`. The next function begins AR/ARQ/sound startup and four ARAM-base assignments, has a main startup caller, then transitions into stage-specific asset and game request code. This is the strongest internal application-responsibility transition; no original filename is recovered.

**Supplied right `0x80129E1C`: inherited partial game-audio boundary.** The next function `fn_80129E1C` still gates on the same game flag, checks actor flags, computes actor/listener positional distance from actor +`0x19C` and game +`0x19E8/EC/F0`, derives attenuation/pan and requests through the same sound wrapper. It is outside the supplied scope. The proposed suffix `front` records that continuation.

Alternatives considered: one 114-function sound unit would be coherent at subsystem level but obscure the clear debugger/game-control transitions. A split at every stream/registry/request/bank helper family would imply unsupported original-file precision and fragment debugger reset from its surrounding initializer/support services. Moving that one initializer into a tiny separate text unit would not improve factory disposition. Extending either outer edge would exceed scope and overlap neighboring scaffold/history. The three-group choice is intentionally coarse.

## Language/compiler disposition and factory evidence

**Measured observations:** all 75 frame-creating scoped entries start `stwu; mflr` (45 in support, 22 in debugger, eight in game controls), with register-save/scheduling patterns reproduced by pinned C probes. Other entries are leaf loops/queries or one no-op. Large functions use fixed records, signed byte/short conversions, procedural dispatch, float math and C-style variadic calls. Inspected SDK callees such as `0x801D3414`, `0x801D3884`, `0x801D5E34` save LR before stack allocation and implement device service primitives; the application layer has distinct orchestration and records. These fingerprints corroborate the exact measurements; they do not independently identify a unique compiler version.

The adjacent actual path `D:/NGC/redhot/prog/snd_seq2.cpp` at `0x80205440` is referenced by panic paths in `fn_801230C4` at `0x80123180/88`, `fn_80123300` at `0x80123490/98`, and `fn_801235EC` at `0x801236BC/C4`. [source-path-xrefs.json](artifacts/source-path-xrefs.json) preserves the complete found uses. All are outside scope. Their callers/callees connect to this sound layer, but that does not assign their filename or C++ language to every sound function. No recovered scoped source-path attribution, class construction, vtable/EH behavior, or vendor-library implementation signature establishes a C++/middleware/SDK portion here. Historical procedural C++ remains possible; current ordinary C support is the classification being proposed.

**Admission rationale:** support has exact stereo/mono service and typed registry-loop probes plus inspected state/transfer/voice/priority handlers; debugger has exact float-varargs rendering and typed editor probes plus every major large renderer; game controls have exact startup and flag-gated request probes plus actual stage paths/game callers. This is broader evidence than one trivial setter. It supports three `game_c` factory-ready claims, subject to reviewer assessment of the extrapolation, not a claim that all functions already match.

| Function | Role | Expected / actual | Result | Experiment |
| --- | --- | ---: | --- | --- |
| `fn_8012587C` | Primary support probe | 136 / 136 | MATCH, zero bytes differ | `7a2fac78026f47e2983c3f6f711cb998` |
| `fn_801265D4` | Support registry-loop corroboration | 84 / 84 | MATCH | `a7afa3206e174898bc172f1af53a2f2d` |
| `fn_8012927C` | Primary debugger probe | 264 / 264 | MATCH | `3c3b7d187a2546e99da5fd165ed4d02b` |
| `fn_80126D80` | Debugger editor corroboration | 104 / 104 | MATCH | `ad40403b68974de680201312554973e5` |
| `fn_801298D8` | Primary game-control probe | 172 / 172 | MATCH | `28cc8d57a74f4958b340a864b291d39e` |
| `fn_80129DC8` | Game request corroboration | 84 / 84 | MATCH | `3310776d956b4fb6bb3366ac1c4a4825` |

Consult [compiler-probes.json](artifacts/compiler-probes.json) for receipt paths, source/header hashes, expected/actual SHA256, configuration and all 18 exploratory attempts. All six exact candidates' current scratch C/H hashes were checked against saved matching snapshots. All saved expected/actual binaries compare equal. Primary expected/actual SHA256 values are:

- Support: `2d7f6169504c29bb349f7f6049fa436d149912db301909b929ccafec05745509`.
- Debugger: `bd52eaf61cbc806a29591bc33ee630be53ebc9114436b66528b7d4e83e1f02e4`.
- Game controls: `fdfb0d867cca84f5c549d5a80cb3099dadd30b04aa5b8e746fc7862b56941982`.

Standalone C/H/notes were written directly under `scratch/unknown/game_or_lib_0_0_0/`, without missing-source `init`. The candidate files use ordinary C and partial observed structures; no inline assembly, instruction arrays, register prescriptions, masking or flag overrides. Reproduce primary comparisons from this workspace:

~~~sh
python3 tools/decomp_function.py try unknown/game_or_lib_0_0_0 fn_8012587C
python3 tools/decomp_function.py try unknown/game_or_lib_0_0_0 fn_8012927C
python3 tools/decomp_function.py try unknown/game_or_lib_0_0_0 fn_801298D8
~~~

[Archived probes](probes/) retain C/H/notes, compiler object, expected/actual bytes and result receipts for all six matches. [Unmatched probes](unmatched-probes/) preserve three exploratory functions and failure receipts: fade stepping `fn_80124870` reaches the original 136-byte size with four differing bytes, voice acquisition `fn_80125648` reaches 220 bytes with twelve differences, and owner release `fn_80126248` remains shorter. They are not promoted or used as admission evidence. A source-shape failure does not justify changing the pin.

## Data ownership and reconstruction limits

Application uses existing `.rodata [0x802054C0,0x802064F0)` in the original container, initialized tables in shared `main_data`, and BSS globals. **Every data owner remains unchanged.** `proposal.splits.txt` contains `.text` only; the harness should retain the original container's `.rodata` even if all text moves. Strings/literals/tables have semantic relationships to the three groups but references alone do not recover original linker-object ownership. No proposed data split is included.

Observed layouts for future declarations are stream array stride `0x14C`, sound voice registry `0x20`, request array `0x28`, sound bank registry `0x20`, stream bank registry `0x10`, sound entries `0x18`, debugger state `0x860`, and AUX records `0x6A8`. Probe structures are accessed prefixes, **not complete stride-safe canonical types**. Reconstruct complete layout or use explicit byte/stride indexing before lifting array code. Float literal widths come from `lfs`/`lfd`, not distance to neighboring pool entries.

## Specific remaining work and review gates

| Part | Disposition now | Specific next work / limits |
| --- | --- | --- |
| Streaming/shared support | Propose pinned C factory admission, medium coarse-boundary confidence | Recompile primary 136-byte probe; review large AX setup/allocator and interleaved reset. Recover full stream/voice/request layouts; preserve incoming r4 in `fn_80125254` and `fn_80126350`. For matching failures, inspect comparison/register scheduling with the fixed pin. Original file extent crosses left bound. |
| Sound debugger body | Propose pinned C factory admission, high responsibility confidence | Recompile 264-byte renderer; verify callback unused-r3 ABI from dispatch at `0x801291A0..B4`. Trace computed/interior table uses or runtime/debug entry to resolve page/editor reachability; do not label code dead from missing direct callers. Preserve float-varargs prototypes and typed descriptor widths. Original source identity/vendor remains unknown. |
| Stage/game controls front | Propose pinned C factory admission, high responsibility confidence | Recompile 172-byte initialization; retain loader argument/arena semantics and shared AUX offsets. Investigate positional continuation at `0x80129E1C` in a separate authorized region, preserving adjacent history. Original right file extent remains open. |

Read-only plan validation must confirm unique new unit names, exact ordered coverage at function starts, no bisected function and qualifying probes in their own segments. Independent reviewer decides classification/boundaries/admission. The harness then waits for canonical idleness, changes text ownership, preserves data/history/replacements, generates supported INCLUDE_ASM scaffolds and proves original full-DOL checksums before queue admission. This session prepares that reviewable evidence and performs none of those canonical steps.

## Preserved analysis and reproducibility

[analyze.py](analyze.py) scans original assembly/DOL, validates scoped bytes and saves every instruction/call/reference. [evidence.py](evidence.py) decodes tables/constants, source-path xrefs, segment prologues, global users and cross-segment direct edges. [map_functions.py](map_functions.py) adds reconstructed per-function responsibilities. [archive_probes.py](archive_probes.py) verifies source/header snapshots and archives receipts.

Useful artifacts: [functions.csv](artifacts/functions.csv), [inventory.json](artifacts/inventory.json), [region.s](artifacts/region.s), [related.s](artifacts/related.s), [callers.json](artifacts/callers.json), [segment-evidence.json](artifacts/segment-evidence.json), [global-users.json](artifacts/global-users.json), [shared-data-xrefs.json](artifacts/shared-data-xrefs.json), [referenced-data.json](artifacts/referenced-data.json), [function-pointer-xrefs.json](artifacts/function-pointer-xrefs.json), [tables.json](artifacts/tables.json), and [compiler-probes.json](artifacts/compiler-probes.json).

Static scans cover established function bodies and aligned initialized DOL data words; they are not complete dynamic call/data-flow proofs. BSS pointers, computed addresses, symbol-interior aliases and runtime table construction can evade them. SDK API names and record field names are explicitly inferred; original asset strings and source-path references are recovered bytes. Split application and complete native DOL verification remain harness review/application work.

## Final read-only validation

[plan-validation.json](artifacts/plan-validation.json) records PASS: the harness validator accepts the three unique new names and exact 114-function coverage; the text-only fragment agrees with the JSON; all six matching C/H snapshots and expected/actual hashes agree; every primary probe is inside its own segment and exceeds 32 bytes; local report links and strict JSON parse correctly. The 781 protected source/config/tool/harness/documentation files retain their baseline bytes and file inventory, and the original DOL checksum is unchanged. Existing unrelated working-tree changes were preserved. The generated-label fallback and interior initialized-pointer scan did not alter the call counts or recover an external debugger entry. No full native build or canonical application was performed; independent review remains pending.

Run `PYTHONDONTWRITEBYTECODE=1 python3 research/regions/unknown_game_or_lib_0_0_0-0c784749/validate.py` to repeat these read-only checks. The validation helper writes only this session's receipt.

## Factory preparation

{
  "final_check": "passed",
  "new_functions": 114,
  "new_units": [
    "audio/stream_and_sound_support",
    "audio/sound_debugger_body",
    "game/stage_audio_controls_front"
  ],
  "unprepared_functions": 0,
  "report": "research/regions/unknown_game_or_lib_0_0_0-0c784749/report.md",
  "usage": {
    "input_tokens": 7454592,
    "cached_input_tokens": 7064064,
    "cache_write_input_tokens": 0,
    "output_tokens": 57801,
    "reasoning_output_tokens": 17525
  }
}
