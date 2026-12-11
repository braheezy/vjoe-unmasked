import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from harness.factory_health import health_snapshot, summarize


class FactoryHealthTests(unittest.TestCase):
    def test_window_boundaries_retries_and_wall_clock_denominator(self):
        now = 200000
        rows = [dict(at=now-10, outcome='matched', size=400),
                dict(at=now-20, outcome='infrastructure', size=400),
                dict(at=now-30, outcome='unmatched', size=800),
                dict(at=now-3600, outcome='unmatched', size=200),
                dict(at=now+1, outcome='matched', size=100)]
        result = summarize([now-5, now-3600, now+1], rows, now)['windows']['1']
        self.assertEqual(result['integrated'], 1)
        self.assertAlmostEqual(result['per_minute'], 1/60)
        self.assertEqual(result['attempts'], 3)
        self.assertAlmostEqual(result['infrastructure_percent'], 100/3)
        self.assertAlmostEqual(result['unmatched_percent'], 100/3)
        self.assertEqual(result['median_size'], 400)
        self.assertEqual(result['previous_median_size'], 200)
        self.assertEqual(sum(b['integrated'] for b in result['bins']), 1)
        self.assertEqual(sum(b['attempts'] for b in result['bins']), 3)

    def test_no_attempts_has_no_error_percentage(self):
        result = summarize([], [], 200000)['windows']['1']
        self.assertEqual(result['per_minute'], 0)
        self.assertIsNone(result['infrastructure_percent'])
        self.assertIsNone(result['unmatched_percent'])

    def test_snapshot_excludes_pending_and_initial_inventory_and_deduplicates_receipts(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            ledger = {('game/unit','fn'):dict(status='integrated',attempts=1,updated_at='1970-01-03T07:33:10+00:00',size=400),
                      ('game/unit','initial'):dict(status='integrated',attempts=0,updated_at='1970-01-03T07:33:10+00:00'),
                      ('game/unit','pending'):dict(status='submitted',attempts=1,updated_at='1970-01-03T07:33:10+00:00')}
            for name in ('fn','old-copy'):
                file=root/'build/GVJE08/harness/artifacts/game/unit'/name/'attempt-1.result.json'
                file.parent.mkdir(parents=True)
                file.write_text(json.dumps(dict(unit='game/unit',function='fn',status='blocked',
                    failure_kind='infrastructure',recorded_at='1970-01-03T07:33:00+00:00',function_size=400)))
            with patch('harness.factory_health.read_ledger',return_value=(ledger,[],[])), patch('harness.factory_health.time.time',return_value=200000):
                result = health_snapshot(root)
            hour = result['windows']['1']
            self.assertEqual(hour['integrated'],1)
            self.assertEqual(hour['attempts'],1)
            self.assertEqual(hour['infrastructure_percent'],100)
            self.assertEqual(hour['estimated_attempt_times'],0)
            self.assertEqual(result['pending_verification'],1)


if __name__ == '__main__':
    unittest.main()
