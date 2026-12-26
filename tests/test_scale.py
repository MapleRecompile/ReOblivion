from types import SimpleNamespace
import unittest
from unittest.mock import patch

from tools.bench.scale import function_count, generate, leaves
from tools.core_loader import activate


class Scale(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        activate()

    def test_leaf_selection(self):
        rows = [[1, [[1, 1]], 'call', [], []], [2, [[2, 1]], 'return', [3], []],
                [3, [[3, 1]], 'return', [], []]]
        self.assertEqual(list(leaves(rows)), [(3, [[3, 1]])])
        with self.assertRaisesRegex(ValueError, 'unordered'):
            list(leaves(rows + rows))

    def test_rejections(self):
        rows = [[i, [[i, 1]], 'return', [], []] for i in range(5)]
        kit = SimpleNamespace(Translator=lambda *args: SimpleNamespace(unmodelled=[]),
                              TranslateError=RuntimeError)
        results = [RuntimeError('unsupported'), ['__builtin_trap(); recomp_return(c);'],
                   ['idiv32(c, d); recomp_return(c);'], [], ['recomp_return(c);']]
        with patch('recompcore.translate.translate_block', side_effect=results):
            _, accepted, rejected = generate(rows, SimpleNamespace(base=0), kit, 1)
        self.assertEqual(accepted, [4])
        self.assertEqual([record['rva'] for record in rejected], list(range(4)))

    def test_function_section(self):
        header = b'\0asm\1\0\0\0'
        self.assertEqual(function_count(header + b'\x03\x82\x01\x80\x01' + bytes(128)), 128)
        with self.assertRaises(ValueError):
            function_count(header)
