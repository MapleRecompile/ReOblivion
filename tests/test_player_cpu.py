from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf.player_cpu import counts, install
from tools.perf.scalar_soak import SAVE, SOAK


class PlayerCPU(unittest.TestCase):
    def test_preserve_low_frequency_zones_and_empty_window(self):
        a=['zone','00401000',2,5]
        b=['zone','006d8000',0,1]
        data=[dict(rows=[a,['js','host.mjs',3,0]]),dict(rows=[b,a])]
        self.assertEqual(counts(data),[[0x401000,7,7],[0x6d8000,0,1]])
        for bad in [a,['zone','something',1,0],['zone','00112233',-1,3]]:
            with self.assertRaises(ValueError):
                counts([dict(rows=[a,bad])])

    def test_preserve_original_menu_route_until_soak(self):
        paths=[SAVE,SOAK,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            root=Path(folder)
            (root/'web/host').mkdir(parents=True)
            for name in ('runtime','startup','locals'):
                value='memory:w.memory,run:w.run,advance' if name=='runtime' else (ROOT/f'web/host/{name}.mjs').read_text()
                (root/f'web/host/{name}.mjs').write_text(value)
            timed=routes.copy()
            install(timed,root,profile=False)
            self.assertNotIn(b"console.profile",timed[SOAK][1]())
            self.assertIn(b"batchPoll(rt)",timed[SOAK][1]())
            install(routes,root)
            script=routes[SAVE][1]()
            self.assertLess(script.index(b'checkSoakWalk(exterior.'),script.index(b'route.driver.run=w.run;'))
            self.assertIn(b'run:w.sidecarRun,',routes['/web/host/runtime.mjs'][1]())
            soak=routes[SOAK][1]()
            self.assertIn(b'batchPoll(rt)',soak)
            self.assertEqual(soak.count(b"console.profile('walk-steady')"),1)
            self.assertEqual(soak.count(b"console.profileEnd('walk-steady')"),1)
