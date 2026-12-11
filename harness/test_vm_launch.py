import json,unittest,subprocess,tempfile
from pathlib import Path
from unittest.mock import patch
from harness.dashboard_vm import BuildVM

class LaunchPreflightTests(unittest.TestCase):
 def test_background_poll_slots_do_not_block_explicit_launch_preflight(self):
  with tempfile.TemporaryDirectory() as temp:
   bridge=BuildVM(Path(temp))
   bridge.read_slots.acquire();bridge.read_slots.acquire()
   result=subprocess.CompletedProcess([],0,stdout=json.dumps(dict(ok=True,value={'exists':True})),stderr='')
   with patch.object(bridge,'ssh_arguments',return_value=['ssh','guest','command']),patch('harness.dashboard_vm.subprocess.run',return_value=result):
    self.assertEqual(bridge.request('queue-present'),{'exists':True})
    with self.assertRaisesRegex(RuntimeError,'refresh is busy'):bridge.request('snapshot')
   bridge.read_slots.release();bridge.read_slots.release()
if __name__=='__main__':unittest.main()
