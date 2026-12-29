import unittest

from tests.test_defer_state import BODY,WRITES
from tools.perf.flag_edges import FUNCTION,after_reads,opportunities,replaced,summarize


class FlagEdges(unittest.TestCase):
    def test_guard_is_only_a_model_of_integer_reads(self):
        for read in ('rd8(c->r[1])','rd16((c->r[7] + 0x4u))','rd32(0x100u)'):
            code='uint32_t r_ = '+read+';\n'+WRITES
            self.assertFalse(replaced(code))
            self.assertEqual(after_reads(code),{'cf','of','zf','sf','pf'})
        cmp='uint32_t a_ = rd32(ad_), b_ = c->r[2];\n'+WRITES
        addr='uint32_t ad_ = c->r[0];\n'
        self.assertTrue(after_reads(addr+cmp))
        self.assertFalse(after_reads(cmp))
        self.assertFalse(after_reads(addr+'ad_ = 0;\n'+cmp))
        for line in ('wr32(0x4u,0);','r_ = rd32(c->eflags_cf);','r_ = rd32(rd32(c->r[1]));',
                     'if (a_) {','r_ = rd8(unknown());','r_ = c->eflags_pf;'):
            self.assertFalse(after_reads(line+'\n'+WRITES))

    def test_condition_stays_and_two_successors_count_once(self):
        bodies={int(pc,16):body for pc,body in FUNCTION.findall(BODY)}
        edges=opportunities(bodies,replaced)
        self.assertEqual(edges,{256:{258:{'cf','of','sf','pf'},259:set()}})
        counts=[(256,20,10),(258,15,200)]
        self.assertEqual(summarize(edges,counts)['held']['bothTargets'],0)
        bodies[259]=bodies[258]
        edges=opportunities(bodies,replaced)
        self.assertEqual(summarize(edges,counts)['held'],
                         dict(samples=210,anyTarget=10,bothTargets=10,commonFlag=10,
                              parity=10,crossZone=0,maxStores=40))
        bodies[256]=bodies[256].replace('parity8','unknown')
        self.assertFalse(opportunities(bodies,replaced))

    def test_rank_only_by_first_window(self):
        edges={512:{513:{'pf'}},64:{512:{'cf'}}}
        result=summarize(edges,[(512,5,1000),(64,6,1)])
        self.assertEqual(result['top'][0]['pc'],'0x40')
        self.assertEqual(result['held']['crossZone'],1)
        self.assertEqual(result['held']['parity'],1000)
