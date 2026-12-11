"""One bounded matching agent per pass, with isolated per-function submissions."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time

from harness.agent_roles import role_arguments
from harness.decompctl import (
    Queue, default_db, default_owner, default_worktree_root, default_artifact_root,
    coordinator_lock, create_worker_workspace, remove_worker_workspace,
    save_worker_baseline, capture_worker_result, row_context, validate_result,
    run_agent_process, run_review, integrate, utc_now, ensure_worker_cli, replacement_check_timeout,
)
from harness.experiments import restore_checkpoint, event_usage, read_json
from harness.focused import publish, recover
from harness.source_lock import source_lock
from harness.workspace_cache import WorkspaceCache
from harness.review_recovery import review_diagnostic
from tools.decomp_progress import atomic_json


def blocked_result(row, message, kind='unknown'):
    return dict(unit=row['unit'], function=row['function'], status='blocked',
                byte_check='NOT_RUN', summary=message, experiments=[], failure_kind=kind,
                next_experiment='Recheck the preserved candidate and inspect the first differing instruction.',
                dependencies=[])


def isolate_check_outputs(workspace):
    # Keep immutable split inputs and installed tools shared, but compiler output
    # must not race checks of the same existing function in a running batch.
    build = workspace/'build/GVJE08'
    if build.is_symlink():
        shared = build.resolve()
        build.unlink()
        build.mkdir()
        for child in shared.iterdir():
            if child.name != 'harness':
                (build/child.name).symlink_to(child, target_is_directory=child.is_dir())
    objects = build/'obj'
    if objects.is_symlink():
        shared = objects.resolve()
        objects.unlink()
        objects.mkdir()
        for child in shared.iterdir():
            if child.name != 'check':
                (objects/child.name).symlink_to(child, target_is_directory=child.is_dir())
    (objects/'check').mkdir(parents=True,exist_ok=True)


def check_submission(root, row, directory, *, function_only=False):
    """Check this candidate and existing unit replacements with trusted guest tooling."""
    unit, function = row['unit'], row['function']
    workspace = Path(row['worktree_path'])
    # Read the immutable session baseline, not a worker-edited compiler manifest.
    manifest = read_json(directory / 'baseline-manifest.json')
    entry = manifest.setdefault(unit, {}).setdefault('functions', {})
    entry[function] = dict(source=f'src/{unit}.c', compiler=row['compiler'], version=row['version'])
    path = directory / f'{function}-attempt-{row["attempts"]}.check-manifest.json'
    atomic_json(path, manifest)
    log = path.with_suffix('.log')
    command = [sys.executable, str(root/'tools/check_replacement_bytes.py'),
               '--manifest', str(path), '--unit', unit]
    if function_only:
        command.extend(['--function', function])
    with log.open('w') as output:
        checked = run_agent_process(
            command,
            cwd=workspace, input='', text=True, stdout=output, stderr=subprocess.STDOUT,
            timeout=replacement_check_timeout(1 if function_only else len(entry)), check=False)
    print(log.read_text(), end='', flush=True)
    if checked.returncode:
        raise ValueError(f'Fresh promoted-source/unit byte check failed; see {log}')


def match_pass(root, private, record, number, directory):
    """Give one agent all unresolved targets and capture individual durable results."""
    options, run_id = record['options'], record['id']
    unit, owner = options['unit'], default_owner()
    rows, contexts = [], []
    baseline = WorkspaceCache(root)
    try:
        # Separate checkouts prevent a group diff from leaking other function bodies
        # into each submitted patch. Research context and matching time are shared.
        with source_lock(root):
            from harness.storage_health import storage_health
            storage=storage_health(root/'build')
            if not storage['ok']:
                raise RuntimeError('Cannot prepare dedicated workspaces: '+storage['reason'])
            baseline.prepare()
            atomic_json(directory/'baseline-manifest.json', read_json(root/'config/GVJE08/functions.json'))
            for name in options['functions']:
                row = private.get(unit, name)
                if row['status'] == 'submitted' or row['status'] == 'integrated':
                    continue
                # This private ledger has no canonical shared-blocker admission gate:
                # investigating those old blockers is the purpose of this session.
                with private.connection:
                    private.connection.execute("UPDATE tasks SET status='ready' WHERE unit=? AND function=?",
                                               (unit, name))
                row = private.claim(unit=unit, function=name, owner=owner,
                                    worktree_root=default_worktree_root(root), compiler=row['compiler'],
                                    allow_blocked_dependencies=True)
                rows.append(row)
                workspace = baseline.create(row)
                isolate_check_outputs(workspace)
                restore_checkpoint(root, row, workspace)
                artifacts = default_artifact_root(root)/unit/name
                artifacts.mkdir(parents=True, exist_ok=True)
                save_worker_baseline(root, row, artifacts)
                context = row_context(root, row)
                receipt = workspace/'scratch'/unit/f'{name}.focus-result.json'
                receipt.unlink(missing_ok=True)
                context.update(result_file=str(receipt))
                contexts.append(context)
                publish(root, run_id, row)
        if not rows:
            return 0
        events = directory/f'pass-{number}.events.jsonl'
        output = directory/f'pass-{number}.result.json'
        prompt = (root/'harness/prompts/decomp-focus.md').read_text().replace(
            '{{GROUP_CONTEXT}}', json.dumps(dict(unit=unit, tasks=contexts,
                minutes_per_pass=options['agent_timeout_seconds']/60, pass_number=number,
                pass_limit=options['max_attempts']), indent=2))
        command = ['codex','exec','--json','--ephemeral','-C',rows[0]['worktree_path'],
                   '--dangerously-bypass-approvals-and-sandbox', '--output-schema',
                   str(root/'harness/schemas/focused-group-result.json'),
                   '--output-last-message', str(output), *role_arguments(root,'decomp_focus'), '-']
        issue, code = None, None
        started = time.monotonic()
        print(f'Unblock pass {number}: one agent investigating {len(rows)} functions in {unit}', flush=True)
        with events.open('w') as log:
            try:
                completed = run_agent_process(command, cwd=Path(rows[0]['worktree_path']),
                    input=prompt, text=True, stdout=log, stderr=subprocess.STDOUT,
                    timeout=options['agent_timeout_seconds'], check=False)
                code = completed.returncode
                if code:
                    diagnostic = review_diagnostic(events)
                    issue = f'Dedicated group agent exited {code}: {diagnostic or "no structured result"}; preserved partial results'
            except subprocess.TimeoutExpired:
                issue = 'Shared pass time limit reached; preserved candidates and partial results'
        final = read_json(output)
        final_results = final.get('results', [])
        if not isinstance(final_results, list):
            final_results = []
        indexed = {}
        for result in final_results:
            if isinstance(result, dict) and isinstance(result.get('function'), str) and result.get('function') not in indexed:
                indexed[result.get('function')] = result
        for row, context in zip(rows, contexts):
            name = row['function']
            try:
                # Durable receipts let completed matches survive a later timeout.
                result = validate_result(read_json(Path(context['result_file'])) or indexed.get(name),
                                         unit=unit, function=name)
            except (ValueError, OSError) as error:
                result = blocked_result(row, issue or f'Missing or invalid function receipt: {error}',
                                        'timeout' if issue and code is None else 'infrastructure')
            if result['status'] == 'matched' and result['byte_check'] == 'MATCH':
                try:
                    check_submission(root, row, directory)
                except subprocess.TimeoutExpired:
                    result = blocked_result(row, 'Promoted-source verification timed out; the matching source is preserved',
                                            'infrastructure')
                except (ValueError, OSError, subprocess.SubprocessError) as error:
                    result = blocked_result(row, str(error), 'codegen')
            result['elapsed_seconds'] = 0  # Shared model time is recorded once in the run.
            result['shared_pass'] = number
            result['shared_elapsed_seconds'] = round(time.monotonic()-started,3)
            capture_worker_result(root=root, queue=private, row=row, result=result,
                result_file=output, events_file=events, shared_session=f'{run_id}/pass-{number}')
            publish(root, run_id, private.get(unit, name))
            print(f'{unit}/{name}: {private.get(unit, name)["status"]} · {result["summary"]}', flush=True)
        atomic_json(directory/f'pass-{number}.usage.json', event_usage(events))
        if issue:
            print(issue, flush=True)
        if code:
            atomic_json(directory/f'pass-{number}.failure.json', dict(task=unit, stage='Dedicated matching', message=issue))
        return len(rows)
    finally:
        # Archive even a setup/provider failure before releasing these task claims.
        for row in rows:
            current = private.get(row['unit'], row['function'])
            workspace = Path(row['worktree_path'])
            if current['status'] == 'claimed':
                capture_worker_result(root=root, queue=private, row=row,
                    result=blocked_result(row, 'Group pass interrupted; work preserved', 'infrastructure'),
                    result_file=directory/f'pass-{number}.result.json',
                    events_file=directory/f'pass-{number}.events.jsonl',
                    shared_session=f'{run_id}/pass-{number}')
                publish(root, run_id, private.get(row['unit'],row['function']))
            if private.get(row['unit'],row['function'])['status'] != 'submitted' and workspace.exists():
                remove_worker_workspace(root, workspace)
        baseline.close()


def execute_group(root, record):
    options, run_id = record['options'], record['id']
    unit, names = options['unit'], options['functions']
    directory = root/'build/GVJE08/harness/dashboard/runs'/run_id
    stop = directory/'stop'
    private = Queue(directory/'queue.sqlite3')
    summary = dict(targeted=len(names), dispatched=0, passes=0, matched=0,
                   integrated_this_run=0, still_blocked=len(names), pending_integration=0,
                   final_check='blocked', failures=[])
    number = 0

    def stage(name):
        statuses = [private.get(unit,n)['status'] for n in names]
        summary.update(matched=sum(s in ('submitted','integrated') for s in statuses),
                       still_blocked=sum(s not in ('submitted','integrated') for s in statuses),
                       pending_integration=statuses.count('submitted'))
        atomic_json(directory/'pipeline.json', dict(stage=name, attempt=number,
            attempt_limit=options['max_attempts'], targeted=len(names),
            matched=summary['matched'], integrated=summary['integrated_this_run'],
            still_blocked=summary['still_blocked'], updated_at=utc_now()))
        print(f'Unblock session: {name} · {summary["matched"]}/{len(names)} matched · '
              f'{summary["integrated_this_run"]} integrated', flush=True)

    try:
        canonical = Queue(default_db(root))
        try:
            seeds = [dict(canonical.get(unit,n)) for n in names]
            if any(s['focused_run_id'] != run_id for s in seeds):
                raise ValueError('Dedicated group reservation was lost')
            with private.connection:
                for seed in seeds:
                    seed.update(status='ready', focused_run_id=None, owner=None)
                    private.connection.execute('INSERT INTO tasks ('+','.join(seed)+') VALUES ('+
                                               ','.join('?' for _ in seed)+')',tuple(seed.values()))
        finally:
            canonical.close()
        (directory/'focused.pid').write_text(str(os.getpid()))
        # Canonical ownership records the real PID for dead-owner recovery.
        for seed in seeds:
            seed['owner'] = default_owner()
            publish(root, run_id, seed)
        ensure_worker_cli('codex')
        for number in range(1,options['max_attempts']+1):
            if stop.exists():
                summary['stopped'] = True
                break
            stage('matching group')
            summary['dispatched'] += match_pass(root, private, record, number, directory)
            summary['passes'] += 1
            failure = read_json(directory/f'pass-{number}.failure.json')
            if failure:
                summary['failures'].append(failure)
                break
            stage('reviewing matches')
            for name in names:
                row = private.get(unit,name)
                if row['status'] != 'submitted' or row['review_status'] == 'approved' or row['review_attempts'] >= 2:
                    continue
                if stop.exists():
                    summary['stopped'] = True
                    break
                args = argparse.Namespace(unit=unit,function=name,codex='codex',model=None,
                    sandbox='read-only',approval='never',agent_timeout_seconds=600,
                    workspace=Path(row['worktree_path']),_source_lock=source_lock(root))
                try:
                    code = run_review(args, root, private)
                    if code == 3:
                        code = run_review(args, root, private)
                except Exception as error:
                    print(f'Review interrupted for {unit}/{name}: {error}; preserving match', flush=True)
                    code = 2
                if code != 0:
                    # Retain feedback for the next shared pass. Missing review
                    # receipts remain submissions for ordinary review recovery.
                    if code == 2:
                        private.update_result(unit=unit,function=name,status='submitted',
                            failure='Independent review could not complete; matched patch preserved for review retry')
                    if code == 1:
                        private.quarantine_submitted(unit,name,reason='Dedicated group review rejected; see review feedback')
                        remove_worker_workspace(root,Path(row['worktree_path']))
                publish(root,run_id,private.get(unit,name))
            if all(private.get(unit,n)['status'] == 'submitted' for n in names):
                break
        approved = [n for n in names if private.get(unit,n)['status'] == 'submitted'
                    and private.get(unit,n)['review_status'] == 'approved']
        if approved and not stop.exists():
            stage('waiting for integration')
            # One coordinator owns canonical writes. Verify approved matches as a
            # group: each integrate() performs its isolated byte check, then one
            # full-game build verifies the complete source update. The ordinary
            # factory already uses this pattern. Fall back to per-function builds
            # only if the combined build fails, so a bad interaction is isolated.
            while not stop.exists():
                try:
                    with coordinator_lock(root), source_lock(root):
                        src = root/'src'/(unit+'.c')
                        manifest = root/'config/GVJE08/functions.json'
                        before = {p:p.read_bytes() for p in (src,manifest)}
                        accepted = []
                        try:
                            for index, name in enumerate(approved, 1):
                                if stop.exists():
                                    break
                                stage(f'integrating match {index}/{len(approved)}')
                                try:
                                    integrate(argparse.Namespace(unit=unit,function=name,artifact=None,
                                        byte_check=True,require_review=True,dry_run=False),root,private)
                                    accepted.append(name)
                                except Exception as error:
                                    if not getattr(error,'candidate_rejected_after_restore',False):
                                        raise
                                    private.update_result(unit=unit,function=name,status='blocked',failure=str(error))
                                    summary['failures'].append(dict(task=unit+'/'+name,message=str(error)))
                            if accepted:
                                stage(f'verifying {len(accepted)} matches with full build')
                                subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                                from harness.blockers import EXPECTED_DOL_SHA1
                                if hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest()!=EXPECTED_DOL_SHA1:
                                    raise ValueError('Canonical full DOL checksum differs')
                        except Exception as group_error:
                            for path,content in before.items():
                                path.write_bytes(content)
                            for name in accepted:
                                row = private.get(unit,name)
                                if row['status'] == 'integrated':
                                    private.update_result(unit=unit,function=name,status='submitted',
                                        failure='Grouped full-build verification failed; retrying isolated integration')
                                    private.update_review(unit=unit,function=name,status='approved',
                                        review_path=Path(row['review_path']) if row['review_path'] else None)
                            if accepted:
                                subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                            print(f'Grouped verification failed; falling back to isolated checks: {group_error}',flush=True)
                            # Preserve the previous safe behavior for difficult
                            # cross-function interactions and identify bad entries.
                            for index, name in enumerate(accepted, 1):
                                src_before = {p:p.read_bytes() for p in (src,manifest)}
                                try:
                                    stage(f'isolated fallback {index}/{len(accepted)}')
                                    integrate(argparse.Namespace(unit=unit,function=name,artifact=None,
                                        byte_check=True,require_review=True,dry_run=False),root,private)
                                    subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                                    from harness.blockers import EXPECTED_DOL_SHA1
                                    if hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest()!=EXPECTED_DOL_SHA1:
                                        raise ValueError('Canonical full DOL checksum differs')
                                    summary['integrated_this_run'] += 1
                                except Exception as error:
                                    for path,content in src_before.items():
                                        path.write_bytes(content)
                                    private.update_result(unit=unit,function=name,status='blocked',
                                        failure=f'Group integration failed; canonical source restored: {error}')
                                    summary['failures'].append(dict(task=unit+'/'+name,message=str(error)))
                                    subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                                publish(root,run_id,private.get(unit,name))
                                stage('integrating matches')
                        else:
                            summary['integrated_this_run'] += len(accepted)
                            for name in accepted:
                                publish(root,run_id,private.get(unit,name))
                            stage('integrating matches')
                    break
                except RuntimeError as error:
                    if 'another coordinator owns' not in str(error):
                        raise
                    time.sleep(1)
        if stop.exists():
            summary['stopped'] = True
        summary['final_check'] = ('failed' if summary['failures'] else
            'passed' if summary['integrated_this_run'] else
            'pending integration' if any(private.get(unit,n)['status']=='submitted' for n in names) else 'blocked')
        if summary['failures']:
            summary['failure'] = dict(summary['failures'][0], stage=summary['failures'][0].get('stage', 'Integration'))
        return 1 if summary['failures'] else 0
    except Exception as error:
        summary.update(final_check='failed',failure=dict(task=unit,stage='Dedicated unblock group',
                                                       message=str(error),diagnostic=str(error)))
        print(f'Unblock session failed: {error}',flush=True)
        return 1
    finally:
        recover(root,run_id,unit)
        for name in names:
            try:
                row = private.get(unit,name)
            except ValueError:
                continue
            if row['worktree_path'] and row['status'] != 'submitted':
                path = Path(row['worktree_path'])
                if path.exists():
                    remove_worker_workspace(root,path)
        if all(private.connection.execute('SELECT 1 FROM tasks WHERE unit=? AND function=?',(unit,n)).fetchone() for n in names):
            stage('finished')
        summary['results'] = [dict(function=n, status='blocked' if private.get(unit,n)['status'] in ('ready','claimed') else private.get(unit,n)['status'],
            failure=private.get(unit,n)['last_failure']) for n in names
            if private.connection.execute('SELECT 1 FROM tasks WHERE unit=? AND function=?',(unit,n)).fetchone()]
        summary['usage'] = [read_json(directory/f'pass-{i}.usage.json') for i in range(1,summary['passes']+1)]
        private.close()
        print(json.dumps(summary,indent=2),flush=True)
