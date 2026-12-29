import unittest

from tools.perf import lookup_parents as probe


class LookupParents(unittest.TestCase):
    def test_distinguishes_tail_calls_and_unresolved_sites(self):
        sample=dict(peakParents=dict(frame=52,hits=20,rows=[[0x423c53,3],[0x456789,9]],
                                     unknown=[0,3,1],bad=0,other=4,overflow=0))
        busy=dict(frame=52,counts=[30,20,20,20])
        table={0x423c53:[0x41d1b7,0x41d1b0,0x423c4c],0x456789:[0x41d197,0x4cdf00,0x456780]}
        checked=probe.peak(sample,busy,table)
        self.assertEqual(checked['ranked'][0],dict(returnPC='0x456789',hits=9,block='0x456780',
                          entry='0x4cdf00',wrapper='0x41d197',key='0x31'))
        self.assertEqual(checked['ranked'][1]['entry'],'0x41d1b0')
        for k,v in [('frame',1),('hits',19),('unknown',[4]),('unknown',[4,0,False]),
                    ('rows',[[0x400000,12]]),('rows',[[0x423c53,1],[0x423c53,11]]),
                    ('bad',1),('other',-1),('overflow',1)]:
            with self.subTest(k=k,v=v),self.assertRaises(ValueError):
                probe.peak(dict(peakParents={**sample['peakParents'],k:v}),busy,table)

    def test_static_candidates_cover_the_three_observed_accessors(self):
        if not (probe.ROOT/'generated/post/source-map.json').exists():
            self.skipTest('local generated source map required')
        from collections import Counter
        table=probe.parents()
        self.assertEqual(Counter(w for w,e,b in table.values()),{0x41d1b7:120,0x41d2b7:129,0x41d197:31})
        self.assertEqual(table[0x423c53],[0x41d1b7,0x41d1b0,0x423c4c])

    def test_regular_tasks_only_at_existing_yield_points(self):
        import subprocess
        code="""async function test(start) {
  const queueProbe={};
  if (swapped || late) {
        if (reading) await scheduler.postTask(()=>{},{priority:'background'});
        else await scheduler.yield();
  }
    samples.at(-1).queueProbe=queueProbe;
}"""
        files={probe.SOAK:('text/javascript',lambda:code.encode())}
        probe.regular_turns(files)
        code=files[probe.SOAK][1]().decode()
        self.assertEqual(code.count('scheduler.postTask('),1)
        self.assertEqual(code.count('await scheduler.yield()'),1)
        self.assertLess(code.index('if (swapped || late)'),code.index('reading || before-taskAt>=64'))
        self.assertIn('taskCounts={extraTurns,musicTurns}',code)
        subprocess.run(['node','--check','--input-type=module'],input=code,text=True,check=True)
        with self.assertRaises(ValueError):
            probe.regular_turns(files)
