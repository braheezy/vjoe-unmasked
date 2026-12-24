"""Compiler-first donor imports with one bounded adapter and one batch review."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time

from harness.agent_roles import role_arguments
from harness.blockers import code_snapshot, private_workspace, write_changes
from harness.decompctl import (CoordinatorBusy, Queue, coordinator_lock, default_db,
                               ensure_worker_cli, in_build_vm, integration_command,
                               run_agent_process, source_patch, utc_now)
from harness.donor_scan import scan_projects, ScanStopped
from harness.donor_sources import donor_units, verified_snapshot, digest
from harness.donor_symbols import plan as plan_names, migrate_queue, validate_queue, require_targets_idle, SYMBOLS, ALIASES
from harness.experiments import read_json, event_usage
from harness.source_lock import source_lock
from tools.check_replacements import include_asm_names
from tools.compiler_config import compiler_settings
from tools.decomp_progress import atomic_json
from tools.make_include_asm_unit import extract_functions

EXPECTED_DOL = 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'
MANIFEST = Path('config/GVJE08/functions.json')


def check(root, *arguments):
    integration_command([sys.executable, *arguments], cwd=root, timeout=1800,
                        stage='SDK import verification')


def verify(root, units):
    # Renames must regenerate split assembly before checking functions by name.
    # The build's function-check target runs after split generation.
    check(root, 'tools/build.py', 'build')
    for unit in units:
        check(root, 'tools/check_replacement_bytes.py', '--unit', unit)
    if hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest() != EXPECTED_DOL:
        raise ValueError('Complete DOL checksum differs from original')


def stub(unit, name):
    return f'INCLUDE_ASM({name})\n{{\n#include "asm/generated/{unit}/{name}.s"\n}}\n'


def scaffold(workspace, candidates):
    added = []
    for candidate in candidates:
        unit, name = candidate['target']['unit'], candidate['target']['name']
        source = workspace/'src'/f'{unit}.c'
        text = source.read_text() if source.exists() else '#include "include_asm.h"\n'
        if not source.exists() or name not in include_asm_names(source):
            text = text.rstrip() + '\n\n' + stub(unit, name)
            source.parent.mkdir(parents=True, exist_ok=True)
            source.write_text(text)
            added.append((unit, name))
        snippet = workspace/'asm/generated'/unit/f'{name}.s'
        if not snippet.exists():
            lines = extract_functions(workspace/'build/GVJE08/asm'/f'{unit}.s')[name]
            snippet.parent.mkdir(parents=True, exist_ok=True)
            snippet.write_text('\n'.join(lines)+'\n')
    return added


def agent(root, workspace, directory, context, *, review=False, timeout=900):
    role = 'reviewer' if review else 'donor_importer'
    label = 'review' if review else 'import'
    result = directory/f'{label}.json'
    schema = root/'harness/schemas'/f'donor-{label}.json'
    prompt = (root/'harness/prompts'/f'donor-{label}.md').read_text().replace('{{CONTEXT}}', json.dumps(context, indent=2))
    command = ['codex', 'exec', '--json', '--ephemeral', '-C', str(workspace),
               *(['-s', 'read-only'] if review else ['--dangerously-bypass-approvals-and-sandbox']),
               '--output-schema', str(schema), '--output-last-message', str(result),
               *role_arguments(root, role), '-']
    events = directory/f'{label}.events.jsonl'
    with events.open('w') as log:
        try:
            completed = run_agent_process(command, cwd=workspace, input=prompt, text=True,
                                          stdout=log, stderr=subprocess.STDOUT, timeout=timeout)
            if completed.returncode:
                print(f'Donor {label} exited {completed.returncode}; saved work remains in {workspace}', flush=True)
                atomic_json(directory/f'{label}-failure.json',dict(message=f'Donor {label} exited {completed.returncode}; source and event log preserved'))
        except subprocess.TimeoutExpired:
            print(f'Donor {label} reached its time limit; inspecting its saved result.', flush=True)
            atomic_json(directory/f'{label}-failure.json',dict(message=f'Donor {label} timed out after {timeout} seconds; source and event log preserved'))
    return read_json(result)


def recover_transaction(root, directory):
    """Recover before another coordinator can use partially imported sources."""
    marker = directory/'donor-transaction.json'
    journal = read_json(marker)
    if not journal:
        return
    entries = journal['files']
    for name, hashes in entries.items():
        path = Path(name)
        allowed = path == MANIFEST or any(path == Path('src')/f'{u}.c' or
                     path.parent == Path('asm/generated')/u and path.suffix == '.s' for u in journal['units'])
        if journal.get('renames'):
            allowed = allowed or path in {SYMBOLS, ALIASES} or (
                path.parts[0] in {'src', 'include', 'asm'} and path.suffix in {'.c', '.cpp', '.h', '.s', '.inc'})
        target = root/path
        if not allowed or path.is_absolute() or '..' in path.parts or target.is_symlink() or not target.resolve().is_relative_to(root.resolve()):
            raise ValueError('Unsafe interrupted donor import path')
        current = digest(target.read_bytes()) if target.exists() else None
        expected = {hashes['after']} if journal['verified'] else {hashes['before'], hashes['after']}
        if current not in expected:
            raise ValueError(f'Donor recovery would overwrite newer edits: {name}')
    if journal['verified']:
        q = Queue(default_db(root))
        try:
            migrate_queue(q, journal.get('renames', []))
            for unit in journal['units']:
                q.sync(root, unit)
        finally:
            q.close()
        receipt = read_json(directory/'import-receipt-plan.json')
        if receipt:
            atomic_json(directory/'imported.json', receipt)
            archive = 'naming/verified' if receipt.get('kind') == 'function-renames' else 'sdk/imports'
            atomic_json(root/'research'/archive/f'{directory.name}.json', receipt)
    else:
        restored = {}
        for name, hashes in entries.items():
            saved = directory/'canonical-before'/name
            data = saved.read_bytes() if hashes['before'] is not None else None
            if data is not None and digest(data) != hashes['before']:
                raise ValueError('Donor recovery baseline changed')
            restored[Path(name)] = data
        write_changes(root, restored)
    marker.unlink()


def integrate(root, directory, baseline, proposed, imports, settings, stop, receipt):
    units = sorted({item['unit'] for item in imports})
    # The caller owns coordinator + source locks. No current task is displaced.
    q = Queue(default_db(root))
    try:
        require_targets_idle(q, imports)
        for item in imports:
            row = q.connection.execute('SELECT status,focused_run_id FROM tasks WHERE unit=? AND function=?',
                                       (item['unit'], item['function'])).fetchone()
            if row and (row['status'] in {'claimed', 'submitted', 'integrated'} or row['focused_run_id']):
                raise ValueError(f'Target changed or has active work: {item["unit"]}/{item["function"]}')
    finally:
        q.close()
    if any(compiler_settings(u) != settings[u] for u in units):
        raise ValueError('Compiler profile changed during import')
    changes = {}
    with tempfile.TemporaryDirectory() as temporary:
        for path, content in proposed.items():
            if path == MANIFEST:
                continue
            current = (root/path).read_bytes() if (root/path).exists() else None
            previous = baseline.get(path)
            if current == content:
                continue
            if current != previous:
                if current is None or previous is None or path.suffix != '.c':
                    raise ValueError(f'Concurrent import conflict: {path}')
                files = [Path(temporary)/n for n in ('current', 'base', 'proposed')]
                for file, data in zip(files, (current, previous, content)):
                    file.write_bytes(data)
                merged = subprocess.run(['git', 'merge-file', '-p', *map(str, files)], cwd=root, capture_output=True)
                if merged.returncode:
                    raise ValueError(f'Concurrent source conflict: {path}; proposal preserved')
                content = merged.stdout
            changes[path] = content
    manifest = read_json(root/MANIFEST)
    candidate_manifest = json.loads(proposed[MANIFEST])
    for item in imports:
        unit, name = item['unit'], item['function']
        target = manifest.setdefault(unit, {}).setdefault('functions', {})
        if name in target:
            raise ValueError(f'Function integrated during donor work: {unit}/{name}')
        target[name] = candidate_manifest[unit]['functions'][name]
    changes[MANIFEST] = (json.dumps(manifest, indent=2)+'\n').encode()
    # Verify the exact merged proposal against the latest repository privately.
    verification = directory/'verification'
    private_workspace(root, verification)
    write_changes(verification, changes)
    renamed, renames, skipped = plan_names(verification, imports)
    changes.update(renamed)
    write_changes(verification, renamed)
    receipt.update(renames=renames, names_deferred=skipped)
    verify(verification, units)
    if stop.exists():
        raise ScanStopped()
    publish(root, directory, changes, units, receipt)


def publish(root, directory, changes, units, receipt, *, verifier=None):
    """Publish a reviewed proposal under caller-owned locks with crash recovery."""
    q = Queue(default_db(root))
    try:
        validate_queue(q, receipt.get('renames', []))
    finally:
        q.close()
    journal = dict(verified=False, units=units, renames=receipt.get('renames', []), files={})
    for path, content in changes.items():
        target = root/path
        if target.is_symlink() or not target.resolve().is_relative_to(root.resolve()):
            raise ValueError(f'Import target escapes checkout: {path}')
        previous = target.read_bytes() if target.exists() else None
        if previous is not None:
            saved = directory/'canonical-before'/path
            saved.parent.mkdir(parents=True, exist_ok=True)
            saved.write_bytes(previous)
        journal['files'][str(path)] = dict(before=digest(previous) if previous is not None else None,
                                         after=digest(content) if content is not None else None)
    atomic_json(directory/'import-receipt-plan.json', receipt)
    atomic_json(directory/'donor-transaction.json', journal)
    try:
        write_changes(root, changes)
        if verifier is None:
            verify(root, units)
        else:
            verifier(root, receipt)
        journal['verified'] = True
        atomic_json(directory/'donor-transaction.json', journal)
        recover_transaction(root, directory)
        for rename in receipt.get('renames', []):
            label = 'Symbol' if receipt.get('kind') == 'function-renames' else 'SDK symbol'
            print(f'{label} {rename["old"]} -> {rename["name"]}', flush=True)
        for deferred in receipt.get('names_deferred', []):
            print(f'SDK name deferred for {deferred["function"]}: {deferred["reason"]}', flush=True)
    except BaseException:
        recover_transaction(root, directory)
        raise


def rename_import(root, run_id):
    """Bring a previously verified import up to the current naming policy."""
    import re
    if not re.fullmatch('[a-f0-9]{32}', run_id):
        raise ValueError('Expected the original dashboard import run ID')
    original = root/'build/GVJE08/harness/dashboard/runs'/run_id
    receipt = read_json(original/'imported.json')
    if not receipt.get('imports') or receipt.get('dol_sha1') != EXPECTED_DOL or read_json(original/'review.json').get('approved') is not True:
        raise ValueError('Naming requires a completed, reviewed donor import')
    directory = original.with_name(run_id+'-names')
    with coordinator_lock(root), source_lock(root):
        q = Queue(default_db(root))
        try:
            require_targets_idle(q, receipt['imports'])
        finally:
            q.close()
        changes, renames, skipped = plan_names(root, receipt['imports'])
        if not changes:
            print(json.dumps(dict(renamed=[], names_deferred=skipped)), flush=True)
            return
        directory.mkdir(parents=True, exist_ok=True)
        verification = directory/('verification-'+str(time.time_ns()))
        private_workspace(root, verification)
        write_changes(verification, changes)
        units = sorted({r['unit'] for r in renames})
        verify(verification, units)
        receipt = dict(receipt, renames=renames, names_deferred=skipped,
                       original_import=run_id, run_id=directory.name, created_at=utc_now())
        publish(root, directory, changes, units, receipt)
        print(json.dumps(dict(renamed=renames, names_deferred=skipped), indent=2), flush=True)


def reviewed_proposal(directory):
    """Recover the exact pre-review baseline from the saved reversible patch."""
    context = read_json(directory/'review-context.json') or read_json(directory/'context.json')
    # Older sessions saved the adapter context before adding review fields.
    if not context.get('imports'):
        dol = directory/'workspace/build/GVJE08/main.dol'
        if dol.is_file() and hashlib.sha1(dol.read_bytes()).hexdigest() == EXPECTED_DOL:
            context['dol_sha1'] = EXPECTED_DOL
            context['imports'] = read_json(directory/'import.json').get('imports', [])
            candidates = read_json(directory/'scan.json').get('candidates', [])
            for item in context['imports']:
                candidate = next(c for c in candidates if c['target']['unit']==item['unit'] and c['target']['name']==item['function'])
                provenance = context['provenance'][item['donor']]
                item.update(snapshot=provenance['snapshot'],source_sha256=provenance['sources'][item['source']],
                            identity_ambiguous=candidate.get('identity_ambiguous',True))
    if read_json(directory/'review.json').get('approved') is not True or context.get('dol_sha1') != EXPECTED_DOL:
        raise ValueError('Resume requires a reviewed, privately verified SDK proposal')
    imports = context.get('imports', [])
    if not imports:
        raise ValueError('No reviewed imports to resume')
    allowed = {MANIFEST} | {Path('src')/f'{i["unit"]}.c' for i in imports}
    allowed |= {Path('asm/generated')/i['unit']/f'{i["function"]}.s' for i in imports}
    proposed = code_snapshot(directory/'proposed')
    if MANIFEST not in proposed or proposed.keys() - allowed:
        raise ValueError('Saved proposal contains files outside its reviewed scope')
    with tempfile.TemporaryDirectory() as temporary:
        before = Path(temporary)
        write_changes(before, proposed)
        command = ['git','apply','--no-index','--reverse',str((directory/'import.patch').resolve())]
        subprocess.run([*command[:4],'--check',command[4]],cwd=before,check=True,capture_output=True)
        subprocess.run(command,cwd=before,check=True,capture_output=True)
        baseline = code_snapshot(before)
        if baseline.keys() - allowed:
            raise ValueError('Saved patch escapes its reviewed scope')
    return context, baseline, proposed


def resume_reviewed(root, record):
    directory = root/'build/GVJE08/harness/dashboard/runs'/record['id']
    stop = directory/'stop'
    context, baseline, proposed = reviewed_proposal(directory)
    imports = context['imports']
    identities = record['options'].get('donor_snapshots', {})
    for identity in identities.values():
        verified_snapshot(root, identity)
    settings = {i['unit']:compiler_settings(i['unit']) for i in imports}
    receipt = dict(snapshot=context['provenance'], imports=imports, compiler=settings,
                   dol_sha1=EXPECTED_DOL, run_id=record['id'], created_at=utc_now(), resumed_review=True)
    while not stop.exists():
        try:
            with coordinator_lock(root), source_lock(root):
                atomic_json(directory/'pipeline.json',dict(stage='merging reviewed SDK imports',matched=len(imports),updated_at=utc_now()))
                integrate(root,directory,baseline,proposed,imports,settings,stop,receipt)
            result = dict(final_check='passed',imported=len(imports),integrated_this_run=len(imports),
                          renamed=len(receipt.get('renames',[])),resumed_review=True)
            print(json.dumps(result,indent=2),flush=True)
            return 0
        except CoordinatorBusy as error:
            atomic_json(directory/'pipeline.json',dict(stage='waiting for SDK integration lock or overlapping target',
                matched=len(imports),reason=str(error),updated_at=utc_now()))
            time.sleep(2)
    print(json.dumps(dict(final_check='proposal preserved',stopped=True,imported=0)),flush=True)
    return 0


def execute(root, record):
    if record['options'].get('resume_reviewed'):
        return resume_reviewed(root, record)
    if record['options'].get('mode') == 'verified_import':
        from harness.donor_fast import execute_saved
        return execute_saved(root, record)
    directory = root/'build/GVJE08/harness/dashboard/runs'/record['id']
    workspace = directory/'workspace'
    options = record['options']
    stop = directory/'stop'
    summary = dict(final_check='scan complete', imported=0, integrated_this_run=0)
    stage_name = 'snapshot'
    def stage(name, **fields):
        nonlocal stage_name
        stage_name = name
        atomic_json(directory/'pipeline.json', dict(stage=name, updated_at=utc_now(), **fields))
        print(f'Donor import · {name}', flush=True)
    try:
        (directory/'donor.pid').write_text(str(os.getpid()))
        identities = options.get('donor_snapshots') or {'mkdd': options['donor_snapshot']}
        donors = {key: verified_snapshot(root, identity) for key, identity in identities.items()}
        if options.get('discovery'):
            from harness.sdk_discovery import discover
            stage('mechanical runtime/MSL discovery — no AI' if options.get('library_family')=='runtime' else 'mechanical SDK discovery — no AI')
            report = discover(root, donors, directory, stop,
                              [options['unit']] if options.get('unit') else None)
            summary.update(final_check='scan complete', candidates=len(report['candidates']),
                           exact_candidates=report['exact_candidates'], compiled_files=report['compiled_files'],
                           modules=report['modules'], discovery_only=True)
            return 0
        units = [options['unit']] if options.get('unit') else donor_units(root)
        if not units or any(u not in donor_units(root) for u in units):
            raise ValueError('Choose a Dolphin SDK unit with an assigned CodeWarrior profile')
        initial_settings = {u:compiler_settings(u) for u in units}
        stage('snapshotting source')
        with source_lock(root):
            private_workspace(root, workspace)
        stage('scanning donor C')
        report = scan_projects(workspace, donors, units, directory, stop, cache_root=root)
        summary.update(candidates=len(report['candidates']), exact_candidates=report['exact_candidates'],
                       compiled_files=report['compiled_files'], compile_failures=len(report['failed_files']),
                       donors=report['donors'])
        if stop.exists():
            raise ScanStopped()
        if not report['compiled_files']:
            raise ValueError('No donor translation units compiled; see scan.json compiler logs')
        if options['mode'] == 'scan' or not report['candidates']:
            return 0
        ensure_worker_cli('codex')
        candidates = report['candidates'][:options['max_functions']]
        baseline = code_snapshot(workspace)
        introduced = scaffold(workspace, candidates)
        prepared = code_snapshot(workspace)
        choices = [choice for c in candidates for choice in [c, *c.get('alternatives', [])]]
        compact_provenance = {key: dict(donor=key, snapshot=provenance['id'], source=provenance['source'],
                                  license_sha256=provenance['files']['LICENSE'],
                                  sources={c['source']:provenance['files'][c['source']] for c in choices if c['donor'] == key})
                              for key, (_, provenance) in donors.items()}
        context = dict(donors={key: str(path) for key, (path, _) in donors.items()},
                       provenance=compact_provenance, candidates=candidates,
                       snapshot_manifests={key: str(path/'snapshot.json') for key, (path, _) in donors.items()},
                       max_functions=options['max_functions'], minutes=options['agent_timeout_seconds']/60,
                       workspace=str(workspace), result=str(directory/'import.json'),
                       allowed_sources=sorted({f'src/{c["target"]["unit"]}.c' for c in candidates}),
                       scan=str(directory/'scan.json'))
        previous = []
        for path in sorted(directory.parent.glob('*/context.json'), key=lambda p:p.stat().st_mtime, reverse=True):
            earlier = read_json(path)
            old = earlier.get('provenance', {})
            snapshots = {old.get('snapshot')} | {v.get('snapshot') for v in old.values() if isinstance(v, dict)}
            if not snapshots.intersection(identities.values()):
                continue
            result_path = path.parent/'import.json'
            previous.append(dict(result=str(result_path), workspace=earlier.get('workspace'),
                                 summary=read_json(result_path).get('summary')))
            if len(previous) == 3:
                break
        context['previous_sessions'] = previous
        atomic_json(directory/'context.json', context)
        stage('adapting donor C', candidates=len(candidates))
        result = agent(root, workspace, directory, context, timeout=options['agent_timeout_seconds'])
        summary['usage'] = event_usage(directory/'import.events.jsonl')
        if stop.exists():
            raise ScanStopped()
        if not result:
            from harness.review_recovery import review_diagnostic
            diagnostic = review_diagnostic(directory/'import.events.jsonl')
            raise ValueError(diagnostic or 'Importer produced no structured result; its workspace and event log are preserved')
        imports = result.get('imports', [])
        if not imports:
            summary.update(final_check='proposal preserved', reason=result.get('summary'))
            return 0
        wanted = {(c['target']['unit'], c['target']['name']):c for c in candidates}
        names = {(i['unit'], i['function']) for i in imports}
        if len(names) != len(imports) or not names <= wanted.keys():
            raise ValueError('Importer returned duplicates or functions outside its shortlist')
        for item in imports:
            candidate = wanted[item['unit'], item['function']]
            evidence = next((c for c in [candidate, *candidate.get('alternatives', [])]
                             if item.get('donor') == c['donor'] and item['source'] == c['source']
                             and item['donor_name'] == c['donor_name']), None)
            if evidence is None:
                raise ValueError('Importer provenance differs from the fresh compiler scan')
            item['identity_ambiguous'] = candidate.get('identity_ambiguous', True)
            item['snapshot'] = evidence['snapshot']
            item['source_sha256'] = donors[item['donor']][1]['files'][item['source']]
        after = code_snapshot(workspace)
        allowed = {Path(p) for p in context['allowed_sources']} | {MANIFEST}
        changed = {p for p in prepared.keys() | after.keys() if prepared.get(p) != after.get(p)}
        if changed - allowed:
            raise ValueError('Importer changed files outside its source/manifest scope: '+str(sorted(changed-allowed)))
        old_manifest = json.loads(baseline.get(MANIFEST, b'{}'))
        new_manifest = json.loads(after[MANIFEST])
        expected = json.loads(json.dumps(old_manifest))
        for unit, name in names:
            entry = new_manifest.get(unit, {}).get('functions', {}).get(name)
            profile = compiler_settings(unit)
            if entry != dict(source=f'src/{unit}.c', compiler=profile['compiler'], version=profile['version']):
                raise ValueError(f'Invalid donor replacement metadata: {unit}/{name}')
            if name in expected.get(unit, {}).get('functions', {}):
                raise ValueError('Importer attempted to replace an existing C function')
            expected.setdefault(unit, {}).setdefault('functions', {})[name] = entry
        if expected != new_manifest:
            raise ValueError('Importer changed unrelated manifest entries')
        # Only successfully promoted functions enter the canonical inventory.
        for unit, name in introduced:
            if (unit, name) not in names:
                source = workspace/'src'/f'{unit}.c'
                text = source.read_text()
                block = stub(unit, name)
                if block not in text:
                    raise ValueError('Unpromoted donor candidate changed its scaffold')
                source.write_text(text.replace(block, '').rstrip()+'\n')
        after = code_snapshot(workspace)
        paths = {Path('src')/f'{u}.c' for u, _ in names} | {MANIFEST}
        paths |= {Path('asm/generated')/u/f'{n}.s' for u, n in names}
        proposed = {p:after[p] for p in paths if after.get(p) != baseline.get(p)}
        proposed[MANIFEST] = after[MANIFEST]
        for path, data in proposed.items():
            saved = directory/'proposed'/path
            saved.parent.mkdir(parents=True, exist_ok=True)
            saved.write_bytes(data)
        patch = source_patch(workspace, workspace, paths=paths,
                             before_files={p:baseline[p] for p in paths if p in baseline})
        (directory/'import.patch').write_text(patch)
        stage('checking imported C', matched=len(imports))
        affected = sorted({u for u, _ in names})
        verify(workspace, affected)
        context.update(imports=imports, patch=str(directory/'import.patch'), dol_sha1=EXPECTED_DOL)
        atomic_json(directory/'review-context.json', context)
        stage('reviewing donor imports', matched=len(imports))
        review = agent(root, workspace, directory, context, review=True, timeout=600)
        if review.get('approved') is not True:
            summary.update(final_check='proposal preserved', reason=review.get('summary') or 'Independent review did not approve')
            return 0
        for identity in identities.values():
            verified_snapshot(root, identity)
        stage('waiting to integrate donor imports', matched=len(imports))
        settings = {u:initial_settings[u] for u in affected}
        while not stop.exists():
            try:
                with coordinator_lock(root), source_lock(root):
                    q = Queue(default_db(root))
                    try:
                        require_targets_idle(q, imports)
                    finally:
                        q.close()
                    stage('integrating donor imports', matched=len(imports))
                    receipt = dict(snapshot=compact_provenance, imports=imports, compiler=settings,
                                   dol_sha1=EXPECTED_DOL, run_id=record['id'], created_at=utc_now())
                    integrate(root, directory, baseline, proposed, imports, settings, stop, receipt)
                    summary.update(final_check='passed', imported=len(imports), integrated_this_run=len(imports),
                                   renamed=len(receipt.get('renames', [])), names_deferred=receipt.get('names_deferred', []))
                    break
            except CoordinatorBusy as error:
                stage('waiting for SDK integration lock or overlapping target', matched=len(imports), reason=str(error))
                time.sleep(2)
        if stop.exists() and not summary['imported']:
            raise ScanStopped()
        return 0
    except ScanStopped:
        summary.update(stopped=True, final_check='proposal preserved', stop_reason='user requested stop')
        return 0
    except Exception as error:
        summary.update(final_check='failed', failure=dict(task='SDK imports', stage=stage_name, message=str(error)))
        print(f'Donor import failed: {error}', flush=True)
        return 1
    finally:
        stage('finished', imported=summary['imported'])
        print(json.dumps(summary, indent=2), flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--run-id', required=True)
    parser.add_argument('--rename-import', action='store_true', help='Name a previously reviewed and integrated import')
    args = parser.parse_args()
    if not in_build_vm():
        parser.error('Donor import sessions run in the project VM')
    root = args.root.resolve()
    if args.rename_import:
        rename_import(root, args.run_id)
        raise SystemExit(0)
    record = read_json(root/'build/GVJE08/harness/dashboard/runs'/args.run_id/'run.json')
    raise SystemExit(execute(root, record))
