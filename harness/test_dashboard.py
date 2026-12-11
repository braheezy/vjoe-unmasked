from __future__ import annotations

import sys

import argparse
import contextlib
import http.client
import io
import json
import os
import sqlite3
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import MagicMock, patch

from harness.dashboard import Conflict, Dashboard, make_server
from harness.dashboard_data import project_snapshot, read_ledger, task_detail
from harness.dashboard_runner import build_command, execute, final_summary, run_directory
from harness.decompctl import Queue, default_db, run_factory, utc_now
from tools.decomp_progress import atomic_json


class DashboardFixture:
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        config = self.root / 'config/GVJE08'
        config.mkdir(parents=True)
        (config / 'splits.txt').write_text('Sections:\n\t.text type:code\nredhot/movie:\n\t.text start:0x80000000 end:0x80000020\nunknown/code:\n\t.text start:0x80000020 end:0x80000060\nredhot/snd_seq2:\n\t.text start:0x80000060 end:0x80000080\n')
        (config / 'symbols.txt').write_text('fn_done = .text:0x80000000; // type:function size:0x4\nfn_ready = .text:0x80000004; // type:function size:0x8\nfn_blocked = .text:0x8000000C; // type:function size:0x14\nfn_unknown = .text:0x80000020; // type:function size:0x40\nfn_cpp = .text:0x80000060; // type:function size:0x20\n')
        (config / 'functions.json').write_text(json.dumps({'redhot/movie': {'functions': {'fn_done': {'source':'src/redhot/movie.c','compiler':'prodg','version':'3.9.3'}}}}))
        (config / 'compiler.json').write_text(json.dumps(dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],profiles={},units={})))
        for unit, names in [('redhot/movie', ['fn_done', 'fn_ready', 'fn_blocked']), ('redhot/snd_seq2', ['fn_cpp'])]:
            directory = self.root / 'asm/nonmatchings' / unit
            directory.mkdir(parents=True)
            for name in names:
                (directory / f'{name}.s').write_text('blr\n')
        source = self.root / 'src/redhot/movie.c'
        source.parent.mkdir(parents=True)
        source.write_text('void fn_done(void) {}\n')
        queue = Queue(default_db(self.root))
        queue.sync(self.root)
        # A stale row should not hide a registered C replacement or invent coverage.
        queue.update_result(unit='redhot/movie', function='fn_done', status='blocked', failure='stale integration error')
        queue.update_result(unit='redhot/movie', function='fn_ready', status='integrated')
        queue.update_result(unit='redhot/movie', function='fn_blocked', status='blocked', failure='register scheduling mismatch')
        queue.close()
        self.app = Dashboard(self.root)


class DashboardTests(DashboardFixture, unittest.TestCase):
    def test_coverage_uses_all_code_and_manifest_not_queue_status(self):
        state = project_snapshot(self.root)
        self.assertEqual(state['totals']['code_bytes'], 128)
        self.assertEqual(state['totals']['registered_bytes'], 4)
        self.assertEqual(state['totals']['source_percent'], 3.125)
        self.assertEqual(state['totals']['registered_functions'], 1)
        self.assertEqual(state['totals']['inventory_functions'], 4)
        self.assertEqual(state['totals']['ready'], 2)
        self.assertEqual(next(f for f in state['functions'] if f['name'] == 'fn_cpp')['compiler'], 'prodg')
        self.assertEqual(next(f for f in state['functions'] if f['name'] == 'fn_unknown')['status'], 'unscaffolded')

    def test_viewing_does_not_migrate_legacy_queue(self):
        path = default_db(self.root)
        path.unlink()
        connection = sqlite3.connect(path)
        connection.execute('CREATE TABLE tasks (unit TEXT, function TEXT, status TEXT)')
        connection.execute("INSERT INTO tasks VALUES ('redhot/movie','fn_ready','ready')")
        connection.commit()
        connection.close()
        self.app.snapshot()
        connection = sqlite3.connect(path)
        self.assertEqual([row[1] for row in connection.execute('PRAGMA table_info(tasks)')], ['unit','function','status'])
        connection.close()

    def test_progress_history_records_real_changes_only(self):
        self.app.snapshot(fresh=True)
        self.app.snapshot(fresh=True)
        path = self.app.directory / 'progress.json'
        self.assertEqual(len(json.loads(path.read_text())['points']), 1)
        manifest = self.root / 'config/GVJE08/functions.json'
        value = json.loads(manifest.read_text())
        value['redhot/movie']['functions']['fn_ready'] = value['redhot/movie']['functions']['fn_done']
        manifest.write_text(json.dumps(value))
        state = self.app.snapshot(fresh=True)
        self.assertEqual(len(state['progress_history']), 2)
        self.assertEqual(state['progress_history'][-1]['registered_bytes'], 12)

    def test_task_inspection_rejects_paths_and_returns_registered_function(self):
        with self.assertRaisesRegex(ValueError, 'Unknown function'):
            task_detail(self.root, '../..', 'passwd')
        detail = task_detail(self.root, 'redhot/movie', 'fn_done')
        self.assertEqual(detail['task']['status'], 'integrated')
        self.assertIsNone(detail['task']['last_failure'])
        self.assertIn('void fn_done', detail['source'])

    def test_start_requires_bounded_inputs_and_supported_unit(self):
        for body in ({'max_tasks':0}, {'workers':True}, {'workers':5}, {'kind':'shell'}, {'unit':'missing/unit'}, {'unit':'--skip-review'}, {'agent_timeout_seconds':0}):
            with self.subTest(body=body), self.assertRaises(ValueError):
                self.app.start(body)

    def test_batches_can_queue_and_commands_preserve_checks(self):
        child = MagicMock(pid=os.getpid())
        with patch('harness.dashboard.subprocess.Popen', return_value=child) as spawn:
            record = self.app.start({'unit':'redhot/movie','max_tasks':4})
            queued = self.app.start({})
            self.assertEqual(queued['status'],'queued')
            self.assertEqual(spawn.call_count,2)
        command = build_command(self.root, record)
        self.assertNotIn('--skip-review', command)
        self.assertNotIn('--skip-byte-check', command)
        self.assertNotIn('--skip-final-check', command)
        self.assertIn('--stop-file', command)
        self.assertEqual(command[command.index('--max-tasks') + 1], '4')
        self.assertTrue(spawn.call_args.kwargs['start_new_session'])
        self.assertNotIn('shell', spawn.call_args.kwargs)
        stopped = self.app.stop({'id':record['id']})
        self.assertIn('Cancellation', stopped['message'])
        self.assertTrue((run_directory(self.root, record['id']) / 'stop').exists())

    def test_blocked_release_preserves_other_task_state(self):
        before = read_ledger(self.root)[0]
        self.app.mutate_queue('release', {'unit':'redhot/movie','function':'fn_blocked'})
        after = read_ledger(self.root)[0]
        self.assertEqual(after[('redhot/movie','fn_blocked')]['status'], 'ready')
        self.assertEqual(after[('redhot/movie','fn_done')]['status'], before[('redhot/movie','fn_done')]['status'])
        with self.assertRaises(ValueError):
            self.app.mutate_queue('release', {'unit':'redhot/movie','function':'fn_done'})

    def test_open_dependency_prevents_release(self):
        queue = Queue(default_db(self.root))
        row = queue.get('redhot/movie','fn_blocked')
        queue.record_experiment(row, {'failure_kind':'types','summary':'Unknown layout', 'next_experiment':'Recover fields','dependencies':['types/player']}, None, None)
        queue.close()
        with self.assertRaisesRegex(Conflict, 'Resolve'):
            self.app.mutate_queue('release', {'unit':'redhot/movie','function':'fn_blocked'})
        result = self.app.mutate_queue('resolve', {'key':'types/player','evidence':'Layout verified by three callers.'})
        self.assertEqual(result['released'], 1)

    def test_runner_persists_exit_and_summary(self):
        run_id = 'a' * 32
        directory = run_directory(self.root, run_id)
        atomic_json(directory / 'run.json', {'id':run_id,'kind':'factory','options':{'workers':1,'max_tasks':2,'max_attempts':2,'agent_timeout_seconds':60,'unit':None},'created_at':utc_now(),'status':'starting'})
        def fake_run(command, **kwargs):
            kwargs['stdout'].write(b'worker output\n{"final_check":"passed","stopped":true,"integrated_this_run":1}\n')
            return argparse.Namespace(returncode=0)
        with patch('harness.dashboard_runner.subprocess.run', side_effect=fake_run):
            self.assertEqual(execute(self.root, run_id), 0)
        record = json.loads((directory / 'run.json').read_text())
        self.assertEqual(record['status'], 'stopped')
        self.assertEqual(record['summary']['final_check'], 'passed')
        self.assertEqual(self.app.get_run(run_id)['status'], 'stopped')

    def test_stop_file_prevents_dispatch_but_still_drains_submissions(self):
        stop = self.root / 'stop'
        stop.touch()
        args = argparse.Namespace(workers=2, unit=None, max_tasks=4, max_attempts=3, max_stagnant_attempts=2,
                                  agent_timeout_seconds=60, skip_review=False, skip_byte_check=False,
                                  skip_final_check=False, codex='codex', model=None, owner=None,
                                  sandbox='danger-full-access', approval='never', stop_file=stop)
        q=Queue(default_db(self.root))
        q.update_result(unit='redhot/movie',function='fn_ready',status='submitted',artifact_path=Path('saved.patch'))
        q.close()
        def approve(review_args,root,queue):
            queue.update_review(unit='redhot/movie',function='fn_ready',status='approved',review_path=Path('review.json'))
            return 0
        def merged(*args,**kwargs):
            q=Queue(default_db(self.root))
            q.update_result(unit='redhot/movie',function='fn_ready',status='integrated')
            q.close()
            return (1,0,0)
        with patch('harness.decompctl.run_review',side_effect=approve) as review, \
             patch('harness.decompctl.integrate_submissions',side_effect=merged) as integrate, \
             patch('harness.decompctl.integration_command',return_value=argparse.Namespace(returncode=0)) as verify, \
             patch('harness.decompctl.run_worker') as worker,contextlib.redirect_stdout(io.StringIO()) as output:
            code=run_factory(args,self.root,default_db(self.root))
        self.assertEqual(code,0,output.getvalue())
        worker.assert_not_called()
        self.assertGreater(review.call_count,0)
        self.assertGreater(integrate.call_count,0)
        self.assertTrue(final_summary(output.getvalue())['stopped'])
        self.assertEqual(final_summary(output.getvalue())['final_check'], 'passed')
        self.assertTrue(any(call.args[0] == [sys.executable, 'tools/build.py', 'build'] for call in verify.call_args_list))


class DashboardHTTPTests(DashboardFixture, unittest.TestCase):
    # Exercise the real HTTP boundary without launching any agents or Git commands.
    def test_http_host_csrf_static_and_json_routes(self):
        server = make_server(self.root, 0)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        self.addCleanup(server.server_close)
        self.addCleanup(server.shutdown)
        port = server.server_port
        def request(method, path, body=None, headers=None):
            connection = http.client.HTTPConnection('127.0.0.1', port, timeout=5)
            connection.request(method, path, body, headers or {})
            response = connection.getresponse()
            content = response.read()
            status = response.status
            connection.close()
            return status, content
        status, body = request('GET', '/api/state')
        self.assertEqual(status, 200)
        token = json.loads(body)['csrf_token']
        self.assertEqual(request('GET', '/', headers={'Host':f'attacker.invalid:{port}'})[0], 403)
        self.assertEqual(request('POST', '/api/run/start', '{}', {'Content-Type':'application/json'})[0], 403)
        self.assertEqual(request('POST', '/api/run/start', '{}', {'Content-Type':'application/json','X-Factory-Token':token,'Origin':'https://attacker.invalid'})[0], 403)
        headers = {'Content-Type':'application/json','X-Factory-Token':token}
        self.assertEqual(request('POST', '/api/run/start', '{"max_tasks":0}', headers)[0], 400)
        self.assertEqual(request('GET', '/../../config/GVJE08/symbols.txt')[0], 404)
        self.assertEqual(request('GET', '/app.js')[0], 200)
        self.assertIn(b'Code map', request('GET', '/')[1])
        self.assertEqual(request('POST', '/api/task/release', json.dumps({'unit':'redhot/movie','function':'fn_blocked'}), headers)[0], 200)


if __name__ == '__main__':
    unittest.main()
