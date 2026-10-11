"""Provider failures must reach the run UI without interpreting tool output as errors."""
import argparse
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import MagicMock, patch

from harness.dashboard_runner import failure_detail
from harness.pipeline import run_pipeline
from harness.review_recovery import review_diagnostic


class AgentFailureTests(unittest.TestCase):
    def test_historical_worker_and_reviewer_usage_errors(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            artifacts = root / 'build/GVJE08/harness/artifacts/game/fn'
            artifacts.mkdir(parents=True)
            for review in (False, True):
                suffix = 'review' if review else 'result'
                receipt = artifacts / f'attempt-1.{suffix}.json'
                events = artifacts / ('attempt-1.review.events.jsonl' if review else 'attempt-1.events.jsonl')
                events.write_text(json.dumps({'type':'turn.failed', 'error':{'message':'You’ve hit your usage limit.'}}))
                log = json.dumps({'task':'game/fn', 'status':'review_retry_pending' if review else 'blocked',
                                  'review' if review else 'result':str(receipt)}, indent=2)
                detail = failure_detail(log, root)
                self.assertEqual(detail['message'], 'You’ve hit your usage limit.')
                self.assertEqual(detail['stage'], 'Review' if review else 'Matching')

    def test_ignore_quoted_error_and_paths_outside_artifacts(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            events = root/'attempt-1.events.jsonl'
            events.write_text(json.dumps({'type':'item.completed', 'item':{'output':'You hit your usage limit'}}))
            self.assertIsNone(review_diagnostic(events))
            events.write_text(json.dumps({'type':'error','message':'private error'}))
            log = json.dumps({'task':'game/fn', 'status':'blocked', 'result':str(root/'attempt-1.result.json')})
            self.assertIsNone(failure_detail(log, root))

    def test_pipeline_keeps_worker_failure_in_final_summary(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            args = argparse.Namespace(workers=1, owner='test', unit=None, codex='codex', model=None,
                sandbox='danger-full-access', approval='never', agent_timeout_seconds=60,
                max_tasks=1, max_attempts=2, max_blocker_investigations=0, skip_review=False,
                _failure_detail=None)
            queue = MagicMock()
            queue.list_rows.return_value=[]
            queue.dispatchable_count.return_value=1
            queue.resume_candidates.return_value=0
            failure = dict(task='game/fn', stage='Matching', message='You’ve hit your usage limit.')
            def failed_worker(worker_args, *_):
                worker_args._worker_row = {'unit':'game','function':'fn'}
                worker_args._failure_detail = failure
                return 2
            with patch('harness.decompctl.Queue', return_value=queue), \
                 patch('harness.decompctl.run_worker', side_effect=failed_worker), \
                 patch('harness.blockers.pending_jobs', return_value=[]):
                progress = run_pipeline(args, root, root/'queue.sqlite3')
            self.assertEqual(progress['halted_reason'], 'worker infrastructure failure')
            self.assertEqual(args._failure_detail, failure)


from contextlib import redirect_stdout
from io import StringIO
from harness.test_dashboard import DashboardFixture
from harness.focused import reserve
from harness.focused_group import execute_group
from harness.dashboard_runner import final_summary, run_directory
from tools.decomp_progress import atomic_json


class DedicatedFailureTests(DashboardFixture, unittest.TestCase):
    def test_provider_failure_preserves_results_and_stops_further_passes(self):
        run_id = 'a'*32
        record = dict(id=run_id, options=dict(unit='redhot/movie', functions=['fn_blocked'],
                      max_attempts=3, agent_timeout_seconds=60))
        directory = run_directory(self.root, run_id)
        directory.mkdir(parents=True)
        reserve(self.root, run_id, 'redhot/movie', 'fn_blocked')
        failure = dict(task='redhot/movie', stage='Dedicated matching', message='Usage limit reached')
        def failed_pass(root, private, record, number, directory):
            atomic_json(directory/f'pass-{number}.failure.json', failure)
            return 1
        output = StringIO()
        with patch('harness.focused_group.ensure_worker_cli'), \
             patch('harness.focused_group.match_pass', side_effect=failed_pass) as matching, \
             redirect_stdout(output):
            code = execute_group(self.root, record)
        summary = final_summary(output.getvalue())
        self.assertEqual(code, 1)
        self.assertEqual(matching.call_count, 1)
        self.assertEqual(summary['failure'], failure)
        self.assertEqual(summary['passes'], 1)


if __name__ == '__main__':
    unittest.main()
