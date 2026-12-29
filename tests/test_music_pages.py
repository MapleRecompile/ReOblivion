import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import music_pages, opt_soak


def fixture():
    rows = [[40000, 10, 0, 20000], [51000, 10, 1000, 20001]]
    timing = opt_soak.metrics(rows)
    demand = dict(received=128, rows=[[2, 51000, 1000, 20001, 128, 0, 0, 0]])
    window = dict(frame=2, frameRows=rows, demand=demand, timing=timing,
                  waitMs=timing['waitMs'], yieldMs=timing['yieldMs'])
    return dict(reload=dict(soak=[dict(frame=0), window]))


def replay(name):
    path = REPORT / f'{name}-distance-120s-1920x1080-76eefdad55d6-local.json'
    return music_pages.analyze(json.loads(path.read_bytes()))


class MusicPages(unittest.TestCase):
    def test_strict_threshold_empty_group_and_foreground_wait_retained(self):
        result = music_pages.analyze(fixture())
        self.assertIsNone(result['music']['over20Fraction'])
        other = result['other']
        self.assertEqual(other['over20Fraction'], 0.5)
        self.assertEqual(other['longYields'][0]['residualMs'], 30.999)
        self.assertEqual(other['over20YieldMs'], 20.001)

    def test_reject_missing_duplicate_and_inconsistent_records(self):
        for corrupt in (lambda w: w.pop('frameRows'),
                        lambda w: w['frameRows'].pop(),
                        lambda w: w['demand']['rows'].append(w['demand']['rows'][0]),
                        lambda w: w['demand']['rows'][0].__setitem__(3, 20005),
                        lambda w: w['demand']['rows'][0].__setitem__(6, 65536),
                        lambda w: w.update(yieldMs=0)):
            data = fixture()
            corrupt(data['reload']['soak'][1])
            with self.assertRaises(ValueError):
                music_pages.analyze(data)

    def test_terrain_runs(self):
        for name, frames, count, total in [('path-phases-1', 5856, 6, 290.4),
                                           ('path-phases-land-1', 6041, 7, 349.6)]:
            result = replay(name)
            music, other = result['music'], result['other']
            self.assertEqual((music['frames'], other['frames']), (44, frames-44))
            self.assertEqual((music['over20'], other['over20']), (count, 0))
            self.assertEqual(music['over20YieldMs'], total)
            self.assertEqual(music['over20Fraction'], count/44)
            if name == 'path-phases-land-1':
                longest = max(music['longYields'], key=lambda r: r['elapsedMs'])
                self.assertEqual((longest['frame'], longest['residualMs']), (5441, 189.3))
                self.assertEqual(music['residualOver50'], 1)

    def test_periodic_yield_includes_short_frame_absent_from_demand_log(self):
        result = replay('task-turn')
        self.assertEqual(result['music']['over20'], 0)
        other = result['other']
        self.assertEqual((other['over20'], other['maxYieldMs']), (6, 75))
        self.assertIn((1259, 26.7), [(r['frame'], r['yieldMs']) for r in other['longYields']])
