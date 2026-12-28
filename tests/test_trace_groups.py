import unittest

from tools.perf.trace_groups import measure,plan,static_edges


class TraceGroups(unittest.TestCase):
    def test_static_call_ignores_continuation_and_unknown_branch(self):
        p,t,k=0x401000,0x402000,0x401005
        rows={p:dict(exit='call',targets=['2000','1005']),t:dict(exit='return'),
              k:dict(exit='branch',targets=['1000','2000'])}
        edges,cold=static_edges(rows,[(p,9,8),(k,4,7),(t,2,3),(0x403000,5,6)])
        self.assertEqual((edges,cold),([(p,t,9,8)],6))

    def test_group_limit_and_no_holdout_leakage(self):
        pcs={512,1024,1536}
        edges=[(512,1024,20,0),(512,1536,10,999),(512,0,50,100)]
        groups,links=plan(pcs,edges,[],1,2,4)
        self.assertEqual(groups[512],groups[1024])
        self.assertNotEqual(groups[512],groups[1536])
        self.assertEqual(links,{(512,1024)})
        self.assertEqual(plan(pcs,edges,[],1,3,1)[1],links)
        self.assertEqual(plan(pcs,edges,[],1,3,4)[1],links|{(512,1536)})

    def test_static_edges_in_same_group_need_no_dynamic_predictor(self):
        result=measure({512,1024},[(1024,512,1,6),(512,0,1,4)],[(512,1024,8,2)],
                       [1,2],3,5,2,1)
        self.assertEqual(result['guards'],0)
        self.assertEqual(result['hotPct'],40)
        self.assertEqual(result['expandedPct'],20)
        self.assertEqual(result['expandedMs'],1)
