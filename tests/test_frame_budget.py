import unittest
from tools.perf.frame_budget import budget


def samples():
    return [dict(frame=0,elapsedMs=0,switches=0),
            dict(frame=3,elapsedMs=180,switches=1,waitMs=5,yieldMs=10,
                 timing=dict(intervals=3,ms=180,longestMs=105,overMs={'50':2,'100':1}),
                 demand=dict(received=4096,rows=[[1,60000,5000,5000,0,0,4096,0],
                                                 [3,105000,0,5000,0,0,0,0]]))]


class FrameBudget(unittest.TestCase):
    def test_include_unsampled_short_intervals_and_strict_thresholds(self):
        b=budget(samples())
        self.assertEqual(b['meanMs'],60)
        self.assertEqual(b['residualMs'],55)
        self.assertAlmostEqual(b['remainingGapMs'],55-1000/60)
        self.assertEqual((b['over50'],b['residualOver50'],b['over100'],b['residualOver100']),(2,1,1,0))
        self.assertEqual(b['received'],4096)

    def test_incomplete_or_inconsistent_timing(self):
        for field,value in [('yieldMs',9),('waitMs',4),('elapsedMs',250),('frame',4)]:
            s=samples()
            s[1][field]=value
            with self.assertRaises(ValueError):
                budget(s)
        s=samples()
        s[-1]['timing']['overMs']['50']=3
        with self.assertRaisesRegex(ValueError,'missing slow frame'):
            budget(s)
