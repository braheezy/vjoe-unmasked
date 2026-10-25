"""Persist researched observations, reconstructed ownership and admission plan."""
from pathlib import Path
import json

S = Path(__file__).resolve().parent
A = S / 'artifacts'
inventory = json.loads((A / 'inventory.json').read_text())
probes = json.loads((A / 'compiler-probes.json').read_text())

segments = [
    dict(unit='game/actor_controller_a5_tail', start='0x800AB2D0', end='0x800AC5D4',
         category='game_c', confidence='medium', factory_ready=True,
         probe_function='fn_800AC39C', evidence=[
             '0x800AC39C: exact 184-byte child actor spawn, inherited field/float configuration and conditional state call; ProDG 3.9.3 -c -O3 receipt 845fd2dfcecf4cfc9461b44c78a2de8b.',
             '0x8021D4F0 registers A5 update/contact at 0x800AA66C/0x800AA73C; update dispatches major array 0x8021E0E8 at PC 0x800AA6C0, and 0x800AAB48 dispatches action array 0x8021E164 at PC 0x800AAB6C.',
             '0x8021E168/0x8021E16C/0x8021E170 contain scoped actions 0x800AB2D0/0x800AB9A4/0x800ABB84; 0x8021E0F4 contains cleanup/effect handler 0x800ABF9C.',
             'Large 0x800AB2D0/0x800ABB84 bodies use actor substages, float timers/movement, shared numeric rows and child helper 0x800AC454; 0x800ABF9C creates six randomized effects and tears down links.'
         ], reason='Seven functions form a reconstructed tail of registered controller A5, including shared spawn helpers. Exact nontrivial C probing and complete movement/effect-handler inspection support the pinned game C lane. The left edge cuts the continuing controller; the right edge begins distinct registered A7 update 0x800AC5D4. Original asset/filename and full controller extent remain unresolved; trace preceding states and resource/placement records before identity renames.'),
    dict(unit='game/actor_controllers_a7_a8', start='0x800AC5D4', end='0x800AD3DC',
         category='game_c', confidence='medium', factory_ready=True,
         probe_function='fn_800AC5D4', evidence=[
             '0x800AC5D4: exact 244-byte frame/gate/clamp/static-dispatch/cleanup callback; ProDG 3.9.3 -c -O3 receipt 65b5581603d54911abfa8634c5935e33.',
             'Registry 0x8021D500/0x8021D504 registers A7 update 0x800AC5D4 and response 0x800AC6C8; 0x8021D508 registers A8 update 0x800AD124, with shared secondary 0x800C25B8 outside scope.',
             '0x800AC658/0x800AC85C dispatch static arrays 0x8021E258/0x8021E274. The 1,888-byte 0x800AC8B8 uses four motion substages, gravity, scale clamps, angle wrapping, target-relative tests and state changes.',
             '0x800AD148 dispatches four-state array 0x8021E35C. 0x800AD15C tests context bitset +0x144 by subtype; 520-byte 0x800AD1BC uses integer-converted proximity tests, staged rotation/timers and audio/event calls. Corroborating A8 initializer 0x800AD15C exactly matches 96 bytes; receipt 35cdaeaae8a0414090a88f9dddaabdbd.'
         ], reason='Sixteen procedural gameplay callbacks/helpers form two small, separately documented controller families kept as one coarse research unit. Exact A7 and A8 probes plus A7 response/motion and A8 proximity/state-table inspection support C compatibility. The next registered A9 update begins at 0x800AD3DC. Recover full field/layout identities, probe the larger A8 handler as needed, and correlate both selectors with assets before finer splits or historical language/filename claims.'),
    dict(unit='game/actor_controller_a9_front', start='0x800AD3DC', end='0x800B1524',
         category='game_c', confidence='medium', factory_ready=True,
         probe_function='fn_800AEF38', evidence=[
             '0x800AEF38: exact 152-byte staged animation/effect/audio and conditional transition body; ProDG 3.9.3 -c -O3 receipt 4f7ba3cbc580406783dcc7dcd81506e9. Corroborating exact 0x800ADC24 flag-priority router is 96 bytes, receipt dc87e335039e4665bc8863af327a155f.',
             '0x8021D510/0x8021D514 registers A9 update/response 0x800AD3DC/0x800AD870. Update calls major array 0x8021E36C at 0x800AD574/0x800AD820; action dispatcher 0x800ADB88 calls 41-entry array 0x8021E3D8 at 0x800ADBB4.',
             'Substantial inspected bodies 0x800AD3DC, 0x800ADD54, 0x800AE3B4, 0x800AF4A4, 0x800AFF0C and 0x800B04F4 implement health-sensitive state selection, linked actors, motion/animation, spawning and effects. Trig/math services are external callees.',
             '0x8021E400 points to next-container action 0x800B1524; it calls scoped helpers 0x800B0E1C/0x800B0FD0. 0x800B10A8 and 0x800B1444 spawn A9 requests with linked/position configuration and have additional outside users.'
         ], reason='Twenty-eight functions are the front of a continuing complex actor controller and its spawning/effect helpers. Two exact C probes and inspection throughout the substantial handlers support the pinned lane. The supplied right edge is a container boundary inside the same action family, recorded by front. Full A9 extent, asset identity and helper reuse need adjacent-region/resource tracing; admission does not classify external SDK/runtime/audio callees or authorize extending scope.')
]

plan = dict(unit='unknown/pre_main_05_1',
            summary='Identified all 51 functions / 25,172 bytes as three reconstructed gameplay controller groups with exact ordered coverage. Five ordinary-C ProDG 3.9.3 -O3 probes reproduce 772 bytes; every proposed group has a nontrivial exact primary probe. Report, proposal and text-only fragment are saved under research/regions/unknown_pre_main_05_1-45ff391b/. Read-only coverage/probe validation passed. Factory readiness is recommended for independent review; no splits, source, compiler settings or queues were changed.',
            segments=segments)
(S / 'proposal.json').write_text(json.dumps(plan, indent=2) + '\n')
(S / 'proposal.splits.txt').write_text(
    '# Proposed .text ownership; independent review and harness application required.\n'
    '# Existing data ownership retained. See this session report.md.\n' +
    ''.join(f"{s['unit']}:\n\t.text       start:{s['start']} end:{s['end']}\n\n" for s in segments))

descriptions = {
    'fn_800AB2D0': 'A5 action 1: ten-substage timer/position/angle sequence with indexed motion rows and child spawning.',
    'fn_800AB9A4': 'A5 action 2: attached actor disposal, audio, gravity/ground clamp and health countdown.',
    'fn_800ABB84': 'A5 action 3: thirty-one-substage repeated movement/spawn/turn/fade sequence.',
    'fn_800ABF9C': 'A5 major 3: health-conditioned six-effect randomized burst, link cleanup and actor disposal.',
    'fn_800AC398': 'A5 repeated empty major callbacks (2/4/5/6); four-byte blr, not compiler evidence.',
    'fn_800AC39C': 'A5 helper used by previous-container action 0: conditional child spawn/configuration; exact 184-byte probe.',
    'fn_800AC454': 'A5 helper used by actions 1/3: alternating offset, matrix/vector transform, child spawn and mode audio.',
    'fn_800AC5D4': 'Registered A7 update: frame/gate/height clamp, seven-state dispatch and cleanup; exact 244-byte probe.',
    'fn_800AC6C8': 'Registered A7 response: contact/mode gate, health reset and four flag-priority action transitions.',
    'fn_800AC784': 'A7 major 0: actor flags/template/model scalar/health initialization, motion and state transition.',
    'fn_800AC838': 'A7 major 1: action byte +0x91 dispatch through fixed array 0x8021E274.',
    'fn_800AC870': 'A7 action 0: reference-height threshold transition to major 3.',
    'fn_800AC8B8': 'A7 action 1: four-substage gravity/bounce, scale/angle clamps, target proximity and template changes.',
    'fn_800AD018': 'A7 major 2: empty callback, no compiler evidence.',
    'fn_800AD01C': 'A7 major 3: removal/effect helper, audio, scale reset and timed cleanup flag.',
    'fn_800AD118': 'A7 major 4: empty callback, no compiler evidence.',
    'fn_800AD11C': 'A7 major 5: empty callback, no compiler evidence.',
    'fn_800AD120': 'A7 major 6: empty callback, no compiler evidence.',
    'fn_800AD124': 'Registered A8 update: four-state fixed callback array 0x8021E35C.',
    'fn_800AD15C': 'A8 major 0: flags and subtype-indexed context-bitset angle initialization; exact 96-byte corroborating C probe.',
    'fn_800AD1BC': 'A8 major 1: bitset/proximity trigger, two action substates, angle ramp and countdown plus audio/event calls.',
    'fn_800AD3C4': 'A8 major 2: sets major byte +0x90 to one; twelve-byte callback, no compiler evidence.',
    'fn_800AD3D0': 'A8 major 3: sets major byte +0x90 to one; twelve-byte callback, no compiler evidence.',
    'fn_800AD3DC': 'Registered A9 update: subtype/gates/gravity, major dispatch, linked actor synchronization and templates.',
    'fn_800AD870': 'Registered A9 response: collision flags, health/damage, linked effect cleanup and response-state routing.',
    'fn_800ADA58': 'A9 major 0: subtype-dependent template/animation/health initialization and state selection.',
    'fn_800ADB88': 'A9 major 1: 41-action dispatcher and health thresholds selecting phase halfword +0x9B8.',
    'fn_800ADC24': 'A9 helper: global/actor flag priorities and boolean transition result; exact 96-byte corroboration.',
    'fn_800ADC84': 'A9 helper: phase-conditioned first/repeated action selection and sequence counter.',
    'fn_800ADD10': 'A9 helper: actor flag +0x178 transition and boolean result.',
    'fn_800ADD54': 'A9 helper: phase/sequence/difficulty-sensitive action selector with sequence increment or reset.',
    'fn_800AE1F0': 'A9 action 0: idle/setup, target-relative turning, timer, global priority and short action selector.',
    'fn_800AE3B4': 'A9 action 22: target-relative movement, repeated timed/effect phases and difficulty-sensitive next state.',
    'fn_800AE92C': 'A9 actions 39/40: staged target movement/animation/audio and repeated next-state choice.',
    'fn_800AED08': 'A9 shared helper: increment substage byte +0x93 and apply cyclic indexed height offset.',
    'fn_800AED34': 'A9 action 23: initial effect callback setup then shared effect update.',
    'fn_800AED84': 'A9 action 26: timed reaction/recovery, short accumulation +0xFB4, turn toward target and transition.',
    'fn_800AEF38': 'A9 action 27: staged animation/effect/audio completion transition; exact 152-byte primary probe.',
    'fn_800AEFD0': 'A9 actions 25/30/31: subtype/state-sensitive animation, turning and temporary vector-motion setup.',
    'fn_800AF2E4': 'A9 action 1: active setup/target turning/cyclic height with long sequence selector.',
    'fn_800AF4A4': 'A9 actions 2/3: matrix-relative vectors, seven substages, timed animation/movement and area effects.',
    'fn_800AFAB8': 'A9 action 34: related six-substage motion/animation/effects with changing shared template scale.',
    'fn_800AFF0C': 'A9 actions 4/32: local 128-byte motion table, angle-sector selection, trajectories and chained transitions.',
    'fn_800B0438': 'A9 local helper: float angle thresholds return eight discrete sectors, used by fn_800AFF0C.',
    'fn_800B04F4': 'A9 actions 5/6/7: four-substage animation/movement, child spawn and trig-based destination setup.',
    'fn_800B099C': 'A9 action 8: animation-linked model effect then four linked actor spawn requests.',
    'fn_800B0B40': 'A9 action 9: linked child modes 1/2, templates, audio and countdown/next state.',
    'fn_800B0E1C': 'A9 helper: effect 0x2B8 creation/configuration, target-relative intensity, random variation and pointer result.',
    'fn_800B0FD0': 'A9 helper: allocation-bitset effect pool traversal, ID query and optional effect reset/deletion.',
    'fn_800B10A8': 'A9 shared helper: child request 0xA9, mode-specific vectors/terrain queries and reciprocal actor links.',
    'fn_800B1444': 'A9 shared helper: request 0xA9 subtype 12 from two vectors/float, health/flags/target configuration.'
}
assert set(descriptions) == {f['name'] for f in inventory}
rows = []
map_text = '# Complete scoped function map\n\nNames below are reconstructed responsibilities; canonical function identities remain unchanged. All extents are original, start inclusive/end exclusive. Full instruction and caller/data surveys are generated under `artifacts/`.\n\n'
map_text += '| Function | Start | End | Bytes | Proposed unit | Observed responsibility |\n|---|---|---|---:|---|---|\n'
for f in inventory:
    owner = next(s['unit'] for s in segments if int(s['start'],16) <= f['address'] < int(s['end'],16))
    row = dict(function=f['name'], start=f"0x{f['address']:08X}", end=f"0x{f['end']:08X}",
               size=f['size'], unit=owner, responsibility=descriptions[f['name']])
    rows.append(row)
    map_text += f"| `{row['function']}` | `{row['start']}` | `{row['end']}` | {row['size']} | `{owner}` | {row['responsibility']} |\n"
(S / 'function-map.md').write_text(map_text)
(A / 'annotated-function-map.json').write_text(json.dumps(rows, indent=2) + '\n')

graph = json.loads((A / 'call-graph.json').read_text())
def owner(address):
    return next((s['unit'] for s in segments if int(s['start'],16) <= address < int(s['end'],16)), None)
cross = [dict(caller=f['name'], caller_unit=owner(f['address']) or f['unit'],
              pc=f"0x{c['pc']:08X}", target=c['target'], target_unit=owner(c['address']),
              target_address=f"0x{c['address']:08X}")
         for f in graph for c in f['calls'] if owner(c['address']) and owner(c['address']) != owner(f['address'])]
(A / 'cross-boundary-calls.json').write_text(json.dumps(cross, indent=2) + '\n')

report = '''# Region identification and factory preparation: unknown/pre_main_05_1

Session `45ff391b`, 2026-10-11. **Proposed, not applied.** All 51 functions / 25,172 bytes belong to procedural gameplay actor controllers and their local/shared helpers. Three reconstructed responsibility groups cover the exact scope. Each has a nontrivial exact ordinary-C probe with pinned ProDG 3.9.3 `-c -O3`; five probes reproduce **772 bytes**. Factory readiness is a recommendation for independent review, not a completed admission or source promotion.

## Inputs, scope and limits

Requested `.text` is **[0x800AB2D0, 0x800B1524)** (0x6254 bytes). Original `out/P-GVJE/sys/main.dol` has SHA1 `d146bb1d3ee33a3350a5c22117f64b65cd19296d`. Local split assembly, split ELF, symbols, current split map and compiler configuration were read. [Inventory validation](artifacts/validation.json) proves that every scoped function is contiguous, has the authoritative symbol extent, and its entire assembly body equals original linked DOL instructions. There are no omitted padding bytes or bisected functions.

The skill, AGENTS.md, research.md and latest shared journal (`python3 tools/decomp_journal.py show`) were read first. Relevant prior research is the [actor-controller ABI/table report](../unknown_pre_main_00_1-475c6856/report.md) and [nearby earlier controller report](../unknown_pre_main_04_0-8a32c174/report.md). Their registry/field observations provide context; their compiler matches are not counted as proof for this scope. No previous detailed report for this exact region was found.

No Ghidra output, external donor, web signature, asset identification or runtime trace was used. Whole-game original assembly supplies direct calls and symbol-bearing data xrefs. Static data words were independently decoded from this DOL. These scans can miss dynamically computed pointers and indirect resource/string users; the absent source paths do not prove historical filenames or language. The numbered container and its existing data ownership are scaffold divisions, not recovered original files.

All edits are confined to this supplied session directory and probe scratch `scratch/unknown/pre_main_05_1/`. No source, symbols, canonical splits, compiler pin, manifest, oracle/tools, original inputs, shared build outputs, queue or canonical checkout was edited. No Ninja/full build, promotion, download, commit or nested agent was run. The skill's general research-index update is superseded by the explicit edit restriction; this report is self-contained. No shared-journal entry was added: the store scheduling/partial ABI findings reuse existing lessons and do not establish a rare new general clue.

## Proposed coarse ownership

All three unit names are **newly reconstructed**. A5/A7/A8/A9 are hexadecimal callback-registry selectors, not recovered character names or filenames. Confidence is medium for responsibility/ownership; exact byte coverage and probe comparisons are measured facts.

| Unit | Text interval, end exclusive | Functions | Bytes | Disposition | Primary exact probe |
|---|---|---:|---:|---|---|
| `game/actor_controller_a5_tail` | `0x800AB2D0..0x800AC5D4` | 7 | 4,868 | game C compatible; recommend ready | `fn_800AC39C`, 184 bytes |
| `game/actor_controllers_a7_a8` | `0x800AC5D4..0x800AD3DC` | 16 | 3,592 | game C compatible; recommend ready | `fn_800AC5D4`, 244 bytes |
| `game/actor_controller_a9_front` | `0x800AD3DC..0x800B1524` | 28 | 16,712 | game C compatible; recommend ready | `fn_800AEF38`, 152 bytes |

[proposal.json](proposal.json) and [the text-only split fragment](proposal.splits.txt) are the application plan. The [complete function map](function-map.md) accounts for all 51 original entries, including five empty callbacks and two twelve-byte state setters. Those seven short functions are not compiler evidence. No anonymous remainder is necessary on the present gameplay/C-compatibility evidence; historical language, asset names and original source-file boundaries remain unresolved.

## Observations: callback and actor interfaces

The registry at **0x8021CFC8** has two 32-bit callback words per selector. **0x8009F5FC** reads actor byte **+0x9A**, **0x8009F60C** multiplies it by eight, and **0x8009F618** invokes the first registry word. Engine loops **0x8009F984/0x8009FB28** invoke these primary/secondary callbacks around model updates. Response bodies establish contact/damage usage; the first word is called “update” here by operational interpretation. See [decoded registry](artifacts/actor-registry.json) and [related assembly](artifacts/related.s).

Scoped controllers index fixed arrays with actor major/action bytes **+0x90/+0x91**, then branch on substage **+0x92** and auxiliary substage **+0x93**. **0x800FE8C0** writes major/action and clears both substages; **0x800FE8D8** writes all four. These functions justify state-transition labels. Subtype **+0x95**, kind **+0x94** and registry selector **+0x9A** are separate fields; they are not silently equated.

Recurring interfaces include position **+0x60/+0x64/+0x68**, orientation/vector floats **+0x6C/+0x70**, scale **+0x78/+0x7C/+0x80**, model pointer **+0x84**, flags **+0x8C/+0x7A8**, contact structure **+0x5E8**, reference/ground-like height **+0x2D4/+0x2E0**, health-like halfword **+0xFAC**, and context pointer **0x803381B0**. Context **+0x52484** supplies a frame factor, **+0x52478** another frame field, and **+0x52430** a suspension gate. Actor **+0x15B** is a per-record gate. The target/player-like record **0x802C6280** is used for relative motion/proximity; its character identity is not recovered here.

All **six indirect call sites** resolve through fixed global arrays (A7 major/action, A8 major, A9 major in two branches, A9 action). [Instruction windows](artifacts/indirect-sites.json) show the global base, byte index, `lwzx`, `mtlr`, `blrl`. None of these six loads a method from an actor/model vtable. The substantial handlers use explicit procedural states and shared engine calls; no scoped RTTI/EH/constructor machinery or SDK implementation was observed. This is positive compatibility evidence plus bounded negative inspection, not a proof that the historical sources could not have used C++ syntax.

## Group 1: controller A5 tail

**Observed table ownership.** Registry pair **0x8021D4F0/0x8021D4F4** contains update **0x800AA66C** and response **0x800AA73C**, both before scope. The update references major array **0x8021E0E8** at **0x800AA6A8/0x800AA6AC** and dispatches at **0x800AA6C0**. Its seven entries include scoped empty callback **0x800AC398** and major-3 cleanup **0x800ABF9C**. Action wrapper **0x800AAB48** references five-entry array **0x8021E164** at **0x800AAB58/0x800AAB5C** and dispatches at **0x800AAB6C**. Entries 1/2/3 at **0x8021E168/0x8021E16C/0x8021E170** contain **0x800AB2D0/0x800AB9A4/0x800ABB84**. Entries 0/4 remain before scope. [Decoded objects and actual users](artifacts/referenced-tables.json) establish the family without relying on code adjacency.

**Substantial bodies inspected.** **0x800AB2D0** (1,748 bytes) increments timer +0xA4 and implements substages 0..9: fade/visibility flags, row-indexed height/depth targets, child helper **0x800AC454**, target-relative turning, float smoothing **0x800E93E8**, position integration and wrapped angles. Numeric row objects **0x8021E104/0x8021E144** are also referenced by initializer **0x800AA864** before scope, corroborating continuation. **0x800AB9A4** (480) disposes attached actor **+0x1060**, invokes actor audio **0x80129E1C**, integrates gravity and clamps to a reference height, then counts health down before transition. **0x800ABB84** (1,048) implements substages 0..30 with repeated timed child spawning, turns and visibility/fade changes. These three are procedural action handlers, not generic library routines.

**0x800ABF9C** (1,020) uses random modulo six, health condition, effect IDs **0x2DE..0x2E3**, six numeric offset rows **0x801FF3E0**, random motion/scales, then clears a reciprocal link and disposes attached/main actors. The effect loop's numeric conversion constants are codegen support inside gameplay; they do not make this a runtime segment. **0x800AC454** (384) alternates an offset by halfword +0x9B4, chooses an orientation-dependent component, builds a matrix, transforms/adds position, requests a child and chooses audio by context flags. Its direct callers are **0x800AB2D0 at 0x800AB430** and **0x800ABB84 at 0x800ABD64**.

**Exact primary probe.** **0x800AC39C** (184) is called by preceding action **0x800AB000 at 0x800AB110**. It spawns a child with request values **0x6B707/0x55**, original mixed GPR/FPR arguments, inherited height/position, then configures angle/scales/reference and transitions the non-null child. The full **0x8009F3C4** callee preserves eight GPR and four FPR inputs, creates a spawn record and returns the actor pointer in r3; its tail **0x8009F4C0** corroborates the pointer result. The [ordinary C probe](probes/fn_800AC39C/fn_800AC39C.c) reproduces all 184 linked bytes. No empty callback or artificial thunk is used for admission.

**Interpretation/disposition.** All seven scoped functions are a coherent A5 tail and its helper pair. Recommend game C admission using the primary exact probe and larger movement/effect evidence. The tail name records that the supplied left boundary is internal to the broader family. Asset/character identity and historical file/language remain hypotheses. Next: trace the complete preceding A5 state family and model/resource/placement keys before extending ownership or renaming symbols.

## Group 2: small A7/A8 controller families

**Observed A7 membership.** Registry **0x8021D500/0x8021D504** contains **0x800AC5D4/0x800AC6C8**. The eleven A7 functions occupy **[0x800AC5D4,0x800AD124)**. Major array **0x8021E258** contains init **0x800AC784**, action wrapper **0x800AC838**, cleanup **0x800AD01C**, and four distinct empty callbacks. **0x800AC658** dispatches this array. **0x800AC85C** dispatches the two leading action pointers **0x800AC870/0x800AC8B8** in object **0x8021E274**. That scaffold object's 64-byte extent includes non-pointer numerical words after the first two entries; it is not asserted to be a 16-callback array.

The [exact 244-byte primary](probes/fn_800AC5D4/fn_800AC5D4.c) handles frame fields, suspension/per-actor gates, height clamp, global freeze bit, static major dispatch, flag-sensitive position and cleanup/model calls. **0x800AC6C8** (188) checks contact +0x6EA, resets +0xFAC to 1,000, tests context mode and routes four collision flags to distinct actions (2,3)/(2,6)/(2,5)/(2,4). Its additional C candidate is close but **not exact**: best 188 bytes/eight differing bytes. **0x800AC784** (180) initializes flags, health/template/model scalar, motion and state. **0x800AC8B8** (1,888) is the representative large handler: four substages, gravity/floor clamps, scale growth, target-relative subtype tests, wrapped rotation, numeric byte-to-float conversion, movement and repeated bounce/cleanup state changes. **0x800AD01C** (252) performs cleanup/effect allocation **0x800A2080**, audio, scale setup and a timed removal flag. All were inspected completely.

**Observed A8 membership.** Registry **0x8021D508** contains **0x800AD124**; its secondary callback **0x800C25B8** is shared outside scope. The five A8 functions occupy **[0x800AD124,0x800AD3DC)**. **0x800AD148** dispatches four-state array **0x8021E35C** containing **0x800AD15C/0x800AD1BC/0x800AD3C4/0x800AD3D0**. The 96-byte initializer uses subtype-indexed bitset at context **+0x144**, mask `0x80000000 >> (subtype & 31)`, flag updates and angle 0/pi with a copied field. The [ordinary C initializer](probes/fn_800AD15C/fn_800AD15C.c) exactly reproduces **96 linked bytes**, including subtype-indexed word/mask selection, flag updates, both float outputs and major state. Keeping the two field stores inside each conditional branch recovered the original schedule; earlier factoring into a common local-float store block remained eight bytes different. The final source uses measured partial struct offsets and ordinary C, with no forced registers/assembly or altered compiler flags.

**0x800AD1BC** (520) checks that bitset, converts target-relative depth/height differences to integers and takes absolute values, tests both against 99, initializes a 900 timer, records side, and calls **0x800D75D4(15)** and audio **0x80129D10(1,0x16)**. The next action substate changes orientation with frame-scaled float arithmetic, advances/wraps a ramp and clamps a countdown before the next action. The two twelve-byte callbacks only set major one. This is substantive procedural gameplay evidence; neither a vtable nor a library signature is used to infer its responsibility.

**Interpretation/disposition.** Keep the two small, table-separated controller families together as one coarse unit. This is a research aggregation, not a claim that A7 and A8 shared an original file or one gameplay identity. Exact A7 callback and A8 bitset-initializer codegen, complete A7 motion/response and A8 proximity inspection support ordinary-C compatibility for both internal families. If further evidence establishes an adapter/compiler issue for A8, narrow admission or preserve it as a remainder rather than reinterpret its short setters as proof. Next: recover full typed field meanings, examine A8's event/bitset lifetime and correlate both registry selectors with resource/placement records; use a larger A8 handler probe if finer language/codegen evidence is needed. The internal A8 boundary is documented for later refinement but does not warrant speculative file splitting now.

## Group 3: controller A9 front and helpers

**Observed membership.** Registry **0x8021D510/0x8021D514** contains update **0x800AD3DC** and response **0x800AD870**. Seven-entry major array **0x8021E36C** is dispatched at **0x800AD574/0x800AD820**. It includes scoped initializer **0x800ADA58**, action wrapper **0x800ADB88**, and five entries into later code. **0x800ADBB4** dispatches **41-entry action array 0x8021E3D8** by +0x91. It contains all scoped large actions, including entry 27 at **0x8021E444** for exact probe **0x800AEF38**, and many actions after scope. Callback order is not source-address order. External common action **0x80039A30** at entry 21 records reuse, not ownership of that external function.

**Update, response and selection.** **0x800AD3DC** (1,172) has subtype-specific update paths, context gating/gravity/ground clamp, major dispatch, normalized orientation, linked actor synchronization **+0x1074/+0x1078** and shared template application. **0x800AD870** (488) interprets contact flags, modifies health through **0x800A270C**, clears/tears down linked effects and selects damage/death/response states. **0x800ADA58** (304) installs templates and health 6,000 or 9,000 with a difficulty-dependent 1.5 multiplier; nonzero subtype follows a minimal linked-actor path. **0x800ADB88** (156) updates phase **+0x9B8** at observed health thresholds 1,500/4,000. **0x800ADD54** (1,180) selects a long action sequence by phase/counter/difficulty and explicit state transitions. The short helper **0x800ADC84** selects the first/repeated action and increments the sequence; **0x800ADC24** is a corroborating exact 96-byte global/actor priority router.

**Large action inspection throughout the group.** **0x800AE3B4** (1,400) follows target-relative vectors, smooths orientation, uses randomized timed substages and cyclic height rows, creates area effects and chooses difficulty-sensitive next states. **0x800AE92C** (988) uses related target motion/animation and repeat transitions. **0x800AED84/0x800AEFD0** (436/788) implement timed reaction/recovery, heading changes and temporary vector-motion setup. **0x800AF4A4** (1,556) uses matrix-relative positions, explicit seven-substage animation/movement, linked child modes and effect-template scale updates. **0x800AFAB8** (1,108) shares those procedures in a six-substage sequence. **0x800AFF0C** (1,324) copies a **128-byte local motion record array 0x801FF6D8**, selects an angle sector through **0x800B0438**, and drives trajectories and subsequent actions; the data-copy loop is not an unexplained C++ object constructor. **0x800B04F4** (1,192) performs four-stage movement/animation, child actor spawning and destination setup using external trig routines **0x801B5C1C/0x801B5D1C**. These gameplay calls do not classify those runtime callees.

Later scoped **0x800B099C/0x800B0B40** (420/732) create model effects and linked child requests and manage action/template/audio/countdown changes. **0x800B0E1C** (436) creates/configures effect ID **0x2B8** using target-relative intensity and random variation, returning a pointer. **0x800B0FD0** (216) traverses an allocation-bitset effect pool with stride **0x388**, queries IDs and resets or removes matching effects. Its saved CR field reflects a reused loop condition, not exception machinery. **0x800B10A8** (924) spawns request **0xA9**, sets mode-specific target/motion vectors, terrain queries and reciprocal links **+0x1068**. **0x800B1444** (224) spawns request **0xA9**, subtype 12, from two vectors and a float and installs flags/health/target fields. Full scoped assembly and the per-body survey remain available.

**Exact probes and helper callers.** Primary [0x800AEF38 C](probes/fn_800AEF38/fn_800AEF38.c) reproduces all **152 bytes**: animation selector 0x47, A9 effect-ring helper **0x800B33B8**, audio **0x80129D10(0,0x40)**, increment/fallthrough, completion result from **0x800E36CC**, then state (1,0x19). Callee and caller inspection establishes the pointer/int argument classes and completion result. [0x800ADC24](probes/fn_800ADC24/fn_800ADC24.c) adds **96 exact bytes** of prioritized flag handling and integer return.

Incoming direct calls are documented rather than used to force finer boundaries. **0x800A63E4 at 0x800A65BC**, **0x800B38EC at 0x800B3BB4**, and **0x800B3DB8** use **0x800B10A8**. Five calls in **0x8016C734 at 0x8016D9C0..0x8016DAF0** and **0x801710E8 at 0x801711A8** use **0x800B1444**. Those may be scripted actor-placement paths, an identity hypothesis requiring separate caller research. The helpers' A9 spawn values and linked/vector layouts support retaining them here despite shared users.

**Interpretation/disposition.** Recommend all 28 scoped functions as game C compatible using two exact probes and large-handler inspection across the range. Health phases and complex combat-like action/effect sequences suggest a substantial enemy/boss controller, but no asset or character name is recovered; the proposal therefore claims only A9 controller responsibility. Next: trace remaining states through **0x800B58AC**, inspect the next registered primary callback to establish full-family extent, and decode model/resource/placement selectors. Helpers with external users need ABI/type reconciliation during normal function work. This recommendation neither moves those callers nor classifies external audio/math/SDK/runtime code.

## Boundary justification and alternatives

- **0x800AB2D0, supplied left edge:** immediately preceding **0x800AB000** ends here. Both are entries in the same A5 action array, and the former calls scoped child helper **0x800AC39C**. This is a valid function/container edge inside one responsibility, not evidence of a source-file break; `tail` records the limit.
- **0x800AC5D4:** preceding **0x800AC454** is used by A5 actions and ends here. The right function is registered A7 update with a distinct response and closed local major/action tables. This is a strong responsibility boundary, without proving an original file boundary.
- **0x800AD3DC:** preceding **0x800AD3D0** is the final A8 table-owned major setter. The right function begins the registered A9 update/response family with distinct major/action arrays and much larger health/linked-actor behaviors. This separates the small A7/A8 aggregate from continuing A9 responsibilities.
- **0x800B1524, supplied right edge:** preceding shared A9 spawn helper **0x800B1444** ends here; the right function is action 10 at array word **0x8021E400**. That 4,340-byte neighboring handler uses the same subtype/stage/timer layout and calls scoped **0x800B0E1C/0x800B0FD0** at eight sites, including **0x800B1944/0x800B1A54**. This is inside A9's continuing responsibility; `front` records the restriction.

There are **29 external incoming direct-call sites** and **14 internal sites**, with **zero direct calls between the three proposed groups**. [Exact PCs and owners](artifacts/cross-boundary-calls.json) and [all incoming calls](artifacts/callers.json) include the adjacent continuations and helper reuse. Table-mediated dependencies are separately mapped; absence of a direct call does not establish historical file ownership. One generic 51-function actor unit would be valid but conceal clear A5/A9 partial-family limits. Four units separating A7 and A8 would also be supported as functional organization by their independent exact probes, but does not improve historical-file confidence; the two small adjacent families are deliberately retained as one coarse unit. Finer action-by-action splitting would overstate the evidence. Expanding either partial family exceeds this scope.

## Strings, constants and data ownership

No source-path, assertion, SDK banner or distinctive literal string was identified among scoped symbol-bearing references. [Strict string xrefs](artifacts/scoped-string-xrefs.json) are empty. Raw four-byte float bits at **0x801FF398** happen to print as ASCII; original **0x800AB8D4** loads that object as a float, so it is not a name. Known RedHot paths were traced to their actual external users in [source-path xrefs](artifacts/source-path-xrefs.json); their proximity cannot name these controllers. Indirect resource/string users remain a limitation.

[Referenced data](artifacts/referenced-data.json) covers **281 distinct addresses**: numeric pools, vector/offset rows, templates, callback arrays and game context/target records. **49 aligned data words** target actual scoped function starts; no scanned non-entry coincidences are asserted as callbacks. Existing symbol extents are scaffold metadata and do not by themselves recover original C array boundaries. Shared template **0x802162E0** has users in earlier actor containers; A5 numeric rows **0x8021E104/0x8021E144** cross the supplied left boundary. A9 tables explicitly cross the right boundary. These references argue against inventing matching data ownership.

**No data split is proposed.** Existing `.rodata [0x801FF368,0x801FF85C)` remains owned by `unknown/pre_main_05_1`; registry/state/template `.data`, small-data globals and context/actor `.bss` stay with their current owners. Numeric pools may have historical controller-local ownership, but this research only proposes text organization. Existing literal relocation support already maps referenced exact constants, including constants in other objects, without moving original data.

## Compiler receipts and factory admission plan

Probes were written directly as standalone `.c/.h`, then checked using `python3 tools/decomp_function.py try unknown/pre_main_05_1 <function>`. No absent source file was initialized, no flags were changed, and no probe was promoted. Successful [compact receipts](artifacts/compiler-probes.json) record **ProDG 3.9.3, exactly `-c -O3`**, full original linked size and zero byte differences, source/header/input hashes and equal target/actual hashes. Current candidate/header files equal their exact experiment snapshots. Notes may contain later research explanations; they are not compiler inputs. Archived probe sources and receipts are durable; generated inventories and disassembly are local ignored output.

| Probe | Bytes | Role | Exact receipt |
|---|---:|---|---|
| [fn_800AC39C](probes/fn_800AC39C/fn_800AC39C.c) | 184 | A5 primary | [845fd2dfcecf4cfc9461b44c78a2de8b](probes/fn_800AC39C/result.json) |
| [fn_800AC5D4](probes/fn_800AC5D4/fn_800AC5D4.c) | 244 | A7/A8 aggregate primary | [65b5581603d54911abfa8634c5935e33](probes/fn_800AC5D4/result.json) |
| [fn_800AEF38](probes/fn_800AEF38/fn_800AEF38.c) | 152 | A9 primary | [4f7ba3cbc580406783dcc7dcd81506e9](probes/fn_800AEF38/result.json) |
| [fn_800AD15C](probes/fn_800AD15C/fn_800AD15C.c) | 96 | A8 corroborating | [35cdaeaae8a0414090a88f9dddaabdbd](probes/fn_800AD15C/result.json) |
| [fn_800ADC24](probes/fn_800ADC24/fn_800ADC24.c) | 96 | A9 corroborating | [dc87e335039e4665bc8863af327a155f](probes/fn_800ADC24/result.json) |

Primary probes total **580 bytes**, distinct exact probes **772 bytes**. They cover mixed-ABI spawning/float configuration, gates and fixed callback dispatch, subtype-indexed context bitset/float initialization, staged animation/effect/audio completion and flag-priority return logic. Together with the substantial surrounding bodies, this supports game C **compatibility**; it does not recover a precise historical ProDG release or prove original filenames ended in `.c`. Calling SDK/vector/trig/audio functions is not evidence that these callers are SDK/runtime/C++ implementations. Additional **0x800AC6C8** remains differing (best eight bytes) and is excluded from exact totals/admission probes. A8's initializer is an independent nontrivial exact result, not an inference from its tiny setters.

The harness must independently recompile the three primary probes, review language/boundary evidence including the A7/A8 aggregation limit, verify new unit names and all exact function ownership, wait for canonical claims to become idle, retain existing data/source/history, scaffold approved text groups and pass complete native DOL/original-input checks before inventory admission. This session does not make a relink claim for unapplied splits. If review rejects a disposition, preserve that portion under its original/unique unknown ownership with the saved evidence rather than change the pin or label it ready without support.

## Durable evidence and verification

The local generators [analyze.py](analyze.py), [evidence.py](evidence.py), [write_report.py](write_report.py), [archive_probes.py](archive_probes.py), [search_probe.py](search_probe.py) and [validate.py](validate.py) reproduce the inventory, table/xref interpretation, report/proposal, saved exact proofs and read-only checks. The bounded store-order generator records two equivalent ordinary-C attempts for the A5 helper; it does not modify oracle/compiler behavior.

- [Full scoped inventory/instructions and body hashes](artifacts/inventory.json), [CSV function/call/reference map](artifacts/functions.csv), [scoped assembly](artifacts/region.s), and [complete read/write/call survey](artifacts/function-survey.json).
- [Whole-game static metadata](artifacts/call-graph.json), [incoming call PCs](artifacts/callers.json), [cross-boundary calls](artifacts/cross-boundary-calls.json), [shared-data users](artifacts/shared-data-xrefs.json) and [related engine/helpers/neighbors](artifacts/related.s).
- [Registry](artifacts/actor-registry.json), [callback objects and referencing PCs](artifacts/referenced-tables.json), [indirect sites](artifacts/indirect-sites.json), [raw pointer words](artifacts/function-pointer-xrefs.json), [source path users](artifacts/source-path-xrefs.json) and [string scan](artifacts/scoped-string-xrefs.json).
- [Original input/coverage verification](artifacts/validation.json), [probe index](artifacts/compiler-probes.json), [annotated map](artifacts/annotated-function-map.json) and [proposal/probe validation](artifacts/proposal-validation.json).

Final read-only validation **passed** exact 51-function coverage, safe unique names, agreement of proposal/fragment/function map, pinned primary receipt input hashes, original DOL bytes for all five exact bodies and source/header equality. See the durable [compact coverage/probe receipt](coverage.json). Application/full-build status remains **not run** and belongs to the reviewed harness transaction.
'''
(S / 'report.md').write_text(report)
print(json.dumps(dict(functions=len(inventory), bytes=sum(f['size'] for f in inventory),
                      proposed_ready_units=[s['unit'] for s in segments],
                      between_proposed_group_calls=sum(owner(f['address']) is not None and owner(c['address']) is not None and owner(f['address'])!=owner(c['address']) for f in graph for c in f['calls']))))
