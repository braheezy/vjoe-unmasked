"""Requeue admission is per function, even while another coordinator is active."""
import unittest
from unittest.mock import patch

from harness.dashboard import Conflict
from harness.decompctl import Queue, default_db
from harness.test_dashboard import DashboardFixture


class RequeueTests(DashboardFixture, unittest.TestCase):
    def test_unrelated_run_does_not_prevent_retry_or_erase_checkpoint(self):
        queue = Queue(default_db(self.root))
        with queue.connection:
            queue.connection.execute("UPDATE tasks SET attempts=4, checkpoint_path='saved-checkpoint' WHERE function='fn_blocked'")
        queue.close()
        with patch.object(self.app, 'active', return_value=True), \
             patch('harness.dashboard.coordinator_lock', side_effect=AssertionError('must not claim coordinator')):
            result = self.app.mutate_queue('release', dict(unit='redhot/movie', function='fn_blocked'))
        self.assertIn('returned to the queue', result['message'])
        queue = Queue(default_db(self.root))
        self.addCleanup(queue.close)
        row = queue.get('redhot/movie', 'fn_blocked')
        self.assertEqual(row['status'], 'ready')
        self.assertEqual(row['attempts'], 4)
        self.assertEqual(row['checkpoint_path'], 'saved-checkpoint')

    def test_reserved_function_cannot_be_released(self):
        queue = Queue(default_db(self.root))
        with queue.connection:
            queue.connection.execute("UPDATE tasks SET focused_run_id='active-dedicated' WHERE function='fn_blocked'")
        queue.close()
        with self.assertRaises(Conflict):
            self.app.mutate_queue('release', dict(unit='redhot/movie', function='fn_blocked'))

    def test_integrated_function_cannot_be_released_even_if_ledger_is_stale(self):
        with self.assertRaises(Conflict):
            self.app.mutate_queue('release', dict(unit='redhot/movie', function='fn_done'))

    def test_unresolved_shared_dependency_still_prevents_retry(self):
        queue = Queue(default_db(self.root))
        row = queue.get('redhot/movie', 'fn_blocked')
        queue.record_experiment(row, {'failure_kind':'types','summary':'Unknown layout',
            'next_experiment':'Recover fields','dependencies':['types/player']}, None, None)
        queue.close()
        with self.assertRaisesRegex(Conflict, 'shared blockers'):
            self.app.mutate_queue('release', dict(unit='redhot/movie', function='fn_blocked'))


if __name__ == '__main__':
    unittest.main()
