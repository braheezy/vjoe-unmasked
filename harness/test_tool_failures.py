import unittest

class ToolFailureTests(unittest.TestCase):
    def test_malformed_tool_call_does_not_pause_provider(self):
        import json
        from pathlib import Path
        import tempfile
        from harness.rate_limit import provider_failure
        with tempfile.TemporaryDirectory() as directory:
            events=Path(directory)/'events.jsonl'
            events.write_text(json.dumps({'type':'turn.failed','error':{'message':'stream disconnected before completion: error parsing tool call: invalid JSON'}}))
            self.assertIsNone(provider_failure(events,0))
            events.write_text(json.dumps({'type':'turn.failed','error':{'message':'stream disconnected before completion: connection reset'}}))
            self.assertEqual(provider_failure(events,0)[0],'provider_unavailable')
