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

    def test_page_receipts_ignore_zero_frames_and_keep_earliest_peak(self):
        rows=samples()
        rows[1]['demand']=dict(received=0,rows=[[1,60000,5000,5000,0,0,0,0],
                                                [3,105000,0,5000,0,0,0,0]])
        self.assertEqual(budget(rows)['pageReceipts'],dict(
            bytesByKind=dict(sound=0,voices=0,music=0,other=0),activeFrames=0,
            activeP95Bytes=0,maxBytes=0,firstMaxFrame=None))
        rows[1]['demand']=dict(received=64,rows=[[1,60000,5000,5000,6,26,0,0],
                                                 [3,105000,0,5000,0,0,12,20]])
        self.assertEqual(budget(rows)['pageReceipts'],dict(
            bytesByKind=dict(sound=6,voices=26,music=12,other=20),activeFrames=2,
            activeP95Bytes=32,maxBytes=32,firstMaxFrame=1))

    def test_p95_is_ranked_only_across_intervals_with_receipts(self):
        rows=samples()
        row=rows[1]
        row.update(frame=21,elapsedMs=198)
        row['timing'].update(intervals=21,ms=198)
        demand=row['demand']
        demand['rows'][1][0]=21
        demand['rows'][1:1]=[[i,1000,0,0,i,0,0,0] for i in range(2,21)]
        demand['received']+=sum(range(2,21))
        self.assertEqual(budget(rows)['pageReceipts']['activeP95Bytes'],20)
