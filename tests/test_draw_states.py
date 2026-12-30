import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.perf.draw_states import instrument


class DrawStates(unittest.TestCase):
    def test_instrument_live_renderer_and_scene(self):
        files = ('/web/gpu/programmable.mjs','/web/gpu/display.mjs','/tests/host/save_scene.mjs')
        routes = instrument({s:('text/javascript',(ROOT/s[1:]).read_bytes) for s in files})
        code = routes[files[0]][1]().decode()
        self.assertEqual(code.count('gpuProbe.counts.scissorCalls++'),2)
        self.assertEqual(code.count('gpuProbe.counts.stencilCalls++'),1)
        self.assertIn('gpuProbe.draw(open,row,offsets,packet,target)',code)
        for _,read in routes.values():
            subprocess.run(['node','--check','--input-type=module'],input=read(),check=True)
