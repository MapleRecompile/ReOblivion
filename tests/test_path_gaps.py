import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import path_gaps


class PathGaps(unittest.TestCase):
    def test_nested_search_and_unmarked_tail(self):
        row = dict(frame=5, us=140, locks=30, parts=dict(before=[10, 3, 1], submit=[45, 10, 2],
                  search=[45, 6, 2], outside=[40, 11, 2]))
        marks = [[10, 1, 1, 3, 1], [30, 3, 2, 9, 3], [75, 4, 2, 15, 5], [90, 2, 1, 17, 5],
                 [110, 1, 1, 22, 6], [120, 2, 1, 24, 6]]
        summary = path_gaps.partition(row, marks, 7)
        self.assertEqual(summary['intervals'], 1)
        self.assertEqual(summary['parts']['between'], [20, 5, 1])
        self.assertEqual(summary['parts']['tail'], [20, 6, 1])
        self.assertEqual(summary['busiest']['startUs'], 90)
        with self.assertRaises(ValueError):
            path_gaps.partition(row, marks, 8)

    def test_verified_terrain_run(self):
        path = REPORT/'path-phases-land-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        data = json.loads(path.read_bytes())
        result = path_gaps.analyze(data, land_off=True)
        first = result['first']
        self.assertEqual(first['frame'], 5154)
        self.assertEqual(first['parts']['between'], [100100, 73787, 3787])
        self.assertEqual(first['busiest']['locks'], 42098)
        self.assertEqual(result['stability']['status']['fps'], 'fail')
        data['pathPhases']['firstSearch']['parts']['outside'][0] -= 1
        with self.assertRaises(ValueError):
            path_gaps.analyze(data, land_off=True)

    def test_burst_bound_includes_unmarked_frames_and_crosses_checkpoints(self):
        def window(times, marks):
            return dict(frameRows=[[t, 1, 0, 0] for t in times], phases=[[n, 0, []] for n in marks])
        first = window([20001, 20000], [2])
        second = window([30000, 10000, 30001], [4])
        self.assertEqual(path_gaps.burst_bound([{}, first, second])['frames'], 2)
        first['phases'][0][2] = [[0, 3, 5, 0, 0]]
        second['phases'][0][2] = [[0, 4, 5, 0, 0]]
        result = path_gaps.burst_bound([{}, first, second])
        self.assertEqual(result['optimisticFps'], 100)
        self.assertEqual(result['spanMs'], 60)
        self.assertEqual(result['frames'], 3)
        self.assertLess(result['outsideFps'], 40)
        with self.assertRaises(ValueError):
            path_gaps.burst_bound([{}, window([10, 15], [1, 2])])

    def test_matching_control_and_terrain(self):
        suffix = '1-distance-120s-1920x1080-76eefdad55d6-local.json'
        a, b = (json.loads((REPORT/(prefix+suffix)).read_bytes())
                for prefix in ('path-phases-', 'path-phases-land-'))
        result = path_gaps.view_trial.compare(a, b)
        self.assertTrue(result['comparable'])
        self.assertLess(result['delta']['low1Fps'], 0)
        control = path_gaps.analyze(a, land_off=False)
        trial = path_gaps.analyze(b, land_off=True)
        self.assertEqual(control['first']['parts']['between'], [100500, 94398, 3778])
        self.assertEqual(control['bound']['frames'], 81)
        self.assertEqual(trial['bound']['frames'], 79)
        for run in (control, trial):
            self.assertLess(run['bound']['optimisticFps'], 52)
        with self.assertRaises(ValueError):
            path_gaps.view_trial.compare(b, a)
