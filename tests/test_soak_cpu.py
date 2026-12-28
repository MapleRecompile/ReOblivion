import unittest
from copy import deepcopy

from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.soak_cpu import instrument, summarize


class SoakCPU(unittest.TestCase):
    def test_only_outdoor_window_is_profiled(self):
        name='/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes)
                for path in (name,'/web/host/startup.mjs')}
        poll_soak_routes(instrument(routes))
        data=routes[name][1]()
        self.assertEqual(data.count(b"console.profile('walk-steady')"),1)
        self.assertEqual(data.count(b"console.profileEnd('walk-steady')"),1)
        self.assertIn(b'rt.poll(65536)',data)
        with self.assertRaises(ValueError):
            instrument(routes)

    def test_profile_is_matched_to_its_own_present_intervals(self):
        samples=[dict(frame=0,elapsedMs=0)]
        for i in (0,1):
            cpu=dict(begin=i*30000+10010,end=i*30000+25010,
                     first=i*800+256,last=i*800+656,draws=100000,waitMs=20,yieldMs=50)
            samples.append(dict(cpu=cpu,elapsedMs=(i+1)*30000,frame=(i+1)*800))
        result=dict(reload=dict(soak=samples,browser='Chrome',wasmSha256='a',movement={},music=dict(underruns=0)))
        profile=dict(samples=100,gaps=1,interval=173,elapsedUs=15000100,
                     rows=[[k,k,10,10] for k in ('router','unit','zone','fn','js')])
        out=summarize(result,[profile,profile],173)
        self.assertEqual([w['meanMs'] for w in out['windows']],[37.5,37.5])
        self.assertEqual(out['resolution'],'640x480')
        result['reload']['resolution']='1920x1080'
        profile['jsLocations']=[['driver.mjs:20',10]]
        hd=summarize(result,[profile,profile],173)
        self.assertEqual(hd['resolution'],'1920x1080')
        self.assertEqual(hd['windows'][1]['jsLocations'],profile['jsLocations'])
        for field,value in [('first',801),('begin',9000),('last',800),('end',27500),('draws',300)]:
            bad=deepcopy(result)
            bad['reload']['soak'][1]['cpu'][field]=value
            with self.assertRaises(ValueError):
                summarize(bad,[profile,profile],173)
        with self.assertRaises(ValueError):
            summarize(result,[profile,profile],100)
        with self.assertRaises(ValueError):
            summarize(result,[profile],173)
