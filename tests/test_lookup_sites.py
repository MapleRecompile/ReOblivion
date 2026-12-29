from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import unittest

from tests.test_lock_soak import routes,prepare
from tools.perf import lookup_sites as probe

VALID=[3,0,2,1,1,2,1,0,5,0,1,0,2,1]


def samples():
    return [dict(frame=0,lookupRows=[],peakLookup=None),
            dict(frame=2,lookupRows=[VALID.copy(),[0]*14],siteRows=[[4,3,3,3],[0]*4],
                 peakLookup=dict(frame=1,hits=3,callers=[[0x41d417,1],[0x41d137,2]]))]


class LookupSites(unittest.TestCase):
    def test_caller_partition_and_bounds(self):
        summary=probe.summarize(samples())[0]
        self.assertEqual(summary['callers'][0],[0x41d137,2])
        self.assertEqual(summary['peak']['clearCandidate'],2)
        self.assertEqual(summary['totals']['nodes'],5)
        for key,bad in [('frame',2),('hits',4),('callers',[[0x41d137,3],[0x41d137,0]]),
                        ('callers',[[0,3]]),('callers',[[0x41d137,2]])]:
            rows=samples()
            rows[1]['peakLookup'][key]=bad
            with self.assertRaises(ValueError):
                probe.summarize(rows)

    def test_nonmatching_or_inconsistent_counts(self):
        for index,bad in [(0,2),(1,1),(3,0),(4,2),(5,3),(7,1),(8,1),(8,193),(9,4),
                          (10,3),(11,4),(12,3),(12,0),(13,False)]:
            row=VALID.copy()
            row[index]=bad
            with self.subTest(index=index,bad=bad),self.assertRaises(ValueError):
                probe.check(row,3)
        probe.check([1,1]+[0]*12,1)

    def test_lookup_counters_include_zero_checkpoint_and_restart_each_frame(self):
        files=routes()
        with TemporaryDirectory() as folder:
            host=Path(folder)
            prepare(host)
            runtime=host/probe.RUNTIME[1:]
            runtime.write_text(runtime.read_text().replace('sidecarActive:','lockBatch,lockCount,sidecarActive:'))
            p=probe.lock_sites
            p.lock_soak.install(files,host,timing=True,seconds=120)
            p.opt_soak.instrument(files)
            probe.instrument(files)
        code=files[probe.SOAK][1]().decode()
        self.assertEqual(code.count('rt.resetLookups();'),2)
        self.assertLess(code.index('lookupRows.splice(0)'),code.index('await checkpoint(sample())'))
        self.assertLess(code.index('rt.lookupCallers()'),code.rindex('rt.resetLookups();'))
        self.assertIn('frameRows=[];\n          peakLookup=null;',code)
        subprocess.run(['node','--check','--input-type=module'],input=code,text=True,check=True)
