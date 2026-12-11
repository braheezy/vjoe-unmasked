import argparse
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from harness.decompctl import (IntegrationError, _integrate,
    integration_command, integration_diagnostic, candidate_integration_diagnostic)

MWCC = """MATCH dolphin/gx.existing size=0x4
### mwcceppc.exe Compiler:
#    File: build\\check\\fn_801EEEC0.c
#      42: typedef struct OSContext {
#   Error:                  ^
#   struct/union/enum/class tag 'OSContext' redefined
#   Too many errors printed, aborting program
"""


class IntegrationDiagnosticsTests(unittest.TestCase):
    def test_whole_unit_check_gets_time_for_all_replacements(self):
        from harness.focused_group import check_submission
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            unit = 'game/stage'
            functions = {f'existing{i}': {} for i in range(158)}
            (root / 'baseline-manifest.json').write_text(json.dumps({unit: {'functions': functions}}))
            row = dict(unit=unit, function='target', compiler='prodg', version='3.9.3',
                       attempts=1, worktree_path=tmp)
            with patch('harness.focused_group.run_agent_process', return_value=Mock(returncode=0)) as run:
                check_submission(root, row, root, function_only=True)
                single_timeout = run.call_args.kwargs['timeout']
                check_submission(root, row, root)
                self.assertGreater(run.call_args.kwargs['timeout'], single_timeout)
                self.assertNotIn('--function', run.call_args.args[0])

    def test_real_compiler_reason_survives_caret_line(self):
        diagnostic=integration_diagnostic(MWCC,1)
        self.assertIn("'OSContext' redefined",diagnostic)
        self.assertIn('fn_801EEEC0.c',diagnostic)
        self.assertTrue(candidate_integration_diagnostic(diagnostic))
        process=Mock(returncode=1)
        process.communicate.return_value=(MWCC,None)
        with patch('harness.decompctl.subprocess.Popen',return_value=process):
            with self.assertRaisesRegex(IntegrationError,'OSContext'):
                integration_command(['compiler'],stage='Compile and check promoted source')

    def test_infrastructure_and_unknown_errors_remain_fatal(self):
        for message in ('No space left on device', 'Permission denied', 'command timed out',
                        'No such file', 'unknown compiler failure'):
            self.assertFalse(candidate_integration_diagnostic(message))
        self.assertFalse(candidate_integration_diagnostic('identifier redeclared; No space left on device'))
        self.assertTrue(candidate_integration_diagnostic("identifier 'lbl_8024DB04' redeclared"))
        self.assertTrue(candidate_integration_diagnostic('MATCH other\nDIFF function'))

    def test_declaration_conflict_quarantines_only_after_exact_restore(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);source=root/'src/dolphin/test.c';source.parent.mkdir(parents=True)
            source.write_bytes(b'int existing;\n')
            manifest=root/'config/GVJE08/functions.json';manifest.parent.mkdir(parents=True)
            manifest.write_bytes(b'{}\n')
            artifact=root/'candidate.patch'
            artifact.write_text('--- a/src/dolphin/test.c\n+++ b/src/dolphin/test.c\n')
            queue=Mock()
            queue.get.return_value=dict(status='submitted',review_status='approved',artifact_path=str(artifact),compiler='mwcc',version='1.2.5n')
            def command(args,*,stage,**kwargs):
                if stage=='Apply source patch':source.write_bytes(b'conflicting source\n')
                if stage=='Compile and check promoted source':raise IntegrationError(stage,integration_diagnostic(MWCC,1))
            def register(**kwargs):manifest.write_bytes(b'{"candidate":true}\n')
            args=argparse.Namespace(unit='dolphin/test',function='target',artifact=None,require_review=True,dry_run=False,byte_check=True)
            with patch('harness.decompctl.load_function_replacements',return_value=[]), \
                 patch('harness.decompctl.row_context',return_value={'source':'src/dolphin/test.c'}), \
                 patch('harness.decompctl.load_worker_baseline',return_value=None), \
                 patch('harness.decompctl.add_replacement',side_effect=register), \
                 patch('harness.decompctl.integration_byte_arguments',return_value=[]), \
                 patch('harness.decompctl.integration_command',side_effect=command):
                with self.assertRaises(IntegrationError) as caught:_integrate(args,root,queue)
            self.assertTrue(caught.exception.candidate_rejected_after_restore)
            self.assertEqual(source.read_bytes(),b'int existing;\n')
            self.assertEqual(manifest.read_bytes(),b'{}\n')
            queue.update_result.assert_not_called()
