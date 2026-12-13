"""Coordinator-side matching slot backed by a fenced, durable runner job."""
from __future__ import annotations

import json
from contextlib import ExitStack
import shutil
import time
import uuid
from pathlib import Path

from harness.runner_broker import Store, home
from harness.runner_protocol import pack, snapshot, unpack, sha
from harness.timing import Timings, phase, timed_lock


def run_remote_worker(args, root, queue):
    timings = Timings()
    args._timings = timings
    from harness.decompctl import (
        create_worker_workspace, default_worktree_root, default_artifact_root,
        save_worker_baseline, capture_worker_result, validate_result, validate_review,
        remove_worker_workspace,
    )
    store=Store(root)
    identifier=uuid.uuid4().hex
    directory=home(root)/'jobs'/identifier
    workspace=None
    row=None
    dispatched=False
    preparation=ExitStack()
    try:
        gate=getattr(args, '_remote_prepare_slots', None)
        if gate is not None:
            with phase(timings, 'remote_preparation_wait'):
                preparation.enter_context(gate)
        # The same admission gate covers local agents and remote dispatch.
        with phase(timings, 'remote_admission'):
            args._rate_limit.wait()
        with timed_lock(args._source_lock, timings, 'source_lock'):
            if args._halt_event.is_set() or (args.stop_file and Path(args.stop_file).exists()):
                return 0
            if not getattr(args, '_inventory_ready', False):
                queue.sync(root,args.unit)
            row=queue.claim(unit=args.unit,function=getattr(args, "function", None),owner=args.owner,
                            worktree_root=default_worktree_root(root),compiler='auto')
            args._worker_row=row
            baseline = getattr(args, '_workspace_cache', None)
            if baseline:
                baseline.prepare()
                baseline.refresh([f"src/{row['unit']}.c", 'config/GVJE08/functions.json'])
            else:
                workspace=create_worker_workspace(root,row)
        if baseline:
            with phase(timings, 'checkout'):
                workspace=baseline.create(row)
        # This checkout is private; transport packaging need not block source integration.
        if workspace:
            args._worker_workspace=str(workspace)
            artifact=default_artifact_root(root)/row['unit']/row['function']
            artifact.mkdir(parents=True,exist_ok=True)
            save_worker_baseline(root,row,artifact)
            directory.mkdir(parents=True)
            payload={'id':identifier,'kind':'match','task':dict(row),
                     'timeout':args.agent_timeout_seconds,'model':args.model,
                     'templates':getattr(args, '_templates', False)}
            with phase(timings, 'remote_package'):
                snapshot(workspace,directory/'package',payload)
                shutil.copytree(artifact,directory/'package/history',dirs_exist_ok=True)
        with phase(timings, 'remote_archive'):
            pack(directory/'package',directory/'input.tar.gz')
        # The immutable archive is the transport/recovery copy. Keep job.json
        # for reservation fencing, but discard the expanded source duplicate.
        for name in ('project', 'history'):
            shutil.rmtree(directory/'package'/name, ignore_errors=True)
        (directory/'package/repository.bundle').unlink(missing_ok=True)
        store.enqueue(identifier,'match',directory/'input.tar.gz')
        dispatched=True
        preparation.close()
        print(f"Remote matching {row['unit']}/{row['function']} · job {identifier}",flush=True)
        getattr(args, '_phase_callback', lambda value: None)('matching')
        queued_at=time.monotonic()
        while True:
            store.expire()
            job=store.get(identifier)
            if job['state']=='returned': break
            if job['state'] in {'expired','cancelled'}:
                raise RuntimeError(job['message'] or 'Remote attempt ended without a result')
            store.service_admission(identifier, args._rate_limit)
            if job['state']=='queued' and (time.monotonic()-queued_at>300 or args._halt_event.is_set()
                    or (args.stop_file and Path(args.stop_file).exists())
                    or (args._weekly_budget and args._weekly_budget.stop_requested.is_set())):
                store.cancel(identifier,'Remote admission stopped or no runner accepted work within five minutes')
                # Nothing ran. Restore eligibility without charging a function attempt.
                with queue.connection:
                    queue.connection.execute("UPDATE tasks SET status='ready',owner=NULL,attempts=attempts-1,worktree_path=NULL WHERE unit=? AND function=? AND owner=? AND status='claimed'",
                        (row['unit'],row['function'],row['owner']))
                del args._worker_row
                return 0
            if args._abort_event.is_set():
                store.cancel(identifier,'Coordinator interrupted; runner must preserve its work')
                raise RuntimeError('Remote attempt interrupted')
            time.sleep(1)
        timings.add('remote_wait', time.monotonic()-queued_at)
        current=queue.get(row['unit'],row['function'])
        if current['status']!='claimed' or current['owner']!=row['owner'] or current['attempts']!=row['attempts']:
            raise RuntimeError('Remote result belongs to an obsolete task reservation')
        if sha(directory/'result.tar.gz')!=job['result_sha']:
            raise ValueError('Remote result checksum mismatch')
        unpack(directory/'result.tar.gz',directory/'received')
        received=directory/'received'
        envelope=json.loads((received/'result.json').read_text())
        if envelope['job']!=identifier:
            raise ValueError('Remote result has the wrong job identity')
        if envelope.get('error'):
            diagnostic=(received/'job.log').read_text(errors='replace')[-4000:] if (received/'job.log').exists() else ''
            raise RuntimeError(envelope['error']+('\n'+diagnostic if diagnostic else ''))
        result=validate_result(envelope['result'],unit=row['unit'],function=row['function'])
        for name, seconds in (result.get('timings_seconds') or {}).items():
            if isinstance(seconds, (int, float)) and seconds >= 0:
                timings.add('remote_'+name, seconds)
        source=received/'source.c'
        if source.exists():
            shutil.copyfile(source,workspace/'src'/f"{row['unit']}.c")
        checkpoint=received/'checkpoint'/'scratch'/row['unit']
        if checkpoint.exists():
            for path in checkpoint.rglob('*'):
                relative=path.relative_to(checkpoint)
                if path.is_file() and (relative.parts[0].startswith(row['function']+'.')
                                      or relative.parts[0]==row['function']):
                    target=workspace/'scratch'/row['unit']/relative
                    target.parent.mkdir(parents=True,exist_ok=True)
                    shutil.copy2(path,target)
        events=received/'events.jsonl'
        # Findings use the same validated append helper as local workers.
        journal = received/'journal.jsonl'
        if journal.exists():
            from tools.decomp_journal import add_entry, journal_path
            for line in journal.read_text().splitlines():
                try:
                    add_entry(journal_path(root), json.loads(line))
                except (ValueError, OSError) as error:
                    print(f'Remote journal entry retained for inspection: {error}',flush=True)
        capture_worker_result(root=root,queue=queue,row=row,result=result,
                              result_file=received/'result.json',events_file=events)
        args._worker_captured=True
        review=envelope.get('review')
        if review and queue.get(row['unit'],row['function'])['status']=='submitted':
            review=validate_review(review,unit=row['unit'],function=row['function'])
            review_path=artifact/f"attempt-{row['attempts']}.review.json"
            review_path.write_text(json.dumps(review,indent=2)+'\n')
            if (received/'review.events.jsonl').exists():
                shutil.copyfile(received/'review.events.jsonl',artifact/f"attempt-{row['attempts']}.review.events.jsonl")
            queue.update_review(unit=row['unit'],function=row['function'],
                status='approved' if review['approved'] else 'rejected',review_path=review_path)
        with store.db:
            store.db.execute("UPDATE jobs SET state='accepted' WHERE id=? AND state='returned'",(identifier,))
        if args._rate_limit.snapshot()['terminal']:
            args._failure_detail={'task':f"{row['unit']}/{row['function']}",
                                  'stage':'Remote matching', 'message':args._rate_limit.snapshot()['terminal']}
            return 2
        return 0 if result['status']=='matched' else 1
    except Exception as error:
        if row is not None:
            current=queue.get(row['unit'],row['function'])
            if current['status']=='claimed' and current['owner']==row['owner']:
                if not dispatched:
                    released = queue.release_unstarted(
                        row, reason=f'Remote setup failed before dispatch; no agent ran: {error}')
                    if released and hasattr(args, '_worker_row'):
                        del args._worker_row
                else:
                    failure={'unit':row['unit'],'function':row['function'],'status':'blocked',
                             'byte_check':'NOT_RUN','failure_kind':'infrastructure',
                             'summary':f'Remote worker infrastructure: {error}', 'experiments':[],
                             'next_experiment':'Restore saved runner evidence and retry after connectivity/setup is fixed.'}
                    if workspace and workspace.exists():
                        capture_worker_result(root=root,queue=queue,row=row,result=failure,
                            result_file=directory/'failure.json',events_file=directory/'received/events.jsonl')
                        args._worker_captured=True
                    else:
                        queue.update_result(unit=row['unit'],function=row['function'],status='blocked',failure=failure['summary'])
            args._failure_detail={'task':f"{row['unit']}/{row['function']}",'stage':'Remote matching','message':str(error)}
        if (directory/'input.tar.gz').exists():
            try: store.cancel(identifier,str(error))
            except ValueError: pass
        print(f'Remote worker failed: {error}',flush=True)
        # A disconnected machine must not cancel healthy local matching slots.
        return 1
    finally:
        preparation.close()
        store.close()
        if workspace and workspace.exists() and not getattr(args,'_worker_captured',False):
            with args._source_lock: remove_worker_workspace(root,workspace)
