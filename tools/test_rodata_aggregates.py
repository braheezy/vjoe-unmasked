"""Whole-table relocation checks for compiler-local array initializers."""
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

from tools.relink import map_local_rodata, takes_absolute_address


class ArrayLiteralTests(unittest.TestCase):
    def map_table(self, payload, owners, *, source_section=".rodata", target_section=".rodata",
                  compiled_relocs=(), original_relocs=(), compiled_low_base=9, original_low_base=9,
                  addend=0, owner_type=1):
        with tempfile.TemporaryDirectory() as directory:
            original, compiled = (Path(directory) / f for f in ("original.o", "compiled.o"))
            original.touch()
            def code(low_base):
                return struct.pack(">II", 0x3d200000, 0x38000000 | (10 << 21) | (low_base << 16))
            def refs(index, name, section):
                return [dict(type=kind, offset=8 * index + pos, symbol_index=index, symbol_value=0,
                             symbol_name=name, symbol_section=section, addend=addend if name else 0)
                        for kind, pos in [(6, 2), (4, 6)]]
            original_refs, symbols, addresses = [], [], {}
            data = b""
            for i, content in enumerate(owners):
                name = f"table_{i}"
                addresses[name] = 0x8020D6AC + len(data)
                symbols.append(dict(name=name, value=len(data), size=len(content), type=owner_type, section=target_section))
                original_refs.extend(refs(i, name, target_section))
                data += content
            def section(path, name):
                if name == ".text":
                    return code(compiled_low_base) if path == compiled else code(original_low_base) * len(owners)
                return payload if path == compiled else data
            def relocations(path, name):
                if name == ".rela.text":
                    return original_refs
                return compiled_relocs if path == compiled else original_relocs
            with patch('tools.relink.read_elf_section_data', side_effect=section), \
                 patch('tools.relink.read_elf_relocations', side_effect=relocations), \
                 patch('tools.relink.read_elf_sections', return_value={target_section: {}}), \
                 patch('tools.relink.read_elf_symbols', return_value=symbols):
                return map_local_rodata(compiled, refs(0, "", source_section), original, 0,
                                        8 * len(owners), addresses, pool_section=source_section)

    def test_entire_table_and_padding(self):
        for size in (10, 16, 22):
            with self.subTest(size=size):
                data = bytes(range(size - 2)) + b"\x00\x00"
                self.assertEqual(self.map_table(data, [data]), {0: 0x8020D6AC})
                for wrong in (data[:-2], data + bytes(2), data[:-1] + b"x"):
                    with self.assertRaises(ValueError):
                        self.map_table(data, [wrong])

    def test_ambiguity_relocations_and_address_evidence(self):
        data = bytes(range(16))
        with self.assertRaisesRegex(ValueError, "found 2"):
            self.map_table(data, [data, data])
        for options in (dict(compiled_relocs=[dict(offset=12)]), dict(original_relocs=[dict(offset=12)]),
                        dict(source_section=".sdata"), dict(target_section=".sdata2"), dict(addend=4),
                        dict(owner_type=0), dict(compiled_low_base=8), dict(original_low_base=8)):
            with self.subTest(options=options), self.assertRaises(ValueError):
                self.map_table(data, [data], **options)

    def test_absolute_table_address_instructions(self):
        high = 0x3D200000  # lis r9, 0
        low = 0x39490000   # addi r10, r9, 0
        ha = {"type": 6, "offset": 2}
        lo = {"type": 4, "offset": 6}
        code = struct.pack(">II", high, low)
        self.assertTrue(takes_absolute_address(code, [lo, ha]))
        for words, references in (
            ((low, high), [{"type": 4, "offset": 2}, {"type": 6, "offset": 6}]),
            ((high, low), [ha]),
            ((high, low), [lo]),
            ((high, low), [ha, {"type": 4, "offset": 4}]),
            ((high, 0x81490000), [ha, lo]),  # lwz r10, 0(r9)
            ((0x3D290000, low), [ha, lo]),  # addis r9, r9, 0
        ):
            with self.subTest(words=words, references=references):
                self.assertFalse(takes_absolute_address(struct.pack(">II", *words), references))

    def test_table_base_cannot_cross_an_overwrite_or_branch(self):
        ha = {"type": 6, "offset": 2}
        lo = {"type": 4, "offset": 10}
        for middle, expected in ((0x81490000, True),   # lwz r10, 0(r9)
                                 (0x81290000, False),  # lwz r9, 0(r9)
                                 (0x48000008, False)): # branch past addi
            with self.subTest(middle=hex(middle)):
                code = struct.pack(">III", 0x3D200000, middle, 0x39490000)
                self.assertEqual(takes_absolute_address(code, [ha, lo]), expected)
