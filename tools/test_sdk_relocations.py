import os
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch
from tools.relink import apply_compiled_relocations,run_c_compiler,SDA_BASE,original_data_pool_address
from tools.relink import single_bss_pool_address, sdk_array_pool_address, isolated_mwcc_source

class SDKRelocationTests(unittest.TestCase):
    def test_dvd_read_requires_four_bytes_before_first_alarm(self):
        anchor, tail = "lbl_80318C48", "lbl_80318CB0"
        addresses = {anchor: 0x80318C48, tail: 0x80318CB0, "fn_801CCDF0": 0x801CCDF0}
        members = [("dvdReadCommands", 0, 60), ("dvdWorkaroundAlarm", 64, 40),
                   ("dvdTimeoutAlarm", 104, 40), ("dvdBreakAlarm", 144, 40),
                   ("dvdPreviousRead", 184, 12), ("dvdCurrentRead", 196, 12)]
        refs = [dict(type=kind, offset=site, addend=0, symbol_value=0)
                for kind, site in ((6, 34), (4, 38))]
        original = [dict(r, symbol_name=anchor, offset=r["offset"] + 128) for r in refs]
        owners = {name: [("data.o", ".bss", 8, 104, start)]
                  for name, start in ((anchor, 256), (tail, 360))}
        for first_alarm_offset, expected in ((64, addresses[anchor]), (60, None)):
            objects = [dict(section=".bss", type=1, name=name, size=size,
                            value=first_alarm_offset if name == "dvdWorkaroundAlarm" else start)
                       for name, start, size in members]
            with self.subTest(offset=first_alarm_offset), \
                 patch.object(Path, "read_bytes", return_value=b""), \
                 patch("tools.relink.read_elf_sections", return_value={".bss": dict(type=8, size=208)}), \
                 patch("tools.relink.read_elf_symbols", return_value=objects), \
                 patch("tools.relink.read_elf_relocations", return_value=original), \
                 patch("tools.relink.split_storage_definitions", return_value=owners):
                self.assertEqual(sdk_array_pool_address(Path("dvd.o"), Path("retail.o"), 128, 664,
                                                        addresses, refs, 0x801CCDF0), expected)

    def test_grouped_pad_bss_checks_members_owners_and_relocation_sites(self):
        anchor, tail = "lbl_80318E60", "lbl_80318E70"
        addresses = {anchor: 0x80318E60, tail: 0x80318E70, "fn_801CF7AC": 0x801CF7AC}
        members = [dict(section=".bss", type=1, name=name, value=start, size=size)
                   for name, start, size in [("PadType", 0, 16), ("PadOrigin", 16, 48), ("PadProbe", 64, 16)]]
        refs = [dict(type=t, offset=p, addend=0, symbol_value=0) for t, p in [(6, 6), (4, 34)]]
        original = [dict(r, symbol_name=anchor, offset=r["offset"]+128) for r in refs]
        owners = {anchor: [("main_data.o", ".bss", 8, 16, 256)],
                  tail: [("main_data.o", ".bss", 8, 112, 272)]}
        for label, objects, storage, sites, expected in [
            ("verified prefix", members, owners, refs, addresses[anchor]),
            ("shifted member", [*members[:2], dict(members[2], value=60)], owners, refs, None),
            ("different owner", members, dict(owners, **{tail: [("other.o", ".bss", 8, 112, 272)]}), refs, None),
            ("gap in original", members, dict(owners, **{tail: [("main_data.o", ".bss", 8, 112, 276)]}), refs, None),
            ("moved relocation", members, owners, [refs[0], dict(refs[1], offset=38)], None),
        ]:
            with self.subTest(label=label), patch.object(Path, "read_bytes", return_value=b""), \
                 patch("tools.relink.read_elf_sections", return_value={".bss": {"type": 8, "size": 80}}), \
                 patch("tools.relink.read_elf_symbols", return_value=objects), \
                 patch("tools.relink.read_elf_relocations", return_value=original), \
                 patch("tools.relink.split_storage_definitions", return_value=storage):
                self.assertEqual(sdk_array_pool_address(Path("c.o"), Path("retail.o"), 128, 812,
                                                        addresses, sites, 0x801CF7AC), expected)

    def test_isolated_array_requires_explicit_pointer_and_extent(self):
        pointer = "static u32 *const PadProbe = lbl_80318E70.probe;"
        self.assertEqual(isolated_mwcc_source(pointer), pointer)
        self.assertEqual(isolated_mwcc_source("/* Isolated MWCC BSS array [4]. */\n"+pointer),
                         "static u32 PadProbe[4];")
        with self.assertRaisesRegex(ValueError, "Unverified"):
            isolated_mwcc_source("/* Isolated MWCC BSS array [4]. */\n"+pointer.replace(".probe", ".origin"))
        with self.assertRaises(ValueError):
            isolated_mwcc_source("/* Isolated MWCC BSS array [unknown]. */\n"+pointer)

    def test_single_bss_pool_requires_unique_matching_storage_and_anchor(self):
        anchor = dict(symbol_name="buffer", symbol_value=0, addend=0, offset=2)
        pair = [dict(anchor, type=6), dict(anchor, type=4, offset=6)]
        obj = dict(section=".bss", type=1, name="buffer", value=0, size=32)
        sections = {".bss": dict(type=8, size=32), ".data": dict(type=1)}
        compiled, original, owner = map(Path, ("candidate.o", "original.o", "storage.o"))
        cases = [
            ("exact", [obj], [obj], pair, pair, 0x1000),
            ("wrong extent", [obj], [dict(obj, size=16)], pair, pair, None),
            ("two owners", [obj], [obj, obj], pair, pair, None),
            ("initialized owner", [obj], [dict(obj, section=".data")], pair, pair, None),
            ("two candidate objects", [obj, obj], [obj], pair, pair, None),
            ("original low half only", [obj], [obj], pair[1:], pair, None),
            ("candidate addend", [obj], [obj], pair, [pair[0], dict(pair[1], addend=4)], None),
        ]
        for label, emitted, definitions, original_refs, refs, expected in cases:
            with self.subTest(label=label), \
                 patch.object(Path, "read_bytes", return_value=b""), \
                 patch.object(Path, "read_text", return_value=json.dumps({"units": [{"object": str(owner)}]})), \
                 patch("tools.relink.read_elf_sections", return_value=sections), \
                 patch("tools.relink.read_elf_relocations", return_value=original_refs), \
                 patch("tools.relink.read_elf_symbols", side_effect=lambda path, *_: emitted if path == compiled else definitions):
                self.assertEqual(single_bss_pool_address(compiled, original, 0, 8, {"buffer": 0x1000}, refs), expected)

    def relocated(self,offset,text=None,address=None):
        text=bytearray(struct.pack('>II',0x80600000,0x4e800020)) if text is None else bytearray(text)
        row=dict(offset=offset,type=109,symbol_name='global',symbol_section='',addend=0)
        with patch('tools.relink.read_elf_relocations',return_value=[row]):
            apply_compiled_relocations(Path('test.o'),text,{'global':SDA_BASE-0x1234 if address is None else address})
        return text
    def test_mwcc_halfword_and_gnu_instruction_offsets_agree(self):
        expected=struct.pack('>II',0x806dedcc,0x4e800020)
        self.assertEqual(self.relocated(0),expected)
        self.assertEqual(self.relocated(2),expected)
    def test_integer_and_float_accesses_preserve_opcode_register_and_next_instruction(self):
        for instruction in (0x80600000,0x90600000,0xa0600000,0xd0200000,0x38600000):
            with self.subTest(instruction=hex(instruction)):
                original=struct.pack('>II',instruction,0x4e800020)
                expected=struct.pack('>II',instruction|(13<<16)|0xedcc,0x4e800020)
                self.assertEqual(self.relocated(2,original),expected)
    def test_final_instruction_and_invalid_offsets(self):
        self.assertEqual(self.relocated(2,struct.pack('>I',0x80600000)),struct.pack('>I',0x806dedcc))
        for offset in (1,3,8,10,-2):
            with self.subTest(offset=offset),self.assertRaises(ValueError):self.relocated(offset)
        with self.assertRaises(ValueError):self.relocated(2,address=SDA_BASE+0x8000)
    def test_local_literal_offsets_are_scoped_by_section(self):
        rows=[dict(offset=2,type=109,symbol_name='@1',symbol_section='.sdata2',
                   symbol_value=0,addend=0),
              dict(offset=6,type=4,symbol_name='@2',symbol_section='.rodata',
                   symbol_value=0,addend=0)]
        text=bytearray(struct.pack('>II',0xc8200000,0xc0220000))
        def mapping(*args,**kwargs):
            return {0:0x80339bd8 if kwargs['pool_section']=='.sdata2' else 0x80201234}
        with patch('tools.relink.read_elf_relocations',return_value=rows), \
             patch('tools.relink.map_local_rodata',side_effect=mapping):
            apply_compiled_relocations(Path('test.o'),text,{},original_object=Path('original.o'),original_size=8)
        self.assertEqual(text,struct.pack('>II',0xc82da578,0xc0221234))

    def test_data_pool_requires_complete_unambiguous_relocation_free_owner(self):
        pool = b"format %d\0\0\0"
        with tempfile.TemporaryDirectory() as directory:
            original = Path(directory) / "original.o"
            original.touch()
            compiled = Path(directory) / "compiled.o"
            owner = dict(name="message", section=".data", type=1, size=len(pool), value=0)
            reference = dict(offset=6, type=6, addend=0, symbol_section=".data",
                             symbol_name="message", symbol_value=0)
            for label, symbols, contents, data_refs, expected in (
                ("exact", [owner], pool, [], 0x1234),
                ("padding", [owner], pool[:-1] + b"x", [], None),
                ("extent", [dict(owner, size=len(pool)-1)], pool, [], None),
                ("relocation", [owner], pool, [dict(offset=0)], None),
                ("ambiguous", [owner, dict(owner, name="other")], pool, [], None),
            ):
                references = [reference, dict(reference, symbol_name="other")]
                def relocs(path, section):
                    if section == ".rela.text":
                        return references
                    return data_refs if path == original else []
                with self.subTest(label=label), \
                     patch("tools.relink.read_elf_sections", return_value={".data": {}}), \
                     patch("tools.relink.read_elf_symbols", return_value=symbols), \
                     patch("tools.relink.read_elf_relocations", side_effect=relocs), \
                     patch("tools.relink.read_elf_section_data", side_effect=[pool, contents]):
                    self.assertEqual(original_data_pool_address(
                        compiled, original, 0, 16, {"message": 0x1234, "other": 0x5678},
                        [reference]), expected)

    def test_short_mwcc_output_is_moved_and_removed_on_failure(self):
        with tempfile.TemporaryDirectory() as directory:
            original=Path.cwd();os.chdir(directory)
            try:
                target=Path('long')/'nested'/'result.o';target.parent.mkdir(parents=True)
                def compiled(args,**kwargs):
                    out=Path(args[args.index('-o')+1]);self.assertFalse(out.is_absolute());self.assertLess(len(str(out)),40);out.write_bytes(b'object')
                with patch('tools.relink.run',side_effect=compiled):run_c_compiler('wibo','mwcc',['-c'],'source.c',target,compiler='mwcc',env={})
                self.assertEqual(target.read_bytes(),b'object');self.assertFalse(list(Path('build').glob('mwcc-*.o')))
                with patch('tools.relink.run',side_effect=RuntimeError('compiler failed')),self.assertRaises(RuntimeError):
                    run_c_compiler('wibo','mwcc',[],'source.c',target,compiler='mwcc',env={})
                self.assertFalse(list(Path('build').glob('mwcc-*.o')))
            finally:os.chdir(original)

    def test_prodg_also_receives_short_output_paths(self):
        with tempfile.TemporaryDirectory() as directory:
            original=Path.cwd();os.chdir(directory)
            try:
                target=Path('very-long-output')/'result.o';target.parent.mkdir()
                def compiled(args,**kwargs):
                    output=Path(args[args.index('-o')+1])
                    self.assertFalse(output.is_absolute())
                    self.assertLess(len(str(output)),40)
                    output.write_bytes(b'pro-dg-object')
                with patch('tools.relink.run',side_effect=compiled):
                    run_c_compiler('wibo','ngccc',['-c'],'source.c',target,compiler='prodg',env={})
                self.assertEqual(target.read_bytes(),b'pro-dg-object')
                self.assertFalse(list(Path('build').glob('prodg-*.o')))
            finally:os.chdir(original)
