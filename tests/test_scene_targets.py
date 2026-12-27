"""Check that the later samples score predictions without influencing them."""
import unittest

from tools.perf.scene_targets import summarize


class SceneTargets(unittest.TestCase):
    def test_temporal_holdout(self):
        result=summarize([(1,2,12,1),(1,3,3,120),(2,4,9,2),(3,4,0,10),(4,5,12,5)],{1,2,3,4})
        self.assertEqual((result['training'],result['heldOut']),(36,138))
        self.assertEqual(result['top1'],8)
        self.assertEqual(result['top2'],128)
        self.assertEqual(result['hotTop1'],3)
        self.assertEqual(result['selected'],1)
        self.assertEqual(result['candidates'],[['0x1','0x2',12,15,1,121]])

    def test_ties_break_by_address(self):
        result=summarize([(1,3,10,99),(1,2,10,1)],{1,2,3})
        self.assertEqual(result['top1'],1)
        self.assertEqual(result['candidates'],[])
