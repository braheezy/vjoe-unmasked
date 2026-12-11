"""Saved imports stay compiler-pinned, isolated, and resumable."""
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from harness.donor_fast import add_definition, preparations, saved_scan, prepare, isolated_context, absolute_externs, review_candidates


class FastImportTests(unittest.TestCase):
    def test_prepared_review_retry_rejects_changed_workspace(self):
        from harness.donor_fast import prepared_proposal,digest
        from harness.decompctl import source_patch
        with tempfile.TemporaryDirectory() as temporary:
            directory=Path(temporary);workspace=directory/'checks'
            manifest=Path('config/GVJE08/functions.json');source=Path('src/dolphin/example.c')
            baseline={manifest:b'{}',source:None};proposed={manifest:b'{"candidate":1}',source:b'void Fn(void) {}\n'}
            for path,data in baseline.items():
                if data is not None:
                    f=directory/'baseline'/path;f.parent.mkdir(parents=True,exist_ok=True);f.write_bytes(data)
            for path,data in proposed.items():
                for base in (directory/'proposed',workspace):
                    f=base/path;f.parent.mkdir(parents=True,exist_ok=True);f.write_bytes(data)
            (directory/'baseline.json').write_text(json.dumps({str(p):digest(d) if d is not None else None for p,d in baseline.items()}))
            (directory/'import.json').write_text(json.dumps(dict(imports=[dict(unit='dolphin/example',function='Fn')],deferred=[])))
            patch=source_patch(workspace,workspace,paths=proposed,before_files={p:d for p,d in baseline.items() if d is not None})
            (directory/'import.patch').write_text(patch)
            self.assertEqual(len(prepared_proposal(directory)[3]),1)
            (workspace/source).write_text('void Fn(void) { /* changed */ }\n')
            with self.assertRaises(ValueError):prepared_proposal(directory)

    def test_anchored_callees_use_current_function_names_without_renaming_symbols(self):
        from harness.donor_fast import resolved_callee_names
        with tempfile.TemporaryDirectory() as temporary:
            root=Path(temporary);p=root/'config/GVJE08/symbols.txt';p.parent.mkdir(parents=True)
            original='fn_801C0D3C = .text:0x801C0D3C; // type:function size:0x14\n'
            p.write_text(original)
            c=dict(resolved_calls=[dict(symbol='OSDisableInterrupts',address=0x801C0D3C)])
            self.assertEqual(resolved_callee_names(root,c),{'OSDisableInterrupts':'fn_801C0D3C'})
            self.assertEqual(p.read_text(),original)
            c['resolved_calls'].append(dict(symbol='OSDisableInterrupts',address=0x801C0000))
            with self.assertRaises(ValueError):resolved_callee_names(root,c)

    def test_review_does_not_duplicate_the_compiler_matrix(self):
        row=dict(target=dict(unit='dolphin/os',name='Target'),source='source.c',donor='mkdd',
                 alternatives=['large compiler recipe'*10000]*12,effective_flags=['many flags'])
        selected=review_candidates([dict(candidate=row)],[dict(unit='dolphin/os',function='Target')])
        self.assertEqual(selected,[dict(target=row['target'],source='source.c',donor='mkdd')])

    def test_absolute_donor_hardware_declarations_survive_context_extraction(self):
        code='volatile unsigned int Registers[8] : 0xCC006C00;\nstruct Bits {\nunsigned value : 0x10;\n};\n'
        result=absolute_externs(code)
        self.assertIn('extern volatile unsigned int Registers[8] : 0xCC006C00;',result)
        self.assertIn('unsigned value : 0x10;',result)
        self.assertNotIn('extern unsigned value',result)

    def test_donor_types_keep_their_semantics_and_unrelated_prototypes_are_removed(self):
        code=('typedef signed long s32;\ntypedef void (*Handler)(s32);\n'
              'extern void Unused(Handler h);\nextern volatile s32 Registers[4] : 0xCC000000;\n'
              's32 Donor(void) { return Registers[0]; }\n')
        result=isolated_context(code,'Donor','fn_80000000')
        self.assertIn('typedef signed long sdk_fn_80000000_s32;',result)
        self.assertIn('extern volatile sdk_fn_80000000_s32 sdk_fn_80000000_Registers[4]',result)
        self.assertNotIn('Unused',result)

    def test_scan_id_cannot_escape_run_directory(self):
        for value in ('../scan', 'a'*31, None):
            with self.assertRaises(ValueError):
                saved_scan(Path('/unused'), value)

    def test_only_exact_assigned_profile_candidates_are_selected(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp); config=root/'config/GVJE08'; config.mkdir(parents=True)
            (config/'functions.json').write_text('{}')
            def row(unit, name, exact=True, version='1.2.5n'):
                return dict(target=dict(unit=unit,name=name),c_source=True,donor='mkdd',snapshot='snapshot',
                            donor_name=name,source='libs/dolphin/os/test.c',exact=exact,
                            identity_ambiguous=False,
                            discovery_compiler=dict(compiler='mwcc',version=version))
            ambiguous=dict(row('dolphin/os','ambiguous'),identity_ambiguous=True)
            report=dict(candidates=[row('dolphin/os','exact'),row('dolphin/os','shape',False),
                                    row('dolphin/os','new_compiler',version='1.3.2'),row('dolphin/unknown','unknown')])
            report['candidates'].append(ambiguous)
            donors={'mkdd':(root,{'id':'snapshot'})}
            with patch('harness.donor_fast.donor_units',return_value=['dolphin/os']), \
                 patch('harness.donor_fast.compiler_settings',return_value=dict(compiler='mwcc',version='1.2.5n')):
                selected,deferred=preparations(root,report,donors)
            self.assertEqual([e['candidate']['target']['name'] for e in selected],['exact'])
            self.assertEqual(deferred[0]['function'],'unknown')
            self.assertIn('ambiguous',[d['function'] for d in deferred])

    def test_promoting_one_body_keeps_existing_code_and_deduplicates_context(self):
        with tempfile.TemporaryDirectory() as temp:
            path=Path(temp)/'unit.c'
            path.write_text('typedef unsigned int u32;\nu32 Existing(void) { return 7; }\n'
                            'INCLUDE_ASM(Target)\n{\n#include "Target.s"\n}\n')
            add_definition(path,'Target','typedef unsigned int u32;\ntypedef int NewType;\n'
                           'extern u32 Target(void);\nu32 Target(void) { return 9; }\n')
            result=path.read_text()
            self.assertEqual(result.count('typedef unsigned int u32;'),1)
            self.assertIn('u32 Existing(void) { return 7; }',result)
            self.assertIn('u32 Target(void) { return 9; }',result)
            self.assertNotIn('INCLUDE_ASM(Target)',result)
            self.assertEqual(result.count('extern u32 Target(void);'),1)

    def test_review_reuse_requires_unchanged_evidence(self):
        from harness.donor_fast import reusable_review
        with tempfile.TemporaryDirectory() as temp:
            directory=Path(temp)
            context=dict(imports=["one"],provenance={},scaffold={},original_assembly={})
            (directory/"context.json").write_text(json.dumps(context))
            (directory/"review.json").write_text(json.dumps(dict(approved=True)))
            self.assertTrue(reusable_review(directory,context)["approved"])
            with self.assertRaises(ValueError):
                reusable_review(directory,dict(context,imports=["two"]))
            (directory/"review.json").write_text(json.dumps(dict(approved=False)))
            with self.assertRaises(ValueError):reusable_review(directory,context)

    def test_failed_candidate_does_not_poison_the_next_candidate_or_manifest(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp); directory=root/'run'; directory.mkdir()
            (root/'config/GVJE08').mkdir(parents=True)
            (root/'config/GVJE08/functions.json').write_text('{}')
            source=root/'src/dolphin/test.c'; source.parent.mkdir(parents=True);source.write_text('')
            def workspace(_,target,units):
                (target/'src/dolphin').mkdir(parents=True)
                (target/'src/dolphin/test.c').write_text('')
                (target/'config/GVJE08').mkdir(parents=True)
            entries=[dict(candidate=dict(target=dict(unit='dolphin/test',name=n),donor='mkdd',
                          snapshot='snap',source='upstream.c',donor_name=n,exact=True)) for n in ('Bad','Good')]
            def code(_,entry,*args):
                name=entry['candidate']['target']['name']
                return f'int {name}(void) {{ return 0; }}\n',dict(unit='dolphin/test',function=name,donor='mkdd',source='upstream.c')
            def gate(workspace,unit,name,log):
                if name=='Bad':raise ValueError('not exact')
                self.assertNotIn('Bad', (workspace/'src/dolphin/test.c').read_text())
            donors={'mkdd':(root,dict(files={'upstream.c':'hash'}))}
            with patch('harness.donor_fast.preparations',return_value=(entries,[])), \
                 patch('harness.donor_fast.check_workspace',side_effect=workspace), \
                 patch('harness.donor_fast.prepare_code',side_effect=code), \
                 patch('harness.donor_fast.byte_gate',side_effect=gate), \
                 patch('harness.donor_fast.compiler_settings',return_value=dict(compiler='mwcc',version='1.2.5n')), \
                 patch('harness.donor_fast.subprocess.run') as run, \
                 patch('harness.donor_fast.extract_functions',return_value={'Good':['blr']}):
                run.return_value.returncode=0;run.return_value.stdout='MATCH';run.return_value.stderr=''
                _,_,proposed,imports,deferred=prepare(root,directory,{},donors,None,directory/'stop',lambda *a,**kw:None)
            self.assertEqual([i['function'] for i in imports],['Good'])
            self.assertEqual([i['function'] for i in deferred],['Bad'])
            manifest=json.loads(proposed[Path('config/GVJE08/functions.json')])
            self.assertEqual(list(manifest['dolphin/test']['functions']),['Good'])


if __name__=='__main__':unittest.main()
