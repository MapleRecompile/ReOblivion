from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
import re

from tools.perf.tier_build import generate,insert,page_router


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

    def test_sparse_pages_and_all_subslots(self):
        pcs=(0x401123,0x401176,0x401e14,0x406401,0x406601,0x409fff)
        code=page_router(pcs)
        self.assertIn('tier_pages[9];',code)
        self.assertIn('if (p>=9u) return false;',code)
        self.assertIn('if (!ordinal) return false;',code)
        slots={int(i):int(n) for i,n in re.findall(r'out\[(\d+)\]=(\d+);',code)}
        self.assertEqual(slots,{0:1,5:2,8:3})
        cases={int(i):int(g,16) for i,g in re.findall(r'case (\d+)u: return zone_([a-f0-9]+)',code)}
        self.assertEqual(len(cases),5)
        for page in range(0x400,0x40b):
            for slot in range(8):
                key=slots.get(page-0x401,0)*8+slot
                bucket=(page<<12)|(slot<<9)
                expect=bucket if bucket in {pc&~511 for pc in pcs} else None
                self.assertEqual(cases.get(key),expect)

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
            indexed=generate(source,pcs,rows,pages=True)
            self.assertIn('if (on && !tier_pages[0]) fill_pages();',indexed)
            self.assertEqual(indexed.count('return tier_zone_'),2)
            self.assertEqual(indexed.split('\nstatic unsigned short')[0],
                             code.split('bool tier_zone_00401000(X86*,')[0])
            rows[pcs[0]]['entry']='wrong'
            with self.assertRaisesRegex(ValueError,'unverified'):
                generate(source,pcs,rows)
