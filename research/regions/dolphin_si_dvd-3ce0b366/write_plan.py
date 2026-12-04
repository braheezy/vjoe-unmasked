#!/usr/bin/env python3
"""Materialize the research-only plan and validate using the read-only harness API."""
import collections
import hashlib
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0,str(ROOT))
from harness.regions import validate_plan

segments = [
    dict(unit='dolphin/si_transfer_sampling',start='0x801C6B10',end='0x801C82AC',category='sdk',confidence='high',factory_ready=False,probe_function='',evidence=[
        '0x801C6B10/0x801C6E0C: 764-byte transfer completion and 836-byte SI interrupt handler share SI MMIO 0xCC006400, control state 0x8024DB04 and four-channel packets 0x80317920.',
        '0x801C73C0..0x801C73C4: SIInit loads version pointer 0x80337DD8 -> SI release banner 0x8024DAC0; 0x801C7414..0x801C741C installs handler 0x801C6E0C as interrupt 0x14.',
        '0x801C81A4/0x801C8288: sampling-rate table selection and refresh; 0x801CD868 calls refresh from VI. Preceding SIBusy/SIIsChanBusy at 0x801C6AB4/0x801C6AD4 lie outside scope.',
        'Pinned MKDD and TWW cached CodeWarrior objects reproduce 14 nontrivial SI relocation patterns plus two short raw-exact command functions; these are SDK identification evidence, not ProDG probes.'
    ],reason='22 SDK functions, a partial SI extent containing transfer, device-type and polling/sampling services. Defer the ProDG game C factory. A separate SDK assignment decision, independently resolved SI globals/callbacks and fresh per-function donor checks are needed; preserve the two out-of-scope busy queries and shared VI/PAD interfaces.'),
    dict(unit='dolphin/db',start='0x801C82AC',end='0x801C8398',category='sdk',confidence='high',factory_ready=False,probe_function='',evidence=[
        '0x801C82AC: DBInit binds the boot debugger interface at 0x80000040 and physical exception destination 0x801C831C; 0x801C832C tests its exception mask.',
        '0x801C82D8..0x801C82F8: auxiliary exception routine references DBExceptionDestination diagnostic at 0x8024DC70 and dumps context before halting.',
        '0x801C831C: mfmsr/ori/mtmsr plus tail branch agrees with donor handwritten __DBExceptionDestination; 0x801C8348 is the 80-byte variadic DBPrintf stub, disambiguated by OS exception callers.'
    ],reason='Five Dolphin debugger-support functions mix SDK C and an explicit assembly exception trampoline. Defer game C admission. Use the existing SDK C import route only after a separate profile/relocation assessment; retain the trampoline as assembly and avoid treating the variadic stub as compiler identification.'),
    dict(unit='dolphin/mtx',start='0x801C8398',end='0x801C91C0',category='sdk',confidence='high',factory_ready=False,probe_function='',evidence=[
        '0x801C8398..0x801C8754: paired-single 3x4 matrix identity, concatenation, transpose, inverse, rotation, translation and scale; 0x801C84E0 reproduces all 248 raw bytes of donor PSMTXInverse.',
        '0x801C87F8 (396 bytes): LookAt uses vector normalization at 0x801C8CC4 and cross product at 0x801C8D6C. Projection builders at 0x801C8984/0x801C8AF8/0x801C8BC8 support shared SDK math responsibility.',
        '0x801C8A50/0x801C8AA4 and 0x801C8C60/0x801C8C84/0x801C8CA8/0x801C8D4C/0x801C8D6C are raw-exact donor paired-single assembly, 608 bytes with the inverse in total.',
        '0x801C8DA8 (600 bytes) converts a rotation matrix to quaternion using index cycle 0x8020E328; 0x801C9000 (372) implements quaternion slerp. 0x801C9174 reorders 3x4 to 4x3 storage before DVD begins.'
    ],reason='25 SDK matrix/vector/quaternion functions, including handwritten paired-single assembly and C wrappers/builders. Defer the ProDG C factory. Preserve assembly or develop a separately reviewed assembly-capable route, assess SDK C functions individually, and resolve exact historical names of the matrix-to-quaternion and reorder helpers without changing shared literal ownership.'),
    dict(unit='dolphin/dvd',start='0x801C91C0',end='0x801CD68C',category='sdk',confidence='high',factory_ready=False,probe_function='',evidence=[
        '0x801C91C0 loads boot FST from 0x80000038 and derives 12-byte entry/string tables. Path resolver 0x801C91F8 references dvdfs.c at 0x80337E00 through 0x801C9364, before panic call 0x801C936C.',
        '0x801C998C..0x801C9990: DVDInit registers banner pointer 0x80337E08 -> 0x8024E088 (Oct 29 2002); it installs interrupt handler 0x801CC88C at 0x801C99B4..0x801C99C0.',
        '0x801CAC00 (800 bytes) dispatches command block +8 through 16-entry table 0x8024E110; completion handler 0x801CAF20 (1592 bytes) manages DMA progress, callbacks, errors and cancellation. Cancellation/check-disk tables are 0x8024E1A0/0x8024E1D4.',
        '0x801CC154..0x801CC34C: four-priority queue at 0x80318BB8; error conversion table 0x8024E370; fstload and low-level DI MMIO services continue through __DVDLowSetWAType at 0x801CD648.',
        'Fresh strict cached-object rechecks of DVDGetCommandBlockStatus 0x801CB9A8 (76 bytes) and __DVDDequeueWaitingQueue 0x801CC2EC (96) match every byte for both pinned donors using independently byte-exact OSDisableInterrupts/OSRestoreInterrupts targets. See compiler-evidence.json.'
    ],reason='88 SDK C functions cover filesystem, command/recovery states, queues, error persistence, disk IDs, fatal callback, FST loading and low-level drive commands. Defer game C admission. The two nontrivial exact cached donor functions are a useful SDK shortlist, but this unassigned unit still needs an explicit SDK profile decision, fresh standalone adaptation/relocation checks, independent review and full-DOL verification. Original DVD revision differs from both donors.'),
    dict(unit='dolphin/vi_retrace_front',start='0x801CD68C',end='0x801CD8BC',category='sdk',confidence='high',factory_ready=False,probe_function='',evidence=[
        '0x801CD68C (560 bytes): retrace handler acknowledges VI halfword interrupt registers 0xCC002030/34/38/3C, increments counter 0x80338434, invokes pre/post callbacks and applies the pending 64-bit register mask.',
        '0x801CD868 calls SIRefreshSamplingRate 0x801C8288; 0x801CD894 wakes the retrace thread queue at 0x8033843C.',
        'Out-of-scope VIInit 0x801CDB5C forms this handler address at 0x801CDFC0/0x801CDFC4, then installs it with interrupt number 0x18 at 0x801CDFCC..0x801CDFE0. Following 0x801CD8BC selects VI timing records.'
    ],reason='One SDK C interrupt handler is the VI front inside the old SI/DVD container; its supporting VI implementation continues beyond scope. Defer the ProDG lane. Coordinate a later migration with the existing VI/PAD/AI/AR/AX/DSP/CARD unit, preserve its replacements/history and current data ownership, and obtain fresh SDK compiler/relocation evidence for this handler.')
]
plan = dict(unit='dolphin/si_dvd',summary='Five SDK groups exactly cover 141 functions and 28,076 original-DOL-verified bytes. The container cuts through SI on the left and VI on the right. Zero functions qualify for the pinned ProDG game C factory. Report, complete function map, reproducible generators, coverage proof and strict cached donor evidence are preserved; no splits, symbols, source, compiler assignments or queues were changed.',segments=segments)
(HERE/'proposal.json').write_text(json.dumps(plan,indent=2)+'\n')
(HERE/'proposal.splits.txt').write_text('# Research-only text ownership proposal, not applied.\n# Keep every existing data range with its existing owner, including dolphin/si_dvd.\n# SI begins before scope; VI continues after scope. No compiler assignments implied.\n\n'+ '\n'.join(s['unit']+':\n\t.text       start:'+s['start']+' end:'+s['end']+'\n' for s in segments))
bounds = dict(unit='dolphin/si_dvd',section='.text',start=0x801C6B10,end=0x801CD8BC)
validated = validate_plan(ROOT,plan,bounds)
names = {}
for line in (HERE/'identities.tsv').read_text().splitlines():
    if line and not line.startswith('#'):
        a,n,k = line.split('\t')
        assert a not in names
        names[a] = n,k
inventory = json.loads((HERE/'artifacts/inventory.json').read_text())
assert set(names) == {f['start'] for f in inventory}
lines = ['# Complete function map','',
    'All 141 extents and instruction bytes agree with the original DOL. The canonical address-based names are retained. Correspondences are research labels; no historical spelling is asserted solely from bytes.', '',
    '`E`: fresh cached raw/resolved equality plus contextual identity. `P`: cached relocation-pattern equality plus semantic/call context, not a complete relocated match. `D`: donor semantics and observed calls/data, without exact compiled equality. `R`: reconstructed responsibility; proposed historical name remains a hypothesis. All are SDK; a C-looking body does not establish the ProDG game compiler.', '',
    '| Canonical function | Start | End (exclusive) | Bytes | Correspondence / responsibility | Basis | PS instructions |',
    '| --- | --- | --- | ---: | --- | --- | ---: |']
for s in segments:
    members=[f for f in inventory if int(s['start'],16)<=int(f['start'],16)<int(s['end'],16)]
    lines += [f'| **{s["unit"]}** | {s["start"]} | {s["end"]} | **{sum(f["size"] for f in members)}** | **{len(members)} functions; factory deferred** | | |']
    for f in members:
        n,k = names[f['start']]
        lines += [f'| `{f["name"]}` | `{f["start"]}` | `{f["end"]}` | {f["size"]} | {n} | {k} | {f["paired_single_instructions"]} |']
(HERE/'function-map.md').write_text('\n'.join(lines)+'\n')
receipt = dict(valid=True,harness_api='harness.regions.validate_plan (read-only)',scope=bounds,functions=sum(len(s['functions']) for s in validated),bytes=28076,segments=[dict(unit=s['unit'],start=f'0x{s["start"]:08X}',end=f'0x{s["end"]:08X}',functions=len(s['functions']),bytes=sum(f['size'] for f in s['functions']),factory_ready=s['factory_ready']) for s in validated],factory_functions=0,unmapped_functions=0,unknown_responsibility_remainders=0,probes_required_for_ready_segments=0,canonical_application=False)
(HERE/'coverage.json').write_text(json.dumps(receipt,indent=2)+'\n')
print(json.dumps(receipt,indent=2))
