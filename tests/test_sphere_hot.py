import unittest

from tools.perf.sphere_hot import scalarize


class SphereTemps(unittest.TestCase):
    # The real source and all three Wasm paths are tested by sphere_hot.mjs.
    begin = '    fpush(c, x);\n'
    tail = '    fpush(c, (double)rdf32((c->r[2] + 0xcu)));\n'
    drop = '    fdrop(c);\n'

    def test_operands_and_suffix(self):
        prefix = self.begin + '    fpush(c, y);\n'
        prefix += '    fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));\n'
        result = scalarize(prefix + self.drop * 2 + self.tail)
        self.assertIn('temp1 = fx87(c, temp1 + temp2);', result)
        self.assertTrue(result.endswith(self.tail))
        self.assertNotIn('fdrop', result)

    def test_reject_unbalanced_or_deeper_stack(self):
        for pushes, drops in [(1, 2), (2, 1), (3, 3)]:
            with self.assertRaises(ValueError):
                scalarize(self.begin * pushes + self.drop * drops + self.tail)
