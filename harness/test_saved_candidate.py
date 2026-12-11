import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch
from harness.trivial import try_saved_candidate

class SavedCandidateTests(unittest.TestCase):
    def test_recheck_preserves_manifest_and_requires_fresh_checks(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary)
            for name,contents in [('src/dolphin/example.c','stub'),('config/GVJE08/functions.json','{}'),('scratch/dolphin/example/Fn.c','preserved candidate')]:
                p=root/name;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(contents)
            row=dict(unit='dolphin/example',function='Fn',compiler='mwcc',version='1.2.5n',attempts=2)
            def compiled(args,**kwargs):
                if args[2]=='promote':(root/'src/dolphin/example.c').write_text('promoted')
                return subprocess.CompletedProcess(args,0)
            with patch('harness.trivial.subprocess.run',side_effect=compiled) as calls:
                self.assertEqual(try_saved_candidate(root,root,row)['status'],'matched')
            self.assertEqual([c.args[0][2] for c in calls.call_args_list[:2]],['try','promote'])
            self.assertEqual(calls.call_args_list[2].args[0][1],'tools/check_replacement_bytes.py')
            self.assertEqual((root/'scratch/dolphin/example/Fn.c').read_text(),'preserved candidate')
            self.assertEqual((root/'config/GVJE08/functions.json').read_text(),'{}')
            review=root/'build/GVJE08/harness/artifacts/dolphin/example/Fn/attempt-1.review.json'
            review.parent.mkdir(parents=True);review.write_text(json.dumps({'approved':False}))
            with patch('harness.trivial.subprocess.run') as calls:
                self.assertIsNone(try_saved_candidate(root,root,row))
            calls.assert_not_called()
            review.unlink()
            with patch('harness.trivial.subprocess.run',return_value=subprocess.CompletedProcess([],1)):
                self.assertIsNone(try_saved_candidate(root,root,row))
            self.assertEqual((root/'src/dolphin/example.c').read_text(),'promoted')
