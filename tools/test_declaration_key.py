import unittest
from tools.decomp_function import declaration_key

class DeclarationKeyTests(unittest.TestCase):
    def test_cpp_comment_removal_does_not_duplicate_a_type(self):
        self.assertEqual(declaration_key('typedef struct X { /* offset */ int n; } X;'),
                         declaration_key('typedef struct X{int n;}X;'))
    def test_semantic_differences_are_not_merged(self):
        for left,right in [('extern int n;', 'extern unsigned int n;'),
                           ('extern int x[1 + +2];','extern int x[1++2];'),
                           ('extern char s[sizeof("/* a */")];','extern char s[sizeof("/* b */")];'),
                           ('struct X{int a; int b;};','struct X{int b; int a;};')]:
            with self.subTest(left=left):self.assertNotEqual(declaration_key(left),declaration_key(right))
