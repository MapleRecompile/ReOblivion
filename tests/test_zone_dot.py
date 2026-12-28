import unittest

from tools.perf.zone_dot import rewrite


MUL="""    { const uint32_t left_ = rd32(c->r[1]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
"""
ADD="""    {   /* 00001000 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
"""
STORE="""    {   /* 00001001 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
"""
DOT=MUL+MUL+ADD+MUL+ADD+STORE


class Dot(unittest.TestCase):
    def test_group_and_alias(self):
        second=DOT.replace('c->r[1]','c->r[4]')
        code,count=rewrite(DOT+second)
        self.assertEqual(count,2)
        fast,slow=code.split('    } else {\n')
        self.assertEqual(slow,DOT+second+'    }\n')
        self.assertIn('c->r[0]<=GUEST_SIZE-20u',fast)
        self.assertIn('c->r[1]<=GUEST_SIZE-4u',fast)
        self.assertIn('!g_watch_len && !g_dirty_count && !recomp_frame_watch',fast)
        self.assertEqual(fast.count('dot_product('),6)
        self.assertLess(fast.index('wrf32('),fast.index('dot_product(c,c->r[4]'))
        self.assertEqual(fast.count('ftag_put('),2)

    def test_barriers(self):
        code,count=rewrite(DOT+'    mutate(c);\n'+DOT)
        self.assertEqual(count,2)
        self.assertEqual(code.count('!g_watch_len'),2)
        for bad in [DOT.replace('true','false',1),DOT.replace(' + ST',' - ST',1),
                    DOT.replace('ST(c, 1)','ST(c, 2)',1),DOT.replace('fto_float','reob_x87_store'),
                    DOT.replace('fdrop(c);','fdrop(c); side_effect();',1),DOT.replace('c->r[1]','x++')]:
            self.assertEqual(rewrite(bad),(bad,0))

    def test_reject_address(self):
        for bad in ('0x1000u','(c->r[1] + 0xfffffffcu)'):
            with self.assertRaises(ValueError):
                rewrite(DOT.replace('c->r[1]',bad,1))
