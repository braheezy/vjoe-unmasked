import hashlib
import json
from pathlib import Path
import tempfile
import unittest

from tools.generate_listings import generate


class ListingTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.config = self.root / "config/test"
        self.config.mkdir(parents=True)
        (self.config / "functions.json").write_text(json.dumps({
            "module": {"functions": {"Compiled": {
                "source": "src/module.c", "compiler": "prodg", "version": "3.9.3"}}}}))
        source = self.root / "src/module.c"
        source.parent.mkdir()
        source.write_text("INCLUDE_ASM(Stub)\n")
        self.split = self.root / "build/test/asm/module.s"
        self.split.parent.mkdir(parents=True)
        self.split.write_text(
            ".fn Compiled, global\n/* 80000000 00000000  4E 80 00 20 */ blr\n.endfn Compiled\n"
            ".fn Stub, global\nnop\n.endfn Stub\n"
            ".fn Kept, global\n# internal symbol\n.sym Label, global\nblr\n.endfn Kept\n"
            ".fn gap_01, local\nnop\n.endfn gap_01\n")
        self.kept = b"nofralloc\n# internal symbol\n.sym Label, global\nblr\n"
        (self.config / "retained_assembly.json").write_text(json.dumps({
            "module": {"Kept": {"assembly_sha256": hashlib.sha256(self.kept).hexdigest()}}}))
        self.out = self.root / "asm/generated/module"

    def test_reproduce_only_requested_listings_and_restore_missing_file(self):
        generate(self.root, "test")
        self.assertEqual({p.name for p in self.out.iterdir()}, {"Compiled.s", "Kept.s", "Stub.s"})
        self.assertEqual((self.out / "Compiled.s").read_text(), "nofralloc\nblr\n")
        self.assertEqual((self.out / "Kept.s").read_bytes(), self.kept)
        (self.out / "Stub.s").unlink()
        generate(self.root, "test")
        self.assertEqual((self.out / "Stub.s").read_text(), "nofralloc\nnop\n")

    def test_reject_changed_retained_assembly(self):
        self.split.write_text(self.split.read_text().replace("blr", "nop"))
        with self.assertRaisesRegex(ValueError, "Retained listing changed"):
            generate(self.root, "test")
        self.assertFalse((self.out / "Kept.s").exists())

    def test_reject_missing_compiled_function(self):
        self.split.write_text(self.split.read_text().replace("Compiled", "Other"))
        with self.assertRaisesRegex(ValueError, "missing function Compiled"):
            generate(self.root, "test")

