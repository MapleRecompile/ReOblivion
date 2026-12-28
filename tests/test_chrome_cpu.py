import unittest
from pathlib import Path

from tools.perf.chrome_cpu import instrument, summarize


class ChromeCpuTest(unittest.TestCase):
    def test_actual_markers_and_ambiguity(self):
        name='/tests/host/save_scene.mjs'
        load=Path(name[1:]).read_bytes
        route=instrument({name:('text/javascript',load)})
        data=route[name][1]()
        self.assertEqual(data.count(b"console.profile('walk-steady')"),1)
        self.assertEqual(data.count(b"console.profileEnd('walk-steady')"),1)
        for wrong in (b'',load()*2):
            with self.assertRaises(ValueError):
                instrument({name:('text/javascript',lambda:wrong)})

    def test_steady_only_and_exclusive_share(self):
        row=dict(intervals=[9]*4+[40000]*40,walkPrograms=[12]*4+[88]*40,
                 movement=dict(polls=24,forward=99),browser='Chrome')
        pair=dict(wasmSha256='a',moduleSha256='b',sourceWasm='c',cold=row,warm=row)
        profile=dict(samples=10,gaps=0,interval=100,elapsedUs=1600000,
                     rows=[[k,'name',1,1] for k in ['router','unit','zone','fn','js']])
        control=summarize(pair,[None,None])
        self.assertEqual(control['cold']['meanMs'],40)
        self.assertNotIn('samples',control['cold'])
        result=summarize(pair,[profile,profile])
        self.assertEqual(result['warm']['routeSharePct'],25)
        self.assertEqual(result['cold']['draws'],3520)
        for bad in [dict(profile,samples=9),dict(profile,elapsedUs=1200000),
                    dict(profile,rows=[['js','foo',5,5]])]:
            with self.assertRaises(ValueError):
                summarize(pair,[profile,bad])
