from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes,prepare
from tools.perf import lock_sites as trial


def samples():
    return [dict(frame=0,lockHits=50,sites=[25,2,4,3],siteRows=[]),
            dict(frame=2,lockHits=72,sites=[36,5,11,8],siteRows=[[4,1,2,3],[7,2,5,2]],
                 locks=[8,14],frameRows=[[40000,50,0,0],[20000,40,0,0]])]


class LockSites(unittest.TestCase):
    def test_probe_attaches_after_the_standalone_counters(self):
        files=routes()
        with TemporaryDirectory() as folder:
            host=Path(folder)
            prepare(host)
            trial.lock_soak.install(files,host,timing=True,seconds=120)
            trial.opt_soak.instrument(files)
            trial.instrument(files)
        code=files[trial.SOAK][1]().decode()
        self.assertEqual(code.count('rt.lockSites()'),2)
        self.assertEqual(code.count('siteRows.splice(0)'),1)
        sample=code[code.index('  function sample()'):code.index('  const locks=[],siteRows=[];')]
        self.assertIn('sites:previousSites,siteRows:siteRows.splice(0)',sample)
        self.assertLess(code.index('let previousSites='),code.index('await checkpoint(sample())'))
        subprocess.run(['node','--check','--input-type=module'],input=code,text=True,check=True)
        with self.assertRaises(ValueError):
            trial.instrument(files)

    def test_peak_can_differ_from_longest_frame(self):
        window=trial.summarize(samples())['windows'][0]
        self.assertEqual(window['medians'],[5.5,1.5,3.5,2.5])
        self.assertEqual(window['slowest']['frame'],1)
        self.assertEqual(window['busiest']['frame'],2)
        self.assertEqual(window['sums'],[11,3,7,5])

    def test_invalid_intersection_and_noninteger_counters(self):
        for invalid in ([4,1,4,3],[4,3,2,3],[4,1,2,0],[9,0,0,0],[4,0,False,0],
                        [3,-1,2,2],[1],[2**53,0,0,0]):
            with self.subTest(invalid=invalid),self.assertRaises(ValueError):
                trial.check(invalid,8)

    def test_inconsistent_checkpoints(self):
        for key,value in [('sites',[36,5,10,8]),('locks',[8]),('frameRows',[]),('siteRows',[])]:
            rows=samples()
            rows[1][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                trial.summarize(rows)
