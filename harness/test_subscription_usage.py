from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from harness.weekly_budget import subscription_snapshot


class SubscriptionUsageTests(unittest.TestCase):
    def test_cache_avoids_repeated_cli_queries(self):
        with tempfile.TemporaryDirectory() as temp:
            usage = dict(remaining_percent=42, used_percent=58, resets_at=999999,
                         short_window=dict(remaining_percent=80,resets_at=999999,duration_minutes=300))
            with patch('harness.weekly_budget.time.time',return_value=200000), patch(
                    'harness.weekly_budget.read_weekly_usage',return_value=usage) as reader:
                first = subscription_snapshot(Path(temp))
                second = subscription_snapshot(Path(temp))
            self.assertEqual(first,second)
            self.assertEqual(reader.call_count,1)
            self.assertEqual(first['remaining_percent'],42)
            self.assertEqual(first['short_window']['remaining_percent'],80)

    def test_failed_refresh_preserves_last_successful_time_and_value(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            with patch('harness.weekly_budget.time.time',return_value=200000), patch(
                    'harness.weekly_budget.read_weekly_usage',return_value=dict(remaining_percent=42,resets_at=999999)):
                first = subscription_snapshot(root)
            with patch('harness.weekly_budget.time.time',return_value=200061), patch(
                    'harness.weekly_budget.read_weekly_usage',side_effect=RuntimeError('Offline')):
                second = subscription_snapshot(root)
            self.assertEqual(second['remaining_percent'],42)
            self.assertEqual(second['checked_at'],first['checked_at'])
            self.assertEqual(second['error'],'Offline')
            self.assertEqual(second['attempted_at'],200061)

    def test_initial_failure_does_not_invent_a_remaining_percentage(self):
        with tempfile.TemporaryDirectory() as temp:
            with patch('harness.weekly_budget.read_weekly_usage',side_effect=RuntimeError('Login required')):
                value = subscription_snapshot(Path(temp))
            self.assertNotIn('remaining_percent',value)
            self.assertNotIn('checked_at',value)
            self.assertEqual(value['error'],'Login required')


if __name__ == '__main__':
    unittest.main()
