import json
import unittest

from tools.accept_exterior import ROOT
from tools.perf.hd_exterior import SIZES, instrument


class ExteriorDisplay(unittest.TestCase):
    def test_only_override_disposable_player_and_extend_modes(self):
        for size,(w,h) in SIZES.items():
            routes={path:('text/javascript',(ROOT/path[1:]).read_bytes) for path in
                    ('/web/host/d3d9.mjs','/web/vfs/profile.mjs')}
            routes['/profile']=('application/json',lambda:b'{"path":[1]}')
            self.assertEqual(instrument(routes,size),w*h)
            profile=json.loads(routes['/profile'][1]())
            self.assertEqual(profile,dict(path=[1],extent=dict(width=w,height=h)))
            self.assertIn(f'[1024,768],[{w},{h}]];',routes['/web/host/d3d9.mjs'][1]().decode())
            ini=routes['/web/vfs/profile.mjs'][1]().decode()
            for key,value in [('w',w),('h',h)]:
                self.assertGreater(ini.index(f"if (id==='display\\0isize {key}') return '{value}';"),
                                   ini.index('personal=parse('))
            with self.assertRaises(ValueError):
                instrument(routes,size)
