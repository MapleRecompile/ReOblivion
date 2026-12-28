import unittest

from tools.perf.gpu_passes import ROOT, instrument, metrics


class GPUPasses(unittest.TestCase):
    def test_probe_covers_all_renderers_and_leaves_copy_untimed(self):
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes) for path in
                ['/web/gpu/'+n+'.mjs' for n in ['probe','fixed','display','programmable']]+
                ['/tests/host/exterior_soak.mjs','/tests/host/exterior_worker.mjs']}
        default=routes.copy()
        instrument(default)
        self.assertNotIn(b'fixedBatch:true',default['/tests/host/exterior_worker.mjs'][1]())
        instrument(routes,fixed_batch=True)
        self.assertIn(b'fixedBatch:true',routes['/tests/host/exterior_worker.mjs'][1]())
        for n in ('fixed','display','programmable'):
            code=routes['/web/gpu/'+n+'.mjs'][1]()
            self.assertNotIn(b'.beginRenderPass(',code)
            self.assertEqual(code.count(b'timedPass('),1)
        self.assertIn(b'.copyTextureToTexture(',routes['/web/gpu/display.mjs'][1]())
        self.assertIn(b"features.has('timestamp-query')",routes['/web/gpu/probe.mjs'][1]())
        self.assertIn(b'gpuPasses.finish()',routes['/tests/host/exterior_soak.mjs'][1]())

    def test_invalid_and_unavailable_readings_are_not_durations(self):
        data=dict(supported=False,stride=7,rows=[],busy=0,invalid=0,overflow=0)
        self.assertIsNone(metrics(data,12))
        data.update(supported=True,invalid=2)
        self.assertIsNone(metrics(data,12))
        data.update(invalid=0,rows=[[1,50000,2,1,2000000,16000000,2000000,2000000,1],
                                    [8,35000,3,0,4000000,4500000,1500000,3500000,2]])
        q=metrics(data,12)
        self.assertEqual(q['sumPassMs']['median'],3)
        self.assertEqual(q['spanMs']['p99'],16)
        self.assertEqual(q['coveredMs']['median'],2.75)
        self.assertEqual(q['excludedClears'],3)
        with self.assertRaises(ValueError):
            metrics(data,15)
        data['rows'][1][0]=1
        with self.assertRaises(ValueError):
            metrics(data,12)
