import contextlib
import io
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from harness.sdk_discovery import discover, summarize, scan_activity, wait_for_storage
from harness.donor_scan import ScanStopped
from harness.donor_session import execute


class SDKDiscoveryTests(unittest.TestCase):
    def test_storage_pause_resumes_and_can_be_cancelled(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);stop=root/'stop'
            low=dict(ok=False,reason='inode pressure',free_inodes=49000)
            with patch('harness.storage_health.storage_health',side_effect=[low,{'ok':True}]), \
                 patch('harness.sdk_discovery.time.sleep') as sleep,contextlib.redirect_stdout(io.StringIO()):
                wait_for_storage(root,root,stop)
            sleep.assert_called_once_with(5)
            self.assertIn('waiting for storage',(root/'pipeline.json').read_text())
            with patch('harness.storage_health.storage_health',return_value=low), \
                 patch('harness.sdk_discovery.time.sleep',side_effect=lambda _:stop.touch()), \
                 contextlib.redirect_stdout(io.StringIO()),self.assertRaises(ScanStopped):
                wait_for_storage(root,root,stop)

    def test_running_legacy_scans_get_live_recipe_counts_without_parsing_results(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);directory=root/'run'
            tool=root/'build/tools/compilers/GC/1.2.5n/mwcceppc.exe'
            tool.parent.mkdir(parents=True);tool.write_bytes(b'tool')
            for label in ('mkdd-release','tww-release'):
                path=directory/'hypotheses'/label/'scan.json'
                path.parent.mkdir(parents=True);path.write_text('large opaque scan result')
            self.assertEqual(scan_activity(root,directory,2),dict(completed_recipes=2,total_recipes=6))

    def test_summary_categories_do_not_double_count_ambiguous_exact_hits(self):
        candidates=[dict(target={'unit':'dolphin/si_dvd'},size=size,exact=exact,identity_ambiguous=ambiguous)
                    for size,exact,ambiguous in ((4,True,False),(8,False,False),(16,True,True))]
        result=summarize(candidates,['dolphin/si_dvd'])[0]
        self.assertEqual(result['exact_bytes'],4)
        self.assertEqual(result['candidates'],result['exact_functions']+result['relocation_candidates']+result['ambiguous_identities'])

    def test_unclassified_scope_and_cross_compiler_hits_are_deduplicated(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);directory=root/'report'
            config=root/'config/GVJE08';config.mkdir(parents=True)
            (config/'splits.txt').write_text('dolphin/si_dvd:\n\t.text start:0 end:4\n')
            for version in ('1.2.5n','1.3.2'):
                path=root/'build/tools/compilers/GC'/version/'mwcceppc.exe'
                path.parent.mkdir(parents=True);path.write_bytes(b'tool')
            donors={d:(root,{'donor':d}) for d in ('mkdd','tww')}
            def scanned(root,source,manifest,units,directory,stop,**kwargs):
                self.assertEqual(units,['dolphin/si_dvd'])
                candidate=dict(donor=manifest['donor'],source='sdk.c',donor_name='DVDRead',size=64,
                               exact=True,identity_ambiguous=False,target=dict(unit=units[0],name='fn_80000000',address=0x80000000))
                return dict(candidates=[candidate],compiled_files=1,failed_files=[],original_dol_sha1='same')
            with patch('harness.sdk_discovery.configuration',return_value={'profiles':{'dolphin-sdk':{'compiler':'mwcc'}}}), \
                 patch('harness.sdk_discovery.scan',side_effect=scanned) as scanner, \
                 patch('harness.storage_health.storage_health',return_value={'ok':True}),contextlib.redirect_stdout(io.StringIO()):
                result=discover(root,donors,directory,root/'stop')
            self.assertEqual(scanner.call_count,12)
            self.assertEqual(len(result['candidates']),1)
            self.assertEqual(result['modules'][0]['exact_bytes'],64)
            self.assertEqual(len(result['candidates'][0]['alternatives']),11)
            self.assertFalse((config/'compiler.json').exists())

    def test_scan_session_never_creates_checkout_or_invokes_agent(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);directory=root/'build/GVJE08/harness/dashboard/runs/test'
            directory.mkdir(parents=True)
            record={'id':'test','options':{'discovery':True,'mode':'scan','unit':None,'donor_snapshots':{'mkdd':'snapshot'}}}
            report=dict(candidates=[],exact_candidates=0,compiled_files=1,modules=[])
            with patch('harness.donor_session.verified_snapshot',return_value=(root,{})), \
                 patch('harness.sdk_discovery.discover',return_value=report), \
                 patch('harness.donor_session.private_workspace',side_effect=AssertionError('no checkout')), \
                 patch('harness.donor_session.agent',side_effect=AssertionError('no AI')),contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(execute(root,record),0)


if __name__=='__main__':unittest.main()
