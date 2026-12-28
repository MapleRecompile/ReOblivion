import unittest

from tools.perf.x87_shapes import describe


PAIR="""{ const uint32_t left_ = rd32(c->r[1]);
  fpush(c, (double)std::bit_cast<float>(left_));
  const uint32_t right_ = rd32(c->r[0]);
  fset(c, 0, reob_x87_binary<true>(c, left_, right_));
}
"""
ADD="""fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
fdrop(c);
"""
STORE="""wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
"""
LOAD='fpush(c, (double)rdf32(c->r[0]));\n'
DROP='fdrop(c);\n'


class Shapes(unittest.TestCase):
    def test_dot_product(self):
        body=PAIR+PAIR+ADD+PAIR+ADD+STORE+DROP
        result=describe(body)
        self.assertEqual(result['dot3'],1)
        self.assertEqual(result['arithmetic'],5)
        self.assertEqual(result['covered'],11)
        self.assertEqual(result['redundant'],9)
        for bad in (body.replace('true','false',1),body.replace(' + ST',' - ST',1),
                    body.replace('ST(c, 1)','ST(c, 3)',1),body.replace('fset','fxch',1)):
            self.assertEqual(describe(bad)['dot3'],0)

    def test_barriers_and_stack(self):
        for middle in ['recomp_call(c, 0x401000u);','fpush_st(c, 0);',
                       'fxch(c, 1);','if (flag) return;','wr32(c->r[1], 1);',
                       'fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));']:
            self.assertEqual(describe(LOAD+middle+'\n'+DROP)['slices'],0)
        self.assertEqual(describe(PAIR+STORE)['slices'],0)
        self.assertEqual(describe(PAIR+STORE+DROP)['pairStore'],1)
        self.assertEqual(describe(LOAD+'fcom(c, ST(c, 0), (double)rdf32(c->r[2]));\n'+DROP)['loadCompare'],1)

    def test_alias_and_register_dependency(self):
        self.assertEqual(describe(LOAD+STORE+LOAD+DROP+DROP)['readAfterStore'],1)
        self.assertEqual(describe(LOAD+STORE+DROP+LOAD+DROP)['readAfterStore'],0)
        self.assertEqual(describe(LOAD+'c->r[0] = rd32(c->r[2]);\n'+STORE+DROP)['registerReload'],1)
