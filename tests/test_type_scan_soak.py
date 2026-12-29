import unittest

from tools.perf.type_scan_soak import instrument, verify, lock_soak, SOAK


class TypeScanSoak(unittest.TestCase):
    def test_counters(self):
        start = dict(frame=10, scanCounts=[2**32-2, 70], scanRows=[])
        end = dict(frame=13, scanCounts=[11, 72], scanRows=[[2, 1], [10, 0], [1, 1]],
                   frameRows=[[100], [200], [500]])
        window, = verify([start, end])
        self.assertEqual(window['totals'], [13, 2])
        self.assertEqual(window['medianHits'], 2)
        self.assertEqual(window['slowest'], dict(frame=13, us=500, hits=1, misses=1))
        self.assertEqual(window['busiest'], dict(frame=12, us=200, hits=10, misses=0))
        for changes in (dict(scanCounts=[11, 73]), dict(frame=12),
                        dict(scanRows=[[2, 1], [11, 0], [0, -1]])):
            with self.assertRaises(ValueError):
                verify([start, end | changes])

    def test_instrumentation(self):
        routes = {lock_soak.RUNTIME: ('js', lambda: b'sidecarActive:!!candidate,'),
                  SOAK: ('js', lambda: b'  const locks=[];        lastLocks=totalLocks;lockHits:rt.lockCount(),')}
        instrument(routes)
        self.assertIn(b'w.type_scan_count(1)', routes[lock_soak.RUNTIME][1]())
        self.assertIn(b'scanRows:scanRows.splice(0)', routes[SOAK][1]())
        routes[SOAK] = ('js', lambda: b'')
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_type_scan_release(self):
        import json
        from tools.analyze.pe import REPORT
        from tools import accept_exterior as exterior
        from tools.perf import camera_match,frame_budget,lock_cache,opt_soak,stability
        data=json.loads((REPORT/'type-scan-distance-120s-1920x1080-ac4b6a2e3713-local.json').read_bytes())
        game=data['reload']
        ref=json.loads((REPORT/'resident-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        self.assertEqual(game['wasmSha256'],'ac4b6a2e37134d05148dcb5fcab6ec29d74d8a0d3c6ef3d6474f016270243659')
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['soakSeconds'],120)
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertTrue(camera_match.compare(ref,data)['comparable'])
        self.assertFalse(any('probes' in w or 'paired' in w for w in rows))
        measured=opt_soak.verify(data,'distance')['all']
        budget=frame_budget.budget(rows)
        metrics=stability.analyze(data)['metrics']
        self.assertEqual(measured['intervals'], 5939)
        self.assertEqual(budget['received'], 13625804)
        self.assertAlmostEqual(budget['remainingGapMs'], 3.296745, places=6)
        self.assertLess(metrics['fps'][1], 50)
        windows = verify(rows)
        self.assertEqual(windows, data['summary']['typeScan'])
        self.assertEqual(sum(w['totals'][0] for w in windows), 1449537)
        self.assertEqual(sum(w['totals'][1] for w in windows), 0)
        peak = windows[-1]['busiest']
        self.assertEqual(peak, windows[-1]['slowest'])
        self.assertEqual(peak, dict(frame=5075, hits=302785, misses=0, us=249801))
        stalls = [r for w in rows[1:] for r in w['demand']['rows'] if r[1] > 100000]
        self.assertEqual(len(stalls), 4)
        self.assertFalse(any(sum(r[4:]) for r in stalls))

    def test_double_scan_rows_and_limits(self):
        start = dict(frame=0, scanCounts=[0, 2, 4], scanRows=[])
        end = dict(frame=2, scanCounts=[11, 3, 536], scanRows=[[10, 1, 20], [1, 0, 512]],
                   frameRows=[[500], [300]])
        row, = verify([start, end], double=True)
        self.assertEqual(row['totals'], [11, 1, 532])
        self.assertEqual(row['busiest']['frame'], 2)
        self.assertEqual(row['slowest']['comparisons'], 20)
        for n in (0, 3, 514):
            invalid = end | dict(scanCounts=[11, 3, 24+n], scanRows=[[10, 1, 20], [1, 0, n]])
            with self.assertRaisesRegex(ValueError, 'number of comparisons'):
                verify([start, invalid], double=True)

    def test_type_miss_release(self):
        import json
        from tools.analyze.pe import REPORT
        from tools import accept_exterior as exterior
        from tools.perf import camera_match,frame_budget,lock_cache,opt_soak,stability
        data=json.loads((REPORT/'type-miss-distance-120s-1920x1080-c20a7dfeeec7-local.json').read_bytes())
        game=data['reload']
        ref=json.loads((REPORT/'resident-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        self.assertEqual(game['wasmSha256'],'c20a7dfeeec7b1b7832aaa575f30f29358a9874d0c6b9b01ef93d7863d83327c')
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['soakSeconds'],120)
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertTrue(camera_match.compare(ref,data)['comparable'])
        self.assertFalse(any('probes' in w or 'paired' in w for w in rows))
        measured=opt_soak.verify(data,'distance')['all']
        budget=frame_budget.budget(rows)
        metrics=stability.analyze(data)['metrics']
        windows = verify(rows, double=True)
        self.assertEqual(windows, data['summary']['typeMiss'])
        self.assertEqual(list(map(sum, zip(*(w['totals'] for w in windows)))), [15939, 52641, 578866])
        self.assertEqual(windows[-1]['busiest'], windows[-1]['slowest'])
        self.assertEqual(windows[-1]['slowest'], dict(frame=4915, hits=7749, misses=28370,
                                                    comparisons=324340, us=289600))
        self.assertEqual(measured['intervals'], 5752)
        self.assertEqual(budget['received'], 15324599)
        self.assertEqual(budget['residualOver100'], 4)
        self.assertLess(metrics['fps'][1], 48)
