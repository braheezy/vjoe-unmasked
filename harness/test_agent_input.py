"""Large prompts must reach a slow CLI even across one-second polling timeouts."""
import hashlib,subprocess,sys,threading,unittest
from harness.decompctl import run_agent_process


class PromptDeliveryTests(unittest.TestCase):
    def test_large_prompt_reaches_delayed_reader_and_eof(self):
        prompt='large SDK evidence café\n'*100000
        result=run_agent_process([sys.executable,'-c',
            'import hashlib,sys,time;time.sleep(1.25);'
            'data=sys.stdin.buffer.read();print(hashlib.sha256(data).hexdigest())'],
            input=prompt,timeout=8,text=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
        self.assertEqual(result.returncode,0)
        self.assertEqual(result.stdout.strip(),hashlib.sha256(prompt.encode()).hexdigest())

    def test_deadline_still_terminates_slow_reader(self):
        with self.assertRaises(subprocess.TimeoutExpired):
            run_agent_process([sys.executable,'-c','import time;time.sleep(10)'],
                              input='x'*1000000,timeout=0.1,text=True,stdout=subprocess.PIPE)

    def test_cancellation_still_applies_during_startup(self):
        event=threading.Event();event.set()
        with self.assertRaisesRegex(RuntimeError,'interrupted'):
            run_agent_process([sys.executable,'-c','import time;time.sleep(10)'],
                              input='x'*1000000,timeout=8,text=True,abort_event=event,stdout=subprocess.PIPE)


if __name__=='__main__':unittest.main()
