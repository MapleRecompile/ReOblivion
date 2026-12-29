import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import path_handoff as h


class PathHandoff(unittest.TestCase):
    def test_runs(self):
        for name, frame, expected in [
            ('clock-io3', 5677, [(442, 10200), (438, 18400), (209, 10000), (3, 3400), (7, 1000)]),
            ('identities-lighting-1-distance', 5848,
             [(443, 11100), (439, 15100), (209, 9000), (3, 2800), (7, 1300)]),
        ]:
            with self.subTest(name=name):
                report = REPORT/f'path-{name}-120s-1920x1080-76eefdad55d6-local.json'
                result = h.evidence(json.loads(report.read_bytes()))
                self.assertEqual(result['frame'], frame)
                self.assertEqual(result['clockChecked'], frame == 5677)
                self.assertEqual(result['counts'], {'candidates': sum(n for n, _ in expected)})
                groups = result['groups']
                self.assertEqual([(groups[k]['spans'], groups[k]['us'])
                                  for k in ('direct', 'change', 'lookup', 'paired', 'other')], expected)
                for g in groups.values():
                    self.assertEqual(g['beforeUs']+g['middleUs']+g['afterUs'], g['us'])
                if frame == 5677:
                    self.assertEqual(sum(result["threadSites"].values()), 7369)
                    self.assertEqual(groups['lookup']['flags'], 1060)
                    self.assertEqual(groups['lookup']['lookups'], 314)
                    self.assertEqual(groups['change']['afterUs'], 8800)

    def test_boundaries_and_actors(self):
        marks = [[0, 6, 1, 0, 0], [100, 1, 1, 0, 0]]
        trace = dict(frame=1, rows=[[0, *s] for s in (h.VISIT, *h.LIST, h.CHECK, h.VISIT)],
                     activityIds=[1, 0, 0, 2, 2], points=[[0, 0], [0, 5]])
        self.assertEqual(h.split(marks, trace)['groups']['direct']['spans'], 1)
        trace['points'][1][1] = 4
        self.assertFalse(h.split(marks, trace)['groups'])
        trace['points'][1][1] = 5
        trace['activityIds'][3] = 1
        self.assertEqual(h.split(marks, trace)['counts']['unmatched'], 1)
        trace['activityIds'][3] = 2
        trace['hours'] = dict(values=[[a, 0x65e446, 0x66367a] for a in (1, 3, 2)])
        self.assertEqual(h.split(marks, trace)['counts']['outsideLow'], 1)
