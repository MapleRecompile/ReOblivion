import unittest

from tools.accept_exterior import ROOT, import_spike_routes, poll_soak_routes
from tools.perf.spike_cpu import instrument, segment, summarize


class SpikeCPU(unittest.TestCase):
    def test_markers_compose_with_existing_server_instrumentation(self):
        name='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes)
                for path in (name,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes))
        import_spike_routes(routes)
        data=routes[name][1]()
        for key in (b'rt.poll(65536)',b'spikes.present(frame,at-previous,programs,at-start)',
                    b"console.profile('walk-spike')",b"console.profileEnd('walk-spike')"):
            self.assertEqual(data.count(key),1)
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_clock_brackets_remove_edges_and_keep_adjacent_reference(self):
        profile=dict(elapsedUs=26000000,interval=100,labels=[['fn','00410000'],['js','runtime.mjs']],
                     ticks=[[10800000,1],[11000000,1],[11010000,0],[11290000,0],[11299900,1],[11410000,1]])
        spike=dict(first=2700,last=3440,begin=91000,armed=91002,end=117000,closed=117001)
        peak=dict(frame=3010,ms=300,endMs=102300)
        last=dict(frame=3500,spike=spike,imports=dict(peak=peak),demand=dict(rows=[[3010,300000,0,0,0,0,0,0]]))
        result=dict(reload=dict(wasmSha256='abc',browser='Chrome',movement={},music=dict(underruns=0),
                                soak=[{},{},{},dict(frame=2650),last]))
        report=summarize(result,profile,100)
        self.assertEqual(report['during']['hits'],{'fn':2})
        self.assertEqual(report['before']['hits'],{'js':1})
        self.assertEqual(report['after']['hits'],{'js':1})
        for changes in [dict(elapsedUs=26010000),dict(interval=173)]:
            with self.assertRaises(ValueError):
                summarize(result,{**profile,**changes},100)
        peak['frame']=2650
        with self.assertRaises(ValueError):
            summarize(result,profile,100)
        for lo,hi in [(100,1),(1,100),(0,26000001)]:
            with self.assertRaises(ValueError):
                segment(profile,lo,hi)
