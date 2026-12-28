import subprocess
import unittest
from unittest.mock import patch

from tools.accept_exterior import ROOT, batch_soak_routes, poll_soak_routes
from tools.perf import music_task, worker_soak


def modules():
    paths=['tests/host/save_scene','tests/host/exterior_soak','web/host/media_graph','web/host/startup']
    return {'/'+path+'.mjs':('text/javascript',(ROOT/(path+'.mjs')).read_bytes) for path in paths}


class MusicTask(unittest.TestCase):
    def test_baseline_and_candidate_routes(self):
        original=worker_soak.instrument
        for baseline in (True,False):
            def trial(*_,yield_detail,batch):
                self.assertTrue(yield_detail and batch)
                routes=worker_soak.instrument(modules(),'worker-test-',yield_detail)
                poll_soak_routes(routes)
                batch_soak_routes(routes)
                return routes
            with patch.object(worker_soak,'run',trial):
                routes=music_task.run(None,None,None,None,None,batch=True,baseline=baseline)
            self.assertIs(worker_soak.instrument,original)
            self.assertEqual('/tools/perf/music_task.mjs' in routes,not baseline)
            for name in ('save_scene','exterior_soak'):
                code=routes['/tests/host/'+name+'.mjs'][1]()
                self.assertEqual(code.count(b'nextMusicTask()'),int(not baseline))
                self.assertEqual(code.count(b"priority:'background'"),int(baseline))
                self.assertEqual(code.count(b'await scheduler.yield()'),1)
                if name=='exterior_soak':
                    self.assertIn(b'polls.next(i)',code)
                    self.assertEqual(code.count(b'workerTiming.step?.(priority)'),int(not baseline))
                subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

    def test_real_media_graph_and_synthetic_stalled_callbacks(self):
        routes=music_task.candidate(worker_soak.instrument(modules(),'worker-test-',True))
        module=routes['/web/host/media_graph.mjs'][1]()
        subprocess.run(['node',ROOT/'tests/perf/music_task.mjs'],input=module,check=True)

    def test_visible_callback_is_nested_in_trace(self):
        trace={1000001+i:(t,t//2) for i,t in enumerate([1,20,32,70])}
        tags=zip(('user-visible','refill','sent','resume'),list(trace))
        self.assertEqual(worker_soak.intervals(20,tags,trace,(0,0),(100,50)),
            [[20,'user-visible',1,69,35,None],[20,'refill',20,12,6,'user-visible']])

    def test_task_duration_summary_separates_nested_music(self):
        spans=[[10,'background',0,52000,50000,None],[10,'refill',5,100,80,'background'],
               [11,'user-visible',20,10900,5400,None],[12,'background',0,10000,100,None]]
        stats=music_task.timings(dict(windows=[dict(yieldDetail=dict(spans=spans))]))
        self.assertEqual(stats['background'],dict(count=2,wallUs=62000,cpuUs=50100,maxUs=52000,
                                                  over10ms=1,over50ms=1))
        self.assertEqual(stats['user-visible']['over10ms'],1)
        self.assertEqual(stats['refill']['wallUs'],100)
