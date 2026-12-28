import unittest

from tools.perf.defer_state import replaced, specialize

WRITES = """        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
"""
BODY = """void hot_00000100(X86 *RECOMP_CTX c) {
    {
        uint32_t r_ = c->r[1] & 0xffu;
""" + WRITES + """    }
    if (c->eflags_zf) { c->eip = 0x101u; recomp_jump(c, 0x102u); return; }  /* branch */
    c->eip = 0x101u; recomp_jump(c, 0x103u); return;
}
void hot_00000102(X86 *RECOMP_CTX c) {
    uint32_t r_ = c->r[0] & 0xffu;
""" + WRITES + """}
        hot_00000100(c);
        prev=0x100u;
        if (!left || reob_fault) return true;
        if (c->eip == 0x102u) { --left; goto L_00000102; }
        return true;
L_00000102:
        hot_00000102(c);
"""


class DeferState(unittest.TestCase):
    def test_barriers(self):
        for prefix in ['rd8(3);','wr32(2, 7);','return;','if (r_) {','c->eip = 4;',
                       'uint32_t b_ = c->eflags_cf;', 'r_ = c->r[8];', 'r_ /= a_;',
                       'c->eflags_cf = unknown(r_);', 'c->eflags_pf = c->eflags_af;']:
            with self.subTest(prefix=prefix):
                self.assertFalse(replaced(prefix+'\n'+WRITES))

    def test_continuation(self):
        code,metrics,selected=specialize(BODY)
        self.assertIn('room && !reob_fault && ((r_ == 0))', code)
        self.assertIn('hot_00000100(c,left!=0);', code)
        self.assertIn('const uint32_t next=c->eip;', code)
        self.assertEqual(code.count(WRITES),2)
        self.assertEqual(metrics['outputs'],4)
        self.assertEqual(list(selected),[256])
        code=specialize(BODY.replace('if (c->eflags_zf)', 'if (!c->eflags_zf)'))[0]
        self.assertIn('room && !reob_fault && !((r_ == 0))',code)
        self.assertNotIn('room',specialize(BODY,False)[0])

    def test_successor_must_be_unconditional_and_complete(self):
        for altered in [BODY.replace('c->r[0]', 'rd8(0)'),
                        BODY.replace('L_00000102:\n','L_00000102:\n        helper();\n'),
                        BODY.replace(WRITES+'}',WRITES.replace('eflags_pf','eflags_af')+'}')]:
            self.assertFalse(specialize(altered)[2])
