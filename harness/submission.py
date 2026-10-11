"""Check and independently review user-supplied C without a matching agent."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time

from harness.blockers import EXPECTED_DOL_SHA1
from harness.decompctl import (Queue, default_db, default_artifact_root,
    default_worktree_root, create_worker_workspace, save_worker_baseline,
    capture_worker_result, run_review, integrate, utc_now, run_agent_process)
from harness.experiments import read_json
from harness.focused import publish, recover
from harness.focused_group import isolate_check_outputs, check_submission
from harness.source_lock import source_lock
from harness.decompctl import coordinator_lock
from tools.decomp_progress import atomic_json


def validate_input(body):
    values = {}
    for key in ('source', 'context'):
        value = body.get(key, '')
        if not isinstance(value, str) or '\0' in value or len(value.encode()) > 200_000:
            raise ValueError(f'{key.title()} must be text of at most 200 KB')
        values[key] = value
    if not values['source'].strip():
        raise ValueError('Paste the matching C function first')
    return values


def reserve(root, run_id, unit, function):
    q = Queue(default_db(root))
    try:
        q.connection.execute('BEGIN IMMEDIATE')
        row = q.get(unit, function)
        if not (root/'asm/nonmatchings'/row['unit']/f"{row['function']}.s").is_file():
            raise ValueError('Choose a function prepared for supported C matching')
        if row['status'] not in {'ready', 'blocked'} or row['focused_run_id'] or row['compiler'] not in {'prodg', 'mwcc'}:
            raise ValueError('This function already has active work or a pending submission; other functions can be submitted independently')
        q.connection.execute("UPDATE tasks SET focused_run_id=?,status='claimed',owner=NULL,updated_at=? WHERE unit=? AND function=?",
                             (run_id, utc_now(), unit, function))
        q.connection.commit()
    except BaseException:
        q.connection.rollback()
        raise
    finally:
        q.close()


def execute(root, record):
    run_id, options = record['id'], record['options']
    unit, function = options['unit'], options['function']
    directory = root/'build/GVJE08/harness/dashboard/runs'/run_id
    stop = directory/'stop'
    (directory/'focused.pid').write_text(str(os.getpid()))
    private = Queue(directory/'queue.sqlite3')
    canonical = Queue(default_db(root))
    summary = dict(human_submissions=1, integrated_this_run=0, final_check='failed', failure=None)
    row = None
    captured = False
    workspace = directory/'check-workspace'
    current_stage = 'Preparing submission'

    def stage(name):
        nonlocal current_stage
        current_stage = name
        atomic_json(directory/'pipeline.json', dict(stage=name,updated_at=utc_now()))
        print(f'{unit}/{function}: {name}', flush=True)

    def command(arguments):
        started = time.monotonic()
        completed = run_agent_process([sys.executable, *arguments], cwd=workspace,
            input='', text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            timeout=300, check=False)
        print(completed.stdout, end='', flush=True)
        if arguments[:2] == ['tools/decomp_function.py', 'try']:
            experiments = workspace/'scratch'/unit/function/'experiments'
            receipts = list(experiments.glob('*/result.json'))
            check = read_json(max(receipts,key=lambda p:p.stat().st_mtime)) if receipts else dict(status='error')
            check.update(elapsed_seconds=round(time.monotonic()-started,2),
                         checked_at=utc_now(),diagnostic=completed.stdout[-4000:])
            atomic_json(directory/'byte-check.json',check)
        if completed.returncode:
            raise ValueError(completed.stdout[-4000:].strip() or 'Compiler check failed')

    def prepare_review_workspace():
        nonlocal workspace
        if workspace == Path(row['worktree_path']):
            return
        with source_lock(root):
            full = create_worker_workspace(root,row)
            isolate_check_outputs(full)
            artifacts = default_artifact_root(root)/unit/function
            artifacts.mkdir(parents=True,exist_ok=True)
            save_worker_baseline(root,row,artifacts)
            atomic_json(directory/'baseline-manifest.json',read_json(root/'config/GVJE08/functions.json'))
        shutil.copytree(workspace/'scratch',full/'scratch',dirs_exist_ok=True)
        workspace = full

    try:
        seed = dict(canonical.get(unit, function))
        if seed['focused_run_id'] != run_id:
            raise ValueError('Submission reservation was lost')
        seed.update(status='ready', focused_run_id=None, owner=None)
        with private.connection:
            private.connection.execute('INSERT INTO tasks ('+','.join(seed)+') VALUES ('+','.join('?' for _ in seed)+')', tuple(seed.values()))
        row = private.claim(unit=unit,function=function,owner=f'human-{run_id}',
            worktree_root=default_worktree_root(root),compiler=seed['compiler'],allow_blocked_dependencies=True)
        # The immediate check needs only installed tools and immutable split
        # inputs. Git checkout creation, source-unit checks and review follow it.
        workspace.mkdir()
        for name in ('tools','harness','config','include','build'):
            (workspace/name).symlink_to(root/name,target_is_directory=True)
        publish(root, run_id, row)
        candidate = workspace/'scratch'/unit/f'{function}.c'
        candidate.parent.mkdir(parents=True, exist_ok=True)
        header = candidate.with_suffix('.h')
        context = (directory/'context.h').read_text()
        source = (directory/'submission.c').read_text()
        # The supplied header has this known local name. Avoid including it twice
        # when pasting the same scratch source shown by the dashboard.
        source = re.sub(rf'^\s*#\s*include\s*"{re.escape(function)}\.h"\s*$', '', source, flags=re.MULTILINE)
        header.write_text(context)
        candidate.write_text(f'#include "{function}.h"\n'+source)
        candidate.with_suffix('.notes.md').write_text(f'User submission {run_id}. Source and context were supplied through the dashboard; no matching agent ran.\n')
        stage('Checking supplied C')
        command(['tools/decomp_function.py', 'try', unit, function])
        if re.search(r'^\s*#\s*define\b', context+'\n'+source, re.MULTILINE):
            # Promotion extracts declarations and a function body, so macros
            # must be expanded first. The second compiler check proves expansion
            # retained the original bytes, regardless of preprocessor choices.
            stage('Expanding supplied macros')
            expanded = run_agent_process(['cpp','-P','-undef','-nostdinc',
                '-I',str(candidate.parent),'-I',str(workspace/'include'),str(candidate)],
                cwd=workspace,input='',text=True,stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,timeout=30,check=False)
            if expanded.returncode:
                raise ValueError('Could not expand header context: '+expanded.stderr[-3000:])
            candidate.write_text(expanded.stdout)
            header.write_text('')
            command(['tools/decomp_function.py', 'try', unit, function])
        stage('Preparing review checkout')
        prepare_review_workspace()
        stage('Checking promoted source')
        command(['tools/decomp_function.py', 'promote', unit, function])
        check_submission(root, row, directory, function_only=True)
        result = dict(unit=unit,function=function,status='matched',byte_check='MATCH',
            summary='User-supplied C passed fresh exact scratch and promoted-function checks.',
            experiments=['Dashboard submission; no matching agent used.'],dependencies=[])
        capture_worker_result(root=root,queue=private,row=row,result=result,
            result_file=directory/'submission.result.json',events_file=directory/'submission.events.jsonl')
        captured = True
        publish(root, run_id, private.get(unit,function))
        if stop.exists():
            summary.update(stopped=True,final_check='pending review')
            return 0
        stage('Reviewing supplied patch')
        args = argparse.Namespace(unit=unit,function=function,codex='codex',model=None,
            sandbox='read-only',approval='never',agent_timeout_seconds=300,
            workspace=workspace,_source_lock=source_lock(root))
        code = run_review(args,root,private)
        if code == 3:
            code = run_review(args,root,private)
        publish(root,run_id,private.get(unit,function))
        if code:
            reviewed = private.get(unit,function)
            review = read_json(Path(reviewed['review_path'])) if reviewed['review_path'] else {}
            raise ValueError(review.get('summary') or reviewed['last_failure'] or 'Review did not approve the supplied source')
        stage('Checking source-unit compatibility')
        check_submission(root,row,directory)
        stage('Waiting for integration')
        while not stop.exists():
            try:
                with coordinator_lock(root), source_lock(root):
                    stage('Integrating verified source')
                    source_path = root/'src'/f'{unit}.c'
                    manifest = root/'config/GVJE08/functions.json'
                    before = {p:p.read_bytes() for p in (source_path,manifest)}
                    try:
                        integrate(argparse.Namespace(unit=unit,function=function,artifact=None,
                            byte_check=True,require_review=True,dry_run=False),root,private)
                        stage('Verifying full game build')
                        subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                        if hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest() != EXPECTED_DOL_SHA1:
                            raise ValueError('Final DOL checksum differs from the original')
                    except BaseException:
                        for path,content in before.items():
                            path.write_bytes(content)
                        private.update_result(unit=unit,function=function,status='blocked',
                            failure='Submission integration failed; source restored and candidate preserved')
                        subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                        raise
                    summary.update(integrated_this_run=1,final_check='passed')
                break
            except RuntimeError as error:
                if 'another coordinator owns' not in str(error):
                    raise
                time.sleep(1)
        if stop.exists() and summary['final_check'] != 'passed':
            summary.update(stopped=True,final_check='pending integration')
        return 0
    except Exception as error:
        summary.update(final_check='failed',failure=dict(task=unit+'/'+function,
            stage=current_stage,message=str(error),diagnostic=str(error)))
        if row is not None and captured:
            private.update_result(unit=unit,function=function,status='blocked',failure=str(error))
        if row is not None and not captured:
            if (workspace/'scratch').exists():
                prepare_review_workspace()
            capture_worker_result(root=root,queue=private,row=row,
                result=dict(unit=unit,function=function,status='blocked',byte_check='NOT_RUN',
                    summary=str(error),experiments=[],failure_kind='codegen',
                    next_experiment='Correct the supplied C/context using the compiler diagnostics, then submit again.'),
                result_file=directory/'submission.result.json',events_file=directory/'submission.events.jsonl')
        print(f'Submission failed: {error}',flush=True)
        return 1
    finally:
        canonical.close()
        if row is not None:
            final = dict(private.get(unit,function))
            if final['status'] in {'ready','claimed'} or (final['status']=='submitted' and final['review_status']=='rejected'):
                final['status'] = 'blocked'
            publish(root,run_id,final,final=True)
        else:
            recover(root,run_id,unit,function)
        private.close()
        print(json.dumps(summary,indent=2),flush=True)


if __name__ == '__main__':
    from harness.decompctl import in_build_vm
    parser = argparse.ArgumentParser()
    parser.add_argument('--root',type=Path,required=True)
    parser.add_argument('--run-id',required=True)
    args = parser.parse_args()
    if not in_build_vm():
        parser.error('Source submissions run inside the build VM')
    record = read_json(args.root/'build/GVJE08/harness/dashboard/runs'/args.run_id/'run.json')
    raise SystemExit(execute(args.root,record))
