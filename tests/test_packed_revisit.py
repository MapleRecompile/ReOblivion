from contextlib import nullcontext
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.analyze.pe import REPORT
from tools.perf import packed_revisit as revisit


class PackedRevisit(unittest.TestCase):
    def test_new_save_per_launch_same_site_and_scripts(self):
        original = revisit.accept_exterior.check_browser
        site = object()
        visits = []
        sample = dict(parks=[[1, 2000, 0]], timedPromotions=0,
                      musicWakes=[[1, 0, None, 0, False, 'none', None, None, 1700, 2000]])

        def launch(*args, timer, packs):
            self.assertEqual((timer, packs), (True, 'pack'))
            self.assertIs(revisit.accept_exterior.check_browser.keywords['site'], site)
            self.assertIs(revisit.outdoor_io.instrument_timer, revisit.music_wake.instrument)
            visit = revisit.quick_soak.check.keywords['warm']
            visits.append(visit)
            routes = {'/module.mjs': ('text/javascript', lambda: str(visit).encode())}
            revisit.outdoor_engine.freeze(routes)
            self.assertEqual(routes['/module.mjs'][1](), b'False')
            return dict(reload=dict(soak=[{}, sample]), launchedWarm=visit)

        with TemporaryDirectory() as tmp, \
                patch.object(revisit.accept_probe, 'private_origin', return_value=nullcontext(site)), \
                patch.object(revisit.sound_reads, 'run', launch), \
                patch.object(revisit, 'camera', return_value={'reasons': []}), \
                patch.object(revisit, 'verify', side_effect=lambda a, b: [a, b]):
            args = (None, None, None, None, 'pack', Path(tmp)/'trial')
            result = revisit.run(*args)
            self.assertEqual(visits, [False, True])
            for n, phase in enumerate(('cold', 'warm')):
                stored = json.loads((Path(tmp)/f'trial-{phase}.json').read_bytes())
                self.assertEqual(stored, result[n])
                self.assertEqual(stored['launchedWarm'], bool(n))
            with self.assertRaisesRegex(ValueError, 'fresh outputs'):
                revisit.run(*args)
        self.assertIs(revisit.accept_exterior.check_browser, original)

    def test_cold_cannot_substitute_for_revisit(self):
        trial = json.loads((REPORT/'outdoor-cold-timer-delta-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        with self.assertRaisesRegex(ValueError, 'missing warm cache'):
            revisit.outdoor_io.traffic(trial['reload'], warm=True)
        with self.assertRaisesRegex(ValueError, 'release changed'):
            revisit.verify(trial, trial)
        with self.assertRaisesRegex(ValueError, 'launch order'):
            revisit.camera(trial, trial)

    def test_cold_wakes_and_sound_demand(self):
        cold = json.loads((REPORT/'packed-revisit-io3-120s-1920x1080-76eefdad55d6-local-cold.json').read_bytes())
        game = cold['reload']
        verify = revisit.outdoor_io.evidence(cold, 'cold')
        self.assertEqual(verify['io']['total']['requested'], 205692788)
        self.assertEqual(game['music']['underruns'], 0)
        self.assertEqual(revisit.music_wake.summarize(game['soak']), cold['musicWake'])
        longest = cold['musicWake']['longest']
        self.assertEqual((longest['frame'], longest['cause'], longest['promoteUs'],
                          longest['resumeUs']), (678, 'timer', 48200, 48200))
        delays = revisit.music_wake.delays(game['soak'])
        self.assertEqual(delays['timer']['dispatchUs'], 700)
        self.assertEqual(sum(g['totalUs'] for g in delays.values()), 504800)
        slowest = cold['pathTrial']['slowest']['frame']
        bursts = [r for s in game['soak'][1:] for r in s['demand']['rows'] if r[0] == slowest]
        self.assertEqual(bursts, [[2270, 231500, 209500, 0, 13*65536, 0, 0, 0]])

    def test_paired_browser_reports(self):
        cold, warm = [json.loads((REPORT/f'packed-restart-io3-120s-1920x1080-76eefdad55d6-local-{phase}.json').read_bytes())
                      for phase in ('cold', 'warm')]
        camera = revisit.camera(cold, warm)
        self.assertTrue(camera['comparable'], camera['reasons'])
        self.assertLess(camera['maxXY'], 2.05)
        runs = revisit.verify(cold, warm)
        self.assertEqual([r['network'] for r in runs], [204370328, 4502035])
        self.assertEqual([r['turn'] for r in runs], [9370410, 2180619])
        self.assertEqual([r['timing']['metrics']['worst10sFps'][0] for r in runs], [29.4, 44])
        self.assertEqual([r['delays']['timer']['slowestUs'] for r in runs], [75500, 141500])
        self.assertTrue(all(data['reload']['music']['underruns'] == 0 for data in (cold, warm)))
        game = warm['reload']
        self.assertEqual(game['assets']['ranges'], dict(engine=0, pages=89, payload=4450331,
                                                      index=0, catalog=34459))
        with self.assertRaisesRegex(ValueError, 'missing cold requests'):
            revisit.outdoor_io.traffic(game)
        disk = game['assets']['pace']['packed']['disk']
        for key in ('restoredPages', 'restoredIndexes'):
            with patch.dict(disk, {key: 0}), self.assertRaisesRegex(ValueError, 'missing warm cache'):
                revisit.outdoor_io.traffic(game, warm=True)
        with patch.dict(warm, hostDigest='1'*64), self.assertRaisesRegex(ValueError, 'different host'):
            revisit.verify(cold, warm)
