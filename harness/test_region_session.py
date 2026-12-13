import sqlite3
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from harness.region_session import archive_report, overlapping_work


class RegionReportTests(unittest.TestCase):
    def test_index_links_to_archived_report_once(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            workspace = root / "worker"
            index = root / "docs/research.md"
            index.parent.mkdir()
            index.write_text("# Research\n")
            report = Path("research/regions/sample/report.md")
            (workspace / report).parent.mkdir(parents=True)
            (workspace / report).write_text("Findings")
            for _ in range(2):
                self.assertEqual(archive_report(root, workspace, root, "sample"), report.as_posix())
            self.assertEqual(index.read_text().count("[sample](../research/regions/sample/report.md)"), 1)
            self.assertEqual((root / report).read_text(), "Findings")
            self.assertFalse((root / "research.md").exists())


class RegionOverlapTests(unittest.TestCase):
    def test_unrelated_claims_do_not_starve_reviewed_admission(self):
        c=sqlite3.connect(':memory:')
        self.addCleanup(c.close)
        c.execute('CREATE TABLE tasks (unit TEXT,status TEXT)')
        q=SimpleNamespace(connection=c)
        bounds={'unit':'game/ripple'}
        plan={'segments':[{'unit':'game/ripple'}]}
        c.execute('INSERT INTO tasks VALUES (?,?)',('unrelated/unit','claimed'))
        self.assertFalse(overlapping_work(q,bounds,plan))
        c.execute('INSERT INTO tasks VALUES (?,?)',('game/ripple','ready'))
        self.assertFalse(overlapping_work(q,bounds,plan))
        for status in ('claimed','submitted'):
            c.execute('UPDATE tasks SET status=? WHERE unit=?',(status,'game/ripple'))
            self.assertTrue(overlapping_work(q,bounds,plan))
        self.assertTrue(overlapping_work(q,{'unit':'old/owner'},plan))
