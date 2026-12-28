from hashlib import sha256
import unittest
from unittest.mock import patch

from tools.perf.fpu_constant import generate,modes,PINS


class ConstantState(unittest.TestCase):
    def test_use_only_training_modes(self):
        summary=dict(globalMode=dict(top=0,cw='0x37f',hits=[9,5]),
                     top32=[dict(pc='0x708901',top=7,cw='0x7f',hits=[5,0])])
        states=modes(dict(summary=summary))
        self.assertEqual(set(states),set(PINS))
        self.assertEqual(states[0x708901],(7,0x7f))
        self.assertEqual(states[0x717120],(0,0x37f))

    def test_preserve_body_and_guard_inputs(self):
        for pc in PINS:
            raw=f'__attribute__((noinline)) void fn_{pc:08x}(X86 *RECOMP_CTX c) {{\n    original(c);\n}}\n'
            with patch.dict(PINS,{pc:sha256(raw.encode()).hexdigest()}):
                code=generate(pc,raw,3,0x37f)
                self.assertTrue(code.startswith(raw))
                self.assertEqual(code.count('original(c);'),2)
                self.assertIn('c->fpu_top==3u && c->fpu_cw==895u && g_mem==arena',code)
                self.assertIn('!(g_watch_len|g_dirty_count|recomp_frame_watch)',code)
                self.assertIn(f'else fn_{pc:08x}(&cpu);',code)
                self.assertIn('c->fpu_top=3u;\n    c->fpu_cw=895u;',code)
                if 'rd32(' in code:
                    self.assertLess(code.index('span(sp,'),code.index('rd32('))
                for args in [(8,0),(-1,0),(3,65536)]:
                    with self.assertRaises(ValueError):
                        generate(pc,raw,*args)
                with self.assertRaises(ValueError):
                    generate(pc,raw+' ',0,0x37f)
