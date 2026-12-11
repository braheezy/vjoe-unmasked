"""Dedicated function work with a private queue and a canonical task reservation."""
from __future__ import annotations
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys
import time

from harness.decompctl import (Queue, default_db, default_owner, coordinator_lock,
                              run_worker, run_review, integrate, utc_now)
from harness.source_lock import source_lock
from harness.workspace_cache import WorkspaceCache
from tools.decomp_progress import atomic_json


def reserve(root, run_id, unit, function=None):
    """Atomically reserve one function, or snapshot all blocked functions in a unit."""
    q = Queue(default_db(root))
    try:
        q.connection.execute('BEGIN IMMEDIATE')
        rows = q.connection.execute("""SELECT function FROM tasks WHERE unit=?
            AND (status='blocked' OR (status='ready' AND (? IS NOT NULL OR EXISTS (
                SELECT 1 FROM task_blockers t JOIN blockers b ON b.key=t.blocker_key
                WHERE t.unit=tasks.unit AND t.function=tasks.function AND b.status='open'))))
            AND compiler IN ('prodg', 'mwcc') AND focused_run_id IS NULL
            AND (? IS NULL OR function=?) ORDER BY size, function""",
            (unit, function, function, function)).fetchall()
        if not rows:
            raise ValueError('Choose blocked supported C functions without an active dedicated attempt')
        for row in rows:
            q.connection.execute("""UPDATE tasks SET focused_run_id=?, status='claimed',
                owner=NULL, updated_at=? WHERE unit=? AND function=?""",
                (run_id, utc_now(), unit, row['function']))
        q.connection.commit()
        return [row['function'] for row in rows]
    except BaseException:
        q.connection.rollback()
        raise
    finally:
        q.close()


def publish(root, run_id, row, *, final=False):
    # No file operations or experiment scans while holding this write transaction.
    fields = ('attempts', 'worktree_path', 'artifact_path', 'result_path', 'review_status',
              'review_path', 'review_attempts', 'last_failure', 'failure_kind',
              'next_experiment', 'checkpoint_path', 'best_mismatched_bytes', 'stagnant_attempts')
    q = Queue(default_db(root))
    try:
        with q.connection:
            q.connection.execute('UPDATE tasks SET '+','.join(f'{k}=?' for k in fields)+
                ',status=?,owner=?,focused_run_id=?,updated_at=? WHERE unit=? AND function=? AND focused_run_id=?',
                (*[row[k] for k in fields], row['status'] if final else 'claimed',
                 None if final else row['owner'], None if final else run_id, utc_now(),
                 row['unit'], row['function'], run_id))
    finally:
        q.close()


def recover(root, run_id, unit, function=None):
    """Release an interrupted run, preserving its latest private ledger evidence."""
    if function is None:
        canonical = Queue(default_db(root))
        try:
            names = [r['function'] for r in canonical.connection.execute(
                'SELECT function FROM tasks WHERE unit=? AND focused_run_id=?', (unit, run_id))]
        finally:
            canonical.close()
        for name in names:
            recover(root, run_id, unit, name)
        return
    path = root / 'build/GVJE08/harness/dashboard/runs' / run_id / 'queue.sqlite3'
    if path.exists():
        q = Queue(path)
        try:
            row = q.connection.execute('SELECT * FROM tasks WHERE unit=? AND function=?', (unit,function)).fetchone()
            if row is not None:
                if row['status'] == 'claimed' and row['owner']:
                    q.recover_owner(row['owner'], reason='Interrupted dedicated attempt; preserved work', root=root)
                    row = q.get(unit,function)
                row = dict(row)
                if row['status'] in ('ready', 'claimed'):
                    row['status'] = 'blocked'
                publish(root, run_id, row, final=True)
                return
        finally:
            q.close()
    q = Queue(default_db(root))
    try:
        with q.connection:
            q.connection.execute("UPDATE tasks SET status='blocked', focused_run_id=NULL, owner=NULL "
                'WHERE unit=? AND function=? AND focused_run_id=?', (unit, function, run_id))
    finally:
        q.close()


def execute(root, record):
    if record['options'].get('functions'):
        from harness.focused_group import execute_group
        return execute_group(root, record)
    run_id, options = record['id'], record['options']
    unit, function = options['unit'], options['function']
    directory = root / 'build/GVJE08/harness/dashboard/runs' / run_id
    stop = directory / 'stop'
    private = Queue(directory / 'queue.sqlite3')
    canonical = Queue(default_db(root))
    try:
        seed = dict(canonical.get(unit, function))
        if seed['focused_run_id'] != run_id:
            raise ValueError('Dedicated function reservation was lost')
        seed.update(status='ready', focused_run_id=None, owner=None)
        with private.connection:
            private.connection.execute('INSERT INTO tasks ('+','.join(seed)+') VALUES ('+
                                       ','.join('?' for _ in seed)+')', tuple(seed.values()))
    except BaseException:
        private.close()
        recover(root,run_id,unit,function)
        raise
    finally:
        canonical.close()
    owner = default_owner()
    (directory/'focused.pid').write_text(str(os.getpid()))
    seed['owner'] = owner
    publish(root, run_id, seed)
    count = 0
    summary = dict(dispatched=0, integrated_this_run=0, final_check='blocked', failure=None)
    workspace_cache=WorkspaceCache(root)

    def stage(name):
        atomic_json(directory/'pipeline.json', {'stage':name, 'attempt':count,
                    'attempt_limit':options['max_attempts'], 'updated_at':utc_now()})
        print(f'Dedicated attempt: {unit}/{function} · {name} · {count}/{options["max_attempts"]}', flush=True)

    try:
        for count in range(1, options['max_attempts']+1):
            if stop.exists():
                summary.update(stopped=True, final_check='stopped')
                break
            row = private.get(unit, function)
            if row['status'] == 'submitted':
                private.retry_submitted(unit, function, reason='Continue after focused review feedback')
            elif row['status'] == 'blocked':
                private.release(unit, function, reason='Dedicated follow-up using preserved experiments')
            args = argparse.Namespace(unit=unit, function=function, compiler=row['compiler'], owner=owner,
                codex='codex', model=None, sandbox='danger-full-access', approval='never',
                agent_timeout_seconds=options['agent_timeout_seconds'], stop_file=stop,
                _source_lock=source_lock(root), _retain_workspace=True, _agent_role='decomp_focus',
                _workspace_cache=workspace_cache, _check_storage=True,
                _allow_blocked_dependencies=True)
            stage('matching')
            code = run_worker(args, root, private)
            summary['dispatched'] += int(hasattr(args, '_worker_row'))
            row = private.get(unit, function)
            publish(root, run_id, row)
            if code == 2:
                raise RuntimeError(row['last_failure'] or 'Dedicated worker infrastructure failure')
            if row['status'] != 'submitted':
                continue
            stage('reviewing')
            review_args = argparse.Namespace(unit=unit, function=function, codex='codex', model=None,
                sandbox='read-only', approval='never', agent_timeout_seconds=600,
                workspace=Path(row['worktree_path']), _source_lock=source_lock(root))
            review_code = run_review(review_args, root, private)
            if review_code == 3:
                review_code = run_review(review_args, root, private)
            publish(root, run_id, private.get(unit, function))
            if review_code == 2:
                raise RuntimeError('Review could not complete; matched patch is preserved')
            if review_code != 0:
                from harness.decompctl import remove_worker_workspace
                remove_worker_workspace(root, Path(row['worktree_path']))
                continue
            stage('waiting for integration')
            # Matching runs beside a batch; canonical integration waits until the
            # existing coordinator releases the project. No model is running here.
            while not stop.exists():
                try:
                    with coordinator_lock(root), source_lock(root):
                        stage('integrating')
                        src = root / 'src' / (unit+'.c')
                        manifest = root / 'config/GVJE08/functions.json'
                        before = {p:p.read_bytes() for p in (src, manifest)}
                        try:
                            integrate(argparse.Namespace(unit=unit, function=function, artifact=None,
                                byte_check=True, require_review=True, dry_run=False), root, private)
                            subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                        except BaseException:
                            for p, content in before.items():
                                p.write_bytes(content)
                            private.update_result(unit=unit,function=function,status='blocked',
                                                  failure='Focused integration failed; canonical source restored')
                            # Rebuild the restored baseline, so generated DOL output
                            # agrees with the restored source as well.
                            subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                            raise
                        summary.update(integrated_this_run=1, final_check='passed')
                    break
                except RuntimeError as error:
                    if 'another coordinator owns' not in str(error):
                        raise
                    time.sleep(1)
            if stop.exists() and summary['final_check'] != 'passed':
                summary.update(stopped=True, final_check='pending integration')
            break
        return 0
    except Exception as error:
        summary.update(final_check='failed', failure={'task':unit+'/'+function,
            'stage':'Dedicated attempt', 'message':str(error), 'diagnostic':str(error)})
        print(f'Dedicated attempt failed: {error}', flush=True)
        return 1
    finally:
        row = dict(private.get(unit, function))
        if row['status'] in ('ready','claimed') or (row['status']=='submitted' and row['review_status']=='rejected'):
            row['status']='blocked'
        publish(root,run_id,row,final=True)
        if row['status']=='integrated' and row['worktree_path'] and Path(row['worktree_path']).exists():
            from harness.decompctl import remove_worker_workspace
            remove_worker_workspace(root,Path(row['worktree_path']))
        private.close()
        workspace_cache.close()
        stage('finished')
        print(json.dumps(summary,indent=2),flush=True)

if __name__ == '__main__':
    from harness.decompctl import in_build_vm
    from harness.experiments import read_json
    parser=argparse.ArgumentParser()
    parser.add_argument('--root',type=Path,required=True)
    parser.add_argument('--run-id',required=True)
    args=parser.parse_args()
    if not in_build_vm():
        parser.error('Dedicated attempts run inside the build VM')
    record=read_json(args.root/'build/GVJE08/harness/dashboard/runs'/args.run_id/'run.json')
    raise SystemExit(execute(args.root,record))
