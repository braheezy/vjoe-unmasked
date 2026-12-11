"""Execute one delivered job in an independent, disposable Linux checkout."""
from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import shutil
import signal
import subprocess
import threading

from harness.runner_protocol import provision


def matching(root, package, output, inputs, cache):
    from harness.decompctl import Queue, default_db, run_worker, run_review, default_artifact_root
    from harness.runner_admission import RemoteCooldown
    from harness.source_lock import source_lock
    job=json.loads((package/'job.json').read_text())
    task=job['task']
    provision(root,inputs,cache)
    subprocess.run(['codex','login','status'],check=True)
    subprocess.run(['python3','tools/build.py','versions'],cwd=root,check=True)
    subprocess.run(['ninja','-f','build/build.ninja','split'],cwd=root,check=True)
    # Downloads are copied, not shared mutable compiler configuration/build state.
    with source_lock(cache):
        for name in ('native-tools','tools/compilers'):
            if (root/'build'/name).exists() and not (cache/name).exists():
                shutil.copytree(root/'build'/name,cache/name)
    from harness.runner_protocol import compiler_probe
    compiler_probe(root,task['unit'],task['function'])
    queue=Queue(default_db(root))
    queue.sync(root,task['unit'])
    history=default_artifact_root(root)/task['unit']/task['function']
    shutil.copytree(package/'history',history,dirs_exist_ok=True)
    with queue.connection:
        queue.connection.execute("UPDATE tasks SET status='ready',attempts=?,best_mismatched_bytes=?,stagnant_attempts=? WHERE unit=? AND function=?",
            (task['attempts']-1,task['best_mismatched_bytes'],task['stagnant_attempts'],task['unit'],task['function']))
    abort=threading.Event(); halt=threading.Event()
    cooldown=RemoteCooldown(abort)
    for sig in (signal.SIGTERM,signal.SIGINT):
        signal.signal(sig,lambda *_:abort.set())
    os.environ['FACTORY_JOURNAL_OUTBOX']=str(output/'journal.jsonl')
    args=argparse.Namespace(unit=task['unit'],function=task['function'],owner='remote-'+job['id'],
        compiler='auto',codex='codex',model=job.get('model'),sandbox='danger-full-access',approval='never',
        agent_timeout_seconds=job['timeout'],_retain_workspace=True,_source_lock=source_lock(root),
        _rate_limit=cooldown,_abort_event=abort,_inventory_ready=True,
        _templates=job.get('templates',False))
    try:
        try:
            run_worker(args,root,queue)
        except Exception as error:
            # run_worker archives interruptions in its finally block.
            print(f'Remote matching interrupted: {error}', flush=True)
        row=queue.get(task['unit'],task['function'])
        review=None
        if row['status']=='submitted' and not abort.is_set() and os.environ.get('FACTORY_DEFER_REVIEW')!='1':
            review_args=argparse.Namespace(unit=task['unit'],function=task['function'],codex='codex',
                model=job.get('model'),sandbox='read-only',approval='never',
                agent_timeout_seconds=job['timeout'],workspace=Path(row['worktree_path']),
                _source_lock=source_lock(root),_rate_limit=cooldown,_abort_event=abort)
            try:
                run_review(review_args,root,queue)
            except Exception as error:
                # A paused review must not discard the saved matching result.
                print(f'Remote review deferred: {error}', flush=True)
            row=queue.get(task['unit'],task['function'])
            if row['review_status'] in {'approved','rejected'} and row['review_path']:
                review=json.loads(Path(row['review_path']).read_text())
        result=json.loads(Path(row['result_path']).read_text())
        workspace=Path(row['worktree_path'] or root/'missing-workspace')
        source=workspace/'src'/f"{task['unit']}.c"
        if source.exists(): shutil.copyfile(source,output/'source.c')
        prefix=history/f"attempt-{task['attempts']}"
        checkpoint=prefix.with_name(prefix.name+'.checkpoint')
        if checkpoint.exists(): shutil.copytree(checkpoint,output/'checkpoint')
        events=prefix.with_name(prefix.name+'.events.jsonl')
        if events.exists(): shutil.copyfile(events,output/'events.jsonl')
        review_events=prefix.with_name(prefix.name+'.review.events.jsonl')
        if review_events.exists(): shutil.copyfile(review_events,output/'review.events.jsonl')
        (output/'result.json').write_text(json.dumps({'job':job['id'],'result':result,'review':review},indent=2)+'\n')
    finally:
        queue.close()


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--package',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--inputs',type=Path,required=True)
    parser.add_argument('--cache',type=Path,required=True)
    args=parser.parse_args()
    root=Path.cwd()
    args.output.mkdir(parents=True,exist_ok=True)
    job=json.loads((args.package/'job.json').read_text())
    try:
        if job['kind']=='commit':
            from harness.runner_commits import publish
            publish(root,args.package,args.output,args.inputs,args.cache)
        else:
            matching(root,args.package,args.output,args.inputs,args.cache)
    except Exception as error:
        (args.output/'result.json').write_text(json.dumps({'job':job['id'],'error':str(error)})+'\n')
        raise


if __name__=='__main__': main()
