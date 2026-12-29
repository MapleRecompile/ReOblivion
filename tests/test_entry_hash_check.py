from copy import deepcopy
import unittest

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
