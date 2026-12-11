from pathlib import Path
import tempfile,unittest
from unittest.mock import patch
from tools.compiler_config import compiler_settings
from harness.donor_scan import c_definition,preprocessed_source
from types import SimpleNamespace
from harness.runtime_donors import runtime_recipes,runtime_flags
from harness.donor_sources import source_files,snapshot,verified_snapshot,discovery_units

CONFIG='''
cflags_base=["-nodefaults", "-proc gekko", "-i include", f"-i build/{version}/include"]
cflags_runtime=[*cflags_base, "-O4,p", "-inline auto, deferred"]
config.libs=[mslLib("MSL",["-inline off", "-opt level=0, peephole"],[Object(Matching,"MSL_C/one.c",extra_cflags=["-str pool"])])]
'''
class RuntimeDonorTests(unittest.TestCase):
 def test_parenthesized_runtime_names_and_char_literals_are_real_c(self):
  self.assertTrue(c_definition("size_t(strlen)(const char *s) { char c='}'; return c; }",'strlen'))
  self.assertTrue(c_definition('double acos(x)\ndouble x;\n{ return x; }','acos'))
  self.assertFalse(c_definition('asm void Save(void) { nop }','Save'))
 def test_preprocessing_cache_is_hash_checked(self):
  with tempfile.TemporaryDirectory() as temp:
   root=Path(temp);output=root/'runtime.o';source=root/'runtime.c'
   code='double acos(double x) { return x; }'
   with patch('harness.donor_scan.subprocess.run',return_value=SimpleNamespace(returncode=0,stdout=code,stderr='')) as run:
    for _ in range(2):self.assertEqual(preprocessed_source(root,source,output,['-c','-O4,p'],root/'wibo',root/'cc'),code)
    self.assertEqual(run.call_count,1)
    output.with_suffix('.preprocessed.c').write_text('corrupt')
    self.assertEqual(preprocessed_source(root,source,output,['-c'],root/'wibo',root/'cc'),code)
    self.assertEqual(run.call_count,2)
 def test_new_runtime_versions_do_not_override_existing_sdk_pin(self):
  config=dict(compiler='prodg',version='3.9.3',flags=['-c','-O3'],
   profiles={'sdk':dict(compiler='mwcc',version='1.2.5n',flags=['-c']),
             'runtime':dict(compiler='mwcc',version='2.6',flags=['-c','-O4,p'])},
   units={'dolphin/os':'sdk','runtime/msl':'runtime'},
   functions={'dolphin/os':{'fn_runtime':'game-c'}})
  with patch('tools.compiler_config.configuration',return_value=config):
   self.assertEqual(compiler_settings('runtime/msl')['version'],'2.6')
   self.assertEqual(compiler_settings('dolphin/os',function='fn_runtime')['compiler'],'prodg')
   self.assertEqual(compiler_settings('dolphin/os',function='fn_sdk')['compiler'],'mwcc')
   with self.assertRaises(ValueError):compiler_settings('dolphin/os',version='2.6')
 def test_reads_flags_and_object_overrides_without_executing_configuration(self):
  base,extra=runtime_recipes(CONFIG+'\nraise RuntimeError("must not execute")\n')
  self.assertIn('-O4,p',base)
  self.assertEqual(extra['MSL_C/one.c'],['-inline off','-opt level=0, peephole','-str pool'])
 def test_snapshot_enumerates_runtime_c_and_keeps_configuration_and_headers(self):
  with tempfile.TemporaryDirectory() as temp:
   parent=Path(temp);root=parent/'project';root.mkdir();donor=parent/'mkdd'
   for name,data in [('libs/dolphin/os/test.c','int SDK(void) { return 0; }'),
     ('libs/PowerPC_EABI_Support/src/MSL_C/one.c','int Runtime(void) { return 1; }'),
     ('libs/PowerPC_EABI_Support/src/Runtime/asm.cp','asm void NoC(void) {}'),
     ('include/types.h','typedef int BOOL;'),('libs/PowerPC_EABI_Support/include/runtime.h',''),
     ('LICENSE','CC0'),('configure.py',CONFIG)]:
    path=donor/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_text(data)
   identity=snapshot(root,'mkdd','runtime');saved,manifest=verified_snapshot(root,identity)
   self.assertEqual([p.name for p in source_files(saved,'mkdd','runtime')],['one.c'])
   flags=runtime_flags('mkdd',saved,next(source_files(saved,'mkdd','runtime')))
   self.assertIn('auto,deferred',flags);self.assertIn('level=0,peephole',flags)
   self.assertIn('off',flags);self.assertIn(str(saved/'include'),flags)
   self.assertIn('libs/PowerPC_EABI_Support/src/Runtime/asm.cp',manifest['files'])
   self.assertNotIn('libs/dolphin/os/test.c',manifest['files'])
 def test_runtime_units_are_discoverable_without_assigning_a_compiler(self):
  with tempfile.TemporaryDirectory() as temp:
   root=Path(temp);p=root/'config/GVJE08/splits.txt';p.parent.mkdir(parents=True)
   p.write_text('runtime/msl:\n\t.text start:0 end:4\nruntime/gpr:\ndolphin/os:\ngame/a:\n')
   self.assertEqual(discovery_units(root),['dolphin/os','runtime/gpr','runtime/msl'])
if __name__=='__main__':unittest.main()
