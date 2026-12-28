import unittest

from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.ordinary_blocks import analyze, instrument


class OrdinaryBlocks(unittest.TestCase):
    def test_sampler_only_in_temporary_route(self):
        routes={name:('text/javascript',(ROOT/name[1:]).read_bytes) for name in
                ('/web/host/startup.mjs','/tests/host/save_scene.mjs','/tests/host/exterior_soak.mjs')}
        poll_soak_routes(instrument(routes,ordinary=True))
        source=routes['/tests/host/exterior_soak.mjs'][1]()
        self.assertIn(b'ordinaryBlocks(blockDriver)',source)
        self.assertIn('/tools/perf/ordinary_blocks.mjs',routes)
        self.assertNotIn(b'lateBlocks',source)
        self.assertEqual(source.count(b'blocks.restore()'),1)

    def test_holdout_only_pc_does_not_influence_training(self):
        windows=[dict(start=t,end=t+15000,frames=300,skipped=1,entries=123456,samples=n)
                 for t,n in [(5000,15),(35000,45)]]
        rows=[[1,6,1],[2,9,4],[3,0,40]]
        record=dict(period=512,threshold=80000,windows=windows,counts=rows)
        def run(**changes):
            return analyze(dict(record,**changes),{1},{2},{1,2,3})
        out=run()
        self.assertEqual(out['cold']['held'],44)
        self.assertEqual(out['spike'],dict(blocks=1,zones=1,train=9,held=4))
        self.assertEqual(out['coverage'][1],dict(minimum=8,**out['spike']))
        for invalid in [dict(counts=rows[:-1]),dict(period=128),dict(threshold=1),
                        dict(counts=rows[::-1]),dict(counts=[*rows[:2],[4,0,40]]),
                        dict(counts=[*rows[:2],[2,0,40]]),dict(windows=windows[::-1])]:
            with self.assertRaises(ValueError):
                run(**invalid)
