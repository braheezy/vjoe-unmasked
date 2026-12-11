import unittest
from pathlib import Path
from unittest.mock import patch
from tools.relink import map_local_jump_tables

class JumpTableTests(unittest.TestCase):
    def map(self, delta=0, duplicate=False, missing=False):
        c,o=Path('c.o'),Path('o.o')
        syms={c:[dict(name='@0',value=0,size=8)],o:[dict(name='table',value=0,size=8)]}
        ref=dict(offset=2,type=6,symbol_section='.data',symbol_index=0,symbol_name='@0',symbol_value=0,addend=0)
        refs=[dict(ref,symbol_name='table')];addresses=dict(fn=0x80001000,table=0x80200000)
        if duplicate:
            syms[o].append(dict(name='other',value=0,size=8));refs.append(dict(ref,symbol_index=1,symbol_name='other'));addresses['other']=0x80200008
        def relocs(p,s):
            if s=='.rela.text':return refs
            return [dict(offset=i*4,type=1,symbol_section='.text',symbol_value=0,symbol_name='fn',addend=v) for i,v in enumerate(([4,8+delta] if p==c else [4] if missing else [4,8]))]
        with patch.object(Path,'read_bytes',return_value=b''),patch('tools.relink.read_elf_sections',return_value={}),patch('tools.relink.read_elf_symbols',side_effect=lambda p,*_:syms[p]),patch('tools.relink.read_elf_section_data',side_effect=lambda p,s:bytes(16 if s=='.text' else 8)),patch('tools.relink.read_elf_relocations',side_effect=relocs):
            return map_local_jump_tables(c,[ref],o,0,16,addresses,0x80001000)
    def test_exact(self):
        self.assertEqual(self.map(),{0:0x80200000})
    def test_invalid(self):
        for args in (dict(delta=4),dict(delta=64),dict(duplicate=True),dict(missing=True)):
            with self.subTest(args=args),self.assertRaises(ValueError):self.map(**args)
