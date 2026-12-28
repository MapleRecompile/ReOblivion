import unittest

from tools.perf.long_frames import summarize


def fixture(windows,paired=True):
    samples=[dict(frame=0,elapsedMs=0,switches=0)]
    for events in windows:
        begin=samples[-1]['frame']
        rows=[[35000,100,20,0,100] for _ in range(40)]
        demand=[]
        for offset,us,wait,park,*pages in events:
            rows[offset-1]=[us,125,21,wait,park]
            demand.append([begin+offset,us,wait,park,*(pages or [0]*4)])
        ms=sum(row[0] for row in rows)/1000
        over={str(t):sum(row[0]>t*1000 for row in rows) for t in (50,100)}
        sample=dict(frame=begin+40,switches=0,elapsedMs=samples[-1]['elapsedMs']+ms,
                    timing=dict(intervals=40,ms=ms,longestMs=max(row[0] for row in rows)/1000,overMs=over),
                    images=[dict(frame=begin+39),dict(frame=begin+40)],
                    waitMs=sum(row[3] for row in rows)/1000,yieldMs=sum(row[4] for row in rows)/1000,
                    demand=dict(received=sum(sum(r[4:]) for r in demand),rows=demand))
        if paired:
            sample['paired']=dict(pattern='ABBABAAB',rows=rows)
        samples.append(sample)
    return dict(soak=samples)


class LongFrames(unittest.TestCase):
    def test_absolute_indices_warmup_readback_and_strict_thresholds(self):
        report=fixture([[(1,80000,0,0),(32,100000,0,0),(33,50000,0,0),(34,60000,9000,1000),
                         (35,100001,0,0),(39,60500,0,0),(40,80800,0,0)],
                        [(1,90000,0,0),(33,60000,0,0),(34,70000,0,0)]])
        # Demand rounds up, paired timing rounds to nearest.
        report['soak'][1]['paired']['rows'][34][0]-=1
        out=summarize([('paired',report)])
        counts=out['groups']
        self.assertEqual([counts[name]['intervals'] for name in
                          ('start','afterCheckpoint','otherWarmup','capture','ordinary')],[1,1,62,2,14])
        self.assertEqual(counts['all']['intervals'],80)
        steady=counts['ordinary']
        self.assertEqual([steady[k] for k in ('rawOver50','residualOver50','residualOver100')],[5,4,1])
        self.assertEqual(steady['residualExcessUs'],90501)
        self.assertEqual(out['ordinary']['pairedRawAtMost50']['intervals'],9)
        self.assertEqual(out['ordinary']['pairedResidualOver50']['driverEntries']['median'],125)
        self.assertEqual([r['frame'] for r in out['ordinary']['longest']],[35,74,39,73])
        self.assertEqual(out['ordinary']['inConsecutiveRuns'],2)
        self.assertEqual(out['ordinary']['maxRun'],2)
        self.assertIsNone(out['measuredBoundaries'])

    def test_checkpoint_cost_is_optional_and_only_subtracted_once(self):
        report=fixture([[(1,110000,0,0)],[(1,101000,1000,0)]])
        first,second=report['soak'][1:]
        first['boundary']=dict(firstMs=110,setupMs=30,readbackMs=0,progressMs=29)
        second['boundary']=dict(firstMs=101,setupMs=50,readbackMs=30,progressMs=18)
        result=summarize([('withBoundary',report)])
        self.assertEqual(result['groups']['all']['residualOver50'],2)
        self.assertEqual(result['measuredBoundaries'],dict(windows=2,firstMs=211,setupMs=80,
                          readbackMs=30,progressMs=47,residualOver50=2,afterSetupOver50=1))
        second['boundary']['progressMs']=21
        with self.assertRaisesRegex(ValueError,'checkpoint'):
            summarize([('bad',report)])

    def test_sparse_denominator_pages_and_yields(self):
        report=fixture([[(33,52000,0,1300,64,0,0,0),(34,64000,0,500,64,0,64,0),
                         (35,71000,0,22000),(36,99000,1000,0),(37,65000,0,5000)]],paired=False)
        data=summarize([('a',report),('b',report)],top=0)
        counts=data['groups']['ordinary']
        self.assertEqual(counts['intervals'],14)
        self.assertEqual(counts['residualOver50'],8)
        self.assertEqual(counts['noPagesAndWaitYieldAtMost1ms'],2)
        self.assertEqual(data['ordinary']['pages'],{'none':4,'sound':2,'sound+music':2})
        self.assertEqual(data['ordinary']['consecutiveRuns'],4)
        self.assertEqual(data['ordinary']['pairedResidualOver50'],dict(intervals=0))
        self.assertEqual(data['ordinary']['longest'],[])

    def test_reject_inconsistent_row_alignment(self):
        for field in ('capture','elapsed','missing','paired'):
            report=fixture([[(33,90000,0,200)],[]])
            first,second=report['soak'][1:]
            if field=='capture':
                first['images'][1]['frame']-=1
            elif field=='elapsed':
                first['demand']['rows'][0][1]+=10
            elif field=='missing':
                first['demand']['rows'].clear()
            else:
                del second['paired']
            with self.subTest(field=field),self.assertRaises(ValueError):
                summarize([('bad',report)])
