"""Check shared entry routing and compare CPU bytes to the translated LOD blocks."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.analyze.pe import ROOT
from tools.perf.lod_math import FAST, ZONE, transform

POST = ROOT / 'generated/post'
BLOCKS = POST / 'src/blocks_00097004.cpp'


class LodMath(unittest.TestCase):
    def test_shared_entry(self):
        driver = 'return stack_zone_00499000(c,va,left,prev);\n' + ZONE + '...) {\n'
        for pc in (0x499080, 0x4990b4, 0x499155, 0x499161, 0x499165, 0x4991a6, 0x4991cf, 0x4991ed):
            driver += f'    L_{pc:08x}:\n        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
            if pc == 0x499080:
                driver += '        if (c->eip == 0x4990b4u) { --left; goto L_004990b4; }\n'
        driver += '}\n'
        for control in (False, True):
            code = transform(driver, control)
            self.assertEqual('lod_math_select' in code, control)
            self.assertEqual('address_space(1)' in code, control)
            markers = ('goto L_004990b4;', 'L_004990b4:', 'if (lod_math(c,left))',
                       'hot_004990b4(c);', 'hot_004991a6(c);', 'lod_math_done:', 'prev=0x4991a6u;')
            offsets = [code.index(m) for m in markers]
            self.assertEqual(offsets, sorted(offsets))
            for bad in (code, driver*2, driver.replace(markers[0], ''), driver.replace(markers[4], '')):
                with self.assertRaises(ValueError):
                    transform(bad)

    @unittest.skipUnless(shutil.which('clang++') and BLOCKS.exists(), 'needs clang++ and generated/post')
    def test_translated_blocks(self):
        src = BLOCKS.read_text()
        code = r"""
#include <cassert>
#include <bit>
#include "x86.h"
unsigned g_watch_len,g_watch_base,g_dirty_count,recomp_frame_watch,reob_fault;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
unsigned char arena[0xb00000],*g_mem=arena;
void recomp_watch_hit(unsigned,unsigned,uint64_t) { assert(false); }
void recomp_jump(X86* c,unsigned t) { c->eip=t; }
"""
        code += src[src.index('template<bool Multiply>'):src.index('static inline float reob_x87_store')]
        for pc in (0x4990b4, 0x499155, 0x499161, 0x499165, 0x49919e, 0x4991a6):
            start = src.index(f'__attribute__((noinline)) void fn_{pc:08x}(')
            code += src[start:src.index('\n}\n', start)+3]
        code += FAST + r"""
int main() {
    constexpr unsigned a=0x11111,b=0x20002,sp=0x30003;
    X86 initial;
    memset(&initial,0x5a,sizeof initial);
    initial.r[0]=a; initial.r[6]=b; initial.r[4]=sp;
    initial.eip=0x4990b4;
    initial.fpu_top=0;
    initial.fpu_sw=0x4200;
    wrf32(a+0x170,0.0000001f);
    wrf32(b+0x170,3.f);
    wrf32(b+0x174,4.f);
    wrf32(b+0x178,0.0001f);
    wrf32(a+0x274,6.f);
    wrf32(0xad9bcc,2.f);
    auto reject=[](X86 c,unsigned left) {
        X86 before=c;
        unsigned char stack[64];
        memcpy(stack,arena+sp,64);
        const unsigned budget=left;
        assert(!lod_math(&c,left));
        assert(budget==left && !memcmp(&before,&c,sizeof c) && !memcmp(stack,arena+sp,64));
    };
    for (unsigned n=0;n<4096;n++) {
        initial.fpu_top=n&7;
        initial.fpu_cw=((n>>3)&15)<<8;
        wrf32(b+0x114,(n&128)?8:1);
        wrf32(b+0x288,(n&256)?0:32);
        wrf32(0xab3688,(n&512)?3:0);
        wr8(b+0x290,(n&1024)?18:0);
        wrf32(0xa60f94,(n&2048)?-0.f:0.f);
        X86 ref=initial, trial=initial;
        memset(arena+sp,0x55,64);
        fn_004990b4(&ref); fn_00499155(&ref); fn_00499161(&ref); fn_00499165(&ref);
        const bool clamp=ref.eip==0x49919e;
        if (clamp) fn_0049919e(&ref);
        fn_004991a6(&ref);
        unsigned char expected[64];
        memcpy(expected,arena+sp,64);
        memset(arena+sp,0x55,64);
        unsigned left=4+clamp;
        reject(initial,left-1);
        assert(lod_math(&trial,left) && !left);
        assert(!memcmp(&trial,&ref,sizeof ref));
        assert(!memcmp(expected,arena+sp,64));
    }
    for (unsigned i=2;i<=7;i++) { wr8(b+0x290,i); reject(initial,9); }
    wr8(b+0x290,0);
    g_watch_len=1; reject(initial,9); g_watch_len=0;
    g_dirty_count=1; reject(initial,9); g_dirty_count=0;
    recomp_frame_watch=1; reject(initial,9); recomp_frame_watch=0;
    reob_fault=1; reject(initial,9); reob_fault=0;
    wr32(b+0x178,0x7fc00001); reject(initial,9); wr32(b+0x178,0);
    initial.r[4]=b+0x280; reject(initial,9);
    initial.r[4]=a+0x168; reject(initial,9);
    initial.r[4]=0xad9bbc; reject(initial,9);
    initial.r[4]=~0u; reject(initial,9);
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'check'
            subprocess.run(['clang++', '-std=c++20', '-O2', '-ffp-contract=off', '-I', POST/'include',
                            '-x', 'c++', '-', '-o', exe], input=code, text=True, check=True)
            subprocess.run([exe], check=True)
