import unittest
from tools.perf.walk_cpu import shape, direct_calls, select, summary


class WalkCpu(unittest.TestCase):
    def test_classify_before_return(self):
        ret='c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;'
        for code,expected in [
                ('','bareRet'),('c->r[0] = 0x1u;','register'),
                ('c->r[0] = rd32(c->r[1]);','reads'),('wr32(c->r[1],0);','stores'),
                ('fset(c, 0, ST(c, 0)); wrf32(42,f);','fpWrite'),
                ('rep_movsd(c); fdrop(c);','fpBulk'),('unexpected(c);','other'),
                ('if (c->r[0]) return;','other'),('rd32(g_alias);','other')]:
            self.assertEqual(shape(code+ret)[0],expected)
        self.assertEqual(shape('return;')[0],'other')

    def test_only_calls_and_training_ranks(self):
        rows={1:{'exit':'branch'},2:{'exit':'indirect-call'},3:{'exit':'call'}}
        edges=[[1,5,10,5],[2,5,3,6],[3,5,2,50]]
        self.assertEqual(direct_calls(rows,edges)[5],61)
        sample=select(edges,{1},limit=1)
        self.assertEqual(sample['pcs'],['0x2'])
        self.assertEqual(sample['heldHits'],6)
        self.assertEqual(sample['held'],56)

    def test_normalize_active_clock(self):
        frame=dict(entries=1,draws=2,elapsedUs=100)
        data=dict(movement=dict(polls=24,forward=3),sample=dict(frames=[frame]*44))
        profile=dict(cpuUs=4000,elapsedUs=4100,samples=5,interval=100,node='test',gaps=0,
                     rows=[['router','run',1,0],['fn','foo',0,1],['zone','bar',1,1],['idle','idle',1,0]])
        row=summary(data,profile)
        self.assertEqual(row['active'],4)
        self.assertEqual(row['estimatedMs'],dict(router=.025,fn=.025,zone=.05))
        self.assertEqual(row['entries'],40)
        profile['samples']=6
        with self.assertRaises(ValueError):
            summary(data,profile)
