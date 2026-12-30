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

    def test_list_turn_and_camera(self):
        before, after, stored = [json.loads((REPORT / name).read_bytes()) for name in (
            'outdoor-store-pair-registers-io3-120s-1920x1080-ae8bf5ca791f-local.json',
            'outdoor-list-miss-io3-120s-1920x1080-7059923b76d0-local.json',
            'turn-delays-store-list-7059923b76d0-local.json')]
        result = turn.compare(before, after)
        self.assertEqual(result, stored)
        self.assertTrue(result['camera']['comparable'])
        measured = result['after']
        self.assertEqual(measured['intervals'], 6298)
        self.assertEqual(measured['thresholds']['50']['intervals'], 35)
        self.assertEqual(measured['receiptAndWait50'], 23)
        self.assertEqual(measured['slow20WithPages'], 18)
        self.assertEqual(measured['residual20WithPages'], 0)
        peak = measured['elapsedTop'][0]
        self.assertEqual((peak['frame'], peak['us'], peak['wait']), (142, 369200, 348600))
        self.assertEqual(peak['pages'], [983040, 0, 0, 0])
        self.assertEqual(len(peak['slowWakes']), 4)
        self.assertEqual(measured['residualTop'][0]['frame'], 5370)
        self.assertEqual(after['reload']['music']['underruns'], 0)
        self.assertEqual(measured['gates'], dict.fromkeys(
            ['fps', 'worst10sFps', 'p99Ms', 'low1Fps'], 'fail'))

    def test_music_parks_are_inside_yields_and_may_repeat(self):
        from unittest.mock import patch
        windows = [dict(frame=0), dict(frame=4,
            parks=[[1,32000,1],[1,33000,0],[2,20000,0],[3,50001,1]],
            frameRows=[[101000,0,0,66000],[101000,0,0,80000],
                       [100002,0,0,50001],[100000,0,0,0]], locks=[0]*4,
            demand=dict(rows=[]), boundary=dict(setupMs=0))]
        with patch.object(turn,'check_wakes'):
            self.assertEqual(turn.stalls(windows),
                             dict(wait=[],music=[1],otherYield=[2],residual=[],tie=[3]))
            windows[1]['parks'][0][1] = 50000
            with self.assertRaisesRegex(ValueError,'park exceeds'):
                turn.stalls(windows)

    def test_packed_object_turn(self):
        import os
        from pathlib import Path
        from tools.perf import sound_reads, sound_receipts
        data = json.loads((REPORT/'outdoor-object-list-compact-sound-io3-120s-1920x1080-f7d07887f563-local.json').read_bytes())
        measured = turn.summarize(data, 'object-list')
        self.assertEqual(measured['intervals'],7053)
        self.assertEqual(measured['thresholds']['100']['intervals'],18)
        self.assertEqual(measured['residualTop'][0]['frame'],6024)
        self.assertEqual(data['reload']['music']['underruns'],0)
        self.assertEqual(sound_reads.summarize(data),dict(reads=84,frames=36,longestUs=221500))
        groups = turn.stalls(data['reload']['soak'])
        self.assertEqual({key:len(v) for key,v in groups.items()},
                         dict(wait=9,music=8,otherYield=0,residual=1,tie=0))
        self.assertIn(3030, groups['music'])
        self.assertIn(6552, groups['music'])
        self.assertEqual(groups['residual'],[6024])
        if directory := os.environ.get('REOBLIVION_COMPACT_PACKS'):
            proof = sound_receipts.compare(data,Path(directory))
            self.assertEqual((proof['unique'],proof['deliveries'],proof['smaller']),(170,170,169))
            self.assertEqual(proof['compact'],dict(bytes=6343329,peak=453262,frame=132,over256KiB=8))
