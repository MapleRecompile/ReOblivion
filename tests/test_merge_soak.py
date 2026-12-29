from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_plane_soak import windows
from tools.analyze.pe import ROOT
from tools.perf.merge_soak import install,verify
from tools.perf.scalar_soak import SAVE,SOAK


def samples():
    rows=windows()
    for cur in rows[1:]:
        pattern=cur['paired']['pattern']
        cur['passCounts']=[[1,2,1,1,1,2] if pattern[i%8]=='B' else [0,2,1,3,2,2] for i in range(41)]
    return rows


class MergeSoak(unittest.TestCase):
    def test_browser_probe_keeps_gpu_memory_and_submits_separate(self):
        display='/web/gpu/display.mjs'
        program='/web/gpu/programmable.mjs'
        paths=[SAVE,SOAK,display,program,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            host=Path(folder)
            (host/'web/host').mkdir(parents=True)
            (host/'web/host/runtime.mjs').write_text(
                'memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,')
            for name in ('startup','locals'):
                path=Path('web/host')/(name+'.mjs')
                (host/path).write_bytes((ROOT/path).read_bytes())
            install(routes,host)
        for name in (SOAK,display,program):
            subprocess.run(['node','--input-type=module','--check'],input=routes[name][1](),check=True)
        code=routes[SOAK][1]().decode()
        self.assertEqual(code.count('gpu:'),1)
        self.assertIn('gpu:memory()',code)
        self.assertIn('passCounts:gpu.splice(0)',code)
        self.assertIn('rt.inlineMathBatch(true)',code)
        self.assertEqual(code.count('target.setMergePasses(trial.enabled())'),2)
        self.assertLess(code.index('passCounts:gpu.splice(0)'),code.index('if (swapped) target.setMergePasses'))

    def test_excludes_warmup_and_incomplete_tail(self):
        report=verify(samples())
        self.assertEqual(len(report['gpu']),2)
        for order in report['gpu'].values():
            self.assertEqual(order['A']['submits'],12)
            self.assertEqual(order['B'],dict(frames=4,passes=8,clears=4,submits=4,uploads=4,draws=8))

    def test_inconsistent_draws_submissions_and_modes(self):
        for i,j,value in [(0,0,1),(1,0,0),(32,1,3),(32,2,0),(32,3,1),(33,3,4),
                          (33,4,2),(40,5,3),(40,5,True)]:
            data=samples()
            data[1]['passCounts'][i][j]=value
            with self.assertRaisesRegex(ValueError,'GPU'):
                verify(data)
        data=samples()
        data[1]['passCounts'].pop()
        with self.assertRaisesRegex(ValueError,'missing GPU'):
            verify(data)

    def test_enabled_but_no_passes_merged(self):
        data=samples()
        for row in data[2]['passCounts'][32:40]:
            row[3]=3
        with self.assertRaisesRegex(ValueError,'no submissions merged'):
            verify(data)
