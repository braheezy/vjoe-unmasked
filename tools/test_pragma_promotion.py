import tempfile
import unittest
from pathlib import Path
from tools.decomp_function import extract_function_text
from tools.permute_function import preprocess_source
from tools.relink import extract_c_function, isolated_mwcc_source
from tools.check_replacements import c_function_names

class PragmaPromotionTests(unittest.TestCase):
    def test_permuter_preserves_mwcc_register_save_scope(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root/'settings.h').write_text('#pragma push\n#pragma use_lmw_stmw off\n')
            source = root/'decoder.c'
            source.write_text('#include "settings.h"\nvoid decoder(void) {}\n'
                              '#pragma pop\nvoid neighbor(void) {}\n')
            result = preprocess_source(source, root, 'mwcc')
        self.assertEqual(result.strip().splitlines(), [
            '#pragma push', '#pragma use_lmw_stmw off', 'void decoder(void) {}',
            '#pragma pop', 'void neighbor(void) {}'])

    def extract(self, suffix):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'test.c'
            p.write_text('void target(void) {\n#pragma push\n#pragma peephole off\n}\n'+suffix)
            return extract_function_text(p,'target')
    def test_preserves_adjacent_pop_not_next_function(self):
        result=self.extract('\n#pragma pop\nvoid other(void) {}\n')
        self.assertTrue(result.endswith('#pragma pop\n'))
        self.assertNotIn('other',result)
    def test_rejects_unbalanced_scope(self):
        with self.assertRaisesRegex(ValueError,'unbalanced'):
            self.extract('void other(void) {}\n')

    def test_private_context_moves_with_target_and_stays_out_of_next_compile(self):
        context = """#pragma push /* target context */
static inline int lookup(int x) {
    return x + 1;
}
int buffer[32];
int target(int x) {
    return lookup(x) + buffer[x];
}
#pragma pop
"""
        with tempfile.TemporaryDirectory() as directory:
            source = Path(directory) / "unit.c"
            source.write_text("extern int shared;\n" + context +
                              "int next(void) { return shared; }\n")
            self.assertEqual(extract_function_text(source, "target"), context)
            self.assertEqual(extract_c_function(source, "target").count("static inline int lookup"), 1)
            following = extract_c_function(source, "next")
            self.assertIn("extern int shared;", following)
            self.assertNotIn("lookup", following)
            self.assertNotIn("buffer", following)

    def test_isolated_bss_anchor_stays_external_in_the_unit_and_its_neighbor(self):
        text = """#pragma push /* target context */
/* Isolated MWCC BSS anchor. */
extern int buffer[32];
int target(void) { return buffer[0]; }
#pragma pop
int neighbor(void) { return buffer[1]; }
"""
        with tempfile.TemporaryDirectory() as directory:
            unit = Path(directory) / "unit.c"
            unit.write_text(text)
            target = isolated_mwcc_source(extract_c_function(unit, "target"))
            self.assertIn("\nint buffer[32];", target)
            neighbor = isolated_mwcc_source(extract_c_function(unit, "neighbor"))
            self.assertIn("extern int buffer[32];", neighbor)
            self.assertNotIn("\nint buffer[32];", neighbor)
            self.assertEqual(unit.read_text(), text)

    def test_companion_section_does_not_register_private_predecessors(self):
        source = """#pragma push /* target context */
#pragma push
#pragma section code_type ".vi_context"
static int predecessor(void) { return 1; }
int external(void) { return 2; }
#pragma pop
static int real_target(void) { return 3; }
int target(void) { return real_target(); }
#pragma pop
#pragma section code_type ".vi_context"
static int unscoped(void) { return 4; }
"""
        self.assertEqual(c_function_names(Path("unit.c"), source),
                         {"external", "real_target", "target", "unscoped"})

    def test_nested_shared_context_reaches_both_targets_only(self):
        source = """#pragma push /* context for init configure */
#pragma push
#pragma section code_type ".vi_context"
static int predecessor(void) { return 1; }
#pragma pop
static inline int adjust(int value) { return value + 1; }
#pragma pop
int init(void) { return adjust(1); }
int configure(void) { return adjust(2); }
int other(void) { return 3; }
"""
        path = Path("unit.c")
        for name in ("init", "configure"):
            text = extract_c_function(path, name, source_text=source)
            self.assertIn("static int predecessor", text)
            self.assertEqual(text.count("static inline int adjust"), 1)
        other = extract_c_function(path, "other", source_text=source)
        self.assertNotIn("predecessor", other)
        self.assertNotIn("adjust", other)
        self.assertNotIn("predecessor", c_function_names(path, source))
