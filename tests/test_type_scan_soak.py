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
