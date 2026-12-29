"""Validate archived evidence for the optional STOSD zero fill."""
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.cold_spike import COLD
from tools.perf.lean_engine import LEAN_COLD,LEAN_ZERO_STOS
from tools.perf.play_compact import SCAN,ZERO_STOS,ZERO_STOS_DRIVER


class ZeroStosRecords(unittest.TestCase):
    def test_differentials(self):
        d=json.loads((REPORT/'zero-stos-checks-local.json').read_bytes())
        self.assertEqual(d['objects'],385)
        self.assertEqual(d['driver'],ZERO_STOS_DRIVER)
        for key in ('hot','cold','traps','spike'):
            self.assertEqual(d[key]['baseline'],SCAN)
            self.assertEqual(d[key]['candidate'],ZERO_STOS)
        hot=d['hot']
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual(hot['excluded'],49)
        self.assertEqual(sum(row['checks'] for row in hot['results']),100360)
        for row in hot['results']:
            self.assertFalse(row['mismatches'])
            self.assertGreater(row['complete'],0)
        self.assertFalse(hot['finalGuestFirstDiffPerPage'])
        self.assertFalse(d['cold']['finalGuestFirstDiffPerPage'])
        self.assertFalse(d['cold']['mismatches'])
        self.assertEqual(d['cold']['checks'],18681)
        self.assertEqual(d['spike']['added']['covered'],559)
        self.assertEqual(d['spike']['two']['totalCovered'],214)
        self.assertFalse(d['spike']['two']['missing'])
        self.assertEqual((d['traps']['checks'],d['traps']['traps']),(128,64))
        self.assertEqual(len(d['zero']),3)
        for row in d['zero']:
            self.assertEqual((row['baseline'],row['candidate']),(COLD,ZERO_STOS))
            self.assertEqual((row['cases'],row['checks'],row['traps'],row['watchTraps']),(312,497,34,28))
            self.assertEqual([(i['budget'],i['offset']) for i in row['threadCpu']],[(1,0),(1,1),(2,0)])
            for timing in row['threadCpu']:
                self.assertEqual(timing['rounds'],12)
                self.assertEqual(timing['iterations'],32768)
                self.assertLessEqual(timing['fasterPairs'],timing['rounds'])

    def test_upgrade_cost(self):
        d=json.loads((REPORT/'zero-stos-lean-stream-local.json').read_bytes())
        plan,load=d['anchored'],d['load']
        self.assertEqual((d['previous']['sha'],load['upgrade']['previous']),(LEAN_COLD,LEAN_COLD))
        self.assertEqual((plan['sha'],load['sha']),(LEAN_ZERO_STOS,LEAN_ZERO_STOS))
        self.assertGreater(plan['reusable'],0)
        self.assertLess(plan['upgrade'],d['fixed']['upgrade'])
        for key,event in [('cold',load['cold']),('metadata',load['warm']),('upgrade',load['upgrade']['changed'])]:
            self.assertEqual((event['requested'],event['arrived']),(plan[key],plan[key]))
            self.assertEqual(event['engine']['cached']+event['arrived'],plan['cold'])
            self.assertEqual(event['profile'],'balanced')
            self.assertEqual(event['flight'],0)
            self.assertLessEqual(event['largest'],131072)

    def test_original_quality_with_real_audio_and_all_frames(self):
        from tools import accept_exterior as exterior
        from tools.perf import ini_soak,lock_soak,lock_cache,opt_soak
        earlier=None
        for tag,digest in [('cold-spike',COLD),('zero-stos',ZERO_STOS)]:
            d=json.loads((REPORT/f'{tag}-120s-1920x1080-{digest[:12]}-local.json').read_bytes())
            game=d['reload']
            self.assertEqual(game['wasmSha256'],digest)
            self.assertEqual(d['sidecarSha256'],lock_cache.DIGEST)
            rows=game['soak']
            common=[d['gate'],d['preparedWith'],game['browser'],game['cell'],game['stage'],
                    game['digests'],game['resolution'],[r['yaw'] for r in rows]]
            if earlier is not None:
                self.assertEqual(earlier,common)
            earlier=common
            exterior.check_audio(game,restart=True)
            exterior.check_batches(rows)
            exterior.frame_io_summary(rows)
            self.assertEqual(d['soakSeconds'],120)
            self.assertEqual(d['ini']['windows'],ini_soak.workload(rows,seconds=120))
            self.assertEqual(lock_soak.verify(rows,timing=True,seconds=120)['locks'],d['summary']['locks'])
            metrics=opt_soak.verify(d,'control')
            self.assertEqual(metrics['all'],d['summary']['frames']['all'])
            self.assertEqual(metrics['all']['intervals'],rows[-1]['frame'])
            self.assertEqual(metrics['all']['longestMs'],
                             max(r[0] for w in rows[1:] for r in w['frameRows'])/1000)
