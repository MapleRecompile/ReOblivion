import unittest

from tests.test_zone_dot import MUL, STORE
from tools.perf.zone_pair_store import rewrite


FIRST=MUL+STORE
SECOND=(MUL.replace('true','false').replace('c->r[1]','c->r[4]')+
        STORE.replace('fto_float','reob_x87_store'))


class PairStore(unittest.TestCase):
    def test_preserve_alias_and_payload_paths(self):
        code,hits=rewrite(FIRST+SECOND)
        self.assertEqual(hits,2)
        fast,slow=code.split('    } else {\n')
        self.assertEqual(slow,FIRST+SECOND+'    }\n')
        self.assertIn('!g_watch_len && !g_dirty_count && !recomp_frame_watch',fast)
        self.assertIn('c->r[0]<=GUEST_SIZE-20u',fast)
        first=fast.index('wrf32(c->r[4],fto_float(c,result))')
        self.assertLess(fast.index('pair_binary<true>'),first)
        self.assertLess(first,fast.index('pair_binary<false>(c,rd32(c->r[4])'))
        self.assertEqual(fast.count('reob_x87_store(c,result)'),1)
        self.assertEqual(fast.count('fset(c,7,result)'),1)

    def test_barriers(self):
        for change in ['    access();\n','    c->r[0]=1;\n','    if (stop) return;\n']:
            body=FIRST+change+SECOND
            self.assertEqual(rewrite(body),(body,0))
        for bad in ('0x1000u','(c->r[1] + 0xfffffffcu)','c->r[8]','next()'):
            body=FIRST.replace('c->r[1]',bad)+SECOND
            self.assertEqual(rewrite(body),(body,0))
        self.assertEqual(rewrite(FIRST),(FIRST,0))
