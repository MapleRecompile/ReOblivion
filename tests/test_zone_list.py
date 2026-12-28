from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.perf.zone_list import FAST, HEADER, optimize


class ListPrefix(unittest.TestCase):
    def test_reject_unverified_body(self):
        with self.assertRaisesRegex(ValueError,'changed list body'):
            optimize(HEADER+'0086cc50(X86 *RECOMP_CTX c) {\n    return;\n}\n')

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_boundaries_preflight_and_last_auxiliary_carry(self):
        source=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
struct X86 {uint32_t r[8],eflags_af;};
constexpr uint32_t GUEST_NULL_LIMIT=65536,GUEST_SIZE=131072;
uint8_t bytes[GUEST_SIZE];
uint32_t reads=0,reob_fault=0;
uint32_t rd32(uint32_t a) {
    assert(a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-4);
    ++reads;
    uint32_t n;
    memcpy(&n,bytes+a,4);
    return n;
}
void put(uint32_t a,uint32_t n) {memcpy(bytes+a,&n,4);}
void skip(X86* c,uint32_t& left) {
""" + FAST + r"""
}
int main() {
    constexpr uint32_t a=GUEST_NULL_LIMIT+1,b=GUEST_SIZE-12,x=a+25,y=a+41;
    put(a,b); put(a+8,x); put(x,16); put(b,a); put(b+8,y); put(y,18);
    X86 c{{a,99,0,0,0,0,1},0},orig=c;
    uint32_t n=3;
    skip(&c,n);
    assert(n==3 && !reads);
    n=8; reob_fault=1; skip(&c,n); reob_fault=0;
    c.r[2]=1; skip(&c,n); c.r[2]=0;
    assert(n==8 && !reads);
    c.r[0]=GUEST_NULL_LIMIT-1; skip(&c,n);
    c.r[0]=b+1; skip(&c,n);
    assert(n==8 && !reads);
    c=orig; n=7; skip(&c,n);
    assert(n==3 && c.r[0]==b && c.r[1]==x && c.eflags_af==1 && reads==3);
    c=orig; n=11; skip(&c,n);
    assert(n==3 && c.r[0]==a && c.r[1]==y && !c.eflags_af && reads==9);
    c=orig; put(y,1); n=12; skip(&c,n);
    assert(n==8 && c.r[0]==b && c.r[1]==x && c.eflags_af==1);
    c=orig; put(b+8,GUEST_SIZE-3); n=12; skip(&c,n);
    assert(n==8 && c.r[0]==b && c.r[1]==x);
    c=orig; put(a,0); n=12; skip(&c,n);
    assert(n==12 && !memcmp(&c,&orig,sizeof c));
    c=orig; put(a,0xffffffffu); n=12; skip(&c,n);
    assert(n==8 && c.r[0]==0xffffffffu && c.r[1]==x);
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/'prefix'
            subprocess.run(['clang++','-x','c++','-std=c++20','-O2','-o',path,'-'],
                           input=source,text=True,check=True)
            subprocess.run([path],check=True)
