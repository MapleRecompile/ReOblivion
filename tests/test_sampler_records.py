"""Recompute paired sampler coverage from the saved Present intervals."""
import json
from statistics import median
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT
from tools.perf import ini_soak,lock_cache,locked_pair,reference_tail
from tools.perf.lean_engine import LEAN_COLD


class SamplerRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path=REPORT/f'sampler-pair-1920x1080-{LEAN_COLD[:12]}-local.json'
        cls.data=json.loads(path.read_bytes())

    def test_player_configuration_and_audio(self):
        data=self.data
        game=data['reload']
        self.assertEqual(game['wasmSha256'],LEAN_COLD)
        self.assertEqual(game['resolution'],'1920x1080')
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['probe'],'sampler')
        self.assertEqual(data['probeModes'],dict(A='off',B='on'))
        for key in ('batch','continuousBatch','mathBatch','asyncMusicStart'):
            self.assertIs(data[key],True)
        self.assertEqual(data['ini']['preset'],'control')
        self.assertEqual(data['ini']['windows'],ini_soak.workload(game['soak']))
        exterior.check_audio(game,restart=True)
        self.assertGreater(game['music']['asyncStarts'],0)
        self.assertLessEqual(game['music']['asyncStarts'],game['music']['opened'])

    def test_sampler_counters_for_both_orders(self):
        samples=self.data['reload']['soak']
        verified=locked_pair.verify(samples,'sampler')
        for field,value in verified.items():
            self.assertEqual(self.data['summary'][field],value)
        tail=reference_tail.report(self.data)
        self.assertEqual(tail['toggle'],'sampler')
        self.assertEqual(set(tail['orders']),{'ABBABAAB','BAABABBA'})
        for window in samples[1:]:
            order=window['paired']['pattern']
            draws=window['paired']['rows']
            probes=window['probes']
            # Exclude the warmup and trailing partial groups from totals.
            selected=[i for i in range(32,len(draws)//8*8) if order[i%8]=='B']
            hits,misses,completed=map(sum,zip(*(probes[i] for i in selected)))
            self.assertEqual(completed,sum(draws[i][2] for i in selected))
            self.assertGreater(misses,0)
            self.assertEqual(verified['probeCoverage'][order],
                             dict(frames=len(selected),hits=hits,misses=misses,completed=completed,
                                  slots=hits+misses,slotHitRatio=hits/(hits+misses)))
            arms=tail['orders'][order]
            self.assertEqual(arms['B']['n'],len(selected))
            for index,key in enumerate(('probeHits','probeMisses')):
                self.assertEqual(arms['A']['workload'][key]['median'],0)
                self.assertEqual(arms['B']['workload'][key]['median'],median(probes[i][index] for i in selected))
