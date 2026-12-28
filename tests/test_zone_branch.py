import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.perf.zone_branch import FAST, HEADER, PCS, optimize


class BranchPrefix(unittest.TestCase):
    def test_require_matching_bodies_and_dispatch_sites(self):
        src=''.join(HEADER+pc+'(X86 *RECOMP_CTX c) {\n    return;\n}\n'+
                    '    L_'+pc+':\n        hot_'+pc+'(c);\n' for pc in PCS)
        with self.assertRaisesRegex(ValueError,'changed conditional'):
            optimize(src)
        with self.assertRaisesRegex(ValueError,'missing active'):
            optimize(src.replace('L_004d8292','L_004d8293'))

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_check_every_access_before_consuming_more_budget(self):
        src=r"""
#include <cassert>
#include <cstdint>
struct X86 {uint32_t r[8];};
constexpr uint32_t GUEST_NULL_LIMIT=65536, GUEST_SIZE=131072;
uint32_t reob_fault,reads,p,q;
uint16_t count=1;
uint16_t rd16(uint32_t a) {
    assert(a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-2 && !reads);
    ++reads;
    return count;
}
uint32_t rd32(uint32_t a) {
    assert(a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-4 && reads>0 && reads<3);
    return ++reads==2?p:q;
}
bool run(X86 *c,uint32_t& left) {
""" + FAST + r"""
    return false;
    L_004d8292: return true;
}
void test(uint32_t a,uint32_t n,uint32_t expected,bool success=false) {
    X86 c{{a,0,0,0,0,42}};
    reads=0;
    uint32_t left=n;
    assert(run(&c,left)==success);
    assert(reads==expected && left==n-(success?3:0));
    assert(c.r[0]==(success?q:a) && c.r[5]==(success?0:42));
}
int main() {
    constexpr uint32_t lo=GUEST_NULL_LIMIT, hi=GUEST_SIZE;
    test(lo,2,0);
    reob_fault=1; test(lo,4,0); reob_fault=0;
    test(lo-1,3,0); test(hi-0x20b,3,0); test(0xffffffff,3,0);
    count=0; test(lo,3,1); count=1;
    p=lo-1; test(lo,3,2); p=hi-3; test(lo,3,2);
    p=hi-4; q=lo-1; test(lo,3,3); q=hi-15; test(lo,3,3);
    q=hi-16; test(hi-0x20c,3,3,true);
    p=q=lo; test(lo,17,3,true);
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/'guard'
            subprocess.run(['clang++','-std=c++17','-x','c++','-','-o',str(path)],text=True,input=src,check=True)
            subprocess.run([str(path)],check=True)
