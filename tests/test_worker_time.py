import unittest

from tools.perf.worker_time import measure, origin_bounds


class WorkerTime(unittest.TestCase):
    def test_two_brackets_intersect_and_allow_timer_quantization(self):
        stamps=[[0,1050,100],[10000,11060,10080]]
        self.assertEqual(origin_bounds(stamps),(980,1050))
        self.assertEqual(origin_bounds(stamps,10),(970,1060))
        for other in ([200,300,400],[500,2600,700],[101,1200,100]):
            with self.subTest(other=other),self.assertRaises(ValueError):
                origin_bounds([stamps[0],other])
        with self.assertRaises(ValueError):
            origin_bounds([[0,100,4000000],[5000000,5000100,9000000]])

    def test_only_whole_polls_within_every_feasible_offset(self):
        # Bracket around [10, 50] ms at ±0.1 ms. CPU updates straddle both
        # endpoints. An ambiguous poll at 10 ms cannot count as the first one.
        polls=[(n*1000000,n*1000000+1000,1000000 if n==10 else n*100000 if n>=11 else 0)
               for n in range(9,52)]
        out=measure(polls,(-100000,100000),10_000_000,50_000_000)
        self.assertEqual(out,dict(wallUs=40000,coveredUs=37999,cpuUs=3800,outerUs=42001,
                                  outerCpuUs=5100,polls=39,largestGapUs=1001))

    def test_reject_missing_edges_backwards_clocks_or_counter_resets(self):
        polls=[(i,i,i) for i in range(13)]
        for rows in (polls[2:],polls[:-2],polls[:1]+polls[6:],polls[:5]+[(5,4,5)]+polls[6:],
                     polls[:5]+[(5,5,0)]+polls[6:]):
            with self.assertRaises(ValueError):
                measure(rows,(0,0),1,11)
        with self.assertRaises(ValueError):
            measure(polls,(0,10),1,11)
