import unittest

from tools.perf.visit_regions import select


class VisitRegions(unittest.TestCase):
    def test_multiple_return_targets_and_held_out_leaves(self):
        hot={0x401000,0x403100}
        rows=[(0x401000,0x401080,99,99),(0x401080,0x402000,2,1),
              (0x401080,0x402001,3,4),(0x402200,0x401000,5,0),
              (0x402400,0x401000,0,50),(0x404000,0x401000,20,5)]
        result=select(hot,rows,5)
        self.assertEqual(result,dict(minimum=5,coldSamples=[30,60],covered=[10,5],
                                     blocks=4,zones=3,added=['0x401080','0x402200']))
        self.assertEqual(select(hot,rows[::-1],5),result)
        self.assertEqual(select(hot,[(pc,to,a,0) for pc,to,a,b in rows],5)['added'],result['added'])

    def test_reject_negative_weights_and_zero_threshold(self):
        with self.assertRaises(ValueError):
            select({1},[(2,1,1,-1)],2)
        with self.assertRaises(ValueError):
            select({1},[(2,1,0,4)],0)
