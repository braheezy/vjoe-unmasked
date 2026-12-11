import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from harness.decompctl import IntegrationError
from harness.group_integration import verify_unit


class GroupVerification(unittest.TestCase):
    def run_group(self, conflict):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            src = root / "src/unit.c"
            src.parent.mkdir()
            src.touch()
            manifest = root / "config/GVJE08/functions.json"
            manifest.parent.mkdir(parents=True)
            manifest.touch()
            checks = []

            def stage(args, workspace, queue):
                for path in (src, manifest):
                    path.write_text(path.read_text() + args.function)

            def check(command, **kwargs):
                if kwargs["stage"] == "check_replacement_bytes":
                    checks.append(src.read_text())
                    if conflict and "ab" in src.read_text():
                        raise IntegrationError(kwargs["stage"], "redefinition of struct Voice")

            results = []
            with patch("harness.group_integration._integrate", stage), patch(
                    "harness.group_integration.integration_command", check):
                verify_unit(root, None, "unit", list("abc"), 30, results)
            self.assertEqual(src.read_text(), manifest.read_text())
            return checks, src.read_text(), results

    def test_three_patches_share_one_unit_check(self):
        checks, source, _ = self.run_group(False)
        self.assertEqual(checks, ["abc"])
        self.assertEqual(source, "abc")

    def test_conflict_preserves_other_matches(self):
        _, source, results = self.run_group(True)
        self.assertEqual(source, "ac")
        self.assertEqual([name for _, name, error in results if error], ["b"])
