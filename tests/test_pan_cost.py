import unittest

from tests.test_long_frames import fixture
from tools.perf.pan_cost import analyze, steady, turns


def sample():
    # Normal fixture rows are 35ms, so the first turn crosses the 40-frame
    # checkpoint on interval 43. Use 80-frame windows instead.
    r = fixture([[], []])
    a, b = r['soak'][1:]
    b['timing'].update(intervals=80, ms=2800)
    b['yieldMs'] += a['yieldMs']
    b['paired']['rows'] = a['paired']['rows'] + b['paired']['rows']
    del r['soak'][1]
    r['resolution']='1920x1080'
    return r


class PanCost(unittest.TestCase):
    def test_matched_arm_and_quiet(self):
        r = sample()
        row = r['soak'][-1]
        # Frame 46, three frames after the first mouse event.
        row['paired']['rows'][45] = [38300, 3600, 20, 1600, 100]
        row['timing']['ms'] += 3.3
        row['elapsedMs'] += 3.3
        row['waitMs'] += 1.6
        row['demand']['rows'] = [[46,38301,1600,100,65536,0,0,0]]
        row['demand']['received'] = 65536
        data = analyze([('a', r)])
        self.assertEqual(data['overall']['events'],1)
        self.assertEqual(data['quiet']['events'],0)
        self.assertEqual(data['laterQuiet']['group']['entries'],0)
        match = data['overall']['byOffset'][2]
        self.assertEqual([match[k] for k in ('entries','draws','rawUs','residualUs')],
                         [3500,0,3300,1700])
        self.assertEqual(data['overall']['group'],match)

    def test_window_crossing_and_order_reset(self):
        # First 40 rows end at 1.4s. Turn on 43. Next turn on 86 stays in
        # warmup. No remaining turn in the final window.
        r = fixture([[], [], []])
        self.assertFalse(list(turns(r['soak'])))
        a = sample()
        b = sample()['soak'][-1]
        b.update(frame=160,elapsedMs=5600,images=[dict(frame=159),dict(frame=160)])
        b['paired']['pattern']='BAABABBA'
        a['soak'].append(b)
        self.assertEqual([e[0] for e in turns(a['soak'])],[43,129])

    def test_uncertain_threshold_and_missing_rows(self):
        r = sample()
        row=r['soak'][-1]
        row['paired']['rows'][0][0] -= 5000
        row['timing']['ms'] -= 5
        row['elapsedMs'] -= 5
        self.assertEqual(list(turns(r['soak'])), [None])
        row['paired']['rows'].pop()
        with self.assertRaisesRegex(ValueError,'paired'):
            list(turns(r['soak']))

    def test_bound_missing_short_frames(self):
        r = fixture([[(1, 95000, 0, 200),(33, 41000, 11000, 100),(34, 56000, 0, 0)]],paired=False)
        stats=steady(r['soak'])
        self.assertEqual(stats['frames'],5)
        self.assertEqual(stats['unknownEdges'],32)
        self.assertLessEqual(stats['meanLowerMs'],34.9)
        self.assertGreaterEqual(stats['meanUpperMs'],34.9)
        row=r['soak'][-1]
        row['timing']['overMs']['25']=40
        for n in sorted({*range(2,33),40}):
            row['demand']['rows'].append([n,35000,0,100,64,0,0,0])
        row['demand']['received'] = 32*64
        row['demand']['rows'].sort()
        stats=steady(r['soak'])
        self.assertEqual(stats['unknownEdges'],0)
        self.assertAlmostEqual(stats['meanLowerMs'],34.9,delta=.02)
        self.assertAlmostEqual(stats['meanUpperMs'],34.9,delta=.02)
