import unittest
from tools.perf.frame_budget import budget, tail_budget


def samples():
    return [dict(frame=0,elapsedMs=0,switches=0),
            dict(frame=3,elapsedMs=180,switches=1,waitMs=5,yieldMs=10,
                 timing=dict(intervals=3,ms=180,longestMs=105,overMs={'50':2,'100':1}),
                 demand=dict(received=4096,rows=[[1,60000,5000,5000,0,0,4096,0],
                                                 [3,105000,0,5000,0,0,0,0]]))]


class FrameBudget(unittest.TestCase):
    def test_tail_reranks_after_removing_pauses_across_checkpoints(self):
        def window(end, rows, pages):
            return dict(frame=end, timing=dict(intervals=len(rows)), frameRows=rows,
                        demand=dict(rows=[[p, 0, 0, 0, 64, 0, 0, 0] for p in pages]))
        rows = [dict(frame=0),
                window(100, [[10000,0,0,0]]*98+[[80000,0,55000,10000], [40000,0,0,0]], [99]),
                window(101, [[39000,0,0,0]], [])]
        result = tail_budget(rows)
        self.assertEqual((result['count'], result['overlap']), (2, 1))
        self.assertEqual((result['rawUs'], result['residualUs']), (120000, 79000))
        self.assertEqual((result['rawWithPages'], result['residualWithPages']), (1, 0))
        self.assertEqual((result['rawWaitUs'], result['rawYieldUs']), (55000, 10000))
        self.assertEqual(result['longestResidualFrame'], 100)
        self.assertAlmostEqual(result['residualGapMs'], 79 - 2000/55)
        rows[-1]['frameRows'][0][2] = 39003
        with self.assertRaisesRegex(ValueError, 'tail pauses'):
            tail_budget(rows)
        rows[-1]['frame'] += 1
        with self.assertRaisesRegex(ValueError, 'tail window'):
            tail_budget(rows)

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

    def test_excess_splits_only_late_time(self):
        from tools.perf.frame_budget import excess
        # A short frame cannot offset other frames. A long pause cannot
        # reclaim more than that frame's excess. Exactly 50 ms stays ordinary.
        data = [dict(frameRows=[[10000, 1, 0, 0], [20000, 1, 5000, 0]],
                     timing=dict(intervals=2)),
                dict(frameRows=[[50000, 1, 1000, 2000], [70000, 1, 2000, 4000]],
                     timing=dict(intervals=2))]
        result = excess(data)
        self.assertAlmostEqual(result['totalMs'], 90)
        self.assertAlmostEqual(result['pauseMs'], 10 / 3 + 9)
        self.assertAlmostEqual(result['residualAtMost50Ms'], 100 / 3 - 3)
        self.assertAlmostEqual(result['residualOver50Ms'], 160 / 3 - 6)
        data[0]['frameRows'][0][2] = 10003
        with self.assertRaises(ValueError):
            excess(data)
        data[0]['frameRows'].pop()
        with self.assertRaises(ValueError):
            excess(data)

    def test_receipts_join_sparse_frames_across_windows(self):
        from tools.perf.frame_budget import receipt_excess, excess
        rows = samples()
        rows[1]['frameRows'] = [[60000, 2, 5000, 5000], [15000, 1, 0, 0], [105000, 2, 0, 5000]]
        rows.append(dict(frame=4, waitMs=0, timing=dict(intervals=1, overMs={'100': 0}),
                         frameRows=[[20000, 1, 0, 0]],
                         demand=dict(received=32, rows=[[4, 20000, 0, 0, 0, 0, 0, 32]])))
        result = receipt_excess(rows)
        a, b = result['withPages'], result['withoutPages']
        self.assertEqual((a['intervals'], b['intervals']), (2, 2))
        self.assertAlmostEqual(a['residualAtMost50Ms'], 10/3)
        self.assertAlmostEqual(b['residualAtMost50Ms'], 0)
        for field, value in excess(rows[1:]).items():
            self.assertAlmostEqual(a[field]+b[field], value)
        rows.pop()
        rows[1]['demand']['rows'][0][-2] = rows[1]['demand']['received'] = 0
        empty = receipt_excess(rows)['withPages']
        self.assertTrue(all(v == 0 for v in empty.values()))
        rows[1]['frameRows'].pop()
        with self.assertRaises(ValueError):
            receipt_excess(rows)

    def test_exterior_receipts_and_ordinary_frame_budget(self):
        from tools.perf import view_trial, frame_budget, setter_pair
        from tools.analyze.pe import REPORT
        import json
        lighting = json.loads((REPORT/'path-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        mixed = json.loads((REPORT/'setter-pair-lighting-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        with view_trial.configuration(setter_pair.EFFECTS):
            view_trial.verify(lighting, True)
        setter_pair.verify(mixed)
        for data, expected, ms in [(lighting, 82, 14516.846), (mixed, 79, 17308.049)]:
            s = data['reload']['soak']
            groups = frame_budget.receipt_excess(s)
            self.assertEqual(groups['withPages']['intervals'], expected)
            self.assertAlmostEqual(groups['withoutPages']['residualAtMost50Ms'], ms)
            for key, value in frame_budget.excess(s[1:]).items():
                self.assertAlmostEqual(sum(g[key] for g in groups.values()), value)
