import json
import sqlite3
import unittest
from pathlib import Path
from harness.test_dashboard import DashboardFixture
from harness.dashboard_data import project_snapshot
from harness.decompctl import Queue, default_db
from harness.retained_assembly import change, load, valid_record


class RetainedAssemblyTests(DashboardFixture, unittest.TestCase):
    def accept(self, q, **kwargs):
        return change(self.root,q,unit='redhot/movie',function='fn_blocked',reason='Fixed-register entry',evidence='research/report.md: caller ABI',**kwargs)

    def test_accept_sync_reopen_preserves_history_and_c_coverage(self):
        q=Queue(default_db(self.root));before=dict(q.get('redhot/movie','fn_blocked'))
        self.accept(q);q.sync(self.root)
        row=q.get('redhot/movie','fn_blocked');self.assertEqual(row['status'],'retained_asm');self.assertEqual(row['attempts'],before['attempts']);self.assertEqual(row['last_failure'],before['last_failure'])
        snap=project_snapshot(self.root);f=next(f for f in snap['functions'] if f['name']=='fn_blocked')
        self.assertEqual(f['status'],'retained_asm');self.assertFalse(f['registered']);self.assertFalse(f['dispatchable']);self.assertFalse(f['needs_deeper_work'])
        self.assertEqual(snap['totals']['registered_bytes'],4);self.assertEqual(snap['totals']['retained_asm_bytes'],20);self.assertEqual(snap['totals']['statuses'].get('blocked',0),0)
        self.assertEqual(snap['totals']['c_target_functions'],4)
        self.assertEqual(snap['totals']['c_completion_percent'],25)
        self.accept(q,reopen=True)
        self.assertEqual(project_snapshot(self.root)['totals']['c_target_functions'],5)
        self.assertEqual(q.get('redhot/movie','fn_blocked')['status'],'ready');self.assertFalse(load(self.root));q.close()

    def test_changed_assembly_invalidates_acceptance(self):
        q=Queue(default_db(self.root));self.accept(q)
        (self.root/'asm/nonmatchings/redhot/movie/fn_blocked.s').write_text('nop\nblr\n')
        self.assertIsNone(valid_record(self.root,'redhot/movie','fn_blocked'))
        q.sync(self.root);self.assertEqual(q.get('redhot/movie','fn_blocked')['status'],'blocked');q.close()

    def test_reject_active_missing_evidence_and_c_replacement(self):
        q=Queue(default_db(self.root))
        with self.assertRaises(ValueError):change(self.root,q,unit='redhot/movie',function='fn_blocked')
        with q.connection:q.connection.execute("UPDATE tasks SET focused_run_id='active' WHERE function='fn_blocked'")
        with self.assertRaises(ValueError):self.accept(q)
        with self.assertRaises(ValueError):change(self.root,q,unit='redhot/movie',function='fn_done',reason='x',evidence='y')
        self.assertFalse(load(self.root));q.close()

    def test_old_schema_migration_preserves_rows_and_indexes(self):
        old=self.root/'old.sqlite3';c=sqlite3.connect(old)
        # Use the complete current schema, then recreate it with the old CHECK.
        q=Queue(self.root/'template.sqlite3');sql=q.connection.execute("SELECT sql FROM sqlite_master WHERE name='tasks'").fetchone()[0];q.close()
        c.execute(sql.replace(", 'retained_asm'",''));c.execute('CREATE INDEX custom_idx ON tasks(attempts)')
        c.execute("INSERT INTO tasks(unit,function,size,kind,compiler,version,status,updated_at,attempts,last_failure) VALUES('u','f',4,'leaf','prodg','3.9.3','blocked','now',7,'saved')");c.commit();c.close()
        q=Queue(old);r=q.get('u','f');self.assertEqual(r['attempts'],7);self.assertEqual(r['last_failure'],'saved')
        with q.connection:q.connection.execute("UPDATE tasks SET status='retained_asm'")
        self.assertIsNotNone(q.connection.execute("SELECT 1 FROM sqlite_master WHERE name='custom_idx'").fetchone());q.close()
        q=Queue(old);self.assertEqual(q.get('u','f')['status'],'retained_asm');q.close()

    def test_retained_cannot_be_claimed_and_registry_recovers_stale_ledger(self):
        q=Queue(default_db(self.root));self.accept(q)
        with self.assertRaisesRegex(ValueError,'no ready task'):
            q.claim(unit='redhot/movie',function='fn_blocked',compiler='auto',owner='test',worktree_root=self.root/'worktrees')
        with q.connection:q.connection.execute("UPDATE tasks SET status='ready' WHERE function='fn_blocked'")
        q.close();q=Queue(default_db(self.root))
        self.assertEqual(q.get('redhot/movie','fn_blocked')['status'],'retained_asm');q.close()

    def test_dashboard_accept_and_reopen_actions(self):
        from harness.dashboard import Dashboard
        app=Dashboard(self.root,remote=False)
        body=dict(unit='redhot/movie',function='fn_blocked',reason='Fixed register contract',evidence='Reviewed assembly ABI')
        self.assertIn('Accepted',app.mutate_queue('retain-assembly',body)['message'])
        self.assertIn('reopened',app.mutate_queue('reopen-assembly',body)['message'])

    def test_runtime_acceptance_reopening_does_not_enable_c_dispatch(self):
        unit='runtime/debug_monitor_support';name='fn_801B26A0'
        p=self.root/'asm/nonmatchings'/unit/(name+'.s');p.parent.mkdir(parents=True);p.write_text('blr\n')
        q=Queue(default_db(self.root))
        with q.connection:q.connection.execute("INSERT INTO tasks(unit,function,size,kind,compiler,version,status,updated_at) VALUES(?,?,4,'leaf','unclassified','','blocked','now')",(unit,name))
        change(self.root,q,unit=unit,function=name,reason='Runtime patch slot',evidence='Established ABI report')
        q.sync(self.root)
        self.assertEqual(q.get(unit,name)['status'],'retained_asm');self.assertEqual(q.get(unit,name)['compiler'],'unclassified')
        change(self.root,q,unit=unit,function=name,reopen=True)
        self.assertEqual(q.get(unit,name)['status'],'blocked');self.assertEqual(q.get(unit,name)['compiler'],'unclassified');q.close()
