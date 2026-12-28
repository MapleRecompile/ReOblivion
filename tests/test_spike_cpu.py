import unittest

from tools.accept_exterior import ROOT, import_spike_routes, poll_soak_routes
from tools.perf.spike_cpu import alignment, instrument, segment, summarize


class SpikeCPU(unittest.TestCase):
    def test_markers_compose_with_existing_server_instrumentation(self):
        name='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes)
                for path in (name,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes))
        import_spike_routes(routes)
        data=routes[name][1]()
        self.assertIn('/tools/perf/spike_anchor.mjs',routes)
        self.assertEqual(data.count(b'sampleAnchor(start)'),2)
        for key in (b'rt.poll(65536)',b'spikes.present(frame,at-previous,programs,at-start)',
                    b"console.profile('walk-spike')",b"console.profileEnd('walk-spike')"):
            self.assertEqual(data.count(key),1)
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_clock_anchors_must_agree_across_the_profile(self):
        profile=dict(elapsedUs=26000000,labels=[['js','spike_anchor.mjs']],
                     ticks=[[t,0] for t in (1000,5000,10000,25989000,25992000,25997000)])
        spike=dict(leading=[91000,91010],trailing=[116988,116998])
        self.assertEqual(alignment(spike,profile),(90998,91001))
        with self.assertRaisesRegex(ValueError,'inconsistent CPU anchors'):
            alignment(dict(spike,trailing=[117100,117110]),profile)
        with self.assertRaisesRegex(ValueError,'incomplete trailing'):
            alignment(spike,dict(profile,ticks=profile['ticks'][:-1]))

    def test_clock_brackets_remove_edges_and_keep_adjacent_reference(self):
        profile=dict(elapsedUs=26000000,interval=100,labels=[['fn','00410000'],['js','runtime.mjs']],
                     ticks=[[10800000,1],[11000000,1],[11010000,0],[11290000,0],[11299900,1],[11410000,1]])
        profile['labels'].append(['js','spike_anchor.mjs'])
        profile['ticks']+=[[t,2] for t in (3000,6000,11000,26001000,26005000,26010000)]
        profile['elapsedUs']=26012000
        spike=dict(first=2700,last=3440,begin=91000,armed=91002,end=117000,closed=117012,
                   leading=[91002,91012],trailing=[117000,117010])
        peak=dict(frame=3010,ms=300,endMs=102300)
        last=dict(frame=3500,spike=spike,imports=dict(peak=peak),demand=dict(rows=[[3010,300000,0,0,0,0,0,0]]))
        result=dict(reload=dict(wasmSha256='abc',browser='Chrome',movement={},music=dict(underruns=0),
                                soak=[{},{},{},dict(frame=2650),last]))
        report=summarize(result,profile,100)
        self.assertEqual(report['during']['hits'],{'fn':2})
        self.assertEqual(report['before']['hits'],{'js':1})
        self.assertEqual(report['after']['hits'],{'js':1})
        for changes in [dict(elapsedUs=60000000),dict(interval=173)]:
            with self.assertRaises(ValueError):
                summarize(result,{**profile,**changes},100)
        peak['frame']=2650
        with self.assertRaises(ValueError):
            summarize(result,profile,100)
        for lo,hi in [(100,1),(1,100),(0,26012001)]:
            with self.assertRaises(ValueError):
                segment(profile,lo,hi)
