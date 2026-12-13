from pathlib import Path
import json
import os
import unittest
from unittest.mock import patch, MagicMock

from harness.test_dashboard import DashboardFixture
from harness.dashboard import Conflict
from harness.dashboard_runner import run_directory, build_command
from harness.decompctl import Queue, default_db
from harness.focused import reserve, execute, recover
from tools.decomp_progress import atomic_json

class FocusedTests(DashboardFixture, unittest.TestCase):
    def test_independent_sessions_launch_together_but_cannot_overlap(self):
        q=Queue(default_db(self.root))
        q.update_result(unit='redhot/movie',function='fn_ready',status='blocked',failure='candidate differs')
        q.close()
        with patch('harness.dashboard.subprocess.Popen') as popen, patch('harness.agent_roles.load_role',return_value={'model':'gpt-6-astra'}):
            popen.return_value.pid=os.getpid()
            first=self.app.start(dict(kind='focused',**self.options()))
            second=self.app.start(dict(kind='focused',**{**self.options(),'function':'fn_ready'}))
            self.assertNotEqual(first['id'],second['id'])
            with self.assertRaises(Conflict):self.app.start(dict(kind='focused',**self.options()))
        q=Queue(default_db(self.root))
        self.assertEqual(q.get('redhot/movie','fn_blocked')['focused_run_id'],first['id'])
        self.assertEqual(q.get('redhot/movie','fn_ready')['focused_run_id'],second['id'])
        q.close()

    def options(self):
        return dict(unit='redhot/movie',function='fn_blocked',max_attempts=2,
                    agent_timeout_seconds=3600,model='gpt-6-astra',reasoning_effort='xhigh')

    def record(self):
        record=dict(id='a'*32,kind='focused',options=self.options())
        run_directory(self.root,record['id']).mkdir(parents=True)
        reserve(self.root,record['id'],'redhot/movie','fn_blocked')
        return record

    def test_only_blocked_can_be_reserved_and_duplicates_rejected(self):
        self.record()
        with self.assertRaises(ValueError):reserve(self.root,'b'*32,'redhot/movie','fn_blocked')
        with self.assertRaises(ValueError):reserve(self.root,'b'*32,'redhot/movie','fn_ready')
        q=Queue(default_db(self.root))
        self.assertEqual(q.get('redhot/movie','fn_blocked')['status'],'claimed')
        q.close()

    def test_launch_during_batch_and_pass_fresh_attempt_budget(self):
        directory=run_directory(self.root,'b'*32);directory.mkdir(parents=True)
        atomic_json(directory/'run.json',dict(id='b'*32,kind='factory',status='running',pid=os.getpid(),created_at='2026-10-09T00:00:00+00:00',options={}))
        with patch('harness.dashboard.subprocess.Popen') as popen, patch('harness.agent_roles.load_role',return_value={'model':'gpt-6-astra','model_reasoning_effort':'xhigh'}):
            popen.return_value.pid=os.getpid()
            result=self.app.start(dict(kind='focused',**self.options()))
        self.assertEqual(result['kind'],'focused')
        self.assertEqual(result['options']['max_attempts'],2)
        self.assertIn('harness.focused',build_command(self.root,result))
        with patch('harness.agent_roles.load_role',return_value={'model':'gpt-6-astra'}), self.assertRaises(Conflict):
            self.app.start(dict(kind='focused',**self.options()))

    def fake_blocked(self, args, root, q):
        canonical=Queue(default_db(root))
        self.assertEqual(canonical.get(args.unit,args.function)['status'],'claimed')
        canonical.close()
        self.assertEqual(args._agent_role,'decomp_focus')
        row=q.claim(unit=args.unit,function=args.function,owner=args.owner,
                    worktree_root=root/'workers',compiler='prodg')
        args._worker_row=row
        q.update_result(unit=args.unit,function=args.function,status='blocked',failure='Still differs')
        return 1

    def test_exhaustion_preserves_attempts_and_releases_reservation(self):
        record=self.record()
        with patch('harness.focused.run_worker',side_effect=self.fake_blocked):
            self.assertEqual(execute(self.root,record),0)
        q=Queue(default_db(self.root));row=q.get('redhot/movie','fn_blocked')
        self.assertEqual(row['attempts'],2)
        self.assertEqual(row['status'],'blocked')
        self.assertIsNone(row['focused_run_id'])
        self.assertEqual(q.get('redhot/movie','fn_ready')['status'],'integrated')
        q.close()

    def test_stop_prevents_new_worker_and_releases_reservation(self):
        record=self.record();(run_directory(self.root,record['id'])/'stop').touch()
        with patch('harness.focused.run_worker') as worker:
            self.assertEqual(execute(self.root,record),0)
            worker.assert_not_called()
        q=Queue(default_db(self.root));row=q.get('redhot/movie','fn_blocked')
        self.assertEqual(row['attempts'],0)
        self.assertEqual(row['status'],'blocked');self.assertIsNone(row['focused_run_id']);q.close()

    def test_interrupted_launch_without_private_queue_releases_reservation(self):
        record=self.record();recover(self.root,record['id'],'redhot/movie','fn_blocked')
        q=Queue(default_db(self.root));self.assertEqual(q.get('redhot/movie','fn_blocked')['status'],'blocked');q.close()


    def matched(self,args,root,q):
        self.fake_blocked(args,root,q)
        q.update_result(unit=args.unit,function=args.function,status='submitted',artifact_path=root/'saved.patch')
        return 0

    def approved(self,args,root,q):
        q.update_review(unit=args.unit,function=args.function,status='approved',review_path=root/'review.json')
        return 0

    def test_match_requires_review_and_full_build_before_publishing(self):
        record=self.record()
        def merge(args,root,q):
            self.assertTrue(args.require_review);self.assertTrue(args.byte_check)
            main=Queue(default_db(root));self.assertEqual(main.get(args.unit,args.function)['status'],'claimed');main.close()
            q.update_result(unit=args.unit,function=args.function,status='integrated')
        with patch('harness.focused.run_worker',side_effect=self.matched), patch('harness.focused.run_review',side_effect=self.approved), patch('harness.focused.integrate',side_effect=merge) as integration, patch('harness.focused.subprocess.run') as build:
            self.assertEqual(execute(self.root,record),0)
        integration.assert_called_once();build.assert_called_once()
        self.assertIn('tools/build.py',build.call_args.args[0])
        q=Queue(default_db(self.root));row=q.get('redhot/movie','fn_blocked');self.assertEqual(row['status'],'integrated');self.assertIsNone(row['focused_run_id']);q.close()

    def test_full_build_failure_restores_source_and_keeps_candidate_blocked(self):
        record=self.record();src=self.root/'src/redhot/movie.c';old=src.read_bytes()
        def merge(args,root,q):
            src.write_text('broken source');q.update_result(unit=args.unit,function=args.function,status='integrated')
        with patch('harness.focused.run_worker',side_effect=self.matched), patch('harness.focused.run_review',side_effect=self.approved), patch('harness.focused.integrate',side_effect=merge), patch('harness.focused.subprocess.run',side_effect=[RuntimeError('build mismatch'),None]):
            self.assertEqual(execute(self.root,record),1)
        self.assertEqual(src.read_bytes(),old)
        q=Queue(default_db(self.root));row=q.get('redhot/movie','fn_blocked');self.assertEqual(row['status'],'blocked');self.assertIsNone(row['focused_run_id']);q.close()

    def test_batch_lock_defers_integration_and_stop_retains_approved_patch(self):
        record=self.record()
        def busy(root):
            (run_directory(root,record['id'])/'stop').touch()
            raise RuntimeError('another coordinator owns this repository; wait for it to finish')
        with patch('harness.focused.run_worker',side_effect=self.matched), patch('harness.focused.run_review',side_effect=self.approved), patch('harness.focused.coordinator_lock',side_effect=busy), patch('harness.focused.integrate') as integration:
            self.assertEqual(execute(self.root,record),0)
        integration.assert_not_called()
        q=Queue(default_db(self.root));row=q.get('redhot/movie','fn_blocked');self.assertEqual(row['status'],'submitted');self.assertEqual(row['review_status'],'approved');self.assertIsNone(row['focused_run_id']);q.close()

    def test_recovery_handles_private_ledger_created_before_seed(self):
        record=self.record();q=Queue(run_directory(self.root,record['id'])/'queue.sqlite3');q.close()
        recover(self.root,record['id'],'redhot/movie','fn_blocked')
        q=Queue(default_db(self.root));self.assertEqual(q.get('redhot/movie','fn_blocked')['status'],'blocked');q.close()

    def test_focus_uses_project_model_and_reasoning(self):
        import tomllib
        from harness.agent_roles import role_arguments
        root = Path(__file__).resolve().parents[1]
        role = tomllib.loads((root / '.codex/agents/decomp_focus.toml').read_text())
        args = role_arguments(root, 'decomp_focus')
        self.assertEqual(args[args.index('--model') + 1], role['model'])
        self.assertIn(f'model_reasoning_effort="{role["model_reasoning_effort"]}"', args)
        self.assertIn('agents.enabled=false', args)

    def test_source_lock_is_reentrant_and_serializes_other_processes(self):
        import subprocess, sys
        from harness.source_lock import source_lock
        marker=self.root/'entered'
        code="from pathlib import Path; from harness.source_lock import source_lock; import sys; print('ready',flush=True);\nwith source_lock(Path(sys.argv[1])): Path(sys.argv[2]).touch()"
        with source_lock(self.root):
            with source_lock(self.root):
                child=subprocess.Popen([sys.executable,'-c',code,str(self.root),str(marker)],stdout=subprocess.PIPE,text=True)
                self.assertEqual(child.stdout.readline().strip(),'ready')
                self.assertFalse(marker.exists())
            self.assertFalse(marker.exists())
        self.assertEqual(child.wait(timeout=5),0)
        child.stdout.close()
        self.assertTrue(marker.exists())

    def test_launch_failure_releases_reservation(self):
        with patch('harness.dashboard.subprocess.Popen',side_effect=OSError('launch failed')), patch('harness.agent_roles.load_role',return_value={'model':'gpt-6-astra','model_reasoning_effort':'xhigh'}):
            with self.assertRaises(OSError):self.app.start(dict(kind='focused',**self.options()))
        q=Queue(default_db(self.root));row=q.get('redhot/movie','fn_blocked')
        self.assertEqual(row['status'],'blocked');self.assertIsNone(row['focused_run_id']);q.close()

if __name__=='__main__':unittest.main()
