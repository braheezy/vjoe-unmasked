"""Route remote agent launches and provider failures through the batch gate."""
import os
from pathlib import Path
import time
import urllib.error
import uuid

from harness.runner import Client


class RemoteCooldown:
    def __init__(self, abort_event):
        self.abort_event = abort_event
        self.client = Client(os.environ['FACTORY_COORDINATOR'],
                             Path(os.environ['FACTORY_TOKEN_FILE']), os.environ.get('RUNNER_CA'))
        self.path = '/v1/jobs/' + os.environ['FACTORY_JOB_ID'] + '/admission'
        self.lease = os.environ['FACTORY_JOB_LEASE']

    def request(self, op, **parameters):
        request = {'id': uuid.uuid4().hex, 'op': op, **parameters}
        while True:
            if self.abort_event.is_set():
                raise RuntimeError('Runner stopping; preserving this attempt')
            try:
                result = self.client.request(self.path, request, lease=self.lease)
                if result.get('error'):
                    raise RuntimeError(result['error'])
                if not result.get('pending'):
                    return result['value']
            except urllib.error.HTTPError as error:
                if error.code in {401, 409}:
                    raise OSError('Remote agent admission revoked; preserving work') from error
            except OSError:
                # The parent maintains the lease and terminates disconnected jobs.
                pass
            time.sleep(1)

    def wait(self):
        return self.request('wait')

    def failed(self, kind, message, generation):
        return self.request('failed', kind=kind, message=message, generation=generation)
