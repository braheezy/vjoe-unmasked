"""Prepare classified SDK C functions for the ordinary matching pipeline."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import time

from harness.donor_sources import donor_units
from tools.check_replacements import c_function_names, include_asm_names
from tools.make_include_asm_unit import extract_functions
from tools.decomp_progress import atomic_json

HARDWARE = {'mfspr','mtspr','mfmsr','mtmsr','mftb','mftbu','mftbl','rfi','sc',
            'sync','isync','eieio','icbi','tlbie','tlbsync','mfsr','mtsr','mfsrin',
            'mtsrin','lswi','stswi','lwarx','stwcx','mffs','mtfsf','mtfsfi','mtfsb0','mtfsb1'}


def assembly_requirements(lines):
    """Conservative admission filter, not a claim about original source language."""
    special = set()
    for line in lines:
        line = line.strip()
        if not line or line.startswith(('.', '#')) or line.endswith(':'):
            continue
        opcode = line.split()[0].rstrip('.')
        if (opcode in HARDWARE or opcode.startswith(('ps_', 'psq_', 'dcb'))
                or (opcode.startswith(('mf','mt')) and opcode not in
                    {'mflr','mtlr','mfctr','mtctr','mfcr','mtcr','mtcrf','mfxer','mtxer'})):
            special.add(opcode)
    return sorted(special)


def plan(root, units=None, scan=None):
    supported = set(donor_units(root))
    units = units or sorted(u for u in supported if u.startswith('dolphin/'))
    if not units or any(u not in supported or not u.startswith('dolphin/') for u in units):
        raise ValueError('Choose an SDK unit with an evidenced MWCC compiler assignment')
    candidates, references = {}, {}
    symbols=root/'config/GVJE08/symbols.txt'
    canonical_names={int(m[2],16):m[1] for m in re.finditer(
        r'^(\w+) = \.\w+:0x([0-9A-Fa-f]+);',symbols.read_text() if symbols.exists() else '',re.M)}
    snapshots = {}
    for item in (scan or {}).get('candidates', []):
        t = item['target']; key = (t['unit'],t['name'])
        hint = {k:item.get(k) for k in
            ('donor','donor_name','source','snapshot','exact','identity_ambiguous','assembly_helpers','resolved_calls')}
        if hint.get('resolved_calls'):
            hint['resolved_calls']=[dict(call,canonical_name=canonical_names.get(call['address']))
                                    for call in hint['resolved_calls']]
        identity = item.get('snapshot','')
        # These donor units contain embedded DSP programs. Keep the source
        # identity for local lookup without copying the programs into Git.
        if (re.fullmatch('[a-f0-9]{64}', identity)
                and Path(item['source']).name not in {'CARDUnlock.c', 'OSAudioSystem.c'}):
            from harness.donor_sources import verified_snapshot, digest
            if identity not in snapshots:snapshots[identity] = verified_snapshot(root,identity)
            directory, manifest = snapshots[identity]
            relative = Path(item['source'])
            if relative.is_absolute() or '..' in relative.parts:raise ValueError('Unsafe donor source path')
            data = (directory/relative).read_bytes()
            if digest(data) != manifest['files'][relative.as_posix()]:raise ValueError('Donor source changed')
            destination = Path('research/sdk/factory/references')/item['donor']/identity/relative
            references[destination] = data
            license_path = destination.parents[len(relative.parts)-1]/'LICENSE'
            references[license_path] = (directory/'LICENSE').read_bytes()
            hint['reference'] = destination.as_posix()
        candidates.setdefault(key, []).append(hint)
    changes = {path:data for path,data in references.items()
               if not (root/path).exists() or (root/path).read_bytes() != data}
    modules = []
    for unit in units:
        source = Path('src')/f'{unit}.c'
        text = (root/source).read_text() if (root/source).exists() else '#include "include_asm.h"\n'
        known = c_function_names(root/source,text) | include_asm_names(root/source,text)
        functions = extract_functions(root/'build/GVJE08/asm'/f'{unit}.s')
        added, excluded, hints = [], [], {}
        for name, lines in functions.items():
            if name in known:
                continue
            instructions = assembly_requirements(lines)
            if instructions:
                excluded.append(dict(function=name,reason='Hardware/assembly adapter required',instructions=instructions))
                continue
            snippet = Path('asm/generated')/unit/f'{name}.s'
            body = '\n'.join(lines)+'\n'
            if (root/snippet).exists() and (root/snippet).read_text() != body:
                raise ValueError(f'Existing snippet differs: {snippet}')
            if not (root/snippet).exists(): changes[snippet] = body.encode()
            text += f'\nINCLUDE_ASM({name})\n{{\n#include "{snippet.as_posix()}"\n}}\n'
            added.append(name)
            if (unit,name) in candidates:hints[name] = candidates[unit,name]
        if added:changes[source] = text.encode()
        modules.append(dict(unit=unit,added=added,excluded=excluded,donor_hints=hints))
    return changes,dict(policy='Ordinary MWCC function matching. Donor evidence is optional; no donor match is required.',
        modules=modules,added_functions=sum(len(m['added']) for m in modules),
        excluded_functions=sum(len(m['excluded']) for m in modules))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=Path.cwd())
    parser.add_argument('--unit',action='append')
    parser.add_argument('--scan-run')
    parser.add_argument('--apply',action='store_true')
    args=parser.parse_args();root=args.root.resolve()
    scan={}
    if args.scan_run:
        if not re.fullmatch('[a-f0-9]{32}',args.scan_run):parser.error('Invalid scan run ID')
        scan=json.loads((root/'build/GVJE08/harness/dashboard/runs'/args.scan_run/'scan.json').read_text())
    if not args.apply:
        _,report=plan(root,args.unit,scan);print(json.dumps(report,indent=2));return
    from harness.decompctl import CoordinatorBusy,Queue,coordinator_lock,default_db,in_build_vm
    from harness.source_lock import source_lock
    from harness.blockers import write_changes
    if not in_build_vm():parser.error('Apply SDK admission inside the project VM')
    last_wait = 0
    while True:
        try:
            with coordinator_lock(root,wait=True),source_lock(root):
                changes,report=plan(root,args.unit,scan)
                saved=root/'research/sdk/factory/admission.json'
                previous=json.loads(saved.read_text()) if saved.exists() else dict(modules=[])
                # Retain prior admissions and hints across idempotent preparations.
                old={m['unit']:m for m in previous['modules']}
                for module in report['modules']:
                    prior=old.get(module['unit'],{})
                    module['added']=list(dict.fromkeys(prior.get('added',[])+module['added']))
                    module['donor_hints']={**prior.get('donor_hints',{}),**module['donor_hints']}
                    old[module['unit']]=module
                report['modules']=list(old.values())
                report['added_functions']=sum(len(m['added']) for m in report['modules'])
                report['excluded_functions']=sum(len(m['excluded']) for m in report['modules'])
                backup=root/'scratch/sdk-factory-admission/before'
                for path in changes:
                    if (root/path).exists():
                        target=backup/path;target.parent.mkdir(parents=True,exist_ok=True)
                        if not target.exists():target.write_bytes((root/path).read_bytes())
                write_changes(root,changes)
                atomic_json(saved,report)
                q=Queue(default_db(root))
                try:
                    for m in report['modules']:q.sync(root,m['unit'])
                finally:q.close()
                print(json.dumps(dict(added_functions=report['added_functions'],excluded_functions=report['excluded_functions'],modules=[m['unit'] for m in report['modules']]),indent=2))
                return
        except CoordinatorBusy:
            if time.monotonic()-last_wait >= 30:
                print('Waiting for canonical integration before SDK admission',flush=True)
                last_wait=time.monotonic()
            time.sleep(2)


if __name__=='__main__':main()
