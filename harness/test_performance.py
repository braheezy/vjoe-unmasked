"""Regression checks for isolation, exact gates, invalidation and slot admission."""
import argparse
import hashlib
import fcntl
import json
import os
from pathlib import Path
import subprocess
import tempfile
import threading
import time
import unittest
from unittest.mock import MagicMock, patch

from harness.decompctl import Queue, load_discovered_tasks, remove_worker_workspace
from harness.workspace_cache import WorkspaceCache
from harness.trivial import candidate, try_template
from harness.region_handoff import ready_regions, yield_coordinator
from tools.check_replacements import Inspection, validate_replacement, validate_sources
from tools.function_manifest import FunctionReplacement
from tools import compiler_config


class PerformanceTests(unittest.TestCase):
    def test_source_index_preserves_prefix_order_and_invalidates_edits(self):
        from tools.relink import extract_c_function, _source_index
        with tempfile.TemporaryDirectory() as tmp:
            p=Path(tmp)/'source.c'
            p.write_text('extern int before;\nint first(void) {\n return before;\n}\n'
                'typedef struct { int x; } Later;\nextern int after;\n'
                'int second(void) {\n return after;\n}\n')
            _source_index.cache_clear()
            self.assertEqual(extract_c_function(p,'first'),
                'extern int before;\n\nint first(void) {\n return before;\n}\n')
            second=extract_c_function(p,'second')
            self.assertIn('typedef struct { int x; } Later;\nextern int after;',second)
            self.assertEqual(_source_index.cache_info().misses,1)
            stamp=p.stat()
            p.write_text(p.read_text().replace('return after;','return before;'))
            os.utime(p,ns=(stamp.st_atime_ns,stamp.st_mtime_ns))
            self.assertIn('return before;',extract_c_function(p,'second'))
            self.assertEqual(_source_index.cache_info().misses,2)

    def test_function_context_keeps_private_storage_with_its_owner(self):
        from tools.relink import extract_c_function
        source = """typedef int Word;
#pragma push /* first context */
static Word pool[2];
#define FIRST_SLOT pool[0]
int first(void) {
    return FIRST_SLOT;
}
#pragma pop
int second(void) {
    return 0;
}
"""
        first = extract_c_function(Path("example.c"), "first", source_text=source)
        second = extract_c_function(Path("example.c"), "second", source_text=source)
        self.assertIn("static Word pool[2];", first)
        self.assertIn("#define FIRST_SLOT pool[0]", first)
        self.assertNotIn("pool", second)
        self.assertNotIn("#pragma push", second)

    def test_declaration_edits_recheck_existing_replacements(self):
        from harness.decompctl import integration_byte_arguments
        before=b'extern int helper(int x);\nINCLUDE_ASM(fn)\n{\n}\n'
        body=b'extern int helper(int x);\nint fn(void) {\nreturn helper(1);\n}\n'
        self.assertEqual(integration_byte_arguments('game/a','fn',before,body),
                         ['--unit','game/a','--function','fn'])
        changed=body.replace(b'helper(int x)',b'helper(unsigned int x)')
        self.assertEqual(integration_byte_arguments('game/a','fn',before,changed),['--unit','game/a'])

    def test_provider_wait_is_separate_from_agent_execution(self):
        from harness.decompctl import run_agent_process
        from harness.timing import Timings
        def backoff(run_once, command, **kwargs):
            time.sleep(0.02)
            kwargs.pop('cooldown')
            return run_once(command, **kwargs)
        def execution(*args, **kwargs):
            time.sleep(0.01)
            return subprocess.CompletedProcess([], 0)
        timings=Timings()
        with patch('harness.rate_limit.run_with_backoff',side_effect=backoff), \
             patch('harness.decompctl._run_agent_process',side_effect=execution):
            run_agent_process(['agent'],input='',timeout=60,rate_limit=object(),timings=timings)
        self.assertGreaterEqual(timings.values['agent'],0.01)
        self.assertGreaterEqual(timings.values['provider_wait'],0.02)

    def test_filtered_inventory_does_not_read_other_units_and_preserves_claim(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root/'config/GVJE08').mkdir(parents=True)
            (root/'config/GVJE08/symbols.txt').write_text('fn_a = .text:0x80000000; // size:0x4\n')
            for unit in ('game/a', 'game/b'):
                directory = root/'asm/nonmatchings'/unit
                directory.mkdir(parents=True)
                (directory/'fn_a.s').write_text('nofralloc\nblr\n')
            with patch('harness.decompctl.asm_instructions', return_value=['blr']) as read:
                rows = load_discovered_tasks(root, 'game/a')
                self.assertEqual(len(rows), 1)
                self.assertEqual(read.call_count, 1)
                self.assertIn('game/a', str(read.call_args.args[0]))
            queue = Queue(root/'queue.sqlite3')
            try:
                queue.sync(root, 'game/a')
                before = queue.connection.total_changes
                queue.sync(root, 'game/a')
                self.assertEqual(queue.connection.total_changes, before)
                row = queue.claim(unit='game/a', function='fn_a', owner='test',
                                  worktree_root=root/'worktrees', compiler='auto')
                queue.sync(root, 'game/a')
                current = queue.get('game/a', 'fn_a')
                self.assertEqual((current['status'], current['attempts'], current['owner']),
                                 ('claimed', row['attempts'], 'test'))
            finally:
                queue.close()

    def test_compiler_config_cache_invalidates_and_does_not_leak_mutation(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            path = root/'compiler.json'
            config = dict(compiler='prodg', version='3.9.3', flags=['-c', '-O3'])
            path.write_text(json.dumps(config))
            with patch.object(compiler_config, 'ROOT', root), patch.object(compiler_config, 'CONFIG_PATH', Path('compiler.json')):
                first = compiler_config.compiler_settings('game/a')
                first['flags'].append('-bad')
                self.assertNotIn('-bad', compiler_config.compiler_settings('game/a')['flags'])
                config['flags'] = ['-c', '-O2']
                stamp=path.stat()
                path.write_text(json.dumps(config))
                # Shared VM temp directories may report whole-second mtimes.
                os.utime(path,ns=(stamp.st_atime_ns,stamp.st_mtime_ns+1_000_000_000))
                self.assertEqual(compiler_config.compiler_settings('game/a')['flags'], ['-c', '-O2'])

    def test_cached_worktrees_preserve_dirty_inputs_and_independent_baselines(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)/'repo'
            root.mkdir()
            def git(*args):
                return subprocess.check_output(['git', *args], cwd=root, stderr=subprocess.DEVNULL)
            git('init')
            (root/'.gitignore').write_text('build/\n')
            (root/'src').mkdir()
            (root/'src/unit.c').write_text('initial\n')
            (root/'deleted').write_text('deleted later')
            git('add', '.')
            git('-c', 'user.name=Fixture', '-c', 'user.email=fixture@example.invalid', 'commit', '-m', 'fixture')
            (root/'src/unit.c').write_text('staged\n')
            git('add', 'src/unit.c')
            (root/'src/unit.c').write_text('unstaged\n')
            (root/'deleted').unlink()
            (root/'untracked').write_text('new input')
            index = git('diff', '--cached', '--binary')
            cache = WorkspaceCache(root)
            workspaces = []
            try:
                cache.prepare()
                first = cache.create({'unit':'unit', 'worktree_path':str(root/'build/first')})
                workspaces.append(first)
                self.assertEqual((first/'src/unit.c').read_text(), 'unstaged\n')
                self.assertFalse((first/'deleted').exists())
                self.assertEqual((first/'untracked').read_text(), 'new input')
                (first/'src/unit.c').write_text('worker edit\n')
                (root/'src/unit.c').write_text('integrated\n')
                cache.refresh(['src/unit.c'])
                self.assertEqual((cache.tree/'src/unit.c').read_text(), 'unstaged\n')
                second = cache.create({'unit':'unit', 'worktree_path':str(root/'build/second')})
                workspaces.append(second)
                self.assertEqual((second/'src/unit.c').read_text(), 'integrated\n')
                self.assertEqual((first/'src/unit.c').read_text(), 'worker edit\n')
                self.assertEqual(git('diff', '--cached', '--binary'), index)
                cache.invalidate()
                old_generation = cache.tree
                # A checkout already admitted remains usable during invalidation.
                third = cache.create({'unit':'unit', 'worktree_path':str(root/'build/third')})
                workspaces.append(third)
                cache.prepare()
                self.assertNotEqual(old_generation, cache.tree)
                self.assertTrue(old_generation.exists())
            finally:
                for workspace in workspaces:
                    remove_worker_workspace(root, workspace)
                cache.close()

    def test_scoped_validation_still_detects_unregistered_neighbor(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source = root/'src/game/a.c'
            source.parent.mkdir(parents=True)
            source.write_text('void fn_a(void) {\n}\nvoid fn_other(void) {\n}\n')
            asm = root/'build/GVJE08/asm/game/a.s'
            asm.parent.mkdir(parents=True)
            asm.write_text('.fn fn_a, global\nblr\n')
            snippet = root/'asm/nonmatchings/game/a/fn_a.s'
            snippet.parent.mkdir(parents=True)
            snippet.write_text('blr\n')
            replacement = FunctionReplacement('game/a', 'fn_a', Path('src/game/a.c'), 'prodg', '3.9.3')
            inspection = Inspection()
            self.assertEqual(validate_replacement(replacement, root=root, units={'game/a'}, inspection=inspection), [])
            errors = validate_sources(root=root, replacements=[replacement], inspection=inspection, unit_filter='game/a')
            self.assertTrue(any('fn_other' in error for error in errors))
            asm.write_text('.fn different, global\nblr\n')
            self.assertTrue(validate_replacement(replacement, root=root, units={'game/a'}, inspection=Inspection()))

    def test_templates_are_bounded_and_failed_bytes_never_promote(self):
        self.assertIsNone(candidate('fn', ['b another']))
        self.assertIsNone(candidate('fn', ['li r3, 65535', 'blr']))
        self.assertIn('return -1', candidate('fn', ['li r3, -1', 'blr']))
        self.assertIn('unsigned short', candidate('fn', ['lhz r3, 0x10(r3)', 'blr']))
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, content in [('src/game/a.c', 'original'), ('config/GVJE08/functions.json', '{}'),
                                  ('asm/nonmatchings/game/a/fn.s', 'blr\n')]:
                p = root/name;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(content)
            row = dict(unit='game/a',function='fn',compiler='prodg',version='3.9.3')
            with patch('harness.trivial.subprocess.run', side_effect=[subprocess.CompletedProcess([],0), subprocess.CompletedProcess([],1)]) as run:
                self.assertIsNone(try_template(root,root,row))
                self.assertEqual([call.args[0][2] for call in run.call_args_list], ['init','try'])
                self.assertEqual((root/'src/game/a.c').read_text(),'original')
            with patch('harness.trivial.subprocess.run') as run:
                self.assertIsNone(try_template(root,root,row))
                run.assert_not_called()  # Preserved candidate must reach ordinary matching.

    def test_region_handoff_restores_lock_after_promotion_and_error(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            marker=root/'build/GVJE08/harness/dashboard/runs/test/region-ready.json'
            marker.parent.mkdir(parents=True)
            marker.write_text(json.dumps(dict(pid=os.getpid())))
            lock=root/'build/GVJE08/harness/coordinator.lock'
            with lock.open('a+') as factory, lock.open('a+') as region:
                fcntl.flock(factory,fcntl.LOCK_EX)
                def promote(_):
                    fcntl.flock(region,fcntl.LOCK_EX | fcntl.LOCK_NB)
                    marker.unlink()
                    fcntl.flock(region,fcntl.LOCK_UN)
                with patch('harness.region_handoff.time.sleep',side_effect=promote):
                    yield_coordinator(root,factory.fileno(),lambda:False)
                with self.assertRaises(BlockingIOError):
                    fcntl.flock(region,fcntl.LOCK_EX | fcntl.LOCK_NB)
                with patch('harness.region_handoff.ready_regions',side_effect=RuntimeError('interrupted')):
                    with self.assertRaises(RuntimeError):
                        yield_coordinator(root,factory.fileno(),lambda:False)
                with self.assertRaises(BlockingIOError):
                    fcntl.flock(region,fcntl.LOCK_EX | fcntl.LOCK_NB)

    def test_reviewer_slot_is_available_while_cleanup_waits(self):
        from harness.pipeline import run_pipeline
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            rows=[]
            for name in ('first','second'):
                workspace=root/name;workspace.mkdir()
                rows.append(dict(unit='game/a',function=name,worktree_path=str(workspace),
                                 status='submitted',review_status='unreviewed'))
            queue=MagicMock()
            queue.list_rows.side_effect=lambda **kw:[r for r in rows if r['status']=='submitted']
            queue.dispatchable_count.return_value=0
            queue.resume_candidates.return_value=0
            second_started=threading.Event()
            observed=[]
            def review(args,*_):
                if args.function=='second':second_started.set()
                next(r for r in rows if r['function']==args.function)['review_status']='approved'
                return 0
            def integrate(*_):
                approved=[r for r in rows if r['status']=='submitted' and r['review_status']=='approved']
                for r in approved:r['status']='integrated'
                return len(approved),0,0
            def cleanup(*_):
                observed.append(second_started.wait(3))
            args=argparse.Namespace(workers=1,owner='test',unit=None,codex='codex',model=None,
                sandbox='danger-full-access',approval='never',agent_timeout_seconds=60,max_tasks=0,
                max_attempts=1,max_blocker_investigations=0,skip_review=False,_failure_detail=None)
            with patch('harness.decompctl.Queue',return_value=queue), \
                 patch('harness.decompctl.run_review',side_effect=review), \
                 patch('harness.decompctl.integrate_submissions',side_effect=integrate), \
                 patch('harness.decompctl.remove_worker_workspace',side_effect=cleanup), \
                 patch('harness.blockers.pending_jobs',return_value=[]):
                result=run_pipeline(args,root,root/'queue.sqlite3')
            self.assertEqual(result['integrated_this_run'],2)
            self.assertEqual(observed,[True,True])
            self.assertIsNone(result['halted_reason'])

    def test_region_boundary_drains_workers_and_preserves_attempt_budget(self):
        from harness.pipeline import run_pipeline
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            dol=root/'build/GVJE08/main.dol';dol.parent.mkdir(parents=True)
            dol.write_bytes(b'verified fixture')
            state=dict(completed=0,pending=True)
            queue=MagicMock()
            queue.list_rows.return_value=[]
            queue.dispatchable_count.side_effect=lambda *_:2-state['completed']
            queue.resume_candidates.return_value=0
            def worker(args,*_):
                args._worker_row={}
                state['completed']+=1
                self.assertTrue(args._inventory_ready)
                return 0
            def handoff(*_):
                self.assertEqual(state['completed'],1)
                state['pending']=False
            args=argparse.Namespace(workers=1,owner='test',unit=None,codex='codex',model=None,
                sandbox='danger-full-access',approval='never',agent_timeout_seconds=60,max_tasks=2,
                max_attempts=1,max_blocker_investigations=0,skip_review=False,_failure_detail=None,
                _coordinator_fd=1234,region_boundary_size=1)
            with patch('harness.decompctl.Queue',return_value=queue), \
                 patch('harness.decompctl.run_worker',side_effect=worker), \
                 patch('harness.decompctl.integration_command') as verify, \
                 patch('harness.blockers.pending_jobs',return_value=[]), \
                 patch('harness.blockers.EXPECTED_DOL_SHA1',hashlib.sha1(dol.read_bytes()).hexdigest()), \
                 patch('harness.region_handoff.ready_regions',side_effect=lambda *_:[1] if state['pending'] else []), \
                 patch('harness.region_handoff.yield_coordinator',side_effect=handoff):
                result=run_pipeline(args,root,root/'queue.sqlite3')
            self.assertEqual(result['dispatched'],2)
            self.assertEqual(result['region_handoffs'],1)
            self.assertIsNone(result['halted_reason'])
            verify.assert_called_once()
            queue.sync.assert_called_once()
