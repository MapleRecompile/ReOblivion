import unittest

from tools.perf.worker_budget import BASE,budget,describe,music_budget,compare
from tools.perf.worker_soak import totals


class TimeCategories(unittest.TestCase):
    def test_deadline_uses_elapsed_and_cpu_at_fractional_microsecond_boundary(self):
        # Keep trace fixed while elapsed crosses the deadline in both CPU groups.
        rows=[dict(elapsed=t,trace=16667,cpu=c,wait=0,park=0,draws=1,pages=0)
              for c in (16666,16667) for t in (16666,16667)]
        result=describe(rows)
        self.assertEqual(result['cpuOver60'],2)
        self.assertEqual(result['meanExcessMs'],0)
        self.assertEqual(result['deadline'],dict(neitherOver=1,elapsedOnlyOver=1,
            cpuOnlyOver=1,bothOver=1,cpuP99Ms=16.667,cpuExcessTotalMs=1/1500,
            cpuExcessPerFrameMs=1/6000,maxConsecutiveCpuOver=2))
        self.assertIsNone(describe([]))

    def test_cpu_streak_breaks_on_gaps_and_frames_under_budget(self):
        row=dict(elapsed=50000,trace=50000,cpu=20000,wait=0,park=0,draws=1,pages=0)
        rows=[dict(row,frame=i) for i in (1,2,4,5,6,7,8)]
        rows[4]['cpu']=16000
        self.assertEqual(describe(rows)['deadline']['maxConsecutiveCpuOver'],2)
        rows=[dict(row,cpu=1000)]*98+[row,dict(row,cpu=49000)]
        self.assertEqual(describe(rows)['deadline']['cpuP99Ms'],20)
        self.assertEqual(describe(rows[:98])['deadline']['maxConsecutiveCpuOver'],0)

    def test_adjacent_worker_windows_still_break_cpu_streak(self):
        def window(frames):
            rows=[[f,22000,22000,20000,0,0,1,0] for f in frames]
            return dict(rows=rows,all=totals([dict(zip(BASE,r)) for r in rows]),
                        pairs=[],matchedSlow=totals([]),control=totals([]),unmatched=0)
        result=budget(dict(timeUnit='us',fields=BASE,windows=[window([1,2]),window([3,4,5])]))
        d=result['all']['deadline']
        self.assertEqual(d['maxConsecutiveCpuOver'],3)
        self.assertEqual(d['bothOver'],5)
        self.assertAlmostEqual(d['cpuExcessTotalMs'],50/3)
        self.assertAlmostEqual(d['cpuExcessPerFrameMs'],10/3)

    def test_other_tasks_can_consume_cpu_during_a_yield_or_wait(self):
        cases=[(81401,78024,0,41700),(60000,50400,10000,0),
               (52000,51000,0,0),(50000,50000,0,0),(80000,41000,32000,0)]
        rows=[dict(elapsed=t,trace=t,cpu=c,wait=w,park=p,draws=833,pages=0)
              for t,c,w,p in cases]
        result=describe(rows)
        self.assertEqual(result['wallOver50'],4)
        self.assertEqual(result['cpuOver50'],3)
        self.assertEqual(result['cpuOver50OutsideSlow'],2)

    def test_trace_wall_time_is_not_deducted_from_cpu(self):
        row=dict(elapsed=50000,trace=50000,cpu=21000,wait=0,park=0,draws=1,pages=0)
        first=dict(row,gc=16000,jit=2000,wasm=3000,engineUnion=17000)
        second=dict(row,gc=0,jit=0,wasm=0,engineUnion=0)
        data=describe([first,second])
        self.assertEqual(data['cpuMs'],21)
        self.assertEqual(data['engine']['gc']['frames'],1)
        self.assertEqual(data['engine']['engineUnion'],dict(
            frames=1,meanMs=8.5,p99Ms=17,maxMs=17,over1=1,over8=1))
        for value in [15000,22000]:
            with self.assertRaisesRegex(ValueError,'inconsistent engine union'):
                describe([dict(first,engineUnion=value)])

    def test_time_after_music_delivery_counts_each_background_task_once(self):
        spans=[[1,'background',30,3000,800,None],[1,'refill',200,50,40,'background'],
               [1,'refill',300,10,10,'background'],[1,'yield',4000,100,100,None],
               [2,'background',10,500,300,None],[3,'background',0,2000,100,None],
               [3,'refill',1000,100,100,'background']]
        read=lambda:music_budget([dict(yieldDetail=dict(spans=spans))])
        result=read()
        self.assertEqual(result['rows'],[[1,3000,170,50,2780],[3,2000,1000,100,900]])
        self.assertEqual(result['empty'],1)
        self.assertEqual(result['afterMs'],3.68)
        self.assertEqual(result['worstAfterMs'],2.78)
        spans[-1][3]=1100
        with self.assertRaisesRegex(ValueError,'refill outside'):
            read()

    def test_pairing_uses_original_phase_in_both_directions(self):
        for pattern in ['ABBABAAB','BAABABBA']:
            rows=[]
            hits=[]
            for frame in range(326,347):
                enabled=pattern[(frame-43)%8]=='B'
                hits.append(3 if enabled else 0)
                # Ends at frame 346, so keep only groups 331–338, 339–346.
                t=29000 if enabled else 31000
                if frame<331:
                    t=60000
                rows.append(dict(frame=frame,cpu=t,elapsed=t+500,trace=t+500,
                                 wait=0,park=0,draws=50,pages=0))
            window=dict(firstFrame=43,pattern=pattern,inlineHits=hits)
            result=compare(window,rows)
            self.assertEqual((result['groups'],result['discarded']),(2,5))
            self.assertEqual(result['B']['cpuP99Ms'],29)
            self.assertEqual(result['hitsPerEnabledFrame'],3)
            self.assertEqual(result['cpu'],dict(bFaster=2,medianSavedMs=2))
            hits[hits.index(0)]=2
            with self.assertRaisesRegex(ValueError,'unexpected inline'):
                compare(window,rows)
