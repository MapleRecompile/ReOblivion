"""Audit movement, resource demand and all intervals for both paced presets."""
import json
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT
from tools.perf import approach,camera_match,ini_soak,lock_cache,lock_soak,opt_soak
from tools.perf.lean_engine import LEAN_COLD


class ApproachRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.reports={p:json.loads((REPORT/f'approach-{p}-120s-1920x1080-{LEAN_COLD[:12]}-local.json').read_bytes())
                     for p in ('control','distance')}

        cls.resident=json.loads((REPORT/f'resident-distance-120s-1920x1080-{LEAN_COLD[:12]}-local.json').read_bytes())

    def test_resident_distance_replay(self):
        from tools.perf import frame_budget,stability
        trial=self.resident
        result=camera_match.compare(self.reports['distance'],trial)
        self.assertTrue(result['comparable'],result['reasons'])
        self.assertEqual(result['presets'],['distance','distance'])
        self.assertEqual(len(result['xy']),5)
        rows=trial['reload']['soak']
        budget=frame_budget.budget(rows)
        self.assertEqual((budget['received'],budget['pageReceipts']['maxBytes']),(12999451,720896))
        self.assertEqual(stability.analyze(trial)['metrics']['worst10sFps'],[51.8,51.8])
        slow=[r for w in rows[1:] for r in w['demand']['rows'] if r[1]>100000]
        self.assertEqual(slow,[[5520,239601,0,600,0,0,0,0]])

    def test_approach_is_separate_from_the_timing_windows(self):
        for preset,data in [*self.reports.items(),('distance',self.resident)]:
            with self.subTest(preset=preset,resident=data is self.resident):
                game=data['reload']
                rows=game['soak']
                self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
                self.assertEqual(game['wasmSha256'],LEAN_COLD)
                self.assertEqual(data['soakSeconds'],120)
                self.assertEqual(data['summary']['approach'],approach.verify(game))
                self.assertEqual(game['firstScene']+52,game['movement']['end'])
                self.assertEqual(game['movement']['positions'][-1],[round(v,3) for v in rows[0]['position']])
                self.assertEqual(rows[0]['frame'],0)
                exterior.check_audio(game,restart=True)
                exterior.check_batches(rows)
                exterior.frame_io_summary(rows)
                self.assertEqual(sum(w['demand']['received'] for w in rows[1:]),
                                 game['assets']['received']-rows[0]['received'])
                self.assertEqual(data['summary']['locks'],lock_soak.verify(rows,timing=True,seconds=120)['locks'])
                self.assertEqual(data['ini']['windows'],ini_soak.workload(rows,seconds=120))
                stats=opt_soak.verify(data,preset)['all']
                self.assertEqual(data['summary']['frames']['all'],stats)
                self.assertEqual(stats['intervals'],rows[-1]['frame'])
                self.assertEqual(stats['longestMs'],max(r[0] for w in rows[1:] for r in w['frameRows'])/1000)

    def test_coincident_headings_and_measured_distances(self):
        a,b=self.reports.values()
        result=camera_match.compare(a,b)
        self.assertTrue(result['comparable'],result['reasons'])
        self.assertEqual(result['paced'],[True,True])
        self.assertEqual(result['startXY'],0)
        self.assertLess(result['maxXY'],10)
        self.assertEqual(len(result['xy']),5)
        self.assertTrue(all(x>0 for x in result['xy']))
        for field,delta in result['delta'].items():
            self.assertAlmostEqual(delta,b['summary']['frames']['all'][field]-a['summary']['frames']['all'][field])
