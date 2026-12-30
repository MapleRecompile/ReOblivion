import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.lock_recurrence import compare, measure, start_ms


def load(name):
    path, = REPORT.glob(name + '-io3-120s-1920x1080-*-local.json')
    return json.loads(path.read_bytes())


class LockRecurrence(unittest.TestCase):
    def test_interval_start(self):
        samples = [dict(frame=0, elapsedMs=0), dict(frame=1, elapsedMs=10, frameRows=[[9999]]),
                   dict(frame=3, elapsedMs=55, frameRows=[[15000], [30000]])]
        self.assertEqual([start_ms(samples, n) for n in (1, 2, 3)], [0, 10, 25])
        with self.assertRaises(ValueError):
            start_ms(samples, 4)

    def test_peak_clocks(self):
        compact = measure(load('outdoor-list-miss-compact-sound'))
        self.assertEqual((compact['frame'], compact['locks']), (5801, 116121))
        self.assertAlmostEqual(compact['startS'], 102.753888)
        self.assertAlmostEqual(compact['maxGain'], 0.067096, places=6)
        self.assertFalse(compact['slowest'])
        self.assertNotIn('clock', compact)
        probe = measure(load('path-clock'))
        clock = probe['clock']
        (old, current, count), = clock['common']
        self.assertLess(clock['previous'] - old, 1)
        self.assertGreaterEqual(current - old, 1)
        self.assertEqual(count, 1310)
        self.assertEqual(clock['low']['newlyDue'], count)
        self.assertEqual(clock['lowSubmitted'], 170)
        summary = compare([compact, probe, measure(load('outdoor-compose-timer')), measure(load('unit-counts'))])
        self.assertEqual(summary['clocks'], 1)
        frames = summary['minMedianMax']['frame']
        self.assertEqual((frames[0], frames[2]), (4041, 6108))
        low, _, high = summary['minMedianMax']['startS']
        self.assertLess(high - low, 2)

    def test_stale_peak(self):
        data = load('outdoor-list-miss')
        data['pathTrial']['mostLocks']['frame'] += 1
        with self.assertRaisesRegex(ValueError, 'stale path trial'):
            measure(data)
