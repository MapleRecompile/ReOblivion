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
        with self.assertRaisesRegex(ValueError,'fixed player'):
            run(None,None,None,None,lock_cache=True,inline_pair=True)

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

    def test_last_packet_to_resume_intersects_only_same_thread_visible_events(self):
        detail={'spans':[
            [2,'background',5,35,27,None],
            [2,'refill',8,1,1,'background'],
            [2,'refill',11,3,2,'background'],
            [2,'background',40,7,4,None],
            [2,'background',50,10,9,None],
            [2,'refill',58,2,1,'background'],
            [2,'yield',65,13,11,None],
            [2,'refill',67,3,2,'yield']]}
        data={'fields':list('abc'),'windows':[{'rows':[[2,80,80]],'yieldDetail':detail}]}
        trace={'marks':[[1,7,9,100,43],[2,7,9,180,104]],'spans':[
            [7,9,107,110,'gc'],[7,9,110,130,'gc'],[7,9,115,125,'gc'],
            [7,9,119,123,'wasm'],[7,9,128,141,'jit'],[7,9,143,170,'gc']]}
        correlate(data,trace)
        self.assertEqual(detail['afterSend'],[[2,14,26,16,4,12,26],[2,60,0,0,0,0,0]])
        self.assertEqual(data['windows'][0]['rows'][0][3:],[50,4,13,61])

    def test_reject_refill_outside_background(self):
        from tools.perf.scan_worker import after_send
        outer=[2,'background',3,10,8,None]
        refill=[2,'refill',6,5,3,'background']
        for entries in ([refill],[outer,refill,refill],[outer,[3,*refill[1:]]],
                        [outer,[2,'refill',12,2,1,'background']]):
            with self.assertRaisesRegex(ValueError,'misaligned soundtrack'):
                list(after_send(entries))

    def test_resume_binds_the_playable_helper_after_clock_probes(self):
        import subprocess
        from tools.analyze.pe import ROOT
        from tools.perf.scan_worker import music_resume
        from tools.perf.worker_soak import instrument
        graph,soak='/web/host/media_graph.mjs','/tests/host/exterior_soak.mjs'
        routes={path:('text/javascript',(ROOT/path[1:]).read_bytes) for path in (graph,soak)}
        instrument(routes,'clock-',True)
        music_resume(routes)
        self.assertIn(b'service.onRead=resume.ready;',routes[graph][1]())
        self.assertIn(b'await rt.serviceMusic.park()',routes[soak][1]())
        for path in (graph,soak):
            subprocess.run(['node','--input-type=module','--check'],input=routes[path][1](),check=True)
