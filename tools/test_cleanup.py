from contextlib import closing
import hashlib
from pathlib import Path
import shutil
import sqlite3
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

from tools import cleanup


class CleanupTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.harness = self.root / "build/GVJE08/harness"
        self.harness.mkdir(parents=True)
        self.output = self.root / "archive"
        self.output.mkdir()
        with self.database("queue.sqlite3") as db:
            db.execute("CREATE TABLE tasks(status, focused_run_id)")
            db.execute("INSERT INTO tasks VALUES ('integrated', NULL)")
        fields = patch.multiple(cleanup, ROOT=self.root, HARNESS=self.harness)
        fields.start()
        self.addCleanup(fields.stop)

    def database(self, name):
        return closing(sqlite3.connect(self.harness / name, isolation_level=None))

    def job(self, status):
        name = "a" * 32
        job = self.harness / "remote/jobs" / name
        (job / "received").mkdir(parents=True)
        (job / "input.tar.gz").write_bytes(b"input")
        (job / "result.tar.gz").write_bytes(b"result")
        with self.database("remote/runners.sqlite3") as db:
            db.execute("CREATE TABLE jobs(id, kind, state, input_sha, result_sha)")
            db.execute("INSERT INTO jobs VALUES (?, 'match', ?, ?, ?)",
                       (name, status, hashlib.sha256(b"input").hexdigest(),
                        hashlib.sha256(b"result").hexdigest()))
        return job

    def test_preview_preserves_received_data(self):
        job = self.job("accepted")
        cleanup.retire("jobs", None)
        self.assertTrue((job / "received").exists())
        self.assertTrue((job / "input.tar.gz").exists())

    def test_unacknowledged_job_is_excluded(self):
        self.job("returned")
        self.assertEqual(cleanup.select(self.harness, "jobs"), ([], []))

    def test_pending_transaction_blocks_preview_before_coordinator_recovery(self):
        marker = self.harness / "dashboard/runs/test/region-transaction.json"
        marker.parent.mkdir(parents=True)
        marker.write_text("{}")
        with self.assertRaisesRegex(RuntimeError, "Pending factory transaction"):
            cleanup.check_idle(self.harness)

    def test_verified_legacy_receipt_is_preserved(self):
        run = self.harness / "dashboard/runs/example"
        run.mkdir(parents=True)
        (run / "run.json").write_text('{"status":"completed"}')
        marker = run / "canonical-transaction.json"
        marker.write_text('{"state":"verified"}')
        cleanup.check_idle(self.harness)
        self.assertTrue(marker.exists())
        marker.write_text('{"state":"verifying"}')
        with self.assertRaisesRegex(RuntimeError, "Pending factory transaction"):
            cleanup.check_idle(self.harness)

    @unittest.skipUnless(sys.platform == "linux" and shutil.which("zstd"), "VM archive tools")
    def test_archive_round_trip(self):
        original = self.harness / "baselines/batch-example/a file"
        original.parent.mkdir(parents=True)
        original.write_bytes(b"test data")
        cleanup.retire("baselines", self.output)
        self.assertFalse(original.exists())
        archive = self.output / "baselines.tar.zst"
        receipt = self.output / "baselines.tar.sha256"
        self.assertEqual(receipt.read_text().split(), [cleanup.sha256(archive), archive.name])
        subprocess.run(["tar", "--zstd", "-xf", archive, "-C", self.output], check=True)
        self.assertEqual((self.output / original.relative_to(self.root)).read_bytes(), b"test data")

    def test_corrupt_result_preserves_input(self):
        job = self.job("accepted")
        (job / "result.tar.gz").write_bytes(b"bad")
        with self.assertRaisesRegex(ValueError, "accepted result"):
            cleanup.retire("jobs", self.output)
        self.assertTrue((job / "input.tar.gz").exists())

    def test_failed_archive_keeps_original(self):
        job = self.job("accepted")
        with patch.object(cleanup, "archive", side_effect=ValueError("mismatch")):
            with self.assertRaisesRegex(ValueError, "mismatch"):
                cleanup.retire("jobs", self.output)
        self.assertTrue((job / "input.tar.gz").exists())
        self.assertTrue((job / "received").is_dir())

    def test_changed_reservation_prevents_removal(self):
        job = self.job("accepted")

        def reserve(*args):
            with self.database("queue.sqlite3") as db:
                db.execute("UPDATE tasks SET focused_run_id='another-run'")

        with patch.object(cleanup, "archive", side_effect=reserve):
            with self.assertRaisesRegex(RuntimeError, "reserved"):
                cleanup.retire("jobs", self.output)
        self.assertTrue((job / "received").is_dir())

    def test_retains_job_receipt(self):
        job = self.job("accepted")
        with patch.object(cleanup, "archive") as archive:
            cleanup.retire("jobs", self.output)
            archive.assert_called_once()
        self.assertEqual((job / "result.tar.gz").read_bytes(), b"result")
        self.assertFalse((job / "input.tar.gz").exists())
        self.assertFalse((job / "received").exists())
        self.assertEqual(cleanup.select(self.harness, "jobs"), ([], []))

    def test_redirect_and_nested_git_are_rejected(self):
        job = self.job("accepted")
        (job / "received/.git").touch()
        with self.assertRaisesRegex(ValueError, "Git checkout"):
            cleanup.retire("jobs", self.output)
        (self.harness.parent / "permuter").symlink_to(self.output)
        with self.assertRaisesRegex(ValueError, "redirected"):
            cleanup.retire("permuter", self.output)
