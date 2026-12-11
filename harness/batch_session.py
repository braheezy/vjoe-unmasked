"""Concurrent matching sessions with private ledgers and serial verified integration."""
from __future__ import annotations
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import threading
import time

from harness.decompctl import (Queue, CoordinatorBusy, coordinator_lock, default_db,
    default_owner, run_worker, run_review, integrate, utc_now, remove_worker_workspace)
from harness.focused import publish
from harness.machine_slots import Slots
from harness.source_lock import source_lock
from harness.rate_limit import RateLimitCooldown
from harness.workspace_cache import WorkspaceCache
from harness.worker_pool import capacity
from tools.decomp_progress import atomic_json

EXPECTED = 'd146bb1d3ee33a3350a5c22117f64b65cd19296d'


def next_ready(canonical, unit, max_attempts):
    return canonical.connection.execute("""SELECT * FROM tasks WHERE status='ready'
            AND focused_run_id IS NULL AND compiler IN ('prodg','mwcc')
            AND attempts < ? AND (? IS NULL OR unit=?)
            AND NOT EXISTS (SELECT 1 FROM task_blockers t JOIN blockers b ON b.key=t.blocker_key
                WHERE t.unit=tasks.unit AND t.function=tasks.function AND b.status='open')
            ORDER BY attempts,size,function LIMIT 1""", (max_attempts,unit,unit)).fetchone()


def has_work(canonical, private, unit, max_attempts):
    if next_ready(canonical, unit, max_attempts) is not None:
        return True
    return private.connection.execute(
        "SELECT 1 FROM tasks WHERE status='ready' AND attempts>0 AND attempts<? LIMIT 1",
        (max_attempts,),
    ).fetchone() is not None


def reserve(root, run_id, private, unit, owner, max_attempts, *, active_tasks=()):
    """Reserve canonical work atomically; the private worker charges the attempt."""
    canonical = Queue(default_db(root))
    try:
        canonical.connection.execute('BEGIN IMMEDIATE')
        # A submitted retry stays ready until its worker thread claims it. Exclude
        # every admitted task, including threads that have not started yet.
        excluded = set(active_tasks)
        retries = private.connection.execute("SELECT * FROM tasks WHERE status='ready' AND attempts>0 "
            "AND attempts < ? ORDER BY attempts,size,function", (max_attempts,)).fetchall()
        retry = next((row for row in retries if (row['unit'], row['function']) not in excluded), None)
        if retry:
            held = canonical.connection.execute('SELECT focused_run_id FROM tasks WHERE unit=? AND function=?',
                (retry['unit'],retry['function'])).fetchone()
            if held and held['focused_run_id']==run_id:
                canonical.connection.execute('UPDATE tasks SET owner=?,updated_at=? WHERE unit=? AND function=?',
                    (owner,utc_now(),retry['unit'],retry['function']))
                canonical.connection.commit()
                return dict(retry)
        row = next_ready(canonical, unit, max_attempts)
        if not row:
            canonical.connection.rollback()
            return None
        seed = dict(row)
        with private.connection:
            private.connection.execute('INSERT OR REPLACE INTO tasks ('+','.join(seed)+') VALUES ('+
                ','.join('?' for _ in seed)+')', tuple(seed.values()))
        canonical.connection.execute("UPDATE tasks SET status='claimed',focused_run_id=?,owner=?,"
            "claimed_at=?,updated_at=? WHERE unit=? AND function=?",
            (run_id,owner,utc_now(),utc_now(),row['unit'],row['function']))
        canonical.connection.commit()
        return seed
    except BaseException:
        canonical.connection.rollback()
        raise
    finally:
        canonical.close()


def should_integrate(approved, active_count, waiting_since, now, worker_limit, *, draining=False):
    """Amortize full DOL checks without leaving a final result waiting forever."""
    return bool(approved) and (draining or approved >= 16 or
        (waiting_since is not None and now - waiting_since >= 600))


def legacy_local(root):
    """Older coordinators don't lease slots: preserve their declared local pool."""
    from harness.dashboard_data import coordinator_busy
    if not coordinator_busy(root):
        return 0
    maximum = 0
    for path in (root/'build/GVJE08/harness/dashboard/runs').glob('*/run.json'):
        try:
            record = json.loads(path.read_text())
            if record['kind']=='factory' and record['status']=='running' and not record['options'].get('shared_workers'):
                maximum = max(maximum, record['options']['workers'])
        except (OSError, ValueError, KeyError):
            continue
    # An untracked external coordinator may occupy all local capacity.
    return maximum or capacity(root,local_default=2,remote_limit=-1,shared=True)[0]


def publish_final(root, run_id, private, row):
    # Carry shared dependencies across private-ledger isolation as well.
    canonical = Queue(default_db(root))
    try:
        links = private.connection.execute('SELECT b.* FROM blockers b JOIN task_blockers t '
            'ON b.key=t.blocker_key WHERE t.unit=? AND t.function=?', (row['unit'],row['function'])).fetchall()
        if links:
            result = dict(failure_kind=row['failure_kind'], next_experiment=row['next_experiment'] or '',
                summary=row['last_failure'] or links[0]['summary'], dependencies=[b['key'] for b in links])
            canonical.record_experiment(canonical.get(row['unit'],row['function']),result,
                Path(row['checkpoint_path']) if row['checkpoint_path'] else None, None)
    finally:
        canonical.close()
    publish(root,run_id,row,final=True)


def recover(root, record):
    path = root/'build/GVJE08/harness/dashboard/runs'/record['id']/'queue.sqlite3'
    if not path.exists():
        return
    private = Queue(path)
    canonical = Queue(default_db(root))
    try:
        for row in canonical.connection.execute('SELECT unit,function FROM tasks WHERE focused_run_id=?', (record['id'],)).fetchall():
            saved = private.get(row['unit'],row['function'])
            if saved['status']=='claimed' and saved['owner']:
                # Fence only this reservation's transport jobs. Other batches
                # may be using the same broker and must remain untouched.
                from harness.runner_broker import Store, home
                store=Store(root)
                try:
                    for job in store.db.execute("SELECT id FROM jobs WHERE state IN ('queued','leased')").fetchall():
                        payload=home(root)/'jobs'/job['id']/'package/job.json'
                        if not payload.exists():continue
                        task=json.loads(payload.read_text()).get('task',{})
                        if all(task.get(k)==saved[k] for k in ('unit','function','owner','attempts')):
                            store.cancel(job['id'],'Owning batch interrupted; preserve runner evidence')
                finally:store.close()
                private.recover_owner(saved['owner'],reason='Concurrent batch interrupted; preserved work',root=root)
                saved = private.get(row['unit'],row['function'])
            publish_final(root,record['id'],private,saved)
    finally:
        canonical.close();private.close()


def resume_submissions(root, run_id, private):
    """Reattach saved reviews released by a previous orderly batch drain."""
    canonical=Queue(default_db(root))
    try:
        with canonical.connection:
            for saved in private.list_rows(unit=None,limit=100000,status='submitted'):
                row=canonical.get(saved['unit'],saved['function'])
                if row['status']=='integrated':
                    private.update_result(unit=saved['unit'],function=saved['function'],status='integrated')
                    continue
                if row['focused_run_id'] not in (None,run_id):
                    raise ValueError('Saved submission is reserved by another session')
                if (row['status']!='submitted' or row['artifact_path']!=saved['artifact_path']
                        or row['attempts']!=saved['attempts']):
                    raise ValueError('Canonical submission changed; preserved review needs inspection')
                canonical.connection.execute('UPDATE tasks SET focused_run_id=? WHERE unit=? AND function=?',
                    (run_id,saved['unit'],saved['function']))
    finally:
        canonical.close()


def execute(root, record):
    run_id, options = record['id'], record['options']
    directory = root/'build/GVJE08/harness/dashboard/runs'/run_id
    (directory/'batch.pid').write_text(str(os.getpid()))
    private_path = directory/'queue.sqlite3'
    private = Queue(private_path)
    slots = Slots(root)
    cache = WorkspaceCache(root)
    stop_file = directory/'stop'
    abort = threading.Event(); halt = threading.Event()
    budget = None
    if options.get('weekly_remaining_min') is not None:
        from harness.weekly_budget import WeeklyBudget
        budget = WeeklyBudget('codex',root,options['weekly_remaining_min'],directory/'weekly-budget.json')
        budget.start()
    cooldown = RateLimitCooldown(abort_event=abort,halt_event=halt,stop_file=stop_file,budget=budget)
    marker = directory/'region-ready.json'
    summary = dict(dispatched=0,integrated_this_run=0,rounds=0,review_failures=0,
        integration_failures=0,final_check='pending',stopped=False,failure=None)
    if record.get('resume_summary'):
        previous=record['resume_summary']
        for key in ('dispatched','integrated_this_run','rounds','review_failures','integration_failures'):
            summary[key]=previous.get(key,0)
        resume_submissions(root,run_id,private)
    active = {}; sequence = 0; owner = default_owner()
    integrations_passed=summary['integrated_this_run']>0
    integration = None; integrating = threading.Event(); integration_waiting_since = None
    phases = {}; phase_lock = threading.Lock()
    integration_progress = {"staged": 0}
    review_slots = threading.Semaphore(2)
    # Keep the coordinator ahead of an eight-slot remote runner. This gates
    # expensive source snapshot/worktree packaging before dispatch; the actual
    # worker ceiling still comes from the live machine pool and global limit.
    remote_prepare_slots = threading.Semaphore(8)

    def stopped():
        return stop_file.exists() or (budget and budget.stop_requested.is_set()) or halt.is_set()

    def stage(message=None):
        local,remote = capacity(root,local_default=2,remote_limit=-1,shared=True)
        rows=private.list_rows(unit=None,limit=100000,status='submitted')
        with phase_lock:
            counts = {name: sum(v == name for v in phases.values()) for name in ('preparing','matching','reviewing')}
            staged = integration_progress['staged']
        approved = sum(row['review_status']=='approved' for row in rows)
        if approved and not integrating.is_set():
            message = f'{approved} reviewed matches awaiting integration'
        label = f'Verifying full game · {staged} staged matches' if staged else 'Integrating verified results'
        atomic_json(directory/'pipeline.json', dict(stage=label if integrating.is_set() else message,staged=staged,matching=counts['matching'],reviewing=counts['reviewing'],preparing=counts['preparing'],
            integrating=int(integrating.is_set()),pending=len(rows),awaiting_integration=approved,
            integration_wait_seconds=round(time.monotonic()-integration_waiting_since) if integration_waiting_since is not None else 0,
            in_flight=len(active),
            dispatched=summary['dispatched'],integrated=summary['integrated_this_run'],
            worker_limit=local+remote,local_worker_limit=local,remote_worker_limit=remote,
            reviewer_limit=2,rate_limit=cooldown.snapshot(),updated_at=utc_now()))

    def work(seed, worker_owner, kind):
        def set_phase(value):
            with phase_lock: phases[worker_owner] = value
        set_phase('preparing')
        q=Queue(private_path)
        args=argparse.Namespace(unit=seed['unit'],function=seed['function'],owner=worker_owner,
            compiler=seed['compiler'],codex='codex',model=None,sandbox='danger-full-access',approval='never',
            agent_timeout_seconds=options['agent_timeout_seconds'],stop_file=stop_file,
            _source_lock=source_lock(root),_retain_workspace=True,_inventory_ready=True,
            _weekly_budget=budget,_rate_limit=cooldown,_halt_event=halt,_abort_event=abort,
            _workspace_cache=cache,_templates=True,_phase_callback=set_phase,_remote_prepare_slots=remote_prepare_slots)
        try:
            if seed.get('_review_only'):
                code=0  # Resume a saved match without another matching attempt.
            elif kind=='remote':
                from harness.remote_match import run_remote_worker
                code=run_remote_worker(args,root,q)
            else:
                set_phase('matching')
                code=run_worker(args,root,q)
            row=q.get(seed['unit'],seed['function'])
            if row['status']=='submitted' and row['review_status']=='unreviewed' and not stopped():
                review_args=argparse.Namespace(unit=row['unit'],function=row['function'],codex='codex',model=None,
                    sandbox='read-only',approval='never',agent_timeout_seconds=options['agent_timeout_seconds'],
                    workspace=Path(row['worktree_path']),_source_lock=source_lock(root),
                    _rate_limit=cooldown,_weekly_budget=budget,_abort_event=abort,_defer_review_cleanup=True)
                set_phase('waiting for review')
                with review_slots:
                    set_phase('reviewing')
                    review_code=run_review(review_args,root,q)
                    if review_code==3 and not stopped():
                        run_review(review_args,root,q)
            return dict(q.get(seed['unit'],seed['function'])),int(hasattr(args,'_worker_row')),code
        finally:
            with phase_lock: phases.pop(worker_owner,None)
            q.close()

    def integrate_group(q, rows):
        from harness.blockers import private_workspace

        nonlocal integrations_passed
        units = {}
        for row in rows:
            units.setdefault(row["unit"], []).append(row["function"])
        paths = [Path("config/GVJE08/functions.json")]
        paths.extend(Path("src") / (unit + ".c") for unit in units)
        integrating.set()
        with tempfile.TemporaryDirectory(dir=root / "build", prefix="verify-") as temporary:
            parent = Path(temporary)
            workspace = parent / "work"
            try:
                private_workspace(root, workspace)
                before = {path: (workspace / path).read_bytes() for path in paths}
                request = parent / "request.json"
                result = parent / "result.json"
                atomic_json(request, dict(queue=str(private_path), units=units,
                            timeout=options.get("integration_timeout_seconds", 300)))
                subprocess.run([sys.executable, "-m", "harness.group_integration",
                                str(request), str(result)], cwd=workspace, check=True)
                outcomes = {(unit, name): error for unit, name, error in json.loads(result.read_text())}
                accepted = [row for row in rows if outcomes[row["unit"], row["function"]] is None]
                with coordinator_lock(root, wait=True), source_lock(root):
                    if any((root / path).read_bytes() != contents for path, contents in before.items()):
                        print("Integration inputs changed during verification; refreshing snapshot", flush=True)
                        return False
                    if accepted:
                        with phase_lock:
                            integration_progress["staged"] = len(accepted)
                        try:
                            for path in paths:
                                contents = (workspace / path).read_bytes()
                                if contents != before[path]:
                                    (root / path).write_bytes(contents)
                            subprocess.run([sys.executable, "tools/build.py", "build"], cwd=root, check=True)
                            if hashlib.sha1((root / "build/GVJE08/main.dol").read_bytes()).hexdigest() != EXPECTED:
                                raise ValueError("Canonical full DOL checksum differs")
                        except BaseException:
                            for path, contents in before.items():
                                (root / path).write_bytes(contents)
                            subprocess.run([sys.executable, "tools/build.py", "build"], cwd=root, check=True)
                            raise
                    for row in rows:
                        unit, name = row["unit"], row["function"]
                        error = outcomes[unit, name]
                        q.update_result(unit=unit, function=name, status="blocked" if error else "integrated",
                                        failure=error)
                        publish_final(root, run_id, q, q.get(unit, name))
                    summary["integration_failures"] += len(rows) - len(accepted)
                    summary["integrated_this_run"] += len(accepted)
                    integrations_passed |= bool(accepted)
                    if accepted:
                        cache.invalidate()
                    marker.unlink(missing_ok=True)
            finally:
                if (workspace / ".git").exists():
                    remove_worker_workspace(root, workspace)
        for row in accepted:
            if row["worktree_path"] and Path(row["worktree_path"]).exists():
                try:
                    remove_worker_workspace(root, Path(row["worktree_path"]))
                except (OSError, RuntimeError) as error:
                    print(f"Verified worktree cleanup deferred: {error}", flush=True)
        return bool(accepted)

    def integrate_ready():
        nonlocal integrations_passed
        q=Queue(private_path)
        rows=[r for r in q.list_rows(unit=None,limit=100000,status='submitted') if r['review_status']=='approved']
        if not rows:
            marker.unlink(missing_ok=True)
            q.close()
            return False
        atomic_json(marker,dict(pid=os.getpid(),reason='Reviewed concurrent batch results ready for serial integration'))
        try:
            if len(rows) > 1:
                return integrate_group(q, rows)
            with coordinator_lock(root),source_lock(root):
                integrating.set()
                paths={root/'config/GVJE08/functions.json',*[root/'src'/f"{r['unit']}.c" for r in rows]}
                before={p:p.read_bytes() for p in paths}
                accepted=[]
                try:
                    for row in rows:
                        try:
                            integrate(argparse.Namespace(unit=row['unit'],function=row['function'],artifact=None,
                                byte_check=True,require_review=True,dry_run=False,
                                command_timeout_seconds=options.get('integration_timeout_seconds',300)),root,q)
                            accepted.append(row)
                        except Exception as error:
                            if not getattr(error,'candidate_rejected_after_restore',False):raise
                            q.update_result(unit=row['unit'],function=row['function'],status='blocked',failure=str(error))
                            summary['integration_failures']+=1
                    if accepted:
                        with phase_lock: integration_progress['staged']=len(accepted)
                        subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                        if hashlib.sha1((root/'build/GVJE08/main.dol').read_bytes()).hexdigest()!=EXPECTED:
                            raise ValueError('Canonical full DOL checksum differs')
                except BaseException:
                    for p,data in before.items():p.write_bytes(data)
                    for row in accepted:
                        q.update_result(unit=row['unit'],function=row['function'],status='submitted')
                        q.update_review(unit=row['unit'],function=row['function'],status='approved',review_path=Path(row['review_path']))
                    # A candidate can fail its isolated byte check before any
                    # source reaches the canonical build. In that case the
                    # source and manifest backups above restore the exact
                    # baseline and the existing DOL is still valid; relinking
                    # every function would only hold both integration locks
                    # while rebuilding an unchanged tree.
                    if accepted:
                        with phase_lock: integration_progress['staged']=len(accepted)
                        subprocess.run([sys.executable,'tools/build.py','build'],cwd=root,check=True)
                    raise
                for row in rows:
                    publish_final(root,run_id,q,q.get(row['unit'],row['function']))
                summary['integrated_this_run']+=len(accepted)
                integrations_passed=integrations_passed or bool(accepted)
                cache.invalidate()
                # Matching retained these checkouts for review. Artifacts and
                # checkpoints are durable; verified integration ends their use.
                for row in accepted:
                    if row['worktree_path'] and Path(row['worktree_path']).exists():
                        try:
                            remove_worker_workspace(root, Path(row['worktree_path']))
                        except (OSError, RuntimeError) as error:
                            print(f"Verified worktree cleanup deferred: {error}", flush=True)
                marker.unlink(missing_ok=True)
                return True
        except CoordinatorBusy:
            return False

        finally:
            with phase_lock: integration_progress['staged']=0
            integrating.clear()
            q.close()

    stage('Admitting work to available machines')
    try:
        with ThreadPoolExecutor(max_workers=256) as pool, ThreadPoolExecutor(max_workers=1) as integration_pool:
            # A graceful stop may finish matching after review admission closed.
            # These saved patches need review, never another matching invocation.
            if record.get('resume_summary'):
                for saved in private.list_rows(unit=None,limit=100000,status='submitted'):
                    if saved['review_status']=='unreviewed':
                        sequence+=1; worker_owner=f'{owner}-saved-review-{sequence}'
                        seed=dict(saved,_review_only=True,_machine_kind='review')
                        active[pool.submit(work,seed,worker_owner,'review')]=(worker_owner,seed)
            while True:
                if integration is not None and integration.done():
                    if integration.result():
                        integration_waiting_since = None
                    integration = None
                for future in list(active):
                    if not future.done():continue
                    reservation,seed=active.pop(future)
                    try:
                        row,charged,code=future.result()
                        summary['dispatched']+=charged
                        publish(root,run_id,row)
                        if row['status']=='blocked' and not stopped():
                            private.resume_candidates(unit=options.get('unit'),max_attempts=options['max_attempts'],max_stagnant=2)
                        current=private.get(row['unit'],row['function'])
                        if current['status'] not in {'submitted','ready'}:
                            publish_final(root,run_id,private,current)
                        elif row['status']=='submitted' and row['review_status']=='rejected':
                            summary['review_failures']+=1
                            if row['attempts'] < options['max_attempts'] and not stopped():
                                review=json.loads(Path(row['review_path']).read_text())
                                reason='; '.join([review.get('summary','Review rejected'), *review.get('issues',[])])
                                private.retry_submitted(row['unit'],row['function'],reason=reason)
                            else:
                                private.quarantine_submitted(row['unit'],row['function'],reason='Review rejected; candidate and history preserved')
                                publish_final(root,run_id,private,private.get(row['unit'],row['function']))
                        if code==2:
                            summary.update(halted_reason='worker infrastructure failure', failure=dict(
                                task=f"{row['unit']}/{row['function']}",stage='Matching',
                                message=row['last_failure'] or 'Worker infrastructure failure'))
                            halt.set()
                    finally:slots.release(reservation)
                submitted=private.list_rows(unit=None,limit=100000,status='submitted')
                approved=sum(r['review_status']=='approved' for r in submitted)
                if approved and integration_waiting_since is None:
                    review_times=[]
                    for saved in submitted:
                        if saved['review_status']=='approved' and saved['review_path']:
                            try:review_times.append(Path(saved['review_path']).stat().st_mtime)
                            except OSError:pass
                    age=max(0,time.time()-min(review_times)) if review_times else 0
                    integration_waiting_since=time.monotonic()-age
                if not approved:
                    integration_waiting_since=None
                worker_limit=sum(capacity(root,local_default=2,remote_limit=-1,shared=True))
                draining=summary['dispatched']>=options['max_tasks']
                if not active and not draining:
                    canonical=Queue(default_db(root))
                    try: draining=not has_work(canonical,private,options.get('unit'),options['max_attempts'])
                    finally: canonical.close()
                if integration is None and not stopped() and should_integrate(
                        approved,len(active),integration_waiting_since,time.monotonic(),worker_limit,draining=draining):
                    integration=integration_pool.submit(integrate_ready)
                    # A busy coordinator must not restart the oldest result's
                    # wait allowance. Reset only after successful integration.
                allowance=options['max_tasks']-summary['dispatched']-len(active)
                from harness.storage_health import storage_health
                storage = storage_health(root/'build')
                if not storage['ok'] and not halt.is_set():
                    halt.set()
                    summary.update(halted_reason='insufficient storage', failure=dict(
                        task='Batch', stage='Storage', message=storage['reason']))
                    print('Factory admission stopped: '+storage['reason']+
                          '; draining active work and preserving results', flush=True)
                admitted=False
                while allowance>0 and not stopped():
                    sequence+=1; worker_owner=f'{owner}-{sequence}'
                    with phase_lock:
                        preparing=sum(phases.get(o,'preparing')=='preparing' and s.get('_machine_kind')=='remote'
                            for o,s in active.values())
                    allowed=('local',) if preparing>=2 else ('local','remote')
                    kind=slots.acquire(worker_owner,legacy_local=legacy_local(root),allowed_kinds=allowed)
                    if not kind:break
                    seed=reserve(root,run_id,private,options.get('unit'),worker_owner,options['max_attempts'],
                        active_tasks=((s['unit'],s['function']) for _,s in active.values()))
                    if seed is None:
                        slots.release(worker_owner)
                        break
                    print(f"Batch {run_id[:8]}: {kind} matching {seed['unit']}/{seed['function']}",flush=True)
                    seed['_machine_kind']=kind
                    active[pool.submit(work,seed,worker_owner,kind)]=(worker_owner,seed)
                    allowance-=1;admitted=True;summary['rounds']+=1
                rows=private.list_rows(unit=None,limit=100000,status='submitted')
                if not active and integration is None and (stopped() or summary['dispatched']>=options['max_tasks'] or not admitted):
                    # No slot may simply mean another batch is using the machines.
                    canonical=Queue(default_db(root))
                    try:remaining=has_work(canonical,private,options.get('unit'),options['max_attempts'])
                    finally:canonical.close()
                    if not rows and (stopped() or remaining==0 or summary['dispatched']>=options['max_tasks']):break
                    if stopped() or (rows and not any(r['review_status']=='approved' for r in rows)):break
                stage('Waiting for serial integration' if rows and not active else
                      None if active else 'Waiting for available machine capacity')
                time.sleep(1)
        summary['stopped']=bool(stop_file.exists() or (budget and budget.stop_requested.is_set()))
        pending=private.list_rows(unit=None,limit=100000,status='submitted')
        summary['final_check']='passed' if integrations_passed and not pending else 'pending integration' if pending else 'no matches'
        return 1 if halt.is_set() else 0
    except BaseException as error:
        halt.set()
        summary.update(final_check='failed',failure=dict(task='Batch',stage='Concurrent execution',message=str(error)))
        import traceback
        traceback.print_exc()
        print(f'Concurrent batch failed: {error}',flush=True)
        return 1
    finally:
        marker.unlink(missing_ok=True)
        for reservation,seed in active.values():
            slots.release(reservation)
        # Publish any preserved rows only after their worker futures have drained.
        recover(root,record)
        slots.close();private.close();cache.close()
        if budget:budget.close()
        summary['weekly_budget']=budget.snapshot() if budget else None
        stage_path=directory/'pipeline.json'
        previous=json.loads(stage_path.read_text()) if stage_path.exists() else {}
        previous.update(matching=0,reviewing=0,integrating=0,staged=0,stage='Finished',
                        dispatched=summary['dispatched'],integrated=summary['integrated_this_run'],updated_at=utc_now())
        atomic_json(stage_path,previous)
        print(json.dumps(summary,indent=2),flush=True)


if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--root',type=Path,required=True);parser.add_argument('--run-id',required=True)
    args=parser.parse_args();os.chdir(args.root)
    record=json.loads((args.root/'build/GVJE08/harness/dashboard/runs'/args.run_id/'run.json').read_text())
    raise SystemExit(execute(args.root,record))
