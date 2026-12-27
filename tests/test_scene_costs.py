import unittest
from tools.accept_winmain import scene_cost_summary


class SceneCosts(unittest.TestCase):
    def setUp(self):
        self.row=dict(guestUs=60,drawUs=20,fixedUs=4,calls=20,drawCalls=3,fixedCalls=1)
        self.rows=[dict(runUs=1),dict(runUs=900),dict(runUs=1000,costs=self.row),dict(runUs=1080)]

    def test_disjoint_paired_sums(self):
        self.assertEqual(scene_cost_summary(self.rows),dict(pairs=1,measuredRunUs=100,controlRunUs=80,
            guestUs=60,programmableUs=16,fixedUs=4,hostOtherUs=20,calls=20,drawCalls=3,fixedCalls=1))
        self.assertEqual(scene_cost_summary(self.rows+[dict(runUs=1180,costs=self.row)]),
                         scene_cost_summary(self.rows))

    def test_invalid_or_overlapping_samples(self):
        for field,value in [('guestUs',81),('drawUs',3),('fixedCalls',4),('calls',0)]:
            with self.subTest(field=field),self.assertRaises(ValueError):
                scene_cost_summary([*self.rows[:2],dict(runUs=1000,costs={**self.row,field:value}),self.rows[3]])
        with self.assertRaises(ValueError):
            scene_cost_summary([*self.rows[:3],dict(runUs=1080,costs=self.row)])
