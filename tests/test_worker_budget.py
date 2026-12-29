import unittest

from tools.perf.worker_budget import describe


class TimeCategories(unittest.TestCase):
    def test_other_tasks_can_consume_cpu_during_a_yield_or_wait(self):
        cases=[(81401,78024,0,41700),(60000,50400,10000,0),
               (52000,51000,0,0),(50000,50000,0,0),(80000,41000,32000,0)]
        rows=[dict(elapsed=t,trace=t,cpu=c,wait=w,park=p,draws=833,pages=0)
              for t,c,w,p in cases]
        result=describe(rows)
        self.assertEqual(result['wallOver50'],4)
        self.assertEqual(result['cpuOver50'],3)
        self.assertEqual(result['cpuOver50OutsideSlow'],2)

    def test_trace_wall_time_is_not_deducted_from_cpu(self):
        row=dict(elapsed=50000,trace=50000,cpu=21000,wait=0,park=0,draws=1,pages=0)
        first=dict(row,gc=16000,jit=2000,wasm=3000,engineUnion=17000)
        second=dict(row,gc=0,jit=0,wasm=0,engineUnion=0)
        data=describe([first,second])
        self.assertEqual(data['cpuMs'],21)
        self.assertEqual(data['engine']['gc']['frames'],1)
        self.assertEqual(data['engine']['engineUnion'],dict(
            frames=1,meanMs=8.5,p99Ms=17,maxMs=17,over1=1,over8=1))
        for value in [15000,22000]:
            with self.assertRaisesRegex(ValueError,'inconsistent engine union'):
                describe([dict(first,engineUnion=value)])
