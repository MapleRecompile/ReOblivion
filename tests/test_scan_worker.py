import unittest

from tools.perf.scan_worker import correlate,union


class ScanWorker(unittest.TestCase):
    def test_nested_overlapping_and_boundary_spanning_collection(self):
        self.assertEqual(union([(10,30),(12,13),(26,36),(43,50)]),33)
        data={'fields':list('abc'),'windows':[{'rows':[[2,10,10],[3,10,10]]}]}
        trace={'marks':[[1,7,9,10,10],[2,7,9,20,20],[3,7,9,30,30],[1000001,7,9,17,16]],
               'spans':[[7,9,9,18,'gc'],[7,9,11,14,'gc'],[7,9,17,23,'jit'],
                        [7,9,19,25,'wasm'],[7,9,30,33,'gc']]}
        correlate(data,trace)
        self.assertEqual(data['fields'][3:],['gc','wasm','jit','engineUnion'])
        self.assertEqual(data['windows'][0]['rows'],[[2,10,10,8,1,3,10],[3,10,10,0,5,3,5]])
        trace['spans'][0][1]=10
        with self.assertRaisesRegex(ValueError,'unexpected trace span'):
            correlate(data,trace)

    def test_fixed_player_cannot_mix_reference_toggles(self):
        from tools.perf.scan_worker import run
        for option in ('resume','inline_pair'):
            with self.assertRaisesRegex(ValueError,'fixed player'):
                run(None,None,None,None,lock_cache=True,**{option:True})

    def test_absolute_present_indices_and_checkpoint_deltas(self):
        from tools.perf.scan_worker import attach_locks
        before=dict(pollCalls=6,pollTurns=500,lockHits=200,inlineHits=40,pairs=17,switches=5,frame=49)
        after=dict(pollCalls=8,pollTurns=550,lockHits=211,inlineHits=43,pairs=22,switches=5,frame=53,
                   locks=[1,2,3,5])
        window=dict(rows=[[51],[52]])
        attach_locks(window,before,after)
        self.assertEqual(window['batch'],dict(pollCalls=2,pollTurns=50,lockHits=11,inlineHits=3,
                                               pairs=5,switches=0,frame=4))
        self.assertEqual(window['lockHits'],[2,3])
        for rows in ([],[[49]],[[54]],[[50],[52]],[[51],[51]]):
            with self.assertRaisesRegex(ValueError,'misaligned lock trace'):
                attach_locks(dict(rows=rows),before,after)
        with self.assertRaisesRegex(ValueError,'misaligned lock trace'):
            attach_locks(window,before,dict(after,lockHits=212))
