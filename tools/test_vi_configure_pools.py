"""Exercise the VI table verifier with the native build's actual SDK object."""
from pathlib import Path
import struct
import tempfile
import unittest

from tools.relink import (read_elf_relocations, read_elf_sections, read_function_metadata,
                          read_symbol_addresses, vi_configure_pools)


class VIConfigurePoolTests(unittest.TestCase):
    def test_vi_init_checks_all_tap_bytes_before_the_dispatch_table(self):
        build = Path("build/GVJE08")
        unit = "dolphin/vi_pad_ai_ar_ax_dsp_card"
        name = "fn_801CDB5C"
        original = build / "obj" / (unit + ".o")
        candidate = build / "obj/src" / unit / (name + ".o")
        if not original.is_file() or not candidate.is_file():
            self.skipTest("Build the VIInit replacement first")
        addresses = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
        target = read_function_metadata(build / "asm" / (unit + ".s"))[name]

        def verify(obj):
            return vi_configure_pools(obj, original, target["offset"], target["size"],
                                      addresses, read_elf_relocations(obj, ".rela.text"))

        self.assertEqual(verify(candidate)["...data.0"], addresses["lbl_8024E858"])
        raw = bytearray(candidate.read_bytes())
        data = read_elf_sections(raw, candidate)[".data"]
        self.assertEqual(data["size"], 608)
        raw[data["offset"] + 448 + 2 * 24] ^= 1
        with tempfile.TemporaryDirectory() as directory:
            corrupt = Path(directory) / "wrong-tap.o"
            corrupt.write_bytes(raw)
            with self.assertRaisesRegex(ValueError, "timings"):
                verify(corrupt)

    def test_retail_data_and_table_relocations(self):
        build = Path("build/GVJE08")
        unit = "dolphin/vi_pad_ai_ar_ax_dsp_card"
        original = build / "obj" / (unit + ".o")
        candidates = [build / "obj/check" / unit / (name + ".o") for name in ("VIConfigure", "fn_801CE4D4")]
        candidate = next((path for path in candidates if path.is_file()), None)
        if not original.is_file() or candidate is None:
            self.skipTest("Build and check the native VIConfigure replacement first")
        addresses = read_symbol_addresses(Path("config/GVJE08/symbols.txt"))
        metadata = read_function_metadata(build / "asm" / (unit + ".s"))
        target = metadata.get("VIConfigure") or metadata["fn_801CE4D4"]

        def verify(obj):
            return vi_configure_pools(obj, original, target["offset"], target["size"],
                                      addresses, read_elf_relocations(obj, ".rela.text"))

        self.assertEqual(verify(candidate), {"...data.0": addresses["lbl_8024E858"],
                                             "...bss.0": addresses["lbl_80318D18"]})
        raw = candidate.read_bytes()
        sections = read_elf_sections(raw, candidate)
        with tempfile.TemporaryDirectory() as directory:
            corrupt = Path(directory) / "candidate.o"
            # The first table pointer still refers to a valid dispatcher instruction,
            # but switching its target would select the wrong timing mode.
            table = bytearray(raw)
            addend = sections[".rela.data"]["offset"] + 8
            struct.pack_into(">i", table, addend, struct.unpack_from(">i", table, addend)[0] + 4)
            corrupt.write_bytes(table)
            with self.assertRaisesRegex(ValueError, "timing table entries differ"):
                verify(corrupt)

            data = bytearray(raw)
            data[sections[".data"]["offset"] + 608] ^= 1
            corrupt.write_bytes(data)
            with self.assertRaisesRegex(ValueError, "diagnostic strings differ"):
                verify(corrupt)
