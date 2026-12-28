import unittest
from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.spike_blocks import analyze, instrument


class SpikeBlocks(unittest.TestCase):
    def test_poll_route_injection(self):
        routes={name:('text/javascript',(ROOT/name[1:]).read_bytes) for name in
                ('/web/host/startup.mjs','/tests/host/save_scene.mjs','/tests/host/exterior_soak.mjs')}
        poll_soak_routes(instrument(routes))
        code=routes['/tests/host/exterior_soak.mjs'][1]()
        for marker in [b'blocks.restore();',b'blocks.present(',b'blocks.result()',b'rt.poll(65536)']:
            self.assertEqual(code.count(marker),1)
        self.assertIn(b'blockDriver:route.driver',routes['/tests/host/save_scene.mjs'][1]())
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_alternate_samples_are_not_used_to_form_the_selection(self):
        peak=dict(threshold=80000,entries=90000,samples=42,period=128,draws=1,elapsed=104000,ms=200,
                  counts=[[1,10,1],[2,11,0],[3,0,20]])
        out=analyze(peak,{1},{1,2,3})
        self.assertEqual(out['coldSamples'],31)
        self.assertEqual(out['coverage'][0],dict(minimum=8,blocks=1,held=0))
        for changes in [dict(entries=80000),dict(samples=41),dict(counts=[[2,21,0],[2,0,21]]),
                        dict(counts=[[4,21,21]]),dict(counts=[[1,20,22]])]:
            with self.assertRaises(ValueError):
                analyze(dict(peak,**changes),{1},{1,2,3})
