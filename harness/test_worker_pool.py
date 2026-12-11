"""Machine admission contracts, exercised without agents or compiler processes."""
import tempfile
import unittest
from pathlib import Path

from harness.runner_broker import Store, describe
from harness.worker_pool import capacity
from tools.decomp_progress import atomic_json


class WorkerPoolTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.store = Store(self.root)
        self.addCleanup(self.store.close)
        self.archive = self.root / 'input.tar.gz'
        self.archive.write_bytes(b'fixture')

    def limit(self, runner, value):
        with self.store.db:
            self.store.db.execute('INSERT OR REPLACE INTO runner_limits VALUES (?,?)', (runner, value))

    def test_pause_and_raise_machine_limit_without_changing_batch_or_losing_lease(self):
        for n in range(4):
            self.store.enqueue(f'{n:032x}', 'match', self.archive)
        first = self.store.poll('base', 2, 'match')
        self.limit('base', 0)
        self.assertIsNone(self.store.poll('base', 2, 'match', running=1))
        self.assertEqual(self.store.get(first['id'])['state'], 'leased')
        self.limit('base', 8)
        self.assertIsNotNone(self.store.poll('base', 2, 'match', running=1))
        self.assertEqual(self.store.capacity('base', 2), 8)
        self.assertEqual(describe(self.root)['runners'][0]['effective_capacity'], 8)

    def test_online_machines_scale_independently_of_lima(self):
        self.store.poll('base', 8, 'match')
        self.store.poll('other', 4, 'match')
        atomic_json(self.root / 'build/GVJE08/harness/worker-pool.json', {'local_workers': 0})
        self.assertEqual(capacity(self.root, local_default=2, remote_limit=-1, shared=True), (0, 12))
        self.limit('base', 3)
        self.assertEqual(capacity(self.root, local_default=2, remote_limit=-1, shared=True), (0, 7))
        with self.store.db:
            self.store.db.execute("UPDATE runners SET seen=0 WHERE id='other'")
        self.assertEqual(capacity(self.root, local_default=2, remote_limit=-1, shared=True), (0, 3))
        self.assertEqual(capacity(self.root, local_default=2, remote_limit=0), (2, 0))
        self.assertEqual(capacity(self.root, local_default=2, remote_limit=1), (2, 1))

    def test_busy_machine_does_not_receive_extra_lease_when_polling_for_updates(self):
        self.store.enqueue('a'*32, 'match', self.archive)
        self.assertIsNone(self.store.poll('base', 2, 'match', running=2))
        self.assertEqual(self.store.get('a'*32)['state'], 'queued')
        self.assertIsNotNone(self.store.poll('base', 2, 'match', running=1))

    def test_automatic_pool_keeps_one_shared_attempt_budget(self):
        from types import SimpleNamespace
        from unittest.mock import MagicMock, patch
        from harness.pipeline import run_pipeline
        self.store.poll('base', 8, 'match')
        atomic_json(self.root / 'build/GVJE08/harness/worker-pool.json', {'local_workers': 0})
        queue = MagicMock()
        queue.list_rows.return_value = []
        queue.dispatchable_count.return_value = 100
        queue.resume_candidates.return_value = 0
        args = SimpleNamespace(workers=2, shared_workers=True, remote_workers=-1,
            max_tasks=3, unit=None, owner=None, codex='unused', model=None,
            max_attempts=3, agent_timeout_seconds=60, skip_review=False,
            sandbox='unused', approval='never', max_blocker_investigations=0,
            _failure_detail=None)
        def complete(worker_args, root, worker_queue):
            worker_args._worker_row = {'unit':'fixture', 'function':'fixture'}
            return 1
        with patch('harness.decompctl.Queue', return_value=queue), \
             patch('harness.blockers.pending_jobs', return_value=[]), \
             patch('harness.remote_match.run_remote_worker', side_effect=complete) as remote, \
             patch('harness.decompctl.run_worker') as local:
            result = run_pipeline(args, self.root, self.root / 'unused.sqlite3')
        self.assertEqual(result['dispatched'], 3)
        self.assertEqual(remote.call_count, 3)
        local.assert_not_called()
        self.assertIsNone(result['halted_reason'])

    def test_dashboard_persists_limits_and_rejects_invalid_changes(self):
        from harness.dashboard import Dashboard
        self.store.poll('base', 2, 'match')
        app = Dashboard(self.root)
        pool = app.configure_pool({'local_workers': 1, 'runners': {'base': 8}})
        self.assertEqual(pool['local_workers'], 1)
        self.assertEqual(pool['runners'][0]['effective_capacity'], 8)
        for body in [{'local_workers':True}, {'local_workers':2,'runners':{'base':33}},
                     {'local_workers':2,'runners':{'unknown':4}}]:
            with self.assertRaises(ValueError):
                app.configure_pool(body)
        self.assertEqual(describe(self.root)['local_workers'], 1)
        self.assertEqual(self.store.capacity('base', 2), 8)


if __name__ == '__main__':
    unittest.main()
