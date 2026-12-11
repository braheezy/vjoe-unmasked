import json
import os
from pathlib import Path
import tempfile
import unittest
from harness.runner_housekeeping import prune_delivered
from harness.runner_protocol import sha


class RunnerHousekeepingTests(unittest.TestCase):
    def test_prunes_only_old_acknowledged_inputs_with_intact_result(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            for name in ('old','recent','unacknowledged','corrupt'):
                d=root/'jobs'/name;d.mkdir(parents=True)
                for sub in ('work','package'):
                    (d/sub).mkdir();(d/sub/'generated').write_text('generated')
                (d/'input.tar.gz').write_bytes(b'input')
                (d/'result.tar.gz').write_bytes(b'valuable result')
                (d/'job.log').write_text('valuable log')
                if name!='unacknowledged':
                    m=d/'delivered.json'
                    m.write_text(json.dumps({'sha256':sha(d/'result.tar.gz') if name!='corrupt' else 'bad'}))
                    os.utime(m,(200000 if name=='recent' else 1,)*2)
            self.assertEqual(prune_delivered(root,now=200000),1)
            old=root/'jobs/old'
            self.assertFalse((old/'work').exists())
            self.assertTrue((old/'result.tar.gz').exists())
            self.assertTrue((old/'job.log').exists())
            self.assertTrue((old/'delivered.json').exists())
            for name in ('recent','unacknowledged','corrupt'):
                self.assertTrue((root/'jobs'/name/'work/generated').exists())
            self.assertEqual(prune_delivered(root,now=200000),0)
