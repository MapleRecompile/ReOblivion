import unittest

from tools.perf.setter_loops import chains


def call(t):
    return f'''wr32(c->r[4], {t:#x}u);
        if (t_ - GUEST_SHIM_BASE) recomp_call(c, t_);
        recomp_jump(c, {t:#x}u);'''


class SetterLoops(unittest.TestCase):
    def setUp(self):
        self.code={1:call(2),2:call(3),3:'recomp_jump(c, 0x1u); recomp_jump(c, 0x4u);'}
        self.edges={'indirect-call':[(1,0x6e0080,256,0),(2,0x6dff70,500,300)]}

    def test_no_holdout_leakage(self):
        self.edges['indirect-call'].append((1,0,0,300))
        self.assertEqual(list(chains(self.code,self.edges)),[[(1,0x6e0080,2),(2,0x6dff70,3)]])
        self.edges['indirect-call'].append((2,0,1,0))
        self.assertFalse(list(chains(self.code,self.edges)))

    def test_reject_wrong_continuation_and_branch(self):
        for changed in (call(2).replace('0x2u','0x3u',1),call(1),call(2)+'recomp_jump(c, 0x4u);'):
            self.assertFalse(list(chains({**self.code,1:changed},self.edges)))
        self.assertFalse(list(chains(self.code,self.edges,257)))
