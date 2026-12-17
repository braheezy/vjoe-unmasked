import hashlib
import tempfile
import unittest
from pathlib import Path

from tools.build import extract_dol


class ExtractionTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.iso = Path(temp.name) / 'game.iso'
        self.dol = Path(temp.name) / 'sys/main.dol'
        data = b'example executable'
        self.iso.write_bytes(bytes(0x420) + (0x430).to_bytes(4, 'big') + bytes(12) + data)
        self.expected = hashlib.sha1(data).hexdigest()

    def test_extract_and_preserve(self):
        extract_dol(self.iso, self.dol, self.expected)
        self.assertEqual(self.dol.read_bytes(), b'example executable')
        modified = self.dol.stat().st_mtime_ns
        extract_dol(self.iso, self.dol, self.expected)
        self.assertEqual(self.dol.stat().st_mtime_ns, modified)
        self.dol.write_bytes(b'existing')
        with self.assertRaisesRegex(SystemExit, 'differs'):
            extract_dol(self.iso, self.dol, self.expected)
        self.assertEqual(self.dol.read_bytes(), b'existing')

    def test_bad_input_never_written(self):
        with self.assertRaisesRegex(SystemExit, 'Unexpected executable'):
            extract_dol(self.iso, self.dol, '0' * 40)
        self.assertFalse(self.dol.exists())


class TransferTests(unittest.TestCase):
    def test_only_verified_transfer_replaces_the_host_output(self):
        from unittest.mock import patch
        from tools.decomp import collect

        with tempfile.TemporaryDirectory() as tmp:
            original = Path(tmp) / 'original.dol'
            output = Path(tmp) / 'build/main.dol'
            original.write_bytes(b'original')
            output.parent.mkdir()
            output.write_bytes(b'previous build')
            with patch('tools.decomp.run', side_effect=lambda *args, stdout: stdout.write(b'partial')):
                with self.assertRaisesRegex(SystemExit, 'transfer failed'):
                    collect(original, output)
            self.assertEqual(output.read_bytes(), b'previous build')
            with patch('tools.decomp.run', side_effect=lambda *args, stdout: stdout.write(original.read_bytes())):
                collect(original, output)
            self.assertEqual(output.read_bytes(), original.read_bytes())
