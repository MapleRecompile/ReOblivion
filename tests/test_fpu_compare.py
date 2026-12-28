import unittest

from tools.perf.fpu_compare import PAIR,double_load,replace


PAIR_BODY="""    fpush(c, (double)rdf32((c->r[1] + 0x114u)));  /* 00700b93 FLD float ptr [ECX + 0x114] */
    {   /* 00700b99 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
"""


class ComparePop(unittest.TestCase):
    def test_only_fuse_exact_compare_and_two_drops(self):
        for body in (PAIR_BODY.replace('        fdrop(c);\n','',1),
                     PAIR_BODY.replace('ST(c, 1)','ST(c, 2)'),
                     PAIR_BODY.replace('    {','L_00700b99: ;\n    {'),
                     PAIR_BODY.replace('rdf32','rdf64')):
            self.assertIsNone(PAIR.search(body))
        with self.assertRaisesRegex(ValueError,'different double-load'):
            double_load(PAIR_BODY,0)

    def test_keep_comparator_and_preserve_old_integer_payload(self):
        for func in ('fucom','fcom'):
            body=PAIR_BODY if func=='fucom' else PAIR_BODY.replace('FUCOMPP','FCOMPP').replace('fucom','fcom')
            result,n=PAIR.subn(replace,body)
            self.assertEqual(n,1)
            self.assertLess(result.index('rdf32('),result.index(func+'(c,v,c->st[old]);'))
            self.assertNotIn('st_bits[old]',result)
            self.assertIn('c->st_bits[slot]=0;',result)
            self.assertIn('c->st_exact[old]=c->st_exact[slot]=0;',result)
            self.assertIn('c->fpu_top=(old+1u)&7u;',result)
