import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from harness.sdk_factory import assembly_requirements, plan
from harness.decompctl import sdk_donor_hints


class SDKFactoryTests(unittest.TestCase):
    def test_dsp_program_sources_stay_in_private_snapshots(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            unit = 'dolphin/example'
            asm = root / 'build/GVJE08/asm/dolphin/example.s'
            asm.parent.mkdir(parents=True)
            asm.write_text('.fn New, global\nblr\n.endfn New\n')
            candidates = [dict(target=dict(unit=unit, name='New'), snapshot='c'*64,
                               donor='mkdd', source=source)
                          for source in ('libs/dolphin/os/OSAudioSystem.c', 'libs/dolphin/card/CARDUnlock.c')]
            with patch('harness.sdk_factory.donor_units', return_value=[unit]):
                changes, report = plan(root, scan={'candidates': candidates})
            self.assertFalse(any(p.parts[0] == 'research' for p in changes))
            hints = report['modules'][0]['donor_hints']['New']
            self.assertEqual([h['source'] for h in hints], [c['source'] for c in candidates])
            self.assertTrue(all('reference' not in h for h in hints))

    def test_hardware_is_excluded_but_normal_scalar_loops_are_admitted(self):
        self.assertEqual(assembly_requirements(['nofralloc','lwz r3,0(r3)','bdnz .L_loop','blr']),[])
        self.assertEqual(assembly_requirements(['psq_l f0,0(r3),0,0','mtspr GQR6,r3']),['mtspr','psq_l'])
        self.assertEqual(assembly_requirements(['dcbf 0,r3','sync']),['dcbf','sync'])

    def test_admission_preserves_existing_c_and_is_idempotent(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);unit='dolphin/example'
            source=root/'src'/f'{unit}.c';source.parent.mkdir(parents=True)
            source.write_text('#include "include_asm.h"\nint Existing(void) { return 7; }\n')
            original=source.read_text()
            asm=root/'build/GVJE08/asm'/f'{unit}.s';asm.parent.mkdir(parents=True)
            asm.write_text('.fn Existing, global\nli r3,7\nblr\n.endfn Existing\n'
                           '.fn New, global\nli r3,1\nblr\n.endfn New\n'
                           '.fn Hardware, global\npsq_l f0,0(r3),0,0\nblr\n.endfn Hardware\n')
            with patch('harness.sdk_factory.donor_units',return_value=[unit]):
                changes,report=plan(root)
                self.assertEqual(report['added_functions'],1)
                self.assertEqual(report['excluded_functions'],1)
                self.assertTrue(changes[Path('src')/f'{unit}.c'].decode().startswith(original))
                for path,data in changes.items():
                    target=root/path;target.parent.mkdir(parents=True,exist_ok=True);target.write_bytes(data)
                changes,report=plan(root)
                self.assertFalse(changes)
                self.assertEqual(report['added_functions'],0)
                with self.assertRaises(ValueError):plan(root,['dolphin/unclassified'])

    def test_references_are_optional_and_available_to_normal_worker_context(self):
        import json
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary)
            self.assertEqual(sdk_donor_hints(root,'game/example','Fn'),[])
            path=root/'research/sdk/factory/admission.json';path.parent.mkdir(parents=True)
            hint={'donor':'mkdd','donor_name':'Example','reference':'research/sdk/factory/references/example.c'}
            path.write_text(json.dumps({'modules':[{'unit':'dolphin/example','donor_hints':{'Fn':[hint]}}]}))
            self.assertEqual(sdk_donor_hints(root,'dolphin/example','Fn'),[hint])
            self.assertEqual(sdk_donor_hints(root,'dolphin/example','Other'),[])

    def test_mwcc_leaf_template_uses_ordinary_byte_gate_before_promotion(self):
        import subprocess
        from harness.trivial import try_template
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary)
            for path,data in [('src/dolphin/example.c','source'),('config/GVJE08/functions.json','{}'),
                              ('asm/generated/dolphin/example/Fn.s','li r3, 1\nblr\n')]:
                p=root/path;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(data)
            row=dict(unit='dolphin/example',function='Fn',compiler='mwcc',version='1.2.5n')
            with patch('harness.trivial.subprocess.run',return_value=subprocess.CompletedProcess([],0)) as compiled:
                result=try_template(root,root,row)
            self.assertEqual(result['byte_check'],'MATCH')
            self.assertEqual([c.args[0][2] for c in compiled.call_args_list],['init','try','promote'])
            self.assertIn('1.2.5n',compiled.call_args_list[1].args[0])
            self.assertEqual((root/'config/GVJE08/functions.json').read_text(),'{}')

    def test_setup_can_queue_for_integration_lock_without_changing_default(self):
        from harness.decompctl import coordinator_lock
        import fcntl
        with tempfile.TemporaryDirectory() as temporary:
            with patch('harness.decompctl.fcntl.flock') as lock:
                with coordinator_lock(Path(temporary),wait=True):pass
                self.assertEqual(lock.call_args_list[0].args[1],fcntl.LOCK_EX)
            with patch('harness.decompctl.fcntl.flock') as lock:
                with coordinator_lock(Path(temporary)):pass
                self.assertEqual(lock.call_args_list[0].args[1],fcntl.LOCK_EX|fcntl.LOCK_NB)

    def test_empty_sdk_body_does_not_invent_no_argument_abi(self):
        from harness.trivial import try_template
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);p=root/'asm/generated/dolphin/example/Fn.s'
            p.parent.mkdir(parents=True);p.write_text('blr\n')
            with patch('harness.trivial.subprocess.run') as compiled:
                self.assertIsNone(try_template(root,root,dict(unit='dolphin/example',function='Fn',compiler='mwcc',version='1.2.5n')))
            compiled.assert_not_called()

    def test_donor_call_hints_use_current_canonical_symbols(self):
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);unit='dolphin/example'
            symbols=root/'config/GVJE08/symbols.txt';symbols.parent.mkdir(parents=True)
            symbols.write_text('fn_Callee = .text:0x80001000; // type:function size:0x4\n')
            asm=root/'build/GVJE08/asm'/f'{unit}.s';asm.parent.mkdir(parents=True)
            asm.write_text('.fn Target, global\nblr\n.endfn Target\n')
            scan={'candidates':[dict(target=dict(unit=unit,name='Target'),resolved_calls=[dict(symbol='DonorCallee',address=0x80001000)])]}
            with patch('harness.sdk_factory.donor_units',return_value=[unit]):_,report=plan(root,scan=scan)
            hint=report['modules'][0]['donor_hints']['Target'][0]
            self.assertEqual(hint['resolved_calls'][0]['canonical_name'],'fn_Callee')
            self.assertEqual(hint['resolved_calls'][0]['symbol'],'DonorCallee')
            import json
            p=root/'research/sdk/factory/admission.json';p.parent.mkdir(parents=True);p.write_text(json.dumps(report))
            symbols.write_text('RenamedCallee = .text:0x80001000; // type:function size:0x4\n')
            current=sdk_donor_hints(root,unit,'Target')[0]
            self.assertEqual(current['resolved_calls'][0]['canonical_name'],'RenamedCallee')
