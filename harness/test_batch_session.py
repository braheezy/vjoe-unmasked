"""Concurrent matching must not wait behind an unrelated coordinator."""
import argparse
import contextlib
import io
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from harness.decompctl import Queue, coordinator_lock, default_db, utc_now
from harness.batch_session import reserve, execute, should_integrate
from harness.machine_slots import Slots
from harness.runner_broker import Store
from tools.decomp_progress import atomic_json


class ConcurrentBatchTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)
        config=self.root/'config/GVJE08';config.mkdir(parents=True)
        (config/'splits.txt').write_text('Sections:\n\t.text type:code\nredhot/movie:\n\t.text start:0x80000000 end:0x80000010\n')
        (config/'symbols.txt').write_text(''.join(f'fn_{i} = .text:0x{0x80000000+4*i:08X}; // type:function size:0x4\n' for i in range(4)))
        (config/'functions.json').write_text('{}')
        asm=self.root/'asm/nonmatchings/redhot/movie';asm.mkdir(parents=True)
        for i in range(4):(asm/f'fn_{i}.s').write_text('blr\n')
        q=Queue(default_db(self.root));q.sync(self.root);q.close()
        store=Store(self.root);store.poll('base',2,'match');store.close()
        atomic_json(self.root/'build/GVJE08/harness/worker-pool.json',{'local_workers':1})

    def test_full_verification_waits_for_boundary_in_small_pools(self):
        self.assertFalse(should_integrate(2,0,100,110,2))
        self.assertFalse(should_integrate(1,10,100,280,10))
        self.assertTrue(should_integrate(16,10,100,110,10))
        self.assertTrue(should_integrate(1,0,100,110,10,draining=True))
        self.assertTrue(should_integrate(1,10,100,700,10))
        self.assertFalse(should_integrate(0,0,None,700,10))

    def test_waiting_batch_gets_next_slot_before_older_batch_reclaims_it(self):
        a=Slots(self.root);b=Slots(self.root)
        self.addCleanup(a.close);self.addCleanup(b.close)
        self.assertEqual(a.acquire('a1',allowed_kinds=('local',)),'local')
        self.assertIsNone(b.acquire('b1',allowed_kinds=('local',)))
        a.release('a1')
        self.assertIsNone(a.acquire('a2',allowed_kinds=('local',)))
        self.assertEqual(b.acquire('b1',allowed_kinds=('local',)),'local')
        # Waiting for a local slot must not block available remote capacity.
        self.assertEqual(a.acquire('a-remote',allowed_kinds=('remote',)),'remote')

    def test_resumed_batch_preserves_original_attempt_budget(self):
        run_id='e'*32
        directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id;directory.mkdir(parents=True)
        record=dict(id=run_id,kind='factory',resume_summary={'dispatched':1,'integrated_this_run':0},
            options=dict(unit=None,workers=1,shared_workers=True,max_tasks=2,max_attempts=3,agent_timeout_seconds=60))
        def worker(args,root,q):
            row=q.claim(unit=args.unit,function=args.function,owner=args.owner,
                worktree_root=root/'workers',compiler='auto')
            args._worker_row=row
            q.update_result(unit=row['unit'],function=row['function'],status='blocked',failure='Fixture mismatch')
            return 1
        with patch('harness.batch_session.run_worker',side_effect=worker) as local, \
             patch('harness.remote_match.run_remote_worker',side_effect=worker) as remote, \
             contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(execute(self.root,record),0)
        self.assertEqual(local.call_count+remote.call_count,1)
        self.assertEqual(json.loads((directory/'pipeline.json').read_text())['dispatched'],2)

    def test_resumed_batch_reattaches_saved_review_without_new_attempt(self):
        from harness.batch_session import resume_submissions, recover
        run_id='f'*32
        directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id;directory.mkdir(parents=True)
        private=Queue(directory/'queue.sqlite3');self.addCleanup(private.close)
        seed=reserve(self.root,run_id,private,None,'owner',3)
        row=private.claim(unit=seed['unit'],function=seed['function'],owner='owner',
            worktree_root=self.root/'work',compiler='auto')
        private.update_result(unit=row['unit'],function=row['function'],status='submitted',artifact_path=Path('/saved.patch'))
        private.update_review(unit=row['unit'],function=row['function'],status='approved',review_path=Path('/review.json'))
        recover(self.root,{'id':run_id})
        canonical=Queue(default_db(self.root));self.addCleanup(canonical.close)
        self.assertIsNone(canonical.get(row['unit'],row['function'])['focused_run_id'])
        resume_submissions(self.root,run_id,private)
        saved=canonical.get(row['unit'],row['function'])
        self.assertEqual(saved['focused_run_id'],run_id)
        self.assertEqual(saved['attempts'],1)
        self.assertEqual(saved['review_status'],'approved')

    def test_two_batches_reserve_distinct_functions_without_spending_attempts(self):
        a=Queue(self.root/'a.sqlite3');b=Queue(self.root/'b.sqlite3')
        self.addCleanup(a.close);self.addCleanup(b.close)
        first=reserve(self.root,'batch-a',a,None,'owner-a',3)
        second=reserve(self.root,'batch-b',b,None,'owner-b',3)
        self.assertNotEqual(first['function'],second['function'])
        q=Queue(default_db(self.root));self.addCleanup(q.close)
        for seed in [first,second]:
            row=q.get(seed['unit'],seed['function'])
            self.assertEqual(row['status'],'claimed')
            self.assertEqual(row['attempts'],0)
        row=q.claim(unit=None,function=None,owner='legacy',worktree_root=self.root/'workers',compiler='auto')
        self.assertNotIn(row['function'],[first['function'],second['function']])

    def test_global_machine_slots_cannot_be_double_booked_by_batches(self):
        a=Slots(self.root);b=Slots(self.root);self.addCleanup(a.close);self.addCleanup(b.close)
        self.assertEqual(a.acquire('a-local'),'local')
        self.assertEqual(a.acquire('a-remote'),'remote')
        self.assertEqual(b.acquire('b-remote'),'remote')
        self.assertIsNone(b.acquire('b-extra'))
        a.release('a-remote')
        self.assertEqual(b.acquire('b-extra'),'remote')
        with a.db:
            a.db.execute('INSERT INTO slots VALUES (?,?,?,?)',('dead','remote',999999999,'gone'))
        self.assertIsNone(a.acquire('still-full'))
        self.assertIsNone(a.db.execute("SELECT * FROM slots WHERE owner='dead'").fetchone())

    def test_remote_batch_matches_while_legacy_coordinator_is_locked(self):
        run_id='a'*32
        directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id;directory.mkdir(parents=True)
        record=dict(id=run_id,kind='factory',options=dict(unit=None,workers=1,shared_workers=True,
            max_tasks=2,max_attempts=3,agent_timeout_seconds=60))
        remote_names=[]
        def worker(args,root,q):
            row=q.claim(unit=args.unit,function=args.function,owner=args.owner,
                        worktree_root=root/'workers',compiler='auto')
            args._worker_row=row
            remote_names.append(row['function'])
            q.update_result(unit=row['unit'],function=row['function'],status='blocked',failure='Fixture codegen mismatch')
            return 1
        with coordinator_lock(self.root), patch('harness.remote_match.run_remote_worker',side_effect=worker), \
             patch('harness.batch_session.run_worker') as local, contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(execute(self.root,record),0)
        local.assert_not_called()
        self.assertEqual(len(set(remote_names)),2)
        q=Queue(default_db(self.root));self.addCleanup(q.close)
        for name in remote_names:
            row=q.get('redhot/movie',name)
            self.assertEqual(row['attempts'],1)
            self.assertIsNone(row['focused_run_id'])
            self.assertEqual(row['status'],'blocked')
        summary=json.loads((directory/'pipeline.json').read_text())
        self.assertEqual(summary['dispatched'],2)

    def test_dashboard_runner_does_not_queue_automatic_batch_behind_lock(self):
        from harness.dashboard_runner import execute as launch
        run_id='b'*32;directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id
        atomic_json(directory/'run.json',dict(id=run_id,kind='factory',status='queued',created_at=utc_now(),options={'shared_workers':True}))
        def child(command,**kwargs):
            self.assertIn('harness.batch_session',command)
            self.assertEqual(kwargs['pass_fds'],())
            kwargs['stdout'].write(b'{"final_check":"no matches","dispatched":0}\n')
            return argparse.Namespace(returncode=0)
        with coordinator_lock(self.root),patch('harness.dashboard_runner.subprocess.run',side_effect=child):
            self.assertEqual(launch(self.root,run_id),0)
        record=json.loads((directory/'run.json').read_text())
        self.assertTrue(record['concurrent'])
        self.assertEqual(record['status'],'completed')

    def test_failed_full_build_restores_source_and_keeps_saved_submission(self):
        import hashlib
        run_id='c'*32
        directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id;directory.mkdir(parents=True)
        source=self.root/'src/redhot/movie.c';source.parent.mkdir(parents=True);source.write_text('baseline')
        dol=self.root/'build/GVJE08/main.dol'
        review=self.root/'review.json';review.write_text('{}')
        record=dict(id=run_id,kind='factory',options=dict(unit=None,workers=1,shared_workers=True,
            max_tasks=1,max_attempts=3,agent_timeout_seconds=60))
        def worker(args,root,q):
            row=q.claim(unit=args.unit,function=args.function,owner=args.owner,worktree_root=root/'workers',compiler='auto')
            args._worker_row=row
            q.update_result(unit=row['unit'],function=row['function'],status='submitted')
            q.update_review(unit=row['unit'],function=row['function'],status='approved',review_path=review)
            return 0
        def integrate(args,root,q):
            source.write_text('candidate')
            q.update_result(unit=args.unit,function=args.function,status='integrated')
        def build(*args,**kwargs):
            if source.read_text()=='candidate':
                import time
                for _ in range(40):
                    state=json.loads((directory/'pipeline.json').read_text())
                    if state.get('staged')==1:break
                    time.sleep(0.05)
                self.assertEqual(state.get('staged'),1)
                self.assertEqual(state['integrated'],0)
                self.assertIn('Verifying full game',state['stage'])
            dol.write_bytes(b'wrong' if source.read_text()=='candidate' else b'baseline')
        with patch('harness.batch_session.run_worker',side_effect=worker), \
             patch('harness.batch_session.integrate',side_effect=integrate), \
             patch('harness.batch_session.subprocess.run',side_effect=build), \
             patch('harness.batch_session.EXPECTED',hashlib.sha1(b'baseline').hexdigest()), \
             contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(execute(self.root,record),1)
        self.assertEqual(source.read_text(),'baseline')
        self.assertEqual(dol.read_bytes(),b'baseline')
        q=Queue(default_db(self.root));self.addCleanup(q.close)
        row=q.get('redhot/movie','fn_0')
        self.assertEqual(row['status'],'submitted')
        self.assertEqual(row['review_status'],'approved')
        self.assertIsNone(row['focused_run_id'])

    def test_live_batch_child_keeps_reservations_if_supervisor_dies(self):
        import os
        from harness.dashboard import Dashboard
        run_id='d'*32;d=self.root/'build/GVJE08/harness/dashboard/runs'/run_id
        atomic_json(d/'run.json',dict(id=run_id,kind='factory',concurrent=True,status='running',
            created_at=utc_now(),pid=999999999,options={'shared_workers':True}))
        (d/'batch.pid').write_text(str(os.getpid()))
        with patch('harness.batch_session.recover') as recover:
            runs=Dashboard(self.root).runs()
        self.assertEqual(runs[0]['status'],'running')
        recover.assert_not_called()

    def test_retry_keeps_same_canonical_reservation_and_attempt_history(self):
        private=Queue(self.root/'private.sqlite3');self.addCleanup(private.close)
        seed=reserve(self.root,'batch',private,None,'owner-1',3)
        row=private.claim(unit=seed['unit'],function=seed['function'],owner='owner-1',
            worktree_root=self.root/'work',compiler='auto')
        private.update_result(unit=row['unit'],function=row['function'],status='submitted')
        private.retry_submitted(row['unit'],row['function'],reason='Preserved review feedback')
        retry=reserve(self.root,'batch',private,None,'owner-2',3)
        self.assertEqual(retry['function'],seed['function'])
        self.assertEqual(retry['attempts'],1)
        self.assertEqual(retry['last_failure'],'Preserved review feedback')
        # The retry has been admitted, but its worker has not claimed it yet.
        # Another free slot must choose different work instead of the same retry.
        other=reserve(self.root,'batch',private,None,'owner-3',3,
            active_tasks={(retry['unit'],retry['function'])})
        self.assertNotEqual(other['function'],retry['function'])
        claimed=private.claim(unit=retry['unit'],function=retry['function'],owner='owner-2',
            worktree_root=self.root/'work',compiler='auto')
        self.assertEqual(claimed['attempts'],2)
        canonical=Queue(default_db(self.root));self.addCleanup(canonical.close)
        self.assertEqual(canonical.get(seed['unit'],seed['function'])['focused_run_id'],'batch')

    def test_busy_integrator_preserves_oldest_review_wait_time(self):
        import hashlib
        from contextlib import contextmanager
        from harness.decompctl import CoordinatorBusy
        run_id='e'*32
        directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id;directory.mkdir(parents=True)
        source=self.root/'src/redhot/movie.c';source.parent.mkdir(parents=True);source.write_text('baseline')
        dol=self.root/'build/GVJE08/main.dol';dol.write_bytes(b'baseline')
        review=self.root/'review.json';review.write_text('{}')
        record=dict(id=run_id,kind='factory',options=dict(unit=None,workers=1,shared_workers=True,max_tasks=1,max_attempts=3,agent_timeout_seconds=60))
        ages=[];locks=[]
        def worker(args,root,q):
            row=q.claim(unit=args.unit,function=args.function,owner=args.owner,worktree_root=root/'workers',compiler='auto')
            args._worker_row=row
            q.update_result(unit=row['unit'],function=row['function'],status='submitted')
            q.update_review(unit=row['unit'],function=row['function'],status='approved',review_path=review)
            return 0
        @contextmanager
        def gate(root):
            locks.append(1)
            if len(locks)==1:raise CoordinatorBusy('busy')
            yield 1
        def ready(approved,active,since,now,limit,**kwargs):
            if approved:ages.append(since)
            return bool(approved)
        def integrate(args,root,q):q.update_result(unit=args.unit,function=args.function,status='integrated')
        with patch('harness.batch_session.run_worker',side_effect=worker), patch('harness.remote_match.run_remote_worker',side_effect=worker), \
             patch('harness.batch_session.coordinator_lock',side_effect=gate), patch('harness.batch_session.should_integrate',side_effect=ready), \
             patch('harness.batch_session.integrate',side_effect=integrate), patch('harness.batch_session.subprocess.run'), \
             patch('harness.batch_session.EXPECTED',hashlib.sha1(b'baseline').hexdigest()), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(execute(self.root,record),0)
        self.assertGreaterEqual(len(locks),2)
        self.assertGreaterEqual(len(ages),2)
        self.assertEqual(ages[0],ages[1])
        self.assertIsNotNone(ages[0])




    def test_resume_reviews_saved_match_without_another_matching_attempt(self):
        import hashlib
        from harness.focused import publish
        run_id='f'*32
        directory=self.root/'build/GVJE08/harness/dashboard/runs'/run_id;directory.mkdir(parents=True)
        source=self.root/'src/redhot/movie.c';source.parent.mkdir(parents=True);source.write_text('baseline')
        (self.root/'build/GVJE08/main.dol').write_bytes(b'baseline')
        review=self.root/'review.json';review.write_text('{}')
        private=Queue(directory/'queue.sqlite3')
        seed=reserve(self.root,run_id,private,None,'old-worker',3)
        row=private.claim(unit=seed['unit'],function=seed['function'],owner='old-worker',worktree_root=self.root/'workers',compiler='auto')
        private.update_result(unit=row['unit'],function=row['function'],status='submitted')
        publish(self.root,run_id,private.get(row['unit'],row['function']),final=True)
        private.close()
        record=dict(id=run_id,kind='factory',options=dict(unit=None,workers=1,shared_workers=True,max_tasks=1,max_attempts=3,agent_timeout_seconds=60),resume_summary=dict(dispatched=1))
        def reviewed(args,root,q):
            q.update_review(unit=args.unit,function=args.function,status='approved',review_path=review)
            return 0
        def integrated(args,root,q):q.update_result(unit=args.unit,function=args.function,status='integrated')
        with patch('harness.batch_session.run_worker') as matching, patch('harness.remote_match.run_remote_worker') as remote, \
             patch('harness.batch_session.run_review',side_effect=reviewed) as reviewing, \
             patch('harness.batch_session.integrate',side_effect=integrated), patch('harness.batch_session.subprocess.run'), \
             patch('harness.batch_session.EXPECTED',hashlib.sha1(b'baseline').hexdigest()), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(execute(self.root,record),0)
        matching.assert_not_called();remote.assert_not_called();reviewing.assert_called_once()
        state=json.loads((directory/'pipeline.json').read_text())
        self.assertEqual(state['dispatched'],1)
        self.assertEqual(state['integrated'],1)


if __name__=='__main__':unittest.main()
