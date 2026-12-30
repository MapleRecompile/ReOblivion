import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import turn_delays as turn


class TurnDelays(unittest.TestCase):
    def test_strict_boundary_ties_and_final_run(self):
        self.assertEqual(turn.runs([16670]*3,16670),
                         dict(intervals=0, runs=0, longest=0, first=None))
        self.assertEqual(turn.runs([16671,16672,16670,16671,16671],16670),
                         dict(intervals=4, runs=2, longest=2, first=1))
        self.assertEqual(turn.runs([50000,50001,50000,50001,60000],50000),
                         dict(intervals=3, runs=2, longest=2, first=4))
        with self.assertRaisesRegex(ValueError, 'frame interval'):
            turn.runs([10, 0], 16)

    def test_baseline_streak_and_io(self):
        data = json.loads((REPORT/'outdoor-store-pair-registers-io3-120s-1920x1080-ae8bf5ca791f-local.json').read_bytes())
        result = turn.summarize(data, 'store-pair')
        self.assertEqual(result['intervals'],6044)
        self.assertEqual(result['thresholds']['16.67'],
                         dict(intervals=4572,runs=455,longest=3009,first=1))
        self.assertEqual(result['thresholds']['50']['longest'],2)
        self.assertEqual(result['receiptAndWait50'],22)
        slow = result['elapsedTop'][0]
        self.assertEqual((slow['frame'],slow['us'],slow['wait']),(198,378401,336300))
        self.assertEqual(slow['pages'],[786432,0,0,0])
        self.assertEqual({r[0] for r in slow['slowWakes']},{'kernel32.dll!ReadFile'})
        self.assertEqual(result['residualTop'][0]['frame'],5046)
        with self.assertRaisesRegex(ValueError,'different host scripts'):
            turn.compare(data, dict(data,hostDigest='0'*64))
        samples = data['reload']['soak']
        samples[1]['demand']['wakes']['slow'][0][1] = -1
        with self.assertRaisesRegex(ValueError,'invalid slow wake'):
            turn.frames(samples)
