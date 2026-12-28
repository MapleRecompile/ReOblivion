import json
from pathlib import Path
import unittest

from tools.build_client import region_owners, region_router
from tools.perf.cluster_walk import cluster


class ClusterWalk(unittest.TestCase):
    def test_use_earlier_visits_and_bound_existing_blocks(self):
        hot={0x1010,0x1210,0x1410}
        edges=[(0x1210,0x1410,5,300),(0x1010,0x1210,6,1),(0x1410,0x1610,4,200)]
        report,added,owners=cluster(hot,edges,limit=2)
        self.assertEqual(owners,[(0x1200,0x1000)])
        self.assertFalse(added)
        self.assertEqual((report['training'],report['heldOut']),(6,1))
        report,added,owners=cluster(hot,edges+[(0x1610,0x1010,7,2)])
        self.assertEqual(owners,[(0x1200,0x1000),(0x1400,0x1000),(0x1600,0x1000)])
        self.assertEqual(added,[0x1610])
        self.assertEqual(report['heldOut'],503)

    def test_refuse_missing_or_indirect_zone_owners(self):
        pcs=(0x1010,0x1210,0x1410)
        for bad in [[(0x1200,0x1100)],[(0x1200,0x1000)]*2,[(0x1200,0x1400)],
                    [(0x1400,0x1200),(0x1200,0x1000)],[(0x1600,0x1400)]]:
            with self.assertRaises(ValueError):
                region_owners(pcs,bad)
        with self.assertRaises(ValueError):
            region_router(pcs,indexed=True,front=True,owners=[(0x1200,0x1000)])
        code=region_router(pcs,indexed=True,front=True,wide=True,owners=[(0x1400,0x1000)])
        self.assertIn('ids[]={1,2,1}',code)
        self.assertNotIn('zone_00001400',code)

    def test_recorded_graph(self):
        from tools.export.regions import EXPANDED_PCS,WALK_PCS
        folder=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb'
        report=json.loads((folder/'walk-cluster.json').read_text())
        pcs=set(EXPANDED_PCS+WALK_PCS)
        for name in ['steady','wide']:
            earlier=json.loads((folder/f'walk-{name}.json').read_text())
            pcs.update(int(pc,16)for pc in earlier['selection']['added'])
        extra={int(pc,16)for pc in report['added']}
        self.assertTrue(extra.isdisjoint(pcs))
        pcs.update(extra)
        pairs=[(int(a,16),int(b,16))for a,b in report['owners']]
        owner=region_owners(pcs,pairs)
        self.assertEqual(len(owner),report['selection']['merged'])
        self.assertEqual(len({pc>>9 for pc in pcs})-len(owner),report['selection']['groups'])
        self.assertEqual(sum(report['heldOutKinds'].values()),report['heldOut'])
