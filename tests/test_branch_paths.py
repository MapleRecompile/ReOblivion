from copy import deepcopy
import unittest

from tools.perf.branch_paths import ROOT, routes, summarize


class BranchPaths(unittest.TestCase):
    def test_verify_every_prefix_and_distinguish_budget_and_stops(self):
        chains=[[[1,2,9],[2,8,3],[3,5,4]]]
        record=dict(period=512,threshold=80000,
                    windows=[dict(start=t,end=t+15000,frames=70,skipped=1,entries=10000,samples=n)
                             for t,n in [(5000,19),(35000,9)]],
                    counts=[[0,6,3],[1,3,1],[4,1,0],[5,4,2],[6,1,0],[7,0,1],[8,2,2],[9,2,0]])
        self.assertEqual(summarize(record,chains)[0][1],
                         dict(pc='0x2',exits={'0x8':[1,0],'0x3':[4,2]},budget=[1,0],interrupted=[0,1]))
        for index in [0,3]:
            bad=deepcopy(record)
            bad['counts'][index][1]+=1
            bad['windows'][0]['samples']+=1
            with self.assertRaisesRegex(ValueError,'branch path'):
                summarize(bad,chains)

    def test_inject_into_temporary_worker_only(self):
        table={path:('text/javascript',(ROOT/path[1:]).read_bytes)
               for path in ['/tests/host/exterior_soak.mjs','/tests/host/save_scene.mjs']}
        code=routes(table,[[[1,2,3]]])['/tests/host/exterior_soak.mjs'][1]()
        self.assertIn(b'ordinaryBlocks(blockDriver,512,80000,followBranches([[[1, 2, 3]]]))',code)
