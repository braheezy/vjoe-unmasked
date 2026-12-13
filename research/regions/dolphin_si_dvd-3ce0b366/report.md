# Dolphin SI / DB / MTX / DVD / VI identification

The requested container contains **five SDK responsibilities, 141 functions and 28,076 bytes**. None qualifies for the pinned ProDG game C factory. Preparation produced a complete ownership proposal, supported routine correspondences, two nontrivial exact cached SDK C candidates for later imports, and specific SDK/assembly prerequisites.

Scope: dolphin/si_dvd, .text [0x801C6B10, 0x801CD8BC), start-inclusive/end-exclusive. [proposal.json](proposal.json) passes the existing read-only harness validator. [proposal.splits.txt](proposal.splits.txt) proposes text ownership only. **No split, symbol, C source, manifest, compiler assignment, queue or shared input was changed. No compilation or full build was run.**

| Proposed unit | Text extent | Functions | Bytes | Responsibility | Confidence | Factory |
| --- | --- | ---: | ---: | --- | --- | --- |
| dolphin/si_transfer_sampling | 0x801C6B10..0x801C82AC | 22 | 6,044 | Partial SI transfer/device/polling service and sampling rate | High | Deferred SDK |
| dolphin/db | 0x801C82AC..0x801C8398 | 5 | 236 | Boot debugger, exception destination and print stub | High | Deferred SDK + assembly |
| dolphin/mtx | 0x801C8398..0x801C91C0 | 25 | 3,624 | Matrix, projection, vector and quaternion support | High | Deferred SDK + assembly |
| dolphin/dvd | 0x801C91C0..0x801CD68C | 88 | 17,612 | Filesystem, command states, queues, recovery and DI access | High | Deferred SDK |
| dolphin/vi_retrace_front | 0x801CD68C..0x801CD8BC | 1 | 560 | VI retrace interrupt; implementation continues after scope | High | Deferred SDK |

These are newly assigned **coarse responsibility names**, not recovered original translation units. Each is unique in the current split inventory. Routine spellings in [function-map.md](function-map.md) are donor correspondences with explicit evidence classes; canonical fn_* names remain unchanged. Two math names remain hypotheses. No unknown responsibility remainder is needed, although compiler settings and some exact identities remain unresolved. High confidence describes component classification and coarse boundaries, not a uniquely historical compiler.

## Inputs and method

Read AGENTS.md, research.md, the identification skill, current split/symbol/compiler maps, and the latest canonical journal using python3 tools/decomp_journal.py show. Relevant previous research:

- [Initial Dolphin boundary observations](../../../docs/research.md) mention SI at 0x801C6B10, first dvdfs.c evidence at 0x801C91F8, and VI data at 0x801CD8BC. They do not establish original files. Earlier finer SDK splits caused a linker failure; this session does not supersede that warning with an unperformed build.
- [MKDD comparison](../../sdk/mkdd-comparison/README.md) and [provenance](../../sdk/mkdd-comparison/provenance.json), pinned to [doldecomp/mkdd 1d2918ca577817ba431baddb78dda24831e0e0bb](https://github.com/doldecomp/mkdd/tree/1d2918ca577817ba431baddb78dda24831e0e0bb).
- [TWW comparison](../../sdk/tww-comparison/README.md) and [provenance](../../sdk/tww-comparison/provenance.json), pinned to [zeldaret/tww 8b93b372dc8e841f12ddfb7e0215626f62b05417](https://github.com/zeldaret/tww/tree/8b93b372dc8e841f12ddfb7e0215626f62b05417). Local snapshots are /work/scratch/{mkdd,tww}-sdk-comparison/upstream/; SDK source prefixes are libs/dolphin/ and src/dolphin/, respectively.
- [2026-11-07 discovery](../../sdk/discovery/2026-11-07.json) reported 37 C candidates here: five exact locations/216 bytes, 30 relocation candidates and two ambiguous identities. It excludes handwritten assembly and does not authorize import or compiler assignment.
- The journal's MKDD/TWW entries already distinguish assembly, short stubs, donor revisions and unresolved relocation fields.

[evidence.py](evidence.py) checks all 141 symbol extents and every scoped instruction against original DOL SHA1 d146bb1d3ee33a3350a5c22117f64b65cd19296d. It decodes linked direct branches, records symbolic references and reads original tables/strings. Global scans use current text owners and authoritative function symbols, excluding stale overlapping generated asm. Direct-edge counts omit callbacks and startup .init; decisive indirect/startup relationships are recorded separately below.

Large inspected bodies include SI completion 0x801C6B10 (764 bytes), SI interrupt 0x801C6E0C (836), device-type completion 0x801C7C0C (664), LookAt 0x801C87F8 (396), quaternion conversion 0x801C8DA8 (600), path resolution 0x801C91F8 (756), DVD error completion 0x801C9D18 (660), command dispatch 0x801CAC00 (800), busy completion 0x801CAF20 (1,592), cancellation 0x801CBB00 (636), DI interrupt 0x801CC88C (736), low-level read 0x801CCDF0 (664), and VI retrace 0x801CD68C (560). Every smaller wrapper has an inventory and responsibility entry.

## Observations

### SI transfer, type, polling and sampling

0x801C6B10 reads SI communication/status 0xCC006434/38, copies input words from the buffer at 0xCC006480, handles partial bytes, updates timestamps and finishes the active channel. All non-relocation instructions agree with donor CompleteTransfer. Its loaded base 0x8024DAC0 also begins the SI banner, but operational fields are at offsets such as +0x44, the Si control block. That base load does not itself mean the function consumes the banner text.

The actual registration chain is 0x801C73C0 loading version pointer 0x80337DD8 -> 0x8024DAC0, then call 0x801C73C4 to registration helper 0x801BE1EC. The SI banner is dated Sep 5 2002. This initializer clears four packets, invokes sampling configuration, waits for completion and installs handler 0x801C6E0C as interrupt 0x14 at 0x801C7414..0x801C741C, then probes channels 0 through 3.

The 836-byte SI handler separates transfer-complete and polling interrupts. It searches four pending packets, stride 0x20 at 0x80317920, compares scheduled 64-bit times, starts the next transfer through 0x801C745C, cancels its alarm and invokes the saved completion callback at 0x801C6F24. Its polling half reads four response buffers, then invokes the four-handler array 0x80317AC0 at 0x801C7110..0x801C7138. Registration/removal at 0x801C71E8/0x801C72B4 manipulate the same array.

0x801C7C0C updates four type words at 0x8024DB18, timestamps and wireless IDs, reissues three-byte fix transfers and drains the per-channel callback matrix at 0x80317A80 (channel stride 0x10). It coheres with SIGetType 0x801C7EA4 and asynchronous query 0x801C8068. Adjacent controller-name strings do not prove another scoped type-string routine.

0x801C81A4 clamps sampling index to 11, chooses line-count tables at 0x8024DBD8/0x8024DC08, consults VI format/progressive state, then calls SISetXY at 0x801C8260. Diagnostic 0x8024DC38 is formed as table-base +0x60 at 0x801C821C and printed at 0x801C8224. 0x801C8288 reloads index 0x80338348 and calls that function: the observed SIRefreshSamplingRate used by VI at 0x801CD868.

There are 49 incoming direct edges and 57 outgoing SDK/helper edges. PAD supplies most external callers; OS startup calls SIInit at 0x801BDB8C. Both pinned donor caches give 14 nontrivial relocation-pattern correspondences and two raw-exact 20/16-byte command routines. Those tiny routines do not identify a compiler family.

### DB debugger and exception support

The five routines agree in order/semantics with donor [db/db.c](https://github.com/zeldaret/tww/blob/8b93b372dc8e841f12ddfb7e0215626f62b05417/src/dolphin/db/db.c). DBInit 0x801C82AC binds cached debugger interface 0x80000040 to 0x80338350, stores the physical exception destination derived from 0x801C831C at 0x80000048, and sets verbosity 0x80338354. Startup .init calls it at 0x800031B0.

0x801C82D4 reads the exception-context word at physical 0xC0, forms its cached address, references DBExceptionDestination diagnostic 0x8024DC70 at 0x801C82D8/0x801C82E0, prints at 0x801C82F8, dumps context at 0x801C8300 and calls the halt helper at 0x801C8304. 0x801C831C is the explicit mfmsr / ori 0x30 / mtmsr / branch trampoline, handwritten assembly in the donor. 0x801C832C tests 1 << exception against the debugger interface mask.

0x801C8348 spills variadic integer/FPR arguments and returns. Its 80 bytes equal donor DBPrintf, but DSP debug print has an identical body. The surrounding debugger interface and 12 OS exception/context direct callers disambiguate responsibility; the stub alone proves neither identity nor compiler. Paired-single matrix construction begins immediately after it at 0x801C8398.

### Matrix, projection, vector and quaternion support

The first ten functions implement 3x4 matrix identity, concatenation, transpose, inverse, rotation, translation and scale. The rotation wrapper calls sine/cosine; its callee tests axes x/y/z at 0x801C8660..0x801C8674. The raw 248-byte inverse 0x801C84E0 equals donor PSMTXInverse, whose body is handwritten paired-single assembly and cannot establish C compiler codegen.

LookAt 0x801C87F8 normalizes camera direction, forms cross products and writes the basis and negative camera dot products. Calls to normalize 0x801C8CC4 and cross product 0x801C8D6C connect the matrix/vector families. Scalar builders 0x801C8984/0x801C8AF8/0x801C8BC8 correspond to light perspective, perspective and orthographic projection; the first two call tangent helper 0x801F6208.

Eight distinct cached donor implementations are raw-exact, **608 bytes**: inverse 248, matrix-vector multiply 84, rotation-only multiply 84, vector add 36, subtract 36, scale 28, dot 32 and cross 60. All eight donor bodies use handwritten paired-single assembly. Normalize/magnitude 0x801C8CC4/0x801C8D08 also use paired-single arithmetic and reciprocal-square-root refinement with 0.5f/3.0f constants at 0x80339654/58.

0x801C8DA8 branches on a rotation matrix trace/largest diagonal, refines square roots and writes four quaternion components. It loads index cycle {1,2,0} at 0x8020E328 through 0x801C8DAC..0x801C8DCC. 0x801C9000 implements quaternion slerp: dot product, shortest-path sign, linear weights near equality, otherwise acos/sine weights. It agrees semantically with donor C_QUATSlerp despite differing compiled bytes.

The final math routine 0x801C9174 reorders twelve floats from 3x4 row-major to 4x3 storage. Input [a00,a01,a02,a03,a10,a11,a12,a13,a20,a21,a22,a23] becomes [a00,a10,a20,a01,a11,a21,a02,a12,a22,a03,a13,a23]. This positive mathematical identification keeps it with MTX.

There are 982 direct incoming edges from 72 other text units, and only eight outgoing external math-helper calls. Caller 0x80052C64 invokes matrix-vector multiply at 0x80052C8C and vector scale at 0x80052C9C. Wide game use and the scalar/assembly mixture support a common SDK math group without establishing game C ownership or original object boundaries.

### DVD filesystem, commands, recovery and DI

DVD begins with __DVDFSInit at 0x801C91C0, before the earlier string anchor: it stores boot info 0x80000000, reads FST from 0x80000038, takes entry count from root +8 and derives the string table with count*12. Globals 0x80338358/5C/60/64 are consumed by the following file routines.

Path resolver 0x801C91F8 handles absolute paths, dot/parent components, optional 8.3 validation, case-insensitive components and subtree skips in 12-byte entries. It forms dvdfs.c at 0x80337E00 at PC 0x801C9364, supplies line 0x17B at 0x801C9368, and panics at 0x801C936C with diagnostic 0x8024DC98. DVDOpen independently loads warning 0x8024DD60 at 0x801C9594/0x801C959C and prints at 0x801C95A8. Async file read 0x801C9870 installs callback 0x801C9930; identical donor seek/stream callback bodies do not prove extra functions or different names.

DVDInit 0x801C9970 loads version pointer 0x80337E08 -> 0x8024E088 at 0x801C998C, registers it at 0x801C9990, initializes FST/queues/workarounds and installs DI handler 0x801CC88C as interrupt 0x15 at 0x801C99AC..0x801C99C0. The original banner is **Oct 29 2002**, differing from pinned TWW Sep 5 2002 and MKDD Jul 23 2003. Exact subsets cannot establish a complete donor revision replacement.

The command layout recurs throughout: next/previous +0/+4, command +8, state +0xC, disc offset +0x10, length +0x14, DMA address +0x18, current transfer +0x1C, transferred bytes +0x20 and callback +0x28. Dispatcher 0x801CAC00 records LastState at 0x803383CC and dispatches command +8 through 16-entry table 0x8024E110. Every target is inside that 800-byte function. Reads cap each DMA chunk at 0x80000 bytes; other cases issue ID, seek, motor, audio and inquiry commands. Paths consistently install busy callback 0x801CAF20.

That 1,592-byte callback handles timeout type 0x10, error codes 0x01234567/68, cancellation, DI +0x18 progress, cover events and DI +0x20 immediate results. PCs 0x801CB0B4..0x801CB0D4 update transferred bytes; 0x801CB204..0x801CB248 continue a read or invoke completion. Current command, executing block and cancellation state/callback are at 0x80338394, 0x80338378, 0x80338398 and 0x8033839C. Preceding error/cover/ID states use the same globals and low-level calls, supporting one coarse DVD group.

DVDCancelAsync 0x801CBB00 and DVDCheckDisk 0x801CBF40 use 13-entry tables 0x8024E1A0/0x8024E1D4; every target is inside its respective function. 0x8024E150 is not a jump table: three 0xFFFFFFFF optional immediate-command codes precede diagnostic text at 0x8024E15C.

Remaining support is coherently SDK DVD:

- 0x801CC154..0x801CC34C: four priority doubly linked queues at 0x80318BB8, interrupt-protected push/pop/check/dequeue.
- 0x801CC34C/0x801CC468: 18-entry error table 0x8024E370, special 0x01234567/68 handling and persistent one-byte SRAM status.
- 0x801CC4E4: disk ID matching; 0x801CC5DC: optional fatal callback. Multilingual strings do not imply a scoped ShowMessage routine.
- 0x801CC60C/0x801CC6E4: FST loading with 32-byte-aligned buffers, boot reads, boot-info updates, disk-ID diagnostics and arena adjustment (donor fstload.c).
- 0x801CC84C..0x801CD68C: workaround init, DI interrupt, timeout alarm, seek/read workarounds and direct commands. DI handler 0x801CC88C acknowledges 0xCC006000, handles cover status at 0xCC006004, advances 20-byte records at 0x80318C48, and invokes callback 0x803383F0 in a temporary OS context. 0x801CD148 emits read-ID 0xA8000040; 0x801CD4C4 emits audio configuration 0xE4000000; 0x801CD560 resets through PI 0xCC003024. Final 0x801CD648 changes workaround settings under interrupt protection.

There are 41 incoming direct edges and 140 outgoing SDK/helper edges. Game disc-loader, movie and audio callers use file/drive wrappers, as do OS startup/reset routines. The function map accounts for every smaller wrapper.

### VI retrace front

0x801CD68C acknowledges VI halfword interrupt registers 0xCC002030/34/38/3C, increments retrace count 0x80338434, invokes pre/post callbacks 0x80338444/48 and applies register updates selected by 64-bit mask 0x80338468/6C. It refreshes SI sampling at 0x801CD868, wakes queue 0x8033843C at 0x801CD894 and restores the incoming OS context.

The decisive out-of-scope installer is VIInit 0x801CDB5C: it forms this handler address at 0x801CDFC0/0x801CDFC4, supplies interrupt 0x18 at 0x801CDFCC, and calls the installer at 0x801CDFE0. Following 0x801CD8BC selects VI timing records through 0x8024EA4C, continuing the same subsystem. This agrees with donor __VIRetraceHandler. Indirect installation is absent from direct call counts; symbolic xrefs establish the relationship.

## Boundaries and alternatives

| Boundary | Evidence on both sides | Decision / alternative |
| --- | --- | --- |
| Scope start 0x801C6B10 | Preceding 0x801C6AB4 reads SI control state; 0x801C6AD4 tests channel packets. Donor SIBios places SIBusy/SIIsChanBusy before CompleteTransfer. | Imposed boundary inside SI. Do not claim the original library start or expand scope. A later adjacent audit should inspect at least 0x801C6AB4. |
| 0x801C82AC | SI refresh 0x801C8288 ends; boot debugger init begins. | Separate SI/DB. An alternative at 0x801C81A4 isolates donor SISamplingRate.c, but SI coherence favors one coarse group. |
| 0x801C8398 | Variadic DBPrintf stub ends; paired-single matrix identity starts. | Separate DB/MTX. Context resolves the identical DSP debug stub alternative. |
| 0x801C91C0 | Twelve-float matrix reorder ends; boot FST and 12-byte entries begin. | Separate MTX/DVD. String-bearing 0x801C91F8 would strand the FST initializer. |
| 0x801CD68C | DVD workaround setter 0x801CD648 ends; VI halfword interrupts begin, installed by later VIInit. | Separate DVD/VI. Old 0x801CD8BC would misclassify a full VI handler. |
| Scope end 0x801CD8BC | VI handler ends; timing selection and VI init/state continue. | Partial-library end; use unique vi_retrace_front and preserve the existing following unit. |

Finer DVD divisions could follow donor dvdfs/dvd/dvdqueue/dvderror/dvdidutils/dvdFatal/fstload/dvdlow responsibilities. Their strong call/global coherence, mixed retained data and different source revision favor one coarse group. Donor file correspondences do not establish the original object inventory.

## Measured compiler evidence and limits

This unit has **no assigned compiler profile**. The existing GC/1.2.5n dolphin-sdk profile is assigned to other coarse SDK units and does not apply here implicitly. The ProDG 3.9.3 -O3 game C pin remains unchanged.

[verify_cached.py](verify_cached.py) checks retained donor source/object hashes against saved receipts, verifies OSDisableInterrupts 0x801C0D3C and OSRestoreInterrupts 0x801C0D64 by raw equality without relocations, then computes caller REL24 relocations from those independent anchors. It never copies expected caller operands or masks final comparisons. [compiler-evidence.json](compiler-evidence.json) preserves commands, source/object/anchor hashes and relocation sites.

| SDK C candidate | Address | Bytes | Fresh cached-object result |
| --- | --- | ---: | --- |
| DVDGetCommandBlockStatus | 0x801CB9A8 | 76 | Every linked byte exact, both pinned MKDD and TWW objects |
| __DVDDequeueWaitingQueue | 0x801CC2EC | 96 | Every linked byte exact, both pinned MKDD and TWW objects |

These **172 distinct bytes** are nontrivial SDK C leads under documented CodeWarrior release settings. Four donor checks cover two targets. They are retained full-TU objects, not new standalone scratch compilation, promotion or ProDG evidence. Discovery's tiny commands/getters, MTX assembly and DB stub are accounted for separately.

Other cached relocation patterns are **not exact matches**. CompleteTransfer still needs independent control/global/timestamp/call mappings. Donor C resemblance and entry/save conventions support CodeWarrior SDK investigation without pinning every function to one release/configuration. No ProDG probe was run: all segments are positively SDK, including assembly; a coincident short game-compiler match could not support game C admission. Every probe_function is empty and every factory_ready is false.

## Hypotheses and specific next work

Observations above establish responsibility, calls/data and measured bytes. Remaining hypotheses or implementation prerequisites:

| Part | Uncertainty | Decisive next work / admission prerequisite |
| --- | --- | --- |
| SI | Exact revision/settings, control/device-fix definitions; two SI functions precede scope. | Independently resolve Si, packets, alarms, timestamps and callbacks; reproduce a large routine with complete relocations; separate SDK profile decision and fresh standalone checks. Coordinate adjacent ownership/history before moving busy queries. |
| DB | Standalone C codegen, historical source spelling; stub is not unique. | Retain MSR trampoline as assembly. Check DBInit/mask/auxiliary C with actual SDK declarations/mappings, using startup/OS context for identity migration. Existing SDK import tooling is relevant. |
| MTX | C_QUATMtx at 0x801C8DA8 and PSMTXReorder at 0x801C9174 are plausible spellings absent from these donors. Rotation wrapper 0x801C85D8 matches multiple short patterns. | Keep reconstructed responsibilities until appropriate SDK source or full semantic/code matches establish names. Resolve rotation via actual axis/trig callee. Preserve paired-single assembly; assess C builders and helper dependencies individually. |
| DVD | Original Oct 2002 revision differs from donors; tiny state wrappers share shapes; assignment absent. | Separately authorize SDK imports for the exact 76/96-byte shortlist: evidenced profile, fresh standalone adaptation/relocations/ABI and combined-unit checks, independent review, private/canonical full DOL checks. Resolve large-handler executing/LastState/DI/queue globals. Distinguish error/retry/motor wrappers through callees/callbacks. |
| VI front | Library continues outside scope; exact handler compiler recipe unestablished. | Audit with following VI state/timing/queue. Consolidation needs a separately reviewed ownership/history migration preserving current SDK replacements. Obtain a nontrivial fresh exact SDK match before source replacement. |

Coarse unit names recover no original filenames. dvdfs.c and dvd.c are actual diagnostic spellings; other file associations are donor comparisons. Procedural SDK C and handwritten assembly are observed; no positive evidence supports a gameplay/C++ island. No journal entry was added: these findings refine this region and reinforce existing donor/relocation limits.

## Data ownership and application disposition

The proposal contains **only .text**. Keep existing dolphin/si_dvd ownership of .data [0x8024DAC0,0x8024E858) and .sdata [0x80337DD8,0x80337E80) if text ownership later changes. SI control/version/sampling, DB diagnostics and DVD tables share this data container. MTX literals live in shared .sdata2; quaternion cycle 0x8020E328 remains in the current anonymous .rodata owner. VI BSS/SBSS is shared with following code. These are observed uses, not proposed data splits.

The harness validator confirms unique names, function-start boundaries, ascending exact coverage and explicit dispositions. All 141 functions appear in the complete map. With zero ready segments the current application path returns **research only**: zero ProDG tasks and no automatic split/scaffold application. A later explicit SDK/migration task must preserve replacements/history and pass full native DOL comparisons, including the historical finer-split linker concern. No build claim is made here.

## Reproduction and evidence

Run with PYTHONDONTWRITEBYTECODE=1 using Python 3, from the workspace: evidence.py, verify_cached.py, then write_plan.py in this report directory. They invoke no compiler, splitter, linker or queue mutation; the donor caches and original inputs are read-only.

Retain this report, proposal/split fragment, the three generators, [identities.tsv](identities.tsv), [function-map.md](function-map.md), [proof.json](proof.json), [coverage.json](coverage.json) and [compiler-evidence.json](compiler-evidence.json). Generated local artifacts/ contains inventory/hashes/disassembly, direct edges, symbolic/MMIO references, selected strings/tables, call summaries, pointer candidates and cached donor comparisons. Pointer coincidences and adjacent unreferenced strings are not identity evidence. Retain generators and compact receipts rather than committing generated tables/disassembly. Session restrictions leave research.md and the global research index unchanged.

## Factory preparation

{
  "final_check": "research only",
  "new_functions": 0,
  "new_units": [],
  "unprepared_functions": 141,
  "timings_seconds": {
    "starting": 0.331,
    "researching region": 1978.057,
    "checking compiler compatibility": 0.45,
    "reviewing region proposal": 181.973,
    "waiting to prepare factory units": 5512.492
  },
  "report": "research/regions/dolphin_si_dvd-3ce0b366/report.md",
  "usage": {
    "input_tokens": 8337520,
    "cached_input_tokens": 8058112,
    "cache_write_input_tokens": 0,
    "output_tokens": 60629,
    "reasoning_output_tokens": 14154
  },
  "reason": "No portion established compatibility with the current game C compiler"
}
