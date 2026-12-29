import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes,prepare
from tools.analyze.pe import REPORT,ROOT
from tools.perf import approach,approach_cpu,cold_spike,ini_soak,lock_cache,lock_soak,opt_soak,soak_cpu
from tools.perf.scalar_soak import SOAK


class ApproachCPU(unittest.TestCase):
    def test_only_steady_worker_is_sampled(self):
        files=routes()
        profile=ini_soak.PROFILE
        files[profile]=('text/javascript',(ROOT/profile[1:]).read_bytes)
        with TemporaryDirectory() as folder:
            host=Path(folder)
            prepare(host)
            soak_cpu.instrument(files)
            lock_soak.install(files,host,timing=True)
            opt_soak.instrument(files)
            approach.install(files)
            ini_soak.install(files,'distance',async_music=True)
            code=files[SOAK][1]()
            self.assertEqual(code.count(b"console.profile('walk-steady')"),1)
            self.assertEqual(code.count(b"console.profileEnd('walk-steady')"),1)
            self.assertIn(b'cpu=undefined',code)
            self.assertIn(b'frameRows',code)
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
        for n in (99,2001,True,173.5):
            with self.assertRaisesRegex(ValueError,'sampling interval'):
                approach_cpu.run(None,None,None,None,n)

    def test_verified_distance_capture(self):
        result=json.loads((REPORT/'approach-cpu-733-distance-da2c52a25e88-local.json').read_bytes())
        self.assertEqual(result['wasm'],cold_spike.COLD)
        self.assertEqual(result['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(result['resolution'],'1920x1080')
        self.assertEqual(result['musicUnderruns'],0)
        self.assertTrue(result['asyncMusicStart'])
        self.assertEqual(result['preset'],'distance')
        lock_soak.check_preset(result['ini'],'distance')
        self.assertEqual(result['approach']['settleFrames'],16)
        self.assertEqual(len(result['windows']),2)
        for i,w in enumerate(result['windows']):
            self.assertEqual(w['interval'],733)
            self.assertEqual(sum(w['hits'].values()),w['samples'])
            self.assertEqual(sum(z[i+1] for z in result['zones']),w['hits']['zone'])
            self.assertEqual(w['counts30s']['frame'],result['ini']['windows'][i]['frames'])
            self.assertGreater(w['counts30s']['lockHits'],0)
            self.assertGreater(w['last']-w['first'],0)
            self.assertLessEqual(sum(a+b for _,a,b in w['otherMain']),w['hits'].get('wasm',0))
