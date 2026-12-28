import unittest
from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.spike_trial import compare, instrument, summarize


class SpikeTrial(unittest.TestCase):
    def test_burst_probe_is_disposable(self):
        name='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes)
                for path in (name,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes))
        self.assertIn(b'pair && burstFrames(',routes[name][1]())
        self.assertIn(b'rt.poll(65536)',routes[name][1]())
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_whole_mixed_group_is_excluded(self):
        for pattern in ('ABBABAAB','BAABABBA'):
            groups=[500 if k=='A' else 700 for k in pattern*8]+[300]
            spike=dict(index=37,groups=groups)
            frames=[[31000,50000,700,10,20] for _ in range(48)]
            frames[37]=[220000,80001+512*65,701,10,20]
            pair=dict(rows=frames,threshold=80000,width=512,pattern=pattern,bursts=[spike])
            rows=[dict(frame=300),dict(paired=pair,timing=dict(ms=1677,intervals=48),waitMs=.48,yieldMs=.96)]
            summary=summarize(rows)
            self.assertEqual(summary['peak']['frame'],338)
            self.assertEqual(summary['ordinary']['groups'],1)
            self.assertEqual(summary['tail']['groups'],8)
            self.assertEqual(summary['tail']['medianDiffMs'],-.2)
            for bad in [[],[dict(index=38,groups=groups)],[dict(spike,groups=groups[:-1])],
                        [dict(spike,groups=[99999]*65)]]:
                pair['bursts']=bad
                with self.assertRaises(ValueError):
                    summarize(rows)
        with self.assertRaises(ValueError):
            compare('ABBABAAB',[1]*7)
