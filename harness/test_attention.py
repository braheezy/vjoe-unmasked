"""The red marker counts matching effort, preserves retry behavior, and clears on match."""
from pathlib import Path
import tempfile
import unittest

from harness.attention import attention_summary, legacy_attempt_kinds
from harness.dashboard_data import project_snapshot
from harness.decompctl import Queue, default_db
from harness.test_dashboard import DashboardFixture
from tools.decomp_progress import atomic_json


def attempts(dedicated):
    return [dict(attempt=1, attempt_kind='factory', status='blocked', failure_kind='codegen')] + [
        dict(attempt=i+2, attempt_kind='dedicated', status='blocked', failure_kind='codegen')
        for i in range(dedicated)]


def summarize(history, **kwargs):
    return attention_summary(history, unit='game', name='fn', legacy={}, **kwargs)


class AttentionTests(unittest.TestCase):
    def test_threshold_requires_normal_work_then_three_dedicated_attempts(self):
        self.assertFalse(summarize(attempts(2))['needs_deeper_work'])
        self.assertTrue(summarize(attempts(3))['needs_deeper_work'])
        self.assertFalse(summarize(attempts(3)[1:])['needs_deeper_work'])

    def test_usage_failure_does_not_count_as_matching_effort(self):
        history = attempts(3)
        history[-1]['failure_kind'] = 'infrastructure'
        summary = summarize(history)
        self.assertFalse(summary['needs_deeper_work'])
        self.assertEqual(summary['dedicated_attempts'], 2)
        self.assertEqual(summary['dedicated_infrastructure_failures'], 1)

    def test_group_passes_count_and_matched_review_failure_is_not_red(self):
        history = attempts(3)
        for a in history[1:]:
            a.pop('attempt_kind')
            a['shared_session'] = f"run/pass-{a['attempt']}"
        self.assertTrue(summarize(history)['needs_deeper_work'])
        history[-1].update(status='matched', byte_check='MATCH', review={'approved':False})
        self.assertFalse(summarize(history)['needs_deeper_work'])
        self.assertFalse(summarize(attempts(3), registered=True)['needs_deeper_work'])
        self.assertFalse(summarize(attempts(3), best_mismatched_bytes=0)['needs_deeper_work'])

    def test_legacy_origin_uses_actual_dispatches_not_requested_budget(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            runs = root/'build/GVJE08/harness/dashboard/runs'
            for id,kind,numbers in [('normal','factory',[1]),('focused','focused',[2,3,4])]:
                path=runs/id
                atomic_json(path/'run.json', dict(kind=kind,options={'max_attempts':20}))
                (path/'output.log').write_text(''.join(f'Running game/fn in /work/fn-owner-attempt{n}\n' for n in numbers))
            with (runs/'focused/output.log').open('a') as log:
                log.write('Running game/fn in /work/fn-owner-attempt5Running other/fn in /work/other-owner-attempt9\n')
            legacy = legacy_attempt_kinds(root, {('game','fn')})
            self.assertEqual(legacy[('game','fn',5)],'dedicated')
            self.assertNotIn(('game','fn',9),legacy)
            history=attempts(3)
            for a in history:a.pop('attempt_kind')
            result=attention_summary(history,unit='game',name='fn',legacy=legacy)
            self.assertEqual(result['dedicated_attempts'],3)
            self.assertTrue(result['needs_deeper_work'])


class AttentionSnapshotTests(DashboardFixture, unittest.TestCase):
    def test_red_classification_is_separate_from_queue_state_and_survives_requeue(self):
        queue=Queue(default_db(self.root)); self.addCleanup(queue.close)
        with queue.connection:
            queue.connection.execute("UPDATE tasks SET attempts=4 WHERE function='fn_blocked'")
        for a in attempts(3):
            atomic_json(self.root/f"build/GVJE08/harness/artifacts/redhot/movie/fn_blocked/attempt-{a['attempt']}.result.json",a)
        snapshot=project_snapshot(self.root)
        f=next(f for f in snapshot['functions'] if f['name']=='fn_blocked')
        self.assertEqual(f['status'],'blocked')
        self.assertTrue(f['needs_deeper_work'])
        self.assertEqual(snapshot['totals']['needs_deeper_work'],1)
        self.assertEqual(next(u for u in snapshot['units'] if u['name']=='redhot/movie')['needs_deeper_work'],1)
        queue.release('redhot/movie','fn_blocked')
        f=next(f for f in project_snapshot(self.root)['functions'] if f['name']=='fn_blocked')
        self.assertEqual(f['status'],'ready')
        self.assertTrue(f['needs_deeper_work'])
        self.assertTrue(f['dispatchable'])


if __name__ == '__main__':
    unittest.main()
