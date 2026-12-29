import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.cold_spike import COLD
from tools.perf.lean_engine import LEAN,LEAN_COLD
from tools.perf.opt_soak import verify
from tools.perf.lock_soak import verify as verify_locks
from tools.perf.ini_soak import workload


class ColdSoak(unittest.TestCase):
    def test_pinned_transfer(self):
        record=json.loads((REPORT/'cold-spike-lean-stream-local.json').read_bytes())
        earlier,plan,load=record['previous'],record['anchored'],record['load']
        self.assertEqual(earlier['sha'],LEAN)
        self.assertEqual(load['upgrade']['previous'],LEAN)
        self.assertEqual(plan['sha'],LEAN_COLD)
        self.assertEqual(plan['sha'],load['sha'])
        self.assertEqual(earlier['cold'],load['upgrade']['old']['requested'])
        for event,key in [(load['cold'],'cold'),(load['warm'],'metadata'),
                          (load['upgrade']['changed'],'upgrade')]:
            self.assertEqual(event['requested'],plan[key])
            self.assertEqual(event['arrived'],plan[key])
            self.assertEqual(event['engine']['cached']+event['arrived'],plan['cold'])
            self.assertLessEqual(event['largest'],131072)
            self.assertEqual(event['profile'],'balanced')
            self.assertEqual(event['flight'],0)

    def test_sustained_trials(self):
        common=None
        for name,sha in [('opt-lean',LEAN),('cold-spike',COLD),('cold-spike-lean',LEAN_COLD)]:
            with self.subTest(name=name):
                path=REPORT/f'{name}-120s-1920x1080-{sha[:12]}-local.json'
                data=json.loads(path.read_bytes())
                game=data['reload']
                setup=(data['gate'],data['sidecarSha256'],data['preparedWith'],game['browser'],
                       game['autoBytes'],game['stage'],game['cell'],game['resolution'])
                common=common or setup
                self.assertEqual(common,setup)
                self.assertEqual(game['wasmSha256'],sha)
                self.assertEqual(game['music']['underruns'],0)
                self.assertGreater(game['music']['nonzero'],0)
                self.assertEqual(data['soakSeconds'],120)
                frames=verify(data)
                self.assertEqual(json.loads(json.dumps(frames)),data['summary']['frames'])
                self.assertGreaterEqual(frames['all']['ms'],120000)
                samples=game['soak']
                self.assertEqual(workload(samples,seconds=120),data['ini']['windows'])
                self.assertEqual(verify_locks(samples,timing=True,seconds=120)['locks'],data['summary']['locks'])
                self.assertEqual(sum(len(w['locks']) for w in samples[1:]),frames['all']['intervals'])
