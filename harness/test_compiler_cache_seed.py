"""Private full checks can reuse only identical, path-independent compilations."""
import hashlib,json,tempfile,unittest
from pathlib import Path
from unittest.mock import patch
from tools.relink import seed_cached_function


class SeedTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        self.root=Path(self.temp.name)/'canonical';self.workspace=Path(self.temp.name)/'private'
        self.cache=self.workspace/'build/GVJE08/compiler-cache';self.cache.mkdir(parents=True)
        (self.workspace/'build/compiler-cache-source.json').write_text(json.dumps(dict(root=str(self.root))))
        self.inputs=dict(source='int Test(void) { return 7; }\n',source_path='build/GVJE08/obj/src/test.c',
                         cwd=str(self.workspace),flags=['-c','-O3'],compiler='prodg',version='3.9.3',
                         toolchain={'compiler.exe':'binaryhash'},wibo='wibohash')
        original=dict(self.inputs,cwd=str(self.root))
        self.old_key=hashlib.sha256(json.dumps(original,sort_keys=True).encode()).hexdigest()
        self.object=self.root/'build/GVJE08/compiler-cache'/f'{self.old_key}.o'
        self.object.parent.mkdir(parents=True);self.object.write_bytes(b'verified compiled object')
        self.object.with_suffix('.json').write_text(json.dumps(dict(key=self.old_key,object_sha256=hashlib.sha256(self.object.read_bytes()).hexdigest())))

    def seed(self, inputs=None):
        with patch('tools.relink.Path.cwd',return_value=self.workspace):
            return seed_cached_function(self.cache,inputs or self.inputs,'new-key')

    def test_identical_source_flags_tools_and_hash_allow_private_copy(self):
        self.assertTrue(self.seed())
        target=self.cache/'new-key.o'
        self.assertEqual(target.read_bytes(),self.object.read_bytes())
        target.write_bytes(b'private mutation')
        self.assertEqual(self.object.read_bytes(),b'verified compiled object')

    def test_changes_to_source_flags_or_binaries_require_fresh_compilation(self):
        for change in (dict(source='int Test(void) { return 8; }'),dict(flags=['-c','-O2']),
                       dict(toolchain={'compiler.exe':'different'}),dict(wibo='different')):
            self.assertFalse(self.seed(dict(self.inputs,**change)))

    def test_path_sensitive_macros_directives_and_debug_flags_never_seed(self):
        for change in (dict(source='char *Test(void) { return __FILE__; }'),dict(source='#include "context.h"'),
                       dict(source='char *Test(void) { return __TIME__; }'),dict(flags=['-c','-O3','-g'])):
            self.assertFalse(self.seed(dict(self.inputs,**change)))

    def test_corrupt_cached_object_does_not_seed(self):
        self.object.write_bytes(b'corrupt')
        self.assertFalse(self.seed())


if __name__=='__main__':unittest.main()
