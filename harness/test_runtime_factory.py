import unittest
from harness.runtime_factory import exclusions

class AdmissionTests(unittest.TestCase):
    def test_ordinary_c(self):
        self.assertIsNone(exclusions(['nofralloc','li r3, 0','blr']))
        self.assertIsNone(exclusions(['stw r31, 8(r1)','mr r31, r3','lwz r31, 8(r1)','blr']))
    def test_assembly_contracts(self):
        self.assertIn('Hardware',exclusions(['mfmsr r3','blr']))
        self.assertIn('Nonstandard',exclusions(['lwz r3, 4(r31)','blr']))
        self.assertIn('Raw',exclusions(['.4byte 0','blr']))

    def test_researched_patch_slots_are_not_ordinary_c_even_when_blr_only(self):
        from harness.runtime_policy import assembly_only_reason
        for address in (0x801B26A0,0x801B26AC,0x801B26F8,0x801B26FC,0x801B3124,0x801B3184):
            self.assertIsNotNone(assembly_only_reason('runtime/debug_monitor_support',f'fn_{address:08X}'))
        self.assertIsNone(assembly_only_reason('runtime/debug_monitor_support','fn_801B0894'))
        self.assertIsNone(assembly_only_reason('game/example','fn_801B26AC'))

    def test_runtime_empty_body_requires_real_abi_investigation(self):
        from pathlib import Path
        import tempfile
        from unittest.mock import patch
        from harness.trivial import try_template
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);p=root/'asm/nonmatchings/runtime/example/Fn.s'
            p.parent.mkdir(parents=True);p.write_text('blr\n')
            with patch('harness.trivial.subprocess.run') as run:
                self.assertIsNone(try_template(root,root,dict(unit='runtime/example',function='Fn',compiler='prodg',version='3.9.3')))
            run.assert_not_called()

    def test_integration_refuses_approved_assembly_entry_before_any_mutation(self):
        import argparse
        from pathlib import Path
        from harness.decompctl import _integrate,IntegrationError
        with self.assertRaises(IntegrationError) as caught:
            _integrate(argparse.Namespace(unit='runtime/debug_monitor_support',function='fn_801B26AC'),Path('/unused'),None)
        self.assertTrue(caught.exception.candidate_rejected_after_restore)

    def test_discovery_ignores_retained_assembly_snippets(self):
        from pathlib import Path
        import tempfile
        from harness.decompctl import load_discovered_tasks
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary)
            config=root/'config/GVJE08';config.mkdir(parents=True)
            (config/'symbols.txt').write_text('fn_801B26AC = .text:0x801B26AC; // type:function size:0x4\n')
            (config/'functions.json').write_text('{}')
            asm=root/'asm/nonmatchings/runtime/debug_monitor_support/fn_801B26AC.s'
            asm.parent.mkdir(parents=True);asm.write_text('blr\n')
            self.assertEqual(load_discovered_tasks(root),[])

    def test_privileged_aliases_are_filtered_but_c_abi_register_moves_are_allowed(self):
        from harness.sdk_factory import assembly_requirements
        self.assertEqual(assembly_requirements(['mtdec r3','blr']),['mtdec'])
        self.assertEqual(assembly_requirements(['mfpvr r3','blr']),['mfpvr'])
        self.assertEqual(assembly_requirements(['mflr r0','mtlr r0','mtctr r3','mfcr r3','blr']),[])
