import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf.zone_flags import lower, PARITY, POPCOUNT, transform
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_arena import START

SUB="""        uint32_t a_ = c->r[0], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_pf = parity8(r_);
"""


class Flags(unittest.TestCase):
    def test_exact_operand_width_and_operation(self):
        for body in (SUB,SUB.replace('        c->r[0] = r_;\n','')):
            after,stats=lower(body)
            self.assertEqual(stats,dict(borrow=1,parity=1))
            self.assertIn('c->eflags_cf = (a_ < b_);',after)
            self.assertIn(POPCOUNT,after)
            self.assertEqual(lower(after)[0],after)
        for other in ('+ b_', '- b_ - carry'):
            self.assertEqual(lower(SUB.replace('- b_',other))[1]['borrow'],0)
        for other in ('>> 8','>> 16'):
            self.assertEqual(lower(SUB.replace('>> 32',other))[1]['borrow'],0)

    def test_original_kernel_and_guest_base_unchanged(self):
        pcs=(0x401000,)
        head='#include "x86.h"\n'
        regions=head+HEADER+'00401000() {\n'+SUB+'}\n'+ZONE+'00401000() { hot_00401000(); }\n'
        router=START+'...) {\nreturn zone_00401000();\n}\n'
        kernel='uint32_t run(uint32_t budget) {\n    return stack_region(&cpu,target,budget,previous);\n}\n'
        driver=head+router+'extern "C" {\n'+kernel+'}\n'+head
        both,prefix,counts=transform(driver,regions,pcs,True)
        self.assertIn(kernel,both)
        self.assertIn('uint32_t run_prefix(',both)
        self.assertIn(POPCOUNT,prefix)
        self.assertNotIn(PARITY,prefix)
        self.assertEqual(counts,dict(borrow=1,parity=1,blocks=1,changedZones=1))
        solo,extra,_=transform(driver,regions,pcs,False)
        self.assertIsNone(extra)
        self.assertIn(prefix,solo)
        self.assertNotIn('run_prefix',solo)

    def test_unchanged_ordinary_thunk_uses_original_table(self):
        pcs=(0x401000,0x974c08)
        head='#include "x86.h"\n'
        regions=(head+HEADER+'00401000() {\n'+SUB+'}\n'+HEADER+'00974c08() {\n    plain();\n}\n'
                 +ZONE+'00401000() { hot_00401000(); }\n'+ZONE+'00974c00() { hot_00974c08(); }\n')
        router=START+'...) {\nreturn zone_00401000();\nreturn zone_00974c00();\n}\n'
        kernel='uint32_t run(uint32_t budget) {\n    return stack_region(&cpu,target,budget,previous);\n}\n'
        for paired in (True,False):
            code,_,_=transform(head+router+'extern "C" {\n'+kernel+'}\n'+head,regions,pcs,paired)
            self.assertNotIn('return flag_zone_00974c00(',code)
            self.assertIn('return zone_00974c00(',code)
            self.assertIn('return flag_zone_00401000(',code)

    def test_compare_all_bytes_high_bits_and_register_overwrite(self):
        text=lower(SUB)[0]
        main="""#include <cstdint>
struct State { uint32_t r[2],eflags_cf,eflags_pf; };
static bool check(uint32_t x, uint32_t y) {
    State cpu{{x,y}}, *c=&cpu;
"""+text+"""
    uint32_t result=x-y;
    unsigned even=1;
    for(unsigned i=0;i<8;i++) even^=(result>>i)&1u;
    return c->r[0]==result && c->eflags_cf==(x<y) && c->eflags_pf==even;
}
int main() {
    const uint32_t high[]={0,0x7fffff00u,0x80000000u,0xffffff00u};
    for(auto h:high) for(auto k:high)
        for(unsigned i=0;i<256;i++) for(unsigned j=0;j<256;j++)
            if(!check(h+i,k+j)) return 1;
}
"""
        with TemporaryDirectory() as folder:
            out=Path(folder)/'flags'
            subprocess.run(['c++','-std=c++17','-O2','-x','c++','-','-o',out],
                           input=main,text=True,check=True)
            subprocess.run([out],check=True)
