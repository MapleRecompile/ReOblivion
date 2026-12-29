import unittest

from tools.perf import store_engine as engine


PUSH='    c->r[4] -= 4; wr32(c->r[4], v_);\n'
SPILL='    wr16((c->r[4] + 0x40u), v_);\n'
ABS='    wr8(0x10000u, v_);\n'


class StoreEngine(unittest.TestCase):
    def test_preflight_uses_original_stack_and_actual_store_width(self):
        self.assertEqual(engine.span(PUSH+SPILL+PUSH),(-8,62,3))
        self.assertEqual(engine.span(PUSH+'    c->r[4] += 4;\n'+SPILL+PUSH),(-4,66,3))
        self.assertEqual(engine.span(ABS*3),(0,0,3))
        self.assertEqual(engine.span(PUSH*3+'    c->r[4] += 8u; return;\n'),(-12,0,3))
        self.assertEqual(engine.span(PUSH*2+'    wr64(c->r[4], v_);\n'),(-8,0,3))

    def test_ambiguous_addresses_and_side_effects_keep_the_original(self):
        self.assertIsNone(engine.span(PUSH*2))
        for other in ['c->r[4] = rd32(c->r[2]);','c->r[4]--;','++c->r[4];',
                      'c->r[4] -= 12;','c->r[4] &= 255;','if (flag) return;',
                      'wr32(0xffffu, v_);','wr32(0x3ffffffdu, v_);',
                      'wr32((c->r[4] + 0xffffffffu), v_);','wr16(c->r[2], v_);',
                      'rep_movsd(c);','wrf32(c->r[4],v_);','reob_stop(c,0,0);']:
            with self.subTest(other=other):
                self.assertIsNone(engine.span(PUSH+other+'\n'+PUSH*2))

    def test_fallback_is_byte_exact_and_reads_remain_in_order(self):
        raw='void hot() {\n'+PUSH+'    v_=rd32(c->r[4]);\n'+SPILL+ABS+'}'
        original='void hot() {\n    original();\n}'
        result,n=engine.specialize(raw,original)
        self.assertEqual(n,3)
        self.assertTrue(result.endswith('    original();\n}'))
        self.assertIn(engine.GUARD+' && c->r[4]>=GUEST_NULL_LIMIT+4u && c->r[4]<=GUEST_SIZE-62u',result)
        self.assertLess(result.index('store_word<uint32_t>'),result.index('rd32('))
        self.assertLess(result.index('rd32('),result.index('store_word<uint16_t>'))
        self.assertLess(result.index('store_word<uint16_t>'),result.index('store_word<uint8_t>'))
        self.assertEqual(engine.specialize(raw.replace(SPILL,''),original),(original,0))
