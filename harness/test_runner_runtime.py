"""Runner startup contracts: private short compiler paths and review deferral."""
import os
import json
from unittest.mock import patch
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from harness.runner_protocol import short_compiler_directory
from harness.review_recovery import inaccessible_review


class RunnerRuntimeTests(unittest.TestCase):
    def test_snapshot_keeps_assigned_unit_assembly_and_shared_context(self):
        from harness.runner_protocol import snapshot
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp)/'root';root.mkdir()
            names=['asm/nonmatchings/game/a/fn.s','asm/nonmatchings/game/b/other.s',
                'src/game/b.c','include/shared.h','config/GVJE08/functions.json',
                'research/regions/a/report.md','research/regions/a/artifacts/huge.json']
            for name in names:
                f=root/name;f.parent.mkdir(parents=True,exist_ok=True);f.write_text('context')
            def git(root,*args):
                if args[0]=='rev-parse':return b'abc\n'
                if args[0]=='bundle':Path(args[2]).write_bytes(b'bundle');return b''
                return ('\0'.join(names)+'\0').encode()
            destination=Path(temp)/'package'
            with patch('harness.runner_protocol.git',side_effect=git):
                snapshot(root,destination,{'task':{'unit':'game/a'}})
            files=json.loads((destination/'job.json').read_text())['files']
            self.assertIn(names[0],files)
            self.assertNotIn(names[1],files)
            for name in names[2:6]:self.assertIn(name,files)
            self.assertNotIn(names[6],files)

    def test_compiler_copies_remain_private_through_short_paths(self):
        with tempfile.TemporaryDirectory(prefix='rt-',dir='/tmp') as temp:
            root=Path(temp);state=root/'s';cache=root/'cache';cache.mkdir()
            (cache/'sn.ini').write_text('original')
            jobs=[root/'job-a',root/'job-b'];physical=[]
            for job in jobs:
                short=short_compiler_directory(job,state);physical.append(short)
                shutil.copytree(cache,job/'build/tools/compilers',dirs_exist_ok=True)
                self.assertLess(len(str(short/'ProDG/3.9.3/NgcAs.exe')),80)
                self.assertEqual(short_compiler_directory(job,state),short.resolve())
            self.assertNotEqual(*physical)
            (jobs[0]/'build/tools/compilers/sn.ini').write_text('private-a')
            self.assertEqual((jobs[1]/'build/tools/compilers/sn.ini').read_text(),'original')
            self.assertEqual((cache/'sn.ini').read_text(),'original')

    def test_read_only_remote_review_is_deferred_before_launching_an_agent(self):
        wrapper=Path(__file__).resolve().parents[1]/'runner/codex.sh'
        for flags in [['-s','read-only'],['--sandbox','read-only'],['--sandbox=read-only']]:
            result=subprocess.run(['sh',str(wrapper),'exec',*flags],
                env={**os.environ,'FACTORY_JOB_ID':'fixture'},capture_output=True,text=True)
            self.assertEqual(result.returncode,75)
            self.assertIn('deferred to the Lima coordinator',result.stderr)

    def test_inaccessible_review_is_distinct_from_rejected_code(self):
        self.assertTrue(inaccessible_review(dict(approved=False,summary='Unable to complete the review',
            issues=['bubblewrap could not create a user namespace'])))
        self.assertTrue(inaccessible_review(dict(approved=False,summary='Unable to review: file access failed because the shell could not start in the restricted environment.',issues=[])))
        self.assertFalse(inaccessible_review(dict(approved=False,summary='Candidate violates the caller ABI',
            issues=['The callee needs a float argument.'])))
        self.assertFalse(inaccessible_review(dict(approved=True,summary='Read files and approved.',
            issues=['Previous attempt had a namespace error.'])))


if __name__=='__main__':unittest.main()
