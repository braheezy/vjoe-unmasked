"""Safety boundaries for a direct float load from a grouped rodata symbol."""
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

from tools.relink import map_local_rodata


class GroupedLiteralMappingTests(unittest.TestCase):
    def mapping(self, opcodes=(48,), symbol_size=24, relocations=(), ambiguous=False, addend=0,
                compiled_section=".rodata", original_section=".rodata", relocation_type=4, relocation_offset=2, other_relocation_type=4):
        with tempfile.TemporaryDirectory() as directory:
            compiled, original = (Path(directory)/name for name in ('compiled.o','original.o'))
            original.write_bytes(b'fixture')
            literal=struct.pack('>f',1.0)
            symbols=[dict(name='group',value=0,size=symbol_size,section=original_section)]
            addresses={'group':0x80200788}
            pool=literal+(bytes(4) if symbol_size==8 else bytes(range(1,21)))
            refs=[dict(type=relocation_type,offset=i*4+relocation_offset,symbol_name='group',symbol_section=original_section,
                       symbol_index=0,addend=addend) for i in range(len(opcodes))]
            words=list(opcodes)
            if ambiguous:
                symbols.append(dict(name='other',value=len(pool),size=24,section=original_section))
                pool+=literal+bytes(range(1,21)); addresses['other']=0x80200800
                refs.append(dict(type=other_relocation_type,offset=len(words)*4+2,symbol_name='other',
                                 symbol_section=original_section,symbol_index=1,addend=0))
                words.append(48)
            original_text=b''.join(struct.pack('>I',op<<26) for op in words)

            def section(path,name):
                if path==compiled: return literal if name==compiled_section else struct.pack('>I',48<<26)
                return pool if name==original_section else original_text

            def relocs(path,name):
                if path==compiled: return []
                return refs if name=='.rela.text' else list(relocations)

            with patch('tools.relink.read_elf_section_data',side_effect=section), \
                 patch('tools.relink.read_elf_relocations',side_effect=relocs), \
                 patch('tools.relink.read_elf_sections',return_value={original_section:{}}), \
                 patch('tools.relink.read_elf_symbols',return_value=symbols):
                return map_local_rodata(compiled,[dict(type=relocation_type,offset=relocation_offset,symbol_value=0,addend=0)],
                    original,0,len(original_text),addresses,pool_section=compiled_section)

    def test_small_data_and_cross_section_constants(self):
        for compiled in ('.rodata','.sdata','.sdata2'):
            for original in ('.rodata','.sdata','.sdata2'):
                for kind,offset in ((4,2),(32,2),(109,0),(109,2)):
                    with self.subTest(compiled=compiled,original=original,kind=kind,offset=offset):
                        self.assertEqual(self.mapping(compiled_section=compiled,
                            original_section=original,relocation_type=kind,relocation_offset=offset),
                            {0:0x80200788})

    def test_small_data_does_not_relax_ambiguity_or_relocation_checks(self):
        for section in ('.sdata','.sdata2'):
            with self.subTest(section=section):
                with self.assertRaisesRegex(ValueError,'found 2'):
                    self.mapping(compiled_section=section,ambiguous=True)
                with self.assertRaisesRegex(ValueError,'found 0'):
                    self.mapping(original_section=section,relocations=({'offset':0},))

    def test_equal_constants_in_different_address_modes_are_not_ambiguous(self):
        self.assertEqual(self.mapping(ambiguous=True,other_relocation_type=109),{0:0x80200788})
        self.assertEqual(self.mapping(ambiguous=True,relocation_type=109,other_relocation_type=4),{0:0x80200788})

    def test_direct_original_lfs_proves_group_prefix(self):
        self.assertEqual(self.mapping(),{0:0x80200788})

    def test_pointer_load_is_not_float_width_evidence(self):
        with self.assertRaisesRegex(ValueError,'found 0'):
            self.mapping(opcodes=(32,))

    def test_mixed_original_load_widths_remain_rejected(self):
        with self.assertRaisesRegex(ValueError,'found 0'):
            self.mapping(opcodes=(48,50))

    def test_relocated_prefix_is_not_a_literal(self):
        with self.assertRaisesRegex(ValueError,'found 0'):
            self.mapping(relocations=({'offset':0},))

    def test_equal_prefixes_at_two_addresses_remain_ambiguous(self):
        with self.assertRaisesRegex(ValueError,'found 2'):
            self.mapping(ambiguous=True)

    def test_interior_addends_stay_unsupported(self):
        with self.assertRaisesRegex(ValueError,'found 0'):
            self.mapping(addend=4)

    def test_existing_zero_alignment_padding_still_matches(self):
        self.assertEqual(self.mapping(symbol_size=8),{0:0x80200788})


if __name__=='__main__':
    unittest.main()
