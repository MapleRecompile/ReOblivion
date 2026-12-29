from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf.tier_build import generate,insert


class TierBuild(unittest.TestCase):
    def test_only_after_primary_miss(self):
        driver='''extern "C" {
bool other() { return a || dispatch(&cpu, target); }
uint32_t run(uint32_t budget) {
    if (!(calls_region(&cpu,target,budget,previous) || dispatch(&cpu, target))) return reason;
    return 1;
}
}'''
        code=insert(driver)
        self.assertEqual(code.count('tier_execute('),2)
        self.assertIn('a || dispatch(&cpu, target);',code)
        self.assertIn('calls_region(&cpu,target,budget,previous) || tier_execute(&cpu,target,budget,previous) '
                      '|| dispatch(&cpu, target)',code)
        for invalid in (code,driver.replace('calls_region','region'),driver+driver):
            with self.assertRaises(ValueError):
                insert(invalid)

    def test_exact_targets_budget_and_trap_site(self):
        with TemporaryDirectory() as temp:
            source=Path(temp)
            pcs=(0x401000,0x401008,0x401200)
            lines=['void reob_stop(X86*,unsigned,unsigned);']
            rows={}
            for pc in pcs:
                rows[pc]=dict(guestVA=f'0x{pc:08X}',entry=f'fn_{pc:08x}',line=len(lines)+1,
                              unit='a.cpp',targets=[])
                lines.extend([f'__attribute__((noinline)) void fn_{pc:08x}(X86* c) {{','}'])
            (source/'a.cpp').write_text('\n'.join(lines))
            rows[pcs[0]]['targets']=['0x1008','0x100c','0x1200']
            code=generate(source,pcs,rows)
            self.assertNotIn('hot_',code)
            self.assertNotIn('always_inline)) static void',code)
            for pc in pcs:
                self.assertEqual(code.count(f'void fn_{pc:08x}(X86*);'),1)
                self.assertEqual(code.count(f'fn_{pc:08x}(c);'),1)
            self.assertEqual(code.count('goto L_'),1)
            self.assertIn('if (!left || reob_fault) return true;',code)
            self.assertIn('if (c->eip == 0x401008u) { --left; static_cast<volatile uint32_t&>(prev)'
                          '=0x00401008u; goto L_00401008; }',code)
            self.assertEqual(code.count('return tier_zone_'),2)
            self.assertIn('if (!tier_enabled) return false;',code)
            self.assertNotIn('constexpr unsigned short ids',code)
            rows[pcs[0]]['entry']='wrong'
            with self.assertRaisesRegex(ValueError,'unverified'):
                generate(source,pcs,rows)
