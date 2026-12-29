from copy import deepcopy
import json
import unittest

from tools.analyze.pe import REPORT

from tools.perf import entry_hash_check as check


class FixedEntrypoints(unittest.TestCase):
    def test_account_for_omitted_and_colliding_entries(self):
        a = 0x401000
        b = next(x for x in range(a+1,a+4096) if check.entry_hash.slot(x) == check.entry_hash.slot(a))
        slots = {check.entry_hash.slot(pc): pc for pc in (a,a+4)}
        inventory = dict(added=[a, b, a+8], excluded=[a+4])
        self.assertEqual(check.classify(inventory, slots),
                         dict(selected=2, tested=1, untested=[a+4], fallbackCollisions=1, fallbackEmpty=1))
        with self.assertRaisesRegex(ValueError, 'inventory'):
            check.classify(inventory, {0:a, 1:a})

    def test_scoped_inventory_and_benchmark_control(self):
        slots = {check.entry_hash.slot(0x401000): 0x401000}
        inventory = dict(added=[0x401000, 0x401004, 0x401200], excluded=[])
        self.assertEqual(check.classify(inventory, slots, scoped=True),
                         dict(selected=1, tested=1, untested=[], fallbackInZone=1, outsideZones=1))
        data = json.loads((REPORT/'entry-hash-64-wasm-local.json').read_text())
        scoped = json.loads((REPORT/'entry-scoped-64-wasm-local.json').read_text())
        self.assertTrue(scoped['scoped'])
        self.assertEqual(scoped['report'], dict(data['report'], candidate=scoped['report']['candidate']))
        check.verify_bench(scoped['bench'], scoped['report']['candidate'])
        rows = data['bench']
        candidate = data['report']['candidate']
        check.verify_bench(rows, candidate)
        for key, value in [('visits', 1), ('candidate', check.BASE), ('hits', 0), ('pairs', 23)]:
            with self.assertRaises(ValueError):
                check.verify_bench([dict(rows[0], **{key:value}), *rows[1:]], candidate)
        with self.assertRaises(ValueError):
            check.verify_bench(rows[::-1], candidate)

    def test_copies_only_close_the_reviewed_gaps(self):
        pcs = [0x532438, 0x532455, 0x7305d3]
        pending = dict(selected=64, tested=61, untested=pcs)
        copies = dict(pcs=pcs, budget=1, checks=48)
        self.assertEqual(check.include_copies(pending, dict(fixedCopies=copies)),
                         dict(selected=64, tested=64, untested=[]))
        for change in [dict(budget=2), dict(checks=47), dict(pcs=pcs[:2])]:
            with self.assertRaises(ValueError):
                check.include_copies(pending, dict(fixedCopies={**copies, **change}))
        with self.assertRaises(ValueError):
            check.include_copies(dict(pending, untested=pcs+[1]), dict(fixedCopies=copies))

    def test_differential_must_include_all_budgets_and_memory(self):
        report = dict(baseline=check.BASE, candidate='1'*64, layout={}, candidateLayout={},
                      finalGuestFirstDiffPerPage=[], routeChecks=88, results=[
                          dict(budget=n, entries=m, checks=m*8, complete=m*8-2, traps=2,
                               other=0, mismatches=[]) for n, m in zip((1,2,4,8), (8993,8,4,2))])
        self.assertEqual(check.check(report), 9007*8)
        for key, value in [('routeChecks', 0), ('finalGuestFirstDiffPerPage', [[0,0,1]]),
                           ('candidateLayout', {'bytes':1}), ('results', report['results'][:-1])]:
            with self.assertRaises(ValueError):
                check.check(dict(report, **{key:value}))
        for key, value in [('mismatches', [2]), ('checks', 0), ('other', 1)]:
            altered = deepcopy(report)
            altered['results'][0][key] = value
            with self.assertRaises(ValueError):
                check.check(altered)
