import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import source_edges as edges


class SourceEdges(unittest.TestCase):
    def test_derive_target_before_guest_return(self):
        self.assertEqual(edges.inputs(1, ['POP ESI', 'ADD ESP,0x1c', 'RET 0x4']), ['stack', 32])
        self.assertEqual(edges.inputs(0x8b36d8, ['POP ESI', 'POP EBX', 'MOV ESP,EBP',
                                                'POP EBP', 'RET 0x2c']), ['stack', 4])
        self.assertEqual(edges.inputs(1, ['PUSH ESI', 'POP ESI', 'RET']), ['stack', 0])
        self.assertEqual(edges.inputs(1, ['CALL dword ptr [EDX + 0x164]']), ['object', 356])
        self.assertEqual(edges.inputs(0x8b2beb, ['JMP dword ptr [ECX*0x4 + 0x8b36e8]']),
                         ['table', 0])
        for ops in [['MOV ESP,EBP', 'RET'], ['POP EBP', 'ADD ESP,0x80', 'RET'],
                    ['PUSH EDI', 'RET'], ['CALL EAX']]:
            with self.assertRaises(ValueError):
                edges.inputs(1, ops)

    def test_results_require_traps_both_modes_and_counters(self):
        data = json.loads((REPORT/'source-fixed-wasm-1c13e280d513-local.json').read_text())
        general, directed = data['general'], data['directed']
        edges.check(general, directed)
        for name in ('enabled', 'disabled', 'traps', 'guestBytes', 'successors', 'fallback'):
            with self.assertRaises(ValueError):
                edges.check(general, dict(directed, **{name:0}))
        for name in ('candidate', 'routeCount', 'routeChecks'):
            with self.assertRaises(ValueError):
                edges.check(dict(general, **{name:1}), directed)
