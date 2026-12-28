import unittest

from tools.perf.fpu_pair import guarded_case


ZONE='''    case 0x708901u:
    L_00708901:
        hot_00708901(c);
        prev=0x708901u;
        if (!left || reob_fault) return true;
        if (c->eip == 0x708935u) { --left; goto L_00708935; }
        if (c->eip == 0x70895du) { --left; goto L_0070895d; }
        return true;
'''
PCS=(0x708901,0x708935,0x70895d)


class ConstantRoute(unittest.TestCase):
    def test_resume_only_at_exact_local_case_with_budget(self):
        code=guarded_case(ZONE,'base_zone',PCS[0],PCS)
        self.assertIn('if (va==0x708901u && guarded_00708901(c))',code)
        self.assertIn('fast_00708901(c);\n        prev=0x708901u;',code)
        self.assertEqual(code.count('return base_zone('),2)
        self.assertNotIn('goto',code)
        self.assertLess(code.index('!left || reob_fault'),code.index('--left'))
        for pc in PCS[1:]:
            self.assertIn(f'if (c->eip == {pc:#x}u) {{ --left; return base_zone(c,{pc:#x}u,left,prev); }}',code)

    def test_reject_unknown_or_mismatched_successor(self):
        with self.assertRaises(ValueError):
            guarded_case(ZONE,'base_zone',PCS[0],PCS[:2])
        with self.assertRaises(ValueError):
            guarded_case(ZONE.replace('goto L_00708935','goto L_0070895d'),'base_zone',PCS[0],PCS)
