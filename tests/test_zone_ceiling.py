from itertools import combinations_with_replacement
import unittest

from tools.perf.zone_ceiling import bounds,coverage,transfer


class ZoneCeiling(unittest.TestCase):
    def test_match_all_small_tail_extrema(self):
        hist=dict(hot={'zone':dict(top=[['A',5,0],['B',2,2]],labels=7)},hits={'zone':21})
        tails=[v[::-1] for v in combinations_with_replacement(range(1,5),5) if sum(v)==12]
        for k in range(8):
            counts=[sum(((5,4)+v)[:k]) for v in tails]
            self.assertEqual(bounds(hist,k),(min(counts),max(counts)))
        hist['hits']['zone']=30
        with self.assertRaises(ValueError):
            bounds(hist,4)

    def test_unknown_training_pc_can_be_absent_or_tie_cutoff(self):
        def window(last):
            hot={'zone':dict(top=[[pc,2,1] for pc in [*range(9),last]],labels=100)}
            return dict(hot=hot,hits=dict(zone=120,idle=10,js=130),samples=260)
        a,b=window(9),window(10)
        self.assertEqual(transfer(a,b)['top'][10],(27,30))
        self.assertEqual(transfer(a,b)['top'][100],(27,120))
        self.assertIsNone(coverage(a)['minHalfActive'])
        self.assertEqual(coverage(a)['minHalfZone'],40)
