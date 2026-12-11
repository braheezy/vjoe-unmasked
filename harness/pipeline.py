"""Keep matching slots busy while reviews and serial integration progress."""
from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import threading
import time

from tools.decomp_progress import atomic_json
from harness.timing import Timings, phase, timed_lock
from harness.workspace_cache import WorkspaceCache


def run_pipeline(args, root: Path, db_path: Path) -> dict:
    # Import lazily: decompctl exposes the existing worker/reviewer/integrator
    # entry points and imports this scheduler only when starting a factory.
    from harness.decompctl import (
        Queue, default_owner, run_worker, run_review, integrate_submissions,
        remove_worker_workspace, utc_now,
    )
    from harness.blockers import enqueue_investigations, pending_jobs, investigate, verify_fix

    from harness.source_lock import source_lock as shared_source_lock
    source_lock = shared_source_lock(root)
    timings = Timings()
    baseline = WorkspaceCache(root)
    args._workspace_cache = baseline
    args._pipeline_timings = timings
    halt_event = threading.Event()
    abort_event = threading.Event()
    wake = threading.Event()
    budget = getattr(args, "_weekly_budget", None)
    stop_file = getattr(args, "stop_file", None)
    from harness.rate_limit import RateLimitCooldown
    rate_limit = RateLimitCooldown(abort_event=abort_event, halt_event=halt_event,
                                   stop_file=stop_file, budget=budget)
    status_path = (Path(stop_file).parent if stop_file else
                   root / "build/GVJE08/harness") / "pipeline.json"
    remote_limit = getattr(args, 'remote_workers', -1)
    shared_workers = getattr(args, 'shared_workers', False)
    from harness.worker_pool import capacity as machine_capacity, MAX_MATCHING
    local_limit, effective_remote = machine_capacity(root, local_default=args.workers,
                                                     remote_limit=remote_limit, shared=shared_workers)
    # The coordinator lock is already held. Fence unfinished transport jobs from
    # a previous coordinator before its recovered tasks can be dispatched again.
    from harness.runner_broker import home, Store
    if (home(root)/'runners.sqlite3').exists():
        remote_store = Store(root)
        try:
            with remote_store.db:
                remote_store.db.execute("UPDATE jobs SET state='cancelled',message='Coordinator restarted; prior reservation revoked' WHERE kind='match' AND state IN ('queued','leased')")
        finally:
            remote_store.close()
    worker_limit = local_limit + effective_remote
    reviewer_limit = max(1, args.workers // 2)
    pending_limit = max(2, worker_limit * 2)
    worker_pool = ThreadPoolExecutor(max_workers=MAX_MATCHING)
    reviewer_pool = ThreadPoolExecutor(max_workers=reviewer_limit)
    integration_pool = ThreadPoolExecutor(max_workers=1)
    specialist_pool = ThreadPoolExecutor(max_workers=1)
    cleanup_pool = ThreadPoolExecutor(max_workers=1)
    cleanups = []
    specialist = None
    specialist_limit = getattr(args, "max_blocker_investigations", 2)
    specialist_args = argparse.Namespace(**vars(args))
    specialist_args._source_lock = source_lock
    specialist_args._halt_event = halt_event
    specialist_args._abort_event = abort_event
    specialist_args._rate_limit = rate_limit
    specialist_args.stop_file = stop_file
    workers, reviews = {}, {}
    integration = None
    retained = set()
    queue = Queue(db_path)
    progress = dict(dispatched=0, integrated_this_run=0, retried_after_review=0,
                    resumed_partial_attempts=0, review_failures=0, integration_failures=0,
                    rounds=0, interrupted=False, stopped=False, stop_reason=None,
                    halted_reason=None)
    progress.update(blocker_investigations=0, blockers_resolved=0, blocker_fixes_rejected=0)
    progress["integration_rejections"] = []
    args._integration_rejections = progress["integration_rejections"]
    progress["review_exhaustions"] = []
    args._review_exhaustions = progress["review_exhaustions"]
    metrics = dict(worker_limit=worker_limit, local_worker_limit=local_limit,
                   remote_worker_limit=effective_remote, reviewer_limit=reviewer_limit,
                   pending_limit=pending_limit, peak_matching=0,
                   worker_seconds=0.0, review_seconds=0.0, integration_seconds=0.0)
    last_status = None
    sequence = 0
    owner = args.owner or default_owner()
    from harness.region_handoff import ready_regions, yield_coordinator
    boundary_size = getattr(args, "region_boundary_size", 16)
    next_boundary = boundary_size
    progress["region_handoffs"] = 0

    def stop_requested():
        if budget is not None and budget.stop_requested.is_set():
            progress.update(stopped=True, stop_reason=budget.snapshot()["stop_reason"])
            return True
        if stop_file and Path(stop_file).exists():
            progress.update(stopped=True, stop_reason="user requested stop")
            return True
        return False

    def halt(reason):
        if progress["halted_reason"] is None:
            progress["halted_reason"] = reason
            print(f"decompctl: halting factory after {reason}; active work will be saved", flush=True)
        halt_event.set()

    def match(worker_args):
        started = time.monotonic()
        worker_queue = Queue(db_path)
        code = 2
        try:
            if getattr(worker_args, '_remote', False):
                from harness.remote_match import run_remote_worker
                code = run_remote_worker(worker_args, root, worker_queue)
            else:
                code = run_worker(worker_args, root, worker_queue)
        except ValueError as error:
            if str(error) == "no ready task matches the requested filters":
                code = 0
            else:
                worker_args._failure_detail = dict(task="Worker", stage="Setup", message=str(error))
                print(f"decompctl: worker setup failed: {error}", flush=True)
        except Exception as error:
            worker_args._failure_detail = dict(task="Worker", stage="Matching", message=str(error))
            print(f"decompctl: worker failed: {error}", flush=True)
        finally:
            worker_queue.close()
            for name, elapsed in getattr(worker_args, "_timings", Timings()).snapshot().items():
                timings.add("worker_" + name, elapsed)
        workspace = getattr(worker_args, "_worker_workspace", None)
        saved = getattr(worker_args, "_worker_captured", False)
        return (int(hasattr(worker_args, "_worker_row")), code,
                time.monotonic() - started, Path(workspace) if saved and workspace else None,
                getattr(worker_args, "_failure_detail", None))

    def review(row):
        if budget is not None and budget.stop_requested.is_set():
            return None, 0.0, None, None
        review_queue = Queue(db_path)
        workspace = Path(row["worktree_path"]) if row["worktree_path"] else None
        review_args = argparse.Namespace(
            unit=row["unit"], function=row["function"], codex=args.codex, model=args.model,
            sandbox="read-only", approval="never", agent_timeout_seconds=args.agent_timeout_seconds,
            workspace=workspace if workspace and workspace.exists() else root,
            _abort_event=abort_event,
            _source_lock=source_lock,
            _weekly_budget=budget,
            _rate_limit=rate_limit,
            _timings=timings,
            _defer_review_cleanup=True,
        )
        started = time.monotonic()
        try:
            code = run_review(review_args, root, review_queue)
        except Exception as error:
            review_args._failure_detail = dict(task=f"{row['unit']}/{row['function']}", stage="Review", message=str(error))
            print(f"decompctl: review failed for {row['unit']}/{row['function']}: {error}", flush=True)
            code = 2
        finally:
            review_queue.close()
        # Fresh workers retain their promoted checkout for a consistent review.
        # Archived submissions from an earlier run use the canonical checkout.
        cleanup_workspace = getattr(review_args, "_review_created_workspace", None) or workspace
        return code, time.monotonic() - started, getattr(review_args, "_failure_detail", None), cleanup_workspace

    def cleanup(workspace):
        with phase(timings, "cleanup"):
            if workspace.exists():
                remove_worker_workspace(root, workspace)

    def record_cleanup(future):
        try:
            future.result()
        except Exception as error:
            args._failure_detail = args._failure_detail or dict(
                task="Workspace cleanup", stage="Cleanup", message=str(error))
            print(f"decompctl: workspace cleanup failed: {error}", flush=True)
            halt("workspace cleanup failure")

    def merge():
        with timed_lock(source_lock, timings, "integration_lock"):
            started = time.monotonic()
            result = integrate_submissions(args, root, db_path)
            if result[2]:
                # Close admission before a worker waiting on this lock can
                # snapshot and claim after a failed canonical integration.
                halt_event.set()
            return result, time.monotonic() - started

    def merge_blocker(job):
        with timed_lock(source_lock, timings, "blocker_lock"):
            started = time.monotonic()
            accepted = verify_fix(specialist_args, root, db_path, job)
            baseline.invalidate()
            if getattr(specialist_args, "_blocker_rollback", False):
                args._blocker_rollback = True
            return {"blocker_resolved": accepted}, time.monotonic() - started

    def submit(pool, function, *parameters):
        future = pool.submit(function, *parameters)
        future.add_done_callback(lambda _: wake.set())
        return future

    def record_worker(future):
        claimed, code, elapsed, workspace, failure = future.result()
        progress["dispatched"] += claimed
        metrics["worker_seconds"] += elapsed
        if workspace:
            retained.add(workspace)
        if code == 2 and not progress["interrupted"] and not stop_requested():
            args._failure_detail = args._failure_detail or failure
            halt(rate_limit.snapshot()["terminal"] or "worker infrastructure failure")

    def record_review(future):
        code, elapsed, failure, workspace = future.result()
        metrics["review_seconds"] += elapsed
        if workspace:
            retained.add(workspace)
        if workspace and code in (0, 1):
            retained.discard(workspace)
            cleanups.append(submit(cleanup_pool, cleanup, workspace))
        if code == 1:
            progress["review_failures"] += 1
        elif code == 3:
            progress["review_failures"] += 1
            print("decompctl: review interrupted; retrying the saved match without a new function attempt", flush=True)
        elif code == 2 and not progress["interrupted"] and not stop_requested():
            args._failure_detail = args._failure_detail or failure
            halt(rate_limit.snapshot()["terminal"] or "review infrastructure failure")

    def record_integration(future):
        result, elapsed = future.result()
        if isinstance(result, dict):
            progress["blockers_resolved"] += int(result["blocker_resolved"])
            progress["blocker_fixes_rejected"] += int(not result["blocker_resolved"])
            metrics["integration_seconds"] += elapsed
            return
        integrated, retried, failures = result
        progress["integrated_this_run"] += integrated
        progress["retried_after_review"] += retried
        progress["integration_failures"] += failures
        metrics["integration_seconds"] += elapsed
        if failures:
            halt("integration failure" if args._failure_detail else "review retry limit")

    def publish(submitted):
        nonlocal last_status
        metrics["peak_matching"] = max(metrics["peak_matching"], len(workers))
        state = dict(matching=len(workers), reviewing=len(reviews), integrating=int(integration is not None),
                     investigating=int(specialist is not None),
                     rate_limit=rate_limit.snapshot(),
                     blocker_investigations=progress["blocker_investigations"],
                     blockers_resolved=progress["blockers_resolved"],
                     integration_rejections=len(progress["integration_rejections"]),
                     pending=submitted, dispatched=progress["dispatched"],
                     integrated=progress["integrated_this_run"], **metrics)
        state["timings_seconds"] = timings.snapshot()
        state["stage"] = None
        if state != last_status:
            atomic_json(status_path, {**state, "updated_at": utc_now()})
            last_status = state

    try:
        while True:
            wake.clear()
            for future in list(cleanups):
                if future.done():
                    record_cleanup(future)
                    cleanups.remove(future)
            # Machine capacity is live; limits constrain new admissions only.
            local_limit, effective_remote = machine_capacity(root, local_default=args.workers,
                remote_limit=remote_limit, shared=shared_workers)
            worker_limit = local_limit + effective_remote
            pending_limit = max(2, worker_limit * 2)
            metrics.update(worker_limit=worker_limit, local_worker_limit=local_limit,
                           remote_worker_limit=effective_remote, pending_limit=pending_limit)
            stop = stop_requested()
            terminal = rate_limit.snapshot()["terminal"]
            if terminal and not halt_event.is_set():
                args._failure_detail = args._failure_detail or dict(
                    task="Factory", stage="Provider", message=terminal)
                halt(terminal)
            if specialist is not None and specialist.done():
                specialist.result()
                specialist = None
            for future in list(workers):
                if not future.done():
                    continue
                record_worker(future)
                del workers[future]
            for future in list(reviews):
                if not future.done():
                    continue
                record_review(future)
                del reviews[future]
            if integration is not None and integration.done():
                record_integration(integration)
                integration = None

            rows = queue.list_rows(unit=args.unit, limit=100000, status="submitted")
            reviews_allowed = not halt_event.is_set() and not (budget and budget.stop_requested.is_set())
            if reviews_allowed and not args.skip_review:
                reviewing = set(reviews.values())
                for row in rows:
                    key = row["unit"], row["function"]
                    if len(reviews) >= reviewer_limit:
                        break
                    if row["review_status"] == "unreviewed" and key not in reviewing:
                        reviews[submit(reviewer_pool, review, row)] = key
            blocker_proposals = pending_jobs(queue, args.unit, states=("awaiting_verification",))
            if not halt_event.is_set() and integration is None and blocker_proposals:
                integration = submit(integration_pool, merge_blocker, blocker_proposals[0])
            elif not halt_event.is_set() and integration is None and any(
                args.skip_review or row["review_status"] in {"approved", "rejected"} for row in rows
            ):
                integration = submit(integration_pool, merge)

            ready = 0
            boundary_due = (boundary_size > 0 and getattr(args, "_coordinator_fd", None) is not None
                            and progress["dispatched"] >= next_boundary and bool(ready_regions(root)))
            if not stop and not halt_event.is_set() and not boundary_due:
                if specialist_limit:
                    enqueue_investigations(queue, args.unit)
                jobs = pending_jobs(queue, args.unit)
                if specialist is None and progress["blocker_investigations"] < specialist_limit and jobs:
                    specialist = submit(specialist_pool, investigate, specialist_args, root, db_path, jobs[0])
                    progress["blocker_investigations"] += 1
                progress["resumed_partial_attempts"] += queue.resume_candidates(
                    unit=args.unit, max_attempts=args.max_attempts,
                    max_stagnant=getattr(args, "max_stagnant_attempts", 2),
                )
                ready = queue.dispatchable_count(args.unit)
                # In-flight workers reserve attempts before they claim. The
                # actual counter advances only for successfully claimed tasks.
                allowance = (args.max_tasks - progress["dispatched"] - len(workers)
                             if args.max_tasks else worker_limit)
                local_active = sum(not getattr(w, '_remote', False) for w in workers.values())
                remote_active = len(workers) - local_active
                # Count reserved/preparing jobs as occupied too; leases may not
                # exist yet while their source snapshots are being packaged.
                remote_free = max(0, effective_remote - remote_active)
                slots = [False] * max(0, local_limit-local_active) + [True] * remote_free
                capacity = min(len(slots), ready, allowance)
                if len(rows) >= pending_limit:
                    capacity = 0
                if capacity > 0:
                    progress["rounds"] += 1
                for remote in slots[:max(0, capacity)]:
                    sequence += 1
                    worker_args = argparse.Namespace(
                        unit=args.unit, function=None, owner=f"{owner}-{sequence}", compiler="auto",
                        codex=args.codex, model=args.model, sandbox=args.sandbox, approval=args.approval,
                        agent_timeout_seconds=args.agent_timeout_seconds, stop_file=stop_file,
                        _weekly_budget=budget, _source_lock=source_lock, _halt_event=halt_event,
                        _retain_workspace=True,
                        _abort_event=abort_event,
                        _rate_limit=rate_limit,
                        _remote=remote,
                        _inventory_ready=True,
                        _workspace_cache=baseline,
                        _templates=not getattr(args, "no_templates", False),
                    )
                    workers[submit(worker_pool, match, worker_args)] = worker_args
            publish(len(rows))
            if not workers and not reviews and integration is None and specialist is None:
                if boundary_due and not rows and not stop and not halt_event.is_set():
                    from harness.decompctl import integration_command
                    import sys
                    # Freeze a fully verified DOL before relinquishing ownership
                    # of shared split inputs. No saved worker uses them now.
                    atomic_json(status_path, {**last_status, "stage": "Verifying before region preparation",
                                              "updated_at": utc_now()})
                    with source_lock, phase(timings, "boundary_verification"):
                        integration_command([sys.executable, "tools/build.py", "build"],
                                            cwd=root, stage="Verify region boundary")
                        import hashlib
                        from harness.blockers import EXPECTED_DOL_SHA1
                        if hashlib.sha1((root / "build/GVJE08/main.dol").read_bytes()).hexdigest() != EXPECTED_DOL_SHA1:
                            raise ValueError("Region boundary DOL checksum differs from the original")
                    print("decompctl: yielding idle coordinator to reviewed region preparation", flush=True)
                    atomic_json(status_path, {**last_status, "stage": "Waiting for region preparation",
                                              "updated_at": utc_now()})
                    with phase(timings, "region_wait"):
                        yield_coordinator(root, args._coordinator_fd, stop_requested)
                    with source_lock, phase(timings, "inventory"):
                        queue.sync(root, args.unit)
                        baseline.invalidate()
                    progress["region_handoffs"] += 1
                    next_boundary = progress["dispatched"] + boundary_size
                    last_status = None
                    continue
                # A budget pause or infrastructure failure retains unreviewed
                # submissions. Manual stop and attempt exhaustion drain reviews.
                if (stop or halt_event.is_set() or ready == 0
                        or (args.max_tasks and progress["dispatched"] >= args.max_tasks)):
                    break
            wake.wait(timeout=1)
    except KeyboardInterrupt:
        progress["interrupted"] = True
        halt_event.set()
        abort_event.set()
    except Exception as error:
        args._failure_detail = {"task": "Factory", "stage": "Pipeline",
                               "message": str(error), "diagnostic": str(error)}
        halt("pipeline infrastructure failure")
    finally:
        # Assigned agents finish and save results. No new claim/review is admitted
        # after a stop; never discard a candidate merely because a quota was hit.
        worker_pool.shutdown(wait=True)
        reviewer_pool.shutdown(wait=True)
        specialist_pool.shutdown(wait=True)
        integration_pool.shutdown(wait=True)
        if specialist is not None and not specialist.cancelled():
            try:
                specialist.result()
            except Exception as error:
                print(f"decompctl: specialist cleanup failed: {error}", flush=True)
                halt("specialist cleanup failure")
        # An interruption can leave completions unconsumed by the main loop.
        for future in workers:
            if not future.cancelled():
                try:
                    record_worker(future)
                except Exception as error:
                    print(f"decompctl: worker cleanup failed: {error}", flush=True)
        for future in reviews:
            if not future.cancelled():
                try:
                    record_review(future)
                except Exception as error:
                    print(f"decompctl: review cleanup failed: {error}", flush=True)
        if integration is not None and not integration.cancelled():
            try:
                record_integration(integration)
            except Exception as error:
                print(f"decompctl: integration cleanup failed: {error}", flush=True)
        cleanup_pool.shutdown(wait=True)
        for future in cleanups:
            record_cleanup(future)
        for workspace in retained:
            if workspace.exists():
                try:
                    remove_worker_workspace(root, workspace)
                except Exception as error:
                    print(f"decompctl: retained workspace cleanup failed: {error}", flush=True)
                    halt("workspace cleanup failure")
        stop_requested()
        pending = len(queue.list_rows(unit=args.unit, limit=100000, status="submitted"))
        queue.close()
        baseline.close()
    progress["pipeline"] = {**metrics, "rate_limit": rate_limit.snapshot(),
                            "timings_seconds": timings.snapshot(),
                            "worker_seconds": round(metrics["worker_seconds"], 2),
                            "review_seconds": round(metrics["review_seconds"], 2),
                            "integration_seconds": round(metrics["integration_seconds"], 2)}
    atomic_json(status_path, {**metrics, "matching": 0, "reviewing": 0,
                             "timings_seconds": timings.snapshot(),
                             "rate_limit": rate_limit.snapshot(),
                             "investigating": 0,
                             "blocker_investigations": progress["blocker_investigations"],
                             "blockers_resolved": progress["blockers_resolved"],
                             "integrating": 0, "pending": pending,
                             "dispatched": progress["dispatched"],
                             "integrated": progress["integrated_this_run"],
                             "integration_rejections": len(progress["integration_rejections"]),
                             "updated_at": utc_now()})
    return progress
