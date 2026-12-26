import unittest
from tools.export.audit import classify


class Audit(unittest.TestCase):
    def test_catch_explicit_fallbacks(self):
        self.assertEqual(classify('recomp_unmodelled(c, pc);'), 'generated-trap')
        self.assertEqual(classify('__builtin_trap();'), 'generated-trap')
        self.assertEqual(classify('recomp_unknown_call(c, 42);'), 'unknown-target')
        self.assertIsNone(classify('recomp_call(c, 42);'))
