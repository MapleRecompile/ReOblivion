"""Cross-check the archived 120-second runs without a browser or game files."""
import json
import unittest

from tools.analyze.pe import ROOT
from tools.perf import lock_cache,lock_soak,lock_worker_budget,opt_soak
from tools.perf.lean_engine import LEAN


def load(name):
    folder=ROOT/'reports/tes4-1.0.228-cb6aa2fb'
    return json.loads((folder/f'{name}-120s-1920x1080-{LEAN[:12]}-local.json').read_bytes())


class LockTraceRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.baseline=load('opt-lean')
        cls.trace=load('lock-spikes')

    def test_same_engine_helper_display_and_music(self):
        base,trace=self.baseline,self.trace
        game=base['reload']
        self.assertEqual(base['soakSeconds'],120)
        self.assertEqual(game['wasmSha256'],LEAN)
        self.assertEqual(trace['wasm'],game['wasmSha256'])
        self.assertEqual(trace['browser'],game['browser'])
        self.assertEqual(trace['resolution'],game['resolution'])
        self.assertEqual(game['resolution'],'1920x1080')
        for data in (base,trace):
            self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
            for k in ('scanModes','stateModes','inlineModes','mergeModes','lockModes'):
                self.assertEqual(data[k],'on')
            self.assertIs(data['asyncMusicStart'],True)
        music=game['music']
        self.assertGreater(music['asyncStarts'],0)
        self.assertGreater(music['nonzero'],0)
        self.assertEqual(music['underruns'],0)
        self.assertEqual(trace['musicUnderruns'],music['underruns'])

    def test_peak_lock_count_and_longest_interval_share_a_frame_in_each_run(self):
        # Frame IDs are absolute, one-based and independent between runs.
        samples=self.baseline['reload']['soak']
        frames=opt_soak.verify(self.baseline)
        locks=lock_soak.verify(samples,timing=True,seconds=120)
        self.assertEqual(locks['locks'],self.baseline['summary']['locks'])
        rows=[dict(frame=before['frame']+i,elapsed=row[0],locks=count)
              for before,after in zip(samples,samples[1:])
              for i,(row,count) in enumerate(zip(after['frameRows'],after['locks'],strict=True),1)]
        self.assertEqual(len(rows),frames['all']['intervals'])
        demand=[r for w in samples[1:] for r in w['demand']['rows']]
        peak=max(demand,key=lambda r:r[1])[0]
        self.check_peaks(rows,peak,('elapsed','locks'))

        trace=self.trace
        self.assertIs(trace['traceV8'],True)
        audit=lock_worker_budget.analyze(trace)
        measured=[dict(zip(trace['fields'],row,strict=True))
                  for w in trace['windows'] for row in w['rows']]
        self.assertEqual(audit['all']['frames'],trace['windows'][-1]['endFrame']-opt_soak.WARMUP)
        spike=trace['over50ms'][0]
        self.assertEqual(spike['phase'],'ordinary')
        self.check_peaks(measured,spike['frame'],('elapsed','locks','cpu'))

    def check_peaks(self,rows,frame,fields):
        for field in fields:
            peak=max(row[field] for row in rows)
            self.assertEqual([r['frame'] for r in rows if r[field]==peak],[frame],field)
