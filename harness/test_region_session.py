import sqlite3
import unittest
from types import SimpleNamespace
from harness.region_session import overlapping_work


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
