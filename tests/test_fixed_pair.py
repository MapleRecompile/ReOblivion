import subprocess
import unittest

from tools.analyze.pe import ROOT
from tools.perf.fixed_pair import instrument, summarize


class FixedPair(unittest.TestCase):
    def test_batch_toggle_is_local_to_the_instrumented_display(self):
        paths=['/web/gpu/display.mjs','/web/gpu/fixed.mjs','/tests/host/exterior_soak.mjs']
        routes={name:('text/javascript',(ROOT/name[1:]).read_bytes) for name in paths}
        instrument(routes)
        for name in paths:
            code=routes[name][1]()
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
        self.assertIn(b'fixedMode(next)',routes[paths[0]][1]())
        self.assertIn(b'fixedCounts.submits++',routes[paths[1]][1]())
        self.assertIn(b'reverse=!reverse',routes[paths[2]][1]())

    def test_reverse_windows_exclude_warmup_and_unmatched_tail(self):
        samples=[{}]
        for pattern in ('ABBABAAB','BAABABBA'):
            labels=(pattern*6)[:43]
            rows=[[1000 if k=='A' else 2000,13,10,0,0] for k in labels]
            submits=[1 if k=='A' else 3 for k in labels]
            samples.append(dict(paired=dict(pattern=pattern,rows=rows,submissions=submits),
                                timing=dict(intervals=43,ms=sum(row[0] for row in rows)/1000),
                                waitMs=0,yieldMs=0))
        for stats in summarize(samples):
            self.assertEqual(stats['groups'],1)
            self.assertEqual(stats['medianSavedMs'],-1)
            self.assertEqual(stats['A']['programDraws'],40)
            self.assertEqual(stats['A']['fixedDraws'],12)
            self.assertEqual(stats['A']['fixedSubmits'],4)
            self.assertEqual(stats['B']['fixedSubmits'],12)
        samples[1]['paired']['submissions'][1]=1
        with self.assertRaisesRegex(ValueError,'invalid fixed submissions'):
            summarize(samples)
