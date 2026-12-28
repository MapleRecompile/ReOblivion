import subprocess
import unittest

from tools.accept_exterior import ROOT, batch_soak_routes, check_batches, poll_soak_routes
from tools.perf.worker_soak import instrument


class PlayerBatchSoak(unittest.TestCase):
    def test_same_controller_for_traced_and_untraced_soaks(self):
        name='/tests/host/exterior_soak.mjs'
        paths=[name,'/web/host/startup.mjs','/web/host/media_graph.mjs']
        for trace in (False,True):
            routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
            if trace:
                instrument(routes,'worker-probe-',True)
            poll_soak_routes(routes)
            batch_soak_routes(routes)
            code=routes[name][1]()
            self.assertEqual(routes['/web/play-poll.mjs'][1](),(ROOT/'web/play-poll.mjs').read_bytes())
            for required in (b'batchPoll(rt)',b'polls.next(i)',b'i+=polls.count-1',
                             b'if (swapped || !(i%2048)', b'soak Present did not return'):
                self.assertEqual(code.count(required),1)
            self.assertNotIn(b'rt.poll(65536)',code)
            self.assertEqual(b'workerTiming.step' in code,trace)
            subprocess.run(['node','--input-type=module','--check'],input=code,check=True)

    def test_counts_are_cumulative_and_allow_a_low_hit_window(self):
        samples=[dict(frame=f,pollCalls=c,pollTurns=t)
                 for f,c,t in [(0,0,0),(100,1000,2000),(200,2000,3000)]]
        check_batches(samples)
        for changes in (dict(pollTurns=2999),dict(pollCalls=1099),dict(pollTurns=3000000),
                        dict(pollCalls=None),dict(frame=100)):
            with self.assertRaises(ValueError):
                check_batches(samples[:-1]+[dict(samples[-1],**changes)])
