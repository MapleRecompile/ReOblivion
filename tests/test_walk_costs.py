"""Check that the diagnostic attaches to the live harness without altering its files."""
import subprocess
import unittest
from unittest.mock import patch

from tools.perf import walk_costs as costs


def sample():
    rows=[]
    for frame in range(1,45):
        row=dict(frame=frame,wallUs=90,ioUs=3,yieldUs=2,readbackUs=5,runUs=80)
        if frame>=3 and frame%2:
            row.update(guestUs=50,calls=30,drawUs=10,drawCalls=4,fixedUs=3,fixedCalls=1,otherUs=20)
        rows.append(row)
    return dict(walkCosts=rows,intervals=[90]*44,wasmSha256='test',timing={})


class WalkCosts(unittest.TestCase):
    def test_probe_route(self):
        name='/tests/host/save_scene.mjs'
        path=costs.accept_exterior.ROOT/name[1:]
        original=path.read_bytes()
        routes=costs.instrument({name:('text/javascript',path.read_bytes)})
        code=routes[name][1]()
        subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
        self.assertIn(b'costs.present(',code)
        self.assertIn(b'await exterior.finish(',code)
        self.assertEqual(original,path.read_bytes())
        with self.assertRaisesRegex(ValueError,'unrecognized'):
            costs.instrument({name:('text/javascript',lambda:b'')})

    def test_both_launches(self):
        a=costs.accept_exterior
        serve=a.server_routes
        with patch.object(a,'check',return_value=dict(exit=sample(),reload=sample())):
            report=costs.measure(None,None,None,restart=True)
        self.assertIs(a.server_routes,serve)
        self.assertEqual(report['exit'],report['reload'])
        result=report['exit']['summary']
        self.assertEqual(result['pairs'],21)
        self.assertEqual(result['probe']['guestUs'],50)
        self.assertNotIn('guestUs',result['control'])
        self.assertEqual(result['meanProbeDeltaUs'],0)
        self.assertNotIn('intervals',report['exit'])

    def test_accounting(self):
        for key in ('wallUs','runUs','guestUs','fixedCalls','frame'):
            data=sample()
            data['walkCosts'][2][key]+=10
            with self.assertRaises(ValueError):
                costs.extract(data)

    def test_decimated_calls(self):
        data=sample()
        for row in data['walkCosts'][2::2]:
            row.update(stride=8,sampled=3)
        self.assertEqual(costs.extract(data)['summary']['probe']['sampled'],3)
        data['walkCosts'][2]['sampled']=5
        with self.assertRaisesRegex(ValueError,'sampled call count'):
            costs.extract(data)
