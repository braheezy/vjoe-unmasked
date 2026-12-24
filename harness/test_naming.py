import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from harness.decompctl import Queue, default_db, load_discovered_tasks
from harness.donor_session import publish
from harness.naming import prepare, verify_batch


class NamingTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.config = self.root / 'config/GVJE08'
        self.config.mkdir(parents=True)
        self.unit = 'game/entity_lookup'
        self.source = self.root / 'src/game/entity_lookup.c'
        self.source.parent.mkdir(parents=True)
        self.asm = self.root / 'asm/generated' / self.unit
        self.asm.mkdir(parents=True)
        self.rows = [
            dict(old='fn_80001000', name='firstStep', evidence='first'),
            dict(old='fn_80001004', name='nextStep', evidence='next'),
        ]
        names = [r['old'] for r in self.rows] + ['caller']
        self.source.write_text('void fn_80001000(void) {}\nvoid fn_80001004(void) {}\n'
                               'void caller(void) { fn_80001000(); fn_80001004(); }\n')
        (self.config / 'symbols.txt').write_text(''.join(
            f'{name} = .text:0x{0x80001000 + i*4:08X}; // type:function size:0x4\n'
            for i, name in enumerate(names)))
        for filename in ['symbol_aliases.json', 'compiler.json', 'retained_assembly.json']:
            (self.config / filename).write_text('{}')
        meta = dict(source='src/game/entity_lookup.c', compiler='prodg', version='3.9.3')
        (self.config / 'functions.json').write_text(json.dumps(
            {self.unit: dict(functions={name: meta for name in names})}))
        for name in names:
            (self.asm / (name + '.s')).write_text('blr\n')
        (self.asm / 'caller.s').write_text('bl fn_80001000\nbl fn_80001004\n')
        self.directory = self.root / 'build/GVJE08/harness/dashboard/runs/example'

    def test_preview_is_read_only_and_deduplicates_callers(self):
        before = self.source.read_bytes()
        changes, receipt = prepare(self.root, self.rows)
        self.assertEqual(receipt['checks'], ['caller', 'firstStep', 'nextStep'])
        self.assertEqual(self.source.read_bytes(), before)
        self.assertFalse(any(p.parts[0] == 'asm' for p in changes))
        self.assertIn(b'firstStep(); nextStep();', changes[self.source.relative_to(self.root)])

    def test_conflicts_abort_entire_batch(self):
        for bad in [self.rows[0], dict(self.rows[1], name='firstStep'),
                    dict(self.rows[1], name='while'), dict(self.rows[1], name='caller'), dict(self.rows[1], evidence='')]:
            with self.assertRaises(ValueError):
                prepare(self.root, [self.rows[0], bad])

    def test_mismatch_rolls_back_all_inputs(self):
        changes, receipt = prepare(self.root, self.rows)
        before = {p: (self.root / p).read_bytes() for p in changes}
        def mismatch(root, plan):
            self.assertIn('firstStep', self.source.read_text())
            raise ValueError('mismatch')
        with self.assertRaisesRegex(ValueError, 'mismatch'):
            publish(self.root, self.directory, changes, [self.unit], receipt, verifier=mismatch)
        self.assertEqual(before, {p: (self.root / p).read_bytes() for p in changes})
        self.assertFalse((self.directory / 'donor-transaction.json').exists())

    def test_one_build_and_history_preserved_despite_stale_listings(self):
        changes, receipt = prepare(self.root, self.rows)
        q = Queue(default_db(self.root))
        self.addCleanup(q.close)
        q.sync(self.root, self.unit)
        with q.connection:
            q.connection.execute("UPDATE tasks SET attempts=7 WHERE function='fn_80001000'")
        for row in self.rows:
            (self.asm / (row['name'] + '.s')).write_text('blr\n')
        for path in ['out/P-GVJE/sys/main.dol', 'build/GVJE08/main.dol']:
            file = self.root / path
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_bytes(b'')
        with patch('harness.naming.subprocess.run') as build, \
             patch('harness.naming.EXPECTED_DOL', 'da39a3ee5e6b4b0d3255bfef95601890afd80709'), \
             patch('harness.naming.check_replacement', return_value=True) as check:
            publish(self.root, self.directory, changes, [self.unit], receipt, verifier=verify_batch)
        build.assert_called_once()
        self.assertEqual(check.call_count, 3)
        self.assertEqual({t['function'] for t in load_discovered_tasks(self.root)}, set(receipt['checks']))
        self.assertEqual(dict(q.connection.execute('SELECT function, attempts FROM tasks')),
                         {'firstStep': 7, 'nextStep': 0, 'caller': 0})
        self.assertTrue((self.root / 'research/naming/verified/example.json').exists())
