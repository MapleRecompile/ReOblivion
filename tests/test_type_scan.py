"""Test the isolated CRT comparison path and its two generated edges."""
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.perf.type_scan import FAST, LOOPS, ZONE, transform


class TypeScan(unittest.TestCase):
    def test_both_edges_preserve_fallback(self):
        driver = 'return stack_zone_00961600(c,va,left,prev);\n' + ZONE + '...) {\n'
        for loop in LOOPS:
            for pc in loop:
                driver += f'    L_{pc:08x}:\n        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
            driver += f'        goto L_{loop[0]:08x};\n'
        driver += '}\n'
        for control in (False, True):
            result = transform(driver, control)
            self.assertEqual('type_scan_select' in result, control)
            self.assertEqual(result.count('++type_scan_hits'), 2 if control else 0)
            for loop in LOOPS:
                head, call, ret, tail = loop
                self.assertLess(result.index(f'hot_{call:08x}(c);'),
                                result.index(f'type_scan<{ret:#x}u,{tail:#x}u>'))
                self.assertIn(f'prev={ret:#x}u; goto L_{tail:08x};', result)
                for pc in loop:
                    self.assertIn(f'hot_{pc:08x}(c);', result)
                    with self.assertRaises(ValueError):
                        transform(driver.replace(f'L_{pc:08x}:', ''))
            with self.assertRaises(ValueError):
                transform(result)

    @unittest.skipUnless(shutil.which('clang++'), 'needs clang++')
    def test_bytewise_comparison_and_boundaries(self):
        code = r"""
#include <cassert>
#include <cstdint>
#include <cstring>
struct X86 {
    uint32_t r[8], eflags_df, eflags_cf, eflags_of, eflags_zf, eflags_sf, eflags_pf, eflags_af, eip;
};
constexpr unsigned GUEST_NULL_LIMIT=65536,GUEST_SIZE=131072;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault;
uint8_t arena[GUEST_SIZE],saved[GUEST_SIZE],*g_mem=arena;
unsigned rd32(unsigned a) {
    assert(a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-4);
    unsigned v;
    memcpy(&v,arena+a,4);
    return v;
}
void put(unsigned a,unsigned v) { memcpy(arena+a,&v,4); }
""" + FAST + r"""
template<unsigned ret,unsigned tail>
void check() {
    constexpr unsigned sp=0x10003,a=0x11000,b=0x12001;
    X86 c{};
    c.r[4]=sp;
    c.eip=0x9683a0;
    c.eflags_cf=c.eflags_of=c.eflags_zf=c.eflags_af=1;
    put(sp,ret); put(sp+4,a); put(sp+8,b);
    auto reject=[&](unsigned left=300) {
        const X86 before=c;
        const unsigned orig=left;
        memcpy(saved,arena,sizeof arena);
        assert((!type_scan<ret,tail>(&c,left)));
        assert(left==orig && !memcmp(&before,&c,sizeof c) && !memcmp(saved,arena,sizeof arena));
    };
    // Exhaust all first-difference positions, either sign, zero on one
    // side, shared zero before the difference and exact budget splits.
    for (unsigned n=0;n<32;n++) {
        for (unsigned side=0;side<2;side++) {
            memset(arena+a,0x81,36);
            memset(arena+b,0x81,36);
            arena[(side?a:b)+n]=0;
            const unsigned cost=5+2*n;
            reject(cost-1);
            for (unsigned spare=0;spare<2;spare++) {
                X86 x=c;
                unsigned left=cost+spare;
                assert((type_scan<ret,tail>(&x,left)));
                assert(left==spare && x.eip==tail && x.r[4]==sp+12);
                assert(x.r[0]==(side?~0u:1u) && x.r[1]==b && x.r[2]==a+(n&~3u));
                assert(x.eflags_sf==side && x.eflags_pf==side);
                assert(!(x.eflags_cf|x.eflags_of|x.eflags_zf|x.eflags_af));
                assert(!memcmp(saved,arena,sizeof arena));
            }
            if (n) {
                arena[a+n-1]=arena[b+n-1]=0;
                reject();
            }
        }
    }
    memset(arena+a,0,36); memset(arena+b,0,36);
    reject();
    arena[a]=1;
    c.eflags_df=1; reject(); c.eflags_df=0;
    g_watch_len=1; reject(); g_watch_len=0;
    g_dirty_count=1; reject(); g_dirty_count=0;
    recomp_frame_watch=1; reject(); recomp_frame_watch=0;
    reob_fault=1; reject(); reob_fault=0;
    g_mem=nullptr; reject(); g_mem=arena;
    c.r[4]=GUEST_SIZE-11; reject(); c.r[4]=sp;
    put(sp,ret+1); reject(); put(sp,ret);
    put(sp+4,a+1); reject(); put(sp+4,a);
    put(sp+8,GUEST_SIZE-3); reject();
    put(sp+8,0); reject();
    // The comparison sees the actual just-pushed return address.
    put(sp+8,sp);
    unsigned left=5;
    assert((type_scan<ret,tail>(&c,left)));
    assert(!left && c.r[0]==~0u && c.r[1]==sp);
}
int main() {
    check<0x961644,0x9616a1>();
    check<0x9616de,0x9616ea>();
}
"""
        with tempfile.TemporaryDirectory() as temp:
            binary = Path(temp) / 'scan'
            subprocess.run(['clang++', '-std=c++17', '-O2', '-x', 'c++', '-', '-o', binary],
                           input=code, text=True, check=True)
            subprocess.run([binary], check=True)
