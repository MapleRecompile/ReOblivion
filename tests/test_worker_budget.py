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
