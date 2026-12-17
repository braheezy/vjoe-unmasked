import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from harness import build_pages


class PublicDashboardTests(unittest.TestCase):
    def test_export_matches_registered_source(self):
        rows = build_pages.inventory()
        with tempfile.TemporaryDirectory() as folder:
            output = Path(folder)
            with patch.object(build_pages, 'OUTPUT', output):
                build_pages.export_source()
            actual = set()
            files = {}
            for bundle in (output / 'source').rglob('*.json'):
                unit = bundle.relative_to(output / 'source').with_suffix('').as_posix()
                for name, entry in json.loads(bundle.read_text()).items():
                    actual.add((unit, name))
                    path = build_pages.ROOT / entry['path']
                    if path not in files:
                        files[path] = path.read_text().splitlines()
                    body = entry['code'].splitlines()
                    index = entry['line'] - 1
                    self.assertIn(name, body[0])
                    self.assertEqual(body, files[path][index:index + len(body)])
            expected = {(f['unit'], f['name']) for f in rows if f['status'] == 'integrated'}
            self.assertEqual(expected, actual)

    def test_history_matches_committed_inventory(self):
        points = build_pages.history(build_pages.ROOT)
        self.assertEqual([p['date'] for p in points], sorted({p['date'] for p in points}))
        rows = build_pages.inventory()
        compiled = [f for f in rows if f['status'] == 'integrated']
        self.assertEqual(points[-1]['registered_bytes'], sum(f['size'] for f in compiled))
        self.assertEqual(points[-1]['compiled'], len(compiled))
        self.assertEqual(points[-1]['named'], sum(f['named'] for f in rows))

    def test_public_batch_fields_have_no_submission_route(self):
        html = build_pages.public_html()
        self.assertIn('<fieldset id="run-fields" disabled>', html)
        self.assertIn('id="max-tasks"', html)
        self.assertIn('id="start-run" disabled', html)
        self.assertNotIn('<form id="run-form"', html)
        self.assertNotIn('/api/', html)
