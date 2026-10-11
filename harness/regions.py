"""Region inventory and guarded promotion of researched, unscaffolded text units."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys

from harness.dashboard_data import code_ranges
from harness.decompctl import Queue, default_db
from harness.experiments import read_json
from tools.decomp_progress import atomic_json
from tools.make_include_asm_unit import extract_functions, write_unit
from tools.function_manifest import load_function_replacements
from tools.split_dol import load_split_units


SAFE_UNIT = re.compile(r'[A-Za-z0-9_-]+(?:/[A-Za-z0-9_-]+)*')


def candidates(root, units):
    spans = code_ranges(root)
    result = []
    for unit in units:
        name = unit['name']
        if not name.startswith('unknown/') and unit['inventory_functions'] >= unit['functions']:
            continue
        bounds = [r for r in spans if r['unit'] == name]
        reason = None
        if unit['inventory_functions'] or unit['registered_functions'] or (root/'src'/(name+'.c')).exists():
            reason = 'Existing source or factory history needs a separate migration; it will be preserved.'
        elif len(bounds) != 1 or bounds[0]['section'] != '.text':
            reason = 'This workflow prepares one .text region; startup assembly needs separate research.'
        elif not unit['functions']:
            reason = 'Function boundaries must be recovered before automatic scaffolding.'
        result.append(dict(unit, unknown=name.startswith('unknown/'), ranges=bounds,
            unprepared_functions=unit['functions']-unit['inventory_functions'],
            can_research=reason is None, preparation_note=reason))
    return sorted(result, key=lambda r:(not r['unknown'], -r['unprepared_functions'], r['name']))


def scope(root, unit):
    if not isinstance(unit,str) or not SAFE_UNIT.fullmatch(unit):
        raise ValueError('Choose an existing code region')
    ranges = [r for r in code_ranges(root) if r['unit'] == unit]
    if len(ranges) != 1 or ranges[0]['section'] != '.text':
        raise ValueError('Region preparation requires one existing .text span')
    if (root/'src'/(unit+'.c')).exists() or (root/'asm/nonmatchings'/unit).exists():
        raise ValueError('Existing source must be preserved; choose an unscaffolded region')
    if any(r.unit==unit for r in load_function_replacements(root/'config/GVJE08/functions.json')):
        raise ValueError('Existing C replacements require a separate ownership migration')
    q = Queue(default_db(root))
    try:
        if q.connection.execute('SELECT 1 FROM tasks WHERE unit=?',(unit,)).fetchone():
            raise ValueError('Region has factory history; automatic preparation will not overwrite it')
    finally:
        q.close()
    return ranges[0]


def functions_in_scope(root, bounds):
    symbols = re.compile(r'^(\S+) = \.text:0x([0-9A-Fa-f]+);.*\btype:function\b.*\bsize:0x([0-9A-Fa-f]+)')
    result = []
    for line in (root/'config/GVJE08/symbols.txt').read_text().splitlines():
        m = symbols.match(line)
        if m and bounds['start'] <= int(m[2],16) < bounds['end']:
            result.append(dict(name=m[1],address=int(m[2],16),size=int(m[3],16)))
    return sorted(result,key=lambda f:f['address'])


def validate_plan(root, plan, bounds):
    if not isinstance(plan,dict) or plan.get('unit') != bounds['unit']:
        raise ValueError('Proposal does not identify the requested region')
    if not isinstance(plan.get('summary'),str) or not plan['summary'].strip():
        raise ValueError('Proposal needs an evidence summary')
    segments = plan.get('segments')
    if not isinstance(segments,list) or not segments:
        raise ValueError('Proposal must cover the entire region with named segments or explicit remainders')
    functions = functions_in_scope(root,bounds)
    starts = {f['address'] for f in functions} | {bounds['start'],bounds['end']}
    existing = set(load_split_units(root/'config/GVJE08/splits.txt'))
    cursor, names, validated = bounds['start'],set(),[]
    for segment in segments:
        name = segment.get('unit')
        if not isinstance(name,str) or not SAFE_UNIT.fullmatch(name) or name in names:
            raise ValueError('Each proposed unit must have a unique safe name')
        if name in existing and name != bounds['unit']:
            raise ValueError(f'Proposed unit already exists: {name}')
        start,end = int(segment['start'],16),int(segment['end'],16)
        if start != cursor or end <= start or end > bounds['end'] or start not in starts or end not in starts:
            raise ValueError(f'{name}: boundaries must cover the region in order at actual function boundaries')
        members = [f for f in functions if start <= f['address'] < end]
        if not members or any(f['address']+f['size'] > end for f in members):
            raise ValueError(f'{name}: empty range or bisected function')
        ready = segment.get('factory_ready')
        category,confidence = segment.get('category'),segment.get('confidence')
        if not isinstance(ready,bool) or category not in ('game_c','game_cpp','runtime','sdk','middleware','unknown'):
            raise ValueError('Each segment needs an explicit language/compiler disposition')
        if confidence not in ('high','medium','low') or not segment.get('evidence') or not segment.get('reason'):
            raise ValueError('Each segment needs confidence, evidence, and a disposition reason')
        if ready:
            if name.startswith('unknown/') or category != 'game_c' or confidence == 'low':
                raise ValueError(f'{name}: unsupported or uncertain units cannot enter the ProDG C lane')
            probe = next((f for f in members if f['name']==segment.get('probe_function')),None)
            if probe is None or probe['size'] < 32:
                raise ValueError(f'{name}: provide a representative compiler probe of at least 32 bytes')
        names.add(name)
        validated.append(dict(segment,start=start,end=end,functions=members))
        cursor = end
    if cursor != bounds['end']:
        raise ValueError('Proposal leaves part of the region uncovered')
    return validated


def split_text(original, bounds, segments, report):
    header = re.search(r'^'+re.escape(bounds['unit'])+r':\s*$',original,re.M)
    if not header:
        raise ValueError('Original split block was not found')
    following = re.search(r'^\S[^\n]*:\s*$',original[header.end():],re.M)
    end = header.end()+following.start() if following else len(original)
    block = original[header.start():end]
    pattern = re.compile(r'^\s+\.text\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)[^\n]*\n?',re.M)
    match = pattern.search(block)
    if not match or int(match[1],16)!=bounds['start'] or int(match[2],16)!=bounds['end']:
        raise ValueError('Region changed since research; proposal retained for another pass')
    # Data ownership remains exactly where it was. Text evidence does not imply
    # that a string table or shared constants belong to the same source file.
    remainder = block[:match.start()]+block[match.end():]
    existing_text = next((s for s in segments if s['unit']==bounds['unit']),None)
    if existing_text:
        line = f"\t.text       start:0x{existing_text['start']:08X} end:0x{existing_text['end']:08X}\n"
        remainder = remainder.replace(bounds['unit']+':',bounds['unit']+':\n'+line.rstrip(),1)
    elif not re.search(r'^\s+\.[A-Za-z0-9]+\s+start:',remainder,re.M):
        remainder = ''
    new = f'# Researched text ownership; see {report}. Data ownership retained.\n'
    # Keep code units in ascending address order, including the original remainder.
    for segment in segments:
        if segment['unit'] == bounds['unit']:
            new += remainder.rstrip()+'\n\n'
        else:
            new += (f"{segment['unit']}:\n\t.text       start:0x{segment['start']:08X} "
                    f"end:0x{segment['end']:08X}\n\n")
    if remainder and not existing_text:
        new += remainder.rstrip()+'\n\n'
    return original[:header.start()]+new+original[end:]


def build(root,*targets):
    subprocess.run([sys.executable,'configure.py'],cwd=root,check=True)
    subprocess.run(['ninja','-f','build/build.ninja',*targets],cwd=root,check=True)
    if 'diff' in targets:
        from harness.blockers import EXPECTED_DOL_SHA1
        if hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest()!=EXPECTED_DOL_SHA1:
            raise ValueError('Native DOL checksum differs from the original game')


def recover_transaction(root,directory):
    """Rollback an interrupted promotion before another coordinator uses the split."""
    marker = directory/'region-transaction.json'
    journal = read_json(marker)
    if not journal:
        return False
    old = (directory/'splits.before').read_bytes()
    if hashlib.sha256(old).hexdigest() != journal['before']:
        raise ValueError('Interrupted region split backup checksum mismatch')
    path = root/'config/GVJE08/splits.txt'
    current = hashlib.sha256(path.read_bytes()).hexdigest()
    if current not in (journal['before'],journal['after']):
        raise ValueError(f'Region recovery overlaps newer split edits; inspect {directory}')
    for relative,expected in journal['created'].items():
        rel = Path(relative)
        allowed = {Path('src')/(u+'.c') for u in journal['admitted_units']}
        snippet = any(rel.parent==Path('asm/nonmatchings')/u and rel.suffix=='.s'
                      for u in journal['admitted_units'])
        if rel.is_absolute() or '..' in rel.parts or (rel not in allowed and not snippet):
            raise ValueError('Invalid interrupted region transaction path')
        target = root/relative
        if not target.resolve().is_relative_to(root.resolve()):
            raise ValueError('Interrupted region target escapes the checkout')
        if target.exists() and (target.is_symlink() or hashlib.sha256(target.read_bytes()).hexdigest()!=expected):
            raise ValueError(f'Region recovery overlaps newer source edits: {relative}')
    q=Queue(default_db(root))
    try:
        with q.connection:
            # New inventory is admitted only after the DOL passes. Restore rows
            # only if a crash occurred in that final admission transaction.
            for unit in journal['admitted_units']:
                rows=q.connection.execute('SELECT * FROM tasks WHERE unit=?',(unit,)).fetchall()
                if any(r['attempts'] or r['status']!='ready' for r in rows):
                    raise ValueError(f'Region recovery overlaps newer task work: {unit}')
                q.connection.execute('DELETE FROM tasks WHERE unit=?',(unit,))
    finally:
        q.close()
    path.write_bytes(old)
    for relative in journal['created']:
        target = root/relative
        target.unlink(missing_ok=True)
        parent = target.parent
        while parent not in (root/'src',root/'asm/nonmatchings',root):
            try:
                parent.rmdir()
            except OSError:
                break
            parent = parent.parent
    build(root,'function-check','diff')
    marker.unlink()
    return True


def apply_plan(root,directory,plan,bounds,report):
    """Called with the coordinator and source locks held; preserve all existing C."""
    current = scope(root,bounds['unit'])
    if current != bounds:
        raise ValueError('Region bounds changed during research; proposal is preserved')
    segments = validate_plan(root,plan,bounds)
    approved = [s for s in segments if s['factory_ready']]
    if not approved:
        return dict(new_functions=0,new_units=[],unprepared_functions=sum(len(s['functions']) for s in segments),
                    final_check='research only',reason='No portion established compatibility with the current game C compiler')
    q = Queue(default_db(root))
    try:
        for segment in segments:
            if q.connection.execute('SELECT 1 FROM tasks WHERE unit=?',(segment['unit'],)).fetchone():
                raise ValueError(f"Existing task history must be preserved: {segment['unit']}")
    finally:
        q.close()
    source = root/'config/GVJE08/splits.txt'
    original = source.read_bytes()
    replacement = split_text(original.decode(),bounds,segments,report).encode()
    for segment in segments:
        if segment['unit'] != bounds['unit'] and ((root/'src'/(segment['unit']+'.c')).exists()
                                               or (root/'asm/nonmatchings'/segment['unit']).exists()):
            raise ValueError(f"Existing files must be preserved: {segment['unit']}")
    # Generate candidate snippets/source from the immutable original disassembly
    # in a staging directory before any canonical edits.
    original_asm = (root/'build/GVJE08/asm'/(bounds['unit']+'.s'))
    blocks = extract_functions(original_asm)
    expected = {f['name'] for f in functions_in_scope(root,bounds)}
    if set(blocks)!=expected:
        raise ValueError('Original disassembly and symbol function inventory disagree')
    created = {}
    staged = directory/'scaffold'
    for segment in approved:
        unit = segment['unit']
        # write_unit consumes .fn blocks; create a function-selected temporary file.
        selected = directory/(unit.replace('/','_')+'.s')
        selected.write_text(''.join(f".fn {f['name']}, global\n"+'\n'.join(blocks[f['name']][1:])+
                                   f"\n.endfn {f['name']}\n" for f in segment['functions']))
        write_unit(unit,selected,staged/'src',staged/'asm/nonmatchings')
    for path in staged.glob('**/*'):
        if path.is_file():
            relative=path.relative_to(staged)
            if not (root/relative).resolve().is_relative_to(root.resolve()):
                raise ValueError(f'Promotion path escapes the checkout: {relative}')
            if (root/relative).exists():
                raise ValueError(f'Promotion would overwrite existing file: {relative}')
            created[relative.as_posix()]=path.read_bytes()
    print('Verifying the existing native DOL baseline',flush=True)
    build(root,'function-check','diff')
    (directory/'splits.before').write_bytes(original)
    atomic_json(directory/'region-transaction.json',dict(before=hashlib.sha256(original).hexdigest(),
        after=hashlib.sha256(replacement).hexdigest(),created={p:hashlib.sha256(b).hexdigest() for p,b in created.items()},
        admitted_units=[s['unit'] for s in approved]))
    try:
        source.write_bytes(replacement)
        build(root,'split')
        ownership=set()
        for segment in segments:
            names=set(extract_functions(root/'build/GVJE08/asm'/(segment['unit']+'.s')))
            wanted={f['name'] for f in segment['functions']}
            if names!=wanted or ownership & names:
                raise ValueError(f"Generated function ownership differs from the proposal: {segment['unit']}")
            ownership.update(names)
        if ownership!=expected:
            raise ValueError('Generated splits lost original functions')
        for relative,data in created.items():
            target=root/relative
            target.parent.mkdir(parents=True,exist_ok=True)
            target.write_bytes(data)
        print('Verifying prepared units with the full native DOL comparison',flush=True)
        build(root,'function-check','diff')
        # Sync and admission happen after all file operations/builds complete.
        # No history from an old unit exists; the journal covers interrupted admission.
        q=Queue(default_db(root))
        try:
            for segment in approved:
                q.sync(root,segment['unit'])
            rows={s['unit']:q.list_rows(unit=s['unit'],limit=100000) for s in approved}
            counts={unit:len(tasks) for unit,tasks in rows.items()}
            if any(r['status']!='ready' or r['compiler']!='prodg' for tasks in rows.values() for r in tasks):
                raise ValueError('Prepared functions did not enter the supported ready queue')
            if any(counts[s['unit']]!=len(s['functions']) for s in approved):
                raise ValueError('Factory inventory does not match prepared functions')
        finally:
            q.close()
        (directory/'region-transaction.json').unlink()
    except BaseException:
        print('Restoring the original split and verifying the baseline',flush=True)
        recover_transaction(root,directory)
        raise
    return dict(new_functions=sum(counts.values()),new_units=list(counts),
                unprepared_functions=sum(len(s['functions']) for s in segments if not s['factory_ready']),
                final_check='passed')
