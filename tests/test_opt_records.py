"""Recompute the stored 1080p trials without a game installation or browser."""
import json
import unittest

from tools.analyze.pe import ROOT
from tools.perf.lean_engine import LEAN
from tools.perf.opt_driver import PASSES
from tools.perf.opt_soak import verify, LIMIT
from tools.perf.ini_soak import workload
from tools.perf.lock_soak import verify as verify_locks
from tools.perf.play_compact import SCAN

REPORTS=ROOT/'reports/tes4-1.0.228-cb6aa2fb'
GATE='01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b'
ANCHOR='d8300c31d25649b5425a759a1aaa6086d89ab307fa9ce464c9de91ad1e7a110e'
SIDECAR='b052af1bc69499c4a80adfd5bd93633668b660d4dfa14c8e5ac8429918a49212'


class OptRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        record=json.loads((REPORTS/'opt-driver-builds-local.json').read_bytes())
        cls.builds=record['builds']
        cls.streams=record['streams']
        cls.digests=dict(baseline=SCAN,lean=LEAN,
                         **{k:cls.builds[k]['sha256'] for k in ('encode','flow')})

    def test_build_modes(self):
        self.assertEqual(self.builds.keys(),PASSES.keys())
        for key,record in self.builds.items():
            with self.subTest(key=key):
                self.assertEqual(record['base'],SCAN)
                self.assertEqual(record['mode'],key)
                self.assertEqual(record['selected'],1477)
                self.assertLessEqual(record['changed'],record['selected'])
                self.assertEqual(record['before'],4132210)
                self.assertEqual(record['options'],['--preserve-type-order','-g',*PASSES[key]])
        self.assertEqual(self.builds['stack']['sha256'],self.digests['encode'])

    def test_frame_and_music_records(self):
        cases={**self.digests,'lean-120s':LEAN}
        for key,sha in cases.items():
            with self.subTest(key=key):
                path=REPORTS/f'opt-{key}-1920x1080-{sha[:12]}-local.json'
                data=json.loads(path.read_bytes())
                reload=data['reload']
                self.assertEqual(reload['wasmSha256'],sha)
                self.assertEqual(data['gate'],GATE)
                self.assertEqual(data['sidecarSha256'],SIDECAR)
                self.assertTrue(all(data[k] is True for k in ('batch','continuousBatch','mathBatch')))
                self.assertEqual((reload['stage'],reload['cell'],reload['autoBytes']),(100,24125,736519))
                self.assertLess(data['browserResultBytes'],LIMIT)
                self.assertGreater(reload['music']['nonzero'],0)
                self.assertEqual(reload['music']['underruns'],0)
                frames=json.loads(json.dumps(verify(data)))
                self.assertEqual(frames,data['summary']['frames'])
                self.assertEqual(reload['browser'],'HeadlessChrome/159.0.0.0')
                seconds=120 if key=='lean-120s' else 60
                self.assertEqual(data.get('soakSeconds',60),seconds)
                samples=reload['soak']
                self.assertEqual(workload(samples,seconds=seconds),data['ini']['windows'])
                locks=verify_locks(samples,timing=True,seconds=seconds)
                self.assertEqual(locks['locks'],data['summary']['locks'])
                elapsed=0
                for n,window in enumerate(frames['windows'],1):
                    # Checkpoints target cumulative time. A long final frame
                    # shortens the following window by its overshoot.
                    elapsed+=window['all']['ms']
                    self.assertGreaterEqual(elapsed,n*30000)
                    self.assertLess(elapsed,n*30000+10000)

    def test_engine_cache(self):
        self.assertEqual(set(self.streams),set(self.digests)-{'baseline'})
        for key,stream in self.streams.items():
            with self.subTest(key=key):
                previous,plan,load=stream['previous'],stream['anchored'],stream['load']
                upgrade=load['upgrade']
                self.assertEqual(stream['sharedAnchor'],ANCHOR)
                self.assertEqual(previous['sha'],SCAN)
                self.assertEqual(upgrade['previous'],SCAN)
                self.assertEqual(plan['sha'],self.digests[key])
                self.assertEqual(load['sha'],plan['sha'])
                self.assertEqual(plan['schema'],2)
                self.assertEqual(upgrade['old']['requested'],previous['cold'])
                raw=self.builds[key]['bytes'] if key!='lean' else 119261682
                for visit,field in [(load['cold'],'cold'),(load['warm'],'metadata'),
                                    (upgrade['changed'],'upgrade')]:
                    self.assertEqual(visit['profile'],'balanced')
                    self.assertEqual(visit['rate'],2*1024*1024)
                    self.assertLessEqual(visit['largest'],131072)
                    self.assertEqual(visit['flight'],0)
                    self.assertEqual(visit['requested'],visit['arrived'])
                    self.assertEqual(visit['requested'],plan[field])
                    self.assertEqual(visit['engine']['raw'],raw)
                    self.assertEqual(visit['requested']+visit['engine']['cached'],plan['cold'])
                self.assertEqual(load['warm']['ranges'],0)
                self.assertEqual(plan['cold']-plan['metadata'],load['cold']['engine']['encoded'])
