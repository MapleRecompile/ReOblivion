import copy
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import type_parents, type_parent_soak
from tools.perf.cold_spike import COLD


class TypeParents(unittest.TestCase):
    def test_all_hooks_required(self):
        source = type_parents.type_scan.ZONE + ''.join(
            f'    L_{pc:08x}:\n        hot_{pc:08x}(c);\n' for pc in type_parents.SITES)
        code = type_parents.transform(source)
        self.assertEqual(code.count('observe_cast(c,'), 3)
        for pc in type_parents.SITES:
            with self.assertRaises(ValueError):
                type_parents.transform(source.replace(f'L_{pc:08x}', 'other'))
        with self.assertRaises(ValueError):
            type_parents.transform(code)

    def test_peak(self):
        valid = {0x4ae123: 0x4ae110}
        initial = dict(frame=0, scanCounts=[0, 0], scanRows=[], castPeak=None)
        end = dict(frame=2, scanCounts=[12, 1], scanRows=[[2, 0], [10, 1]],
                   frameRows=[[500], [300]], castPeak=dict(frame=2, compared=11,
                   rows=[[0x4ae123, 2, 6, 4]], other=[1, 1, 0], dropped=0))
        def verify(sample):
            return type_parent_soak.verify([initial, sample], valid)
        row, = verify(end)
        self.assertEqual([row[k] for k in ('frame', 'calls', 'first', 'second')], [2, 3, 7, 4])
        for changes in (dict(frame=1), dict(other=[1, 2, 0]), dict(rows=[[0x123456, 2, 6, 4]]),
                        dict(compared=10), dict(dropped=1), dict(rows=end['castPeak']['rows'] * 2)):
            sample = copy.deepcopy(end)
            sample['castPeak'].update(changes)
            with self.assertRaises(ValueError):
                verify(sample)

    def test_double_miss_and_observer_wasm(self):
        for name, key, digest, counts in (
            ('type-miss', 'double', 'c20a7dfeeec7b1b7832aaa575f30f29358a9874d0c6b9b01ef93d7863d83327c', (4350, 8472, 15)),
            ('type-parents', 'scan', '30f619233b8d395f518c8bd5224b794ce51229f9b5c0d4c60cf2751fe16ab348', (4370, 8482, 14)),
        ):
            record = json.loads((REPORT / f'{name}-checks-local.json').read_bytes())
            self.assertEqual({v['candidate'] for v in record.values()}, {digest})
            self.assertEqual(record[key]['baseline'], COLD)
            self.assertEqual(tuple(record[key][k] for k in ('cases', 'checks', 'traps')), counts)
            hot = record['hot']
            self.assertEqual(hot['layout'], hot['candidateLayout'])
            self.assertEqual(sum(r['checks'] for r in hot['results']), 100360)
            self.assertTrue(all(not r['mismatches'] for r in hot['results']))
            self.assertEqual(record['cold']['checks'], 18681)
            self.assertFalse(record['cold']['mismatches'])
            for mode in ('hot', 'cold'):
                self.assertFalse(record[mode]['finalGuestFirstDiffPerPage'])
            self.assertEqual(record['spike']['two']['totalCovered'], 214)
            self.assertEqual(record['traps']['checks'], 128)
