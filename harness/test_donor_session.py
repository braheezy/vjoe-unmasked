"""SDK imports keep installed tools and expose useful verification failures."""
import contextlib
import io
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from harness.blockers import copy_private_build_inputs, private_workspace, refresh_private_tool_log
from harness.decompctl import IntegrationError
from harness.donor_session import check
from harness.donor_symbols import plan
from tools.check_replacements import c_function_names, include_asm_names
import json
from unittest.mock import patch


@unittest.skipUnless(shutil.which('ninja'), 'Ninja is required')
class CopiedToolTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        (self.root/'tools').mkdir()
        (self.root/'build').mkdir()
        (self.root/'configure.py').write_text('')
        (self.root/'tools/download_tool.py').write_text('')
        self.outputs = ['build/native-tools/dtk', 'build/native-tools/wibo', 'build/tools/compilers']
        (self.root/'install.py').write_text(
            'import sys\nfrom pathlib import Path\n'
            'p=Path(sys.argv[1]);p.parent.mkdir(parents=True,exist_ok=True)\n'
            'p.write_text("installed-tool")\n')
        (self.root/'build/build.ninja').write_text(
            'builddir = build\nrule install\n  command = python3 install.py $out\n'
            + ''.join('build '+name+': install tools/download_tool.py\n' for name in self.outputs))
        subprocess.run(['ninja', '-f', 'build/build.ninja', *self.outputs], cwd=self.root,
                       check=True, capture_output=True)
        # Model a checkout's fresh script and the newer copied tool outputs;
        # the copied Ninja installation records still retain their old mtimes.
        later = (self.root/'tools/download_tool.py').stat().st_mtime_ns + 2_000_000_000
        os.utime(self.root/'tools/download_tool.py', ns=(later,later))
        for name in self.outputs:
            os.utime(self.root/name, ns=(later+2_000_000_000,later+2_000_000_000))

    def dry_run(self):
        return subprocess.check_output(['ninja', '-f', 'build/build.ninja', '-n', *self.outputs],
                                       cwd=self.root,text=True)

    def test_restat_keeps_installed_copies_without_redownloading(self):
        self.assertIn('install.py', self.dry_run())
        refresh_private_tool_log(self.root)
        self.assertIn('no work to do', self.dry_run())
        for name in self.outputs:
            self.assertEqual((self.root/name).read_text(),'installed-tool')

    def test_missing_tool_remains_a_real_build_dependency(self):
        (self.root/self.outputs[1]).unlink()
        refresh_private_tool_log(self.root)
        commands = self.dry_run()
        self.assertIn('install.py build/native-tools/wibo',commands)
        self.assertNotIn('install.py build/tools/compilers',commands)


class VerificationDiagnosticsTests(unittest.TestCase):
    def test_actual_error_survives_into_the_failure_diagnostic(self):
        with tempfile.TemporaryDirectory() as temporary, contextlib.redirect_stdout(io.StringIO()):
            with self.assertRaisesRegex(IntegrationError, 'SSL: WRONG_VERSION_NUMBER'):
                check(Path(temporary), '-c',
                      'print("ssl.SSLError: [SSL: WRONG_VERSION_NUMBER] wrong version number");'
                      'raise SystemExit(1)')


class SDKCommentParsingTests(unittest.TestCase):
    def test_provenance_and_quoted_braces_do_not_invent_functions(self):
        source = ('/* MKDD :: VIGetDTVStatus (CC0-1.0).\nvoid Fake(void) {}\n*/\n'
                  'unsigned int fn_801CF12C(void) {\n char brace = \'}\';\n return brace;\n}\n'
                  'const char *text = "void StringFake(void) { }";\n'
                  'void Real(void) {}\n/*\nINCLUDE_ASM(comment_fake)\n*/\nINCLUDE_ASM(actual_asm)\n')
        self.assertEqual(c_function_names(Path('unused'),source),{'fn_801CF12C','Real'})
        self.assertEqual(include_asm_names(Path('unused'),source),{'actual_asm'})

    def test_upstream_name_in_comment_does_not_block_symbol_rename(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);config=root/'config/GVJE08';config.mkdir(parents=True)
            source=root/'src/dolphin/example.c';source.parent.mkdir(parents=True)
            source.write_text('/* MKDD :: VIGetDTVStatus (CC0-1.0). */\n'
                              'unsigned int fn_801CF12C(void) { return 0; }\n')
            (config/'symbols.txt').write_text('fn_801CF12C = .text:0x801CF12C; // type:function size:0x3C\n')
            (config/'symbol_aliases.json').write_text('{}')
            (config/'functions.json').write_text(json.dumps({'dolphin/example':{'functions':{'fn_801CF12C':
                {'source':'src/dolphin/example.c','compiler':'mwcc','version':'1.2.5n'}}}}))
            changes,renames,deferred=plan(root,[{'unit':'dolphin/example','function':'fn_801CF12C',
                'donor_name':'VIGetDTVStatus','identity_ambiguous':False,'source':'libs/dolphin/vi/vi.c'}])
            self.assertEqual([r['name'] for r in renames],['VIGetDTVStatus'])
            self.assertEqual(deferred,[])
            self.assertIn(b'VIGetDTVStatus',changes[Path('config/GVJE08/functions.json')])


class PrivateBuildInputsTests(unittest.TestCase):
    def test_original_objects_are_independent_and_old_outputs_are_not_copied(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary)/'root';workspace=Path(temporary)/'private'
            build=root/'build/GVJE08';build.mkdir(parents=True)
            (build/'config.json').write_text(json.dumps({'units':[{'object':'build/GVJE08/obj/game/example.o'}]}))
            for name in ('obj/game/example.o','asm/game/example.s','obj/src/game/generated.o',
                         'obj/check/game/check.o','permuter/saved/source.c','research/generated.json',
                         'compiler-cache/cached.o','harness/another-run/queue.sqlite3'):
                path=build/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(b'original')
            copy_private_build_inputs(root,workspace)
            private=workspace/'build/GVJE08'
            self.assertEqual((private/'obj/game/example.o').read_bytes(),b'original')
            self.assertTrue((private/'asm/game/example.s').exists())
            self.assertFalse((private/'obj/src').exists())
            self.assertFalse((private/'obj/check').exists())
            self.assertFalse((private/'permuter').exists())
            self.assertFalse((private/'harness').exists())
            (private/'obj/game/example.o').write_bytes(b'changed')
            self.assertEqual((build/'obj/game/example.o').read_bytes(),b'original')

    def test_low_inode_headroom_stops_before_creating_a_checkout(self):
        with patch('harness.storage_health.storage_health',return_value={'ok':False,'reason':'fewer than 50,000 free filesystem entries'}), \
             patch('harness.decompctl.create_worker_workspace') as create:
            with self.assertRaisesRegex(RuntimeError,'Insufficient storage'):
                private_workspace(Path('/unused'),Path('/unused/private'))
            create.assert_not_called()


if __name__ == '__main__':
    unittest.main()


class ConcurrentSDKIntegrationTests(unittest.TestCase):
    def test_only_overlapping_targets_block_sdk_publication(self):
        import sqlite3
        from types import SimpleNamespace
        from harness.decompctl import CoordinatorBusy
        from harness.donor_symbols import require_targets_idle
        connection=sqlite3.connect(':memory:');self.addCleanup(connection.close)
        connection.row_factory=sqlite3.Row
        connection.execute('CREATE TABLE tasks(unit TEXT,function TEXT,status TEXT,focused_run_id TEXT)')
        connection.execute('INSERT INTO tasks VALUES(?,?,?,?)',('game/other','Busy','claimed','session'))
        queue=SimpleNamespace(connection=connection)
        target=dict(unit='dolphin/example',function='Target')
        require_targets_idle(queue,[target])
        connection.execute('INSERT INTO tasks VALUES(?,?,?,?)',('dolphin/example','Other','claimed','session'))
        require_targets_idle(queue,[target])
        connection.execute('INSERT INTO tasks VALUES(?,?,?,?)',('dolphin/example','Target','ready','reserved'))
        with self.assertRaises(CoordinatorBusy):require_targets_idle(queue,[target])
        connection.execute('UPDATE tasks SET focused_run_id=NULL,status=? WHERE function=?',('submitted','Target'))
        with self.assertRaises(CoordinatorBusy):require_targets_idle(queue,[target])

    def test_reviewed_patch_recovers_original_baseline_without_agent(self):
        from harness.donor_session import reviewed_proposal,EXPECTED_DOL
        from harness.decompctl import source_patch
        with tempfile.TemporaryDirectory() as temporary:
            directory=Path(temporary);source=Path('src/dolphin/example.c')
            manifest=Path('config/GVJE08/functions.json')
            proposed={source:b'int Target(void) { return 1; }\n',manifest:b'{"new":1}\n'}
            baseline={source:b'INCLUDE_ASM(Target)\n',manifest:b'{}\n'}
            for path,data in proposed.items():
                target=directory/'proposed'/path;target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(data)
            patch_text=source_patch(directory,directory/'proposed',paths=set(proposed),before_files=baseline)
            (directory/'import.patch').write_text(patch_text)
            (directory/'review.json').write_text('{"approved":true}')
            (directory/'review-context.json').write_text(json.dumps(dict(dol_sha1=EXPECTED_DOL,imports=[dict(unit='dolphin/example',function='Target')])))
            _,actual,after=reviewed_proposal(directory)
            self.assertEqual(actual,baseline);self.assertEqual(after,proposed)

    def test_import_merges_latest_unrelated_edit_before_verification(self):
        from harness import donor_session as session
        from types import SimpleNamespace
        import sqlite3
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);directory=root/'run';directory.mkdir()
            source=Path('src/dolphin/example.c');manifest=Path('config/GVJE08/functions.json')
            original=b'INCLUDE_ASM(Target)\n'+b'\n'*12+b'int Other(void) { return 0; }\n'
            proposed_source=original.replace(b'INCLUDE_ASM(Target)',b'int Target(void) { return 1; }')
            current=original.replace(b'return 0',b'return 2')
            for path,data in {source:current,manifest:b'{}'}.items():
                file=root/path;file.parent.mkdir(parents=True,exist_ok=True);file.write_bytes(data)
            connection=sqlite3.connect(':memory:');self.addCleanup(connection.close);connection.row_factory=sqlite3.Row
            connection.execute('CREATE TABLE tasks(unit TEXT,function TEXT,status TEXT,focused_run_id TEXT)')
            connection.execute('INSERT INTO tasks VALUES(?,?,?,?)',('dolphin/example','Other','claimed','session'))
            queue=SimpleNamespace(connection=connection,close=lambda:None)
            entry=dict(source=str(source),compiler='mwcc',version='1.2.5n')
            proposed_manifest={'dolphin/example':{'functions':{'Target':entry}}}
            def snapshot(root,workspace):
                for path in (source,manifest):
                    file=workspace/path;file.parent.mkdir(parents=True,exist_ok=True);file.write_bytes((root/path).read_bytes())
            def verify(workspace,units):
                text=(workspace/source).read_text()
                self.assertIn('Target(void) { return 1;',text)
                self.assertIn('Other(void) { return 2;',text)
            with patch.object(session,'Queue',return_value=queue),patch.object(session,'compiler_settings',return_value={'version':'1.2.5n'}), \
                 patch.object(session,'private_workspace',side_effect=snapshot),patch.object(session,'plan_names',return_value=({},[],[])), \
                 patch.object(session,'verify',side_effect=verify) as checked,patch.object(session,'publish') as publish:
                session.integrate(root,directory,{source:original,manifest:b'{}'},
                    {source:proposed_source,manifest:json.dumps(proposed_manifest).encode()},
                    [dict(unit='dolphin/example',function='Target')],{'dolphin/example':{'version':'1.2.5n'}},root/'stop',{})
            checked.assert_called_once();publish.assert_called_once()
            self.assertEqual((root/source).read_bytes(),current,'private verification must not mutate canonical source')
