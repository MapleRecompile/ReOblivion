"""Check double-scan accounting and side-effect-free rejection."""
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.perf.type_miss import ENTRY, HEAD, ZONE, transform

DRIVER = ZONE + """X86* c,unsigned va,unsigned& left,unsigned& prev) {
    switch (va) {
""" + ENTRY + HEAD + """
        if (va==0) goto L_0096162c;
        return false;
    default: return false;
    }
}
"""


class TypeMiss(unittest.TestCase):
    def test_entry_only(self):
        for control in (False, True):
            result = transform(DRIVER, control)
            self.assertEqual('type_miss_select' in result, control)
            self.assertEqual(result.count('type_miss(c,left,prev)'), 1)
            self.assertLess(result.index('type_miss(c,left,prev)'), result.index(HEAD))
            with self.assertRaises(ValueError):
                transform(result)
        for marker in (HEAD, ENTRY, 'goto L_0096162c;'):
            with self.assertRaises(ValueError):
                transform(DRIVER.replace(marker, ''))

    @unittest.skipUnless(shutil.which('clang++'), 'needs clang++')
    def test_two_passes(self):
        code = r"""
#include <cassert>
#include <cstdint>
#include <cstring>
struct X86 {
    unsigned r[8],eflags_df,eflags_cf,eflags_of,eflags_zf,eflags_sf,eflags_pf,eflags_af,eip;
};
constexpr unsigned GUEST_NULL_LIMIT=65536,GUEST_SIZE=131072;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault;
uint8_t arena[GUEST_SIZE],saved[GUEST_SIZE],*g_mem=arena;
unsigned rd32(unsigned p) {
    assert(p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4);
    unsigned v;
    memcpy(&v,arena+p,4);
    return v;
}
void wr32(unsigned p,unsigned v) { memcpy(arena+p,&v,4); }
void hot_0096162c(X86*) {}
""" + transform(DRIVER, True) + r"""
int main() {
    constexpr unsigned fp=0x11001,obj=0x12000,h=0x13000,t=0x14000,row=0x15000,
                       a=0x16000,b=0x17000,target=0x18001,pc=0x96162c;
    X86 c{{h,11,22,obj,fp-24,fp,t,77},0,1,1,0,1,0,1,pc};
    wr32(obj+16,h); wr32(h+8,2); wr32(h+12,t);
    wr32(t,row); wr32(t+4,row+4); wr32(row,a); wr32(row+4,b);
    wr32(fp+20,target);
    memset(arena+target+8,'x',260);
    memset(arena+a+8,'x',5);
    auto reject=[&](unsigned budget=5000) {
        X86 x=c;
        unsigned left=budget,prev=pc;
        memcpy(saved,arena,sizeof arena);
        assert(!stack_zone_00961600(&x,pc,left,prev));
        assert(prev==pc && left==budget && !memcmp(&c,&x,sizeof c));
        assert(!memcmp(saved,arena,sizeof arena));
    };
    type_miss_select(0); reject(); assert(!type_miss_count(1)); type_miss_select(1);
    for (unsigned k=0;k<256;k++) {
        memset(arena+b+8,'x',k);
        arena[b+8+k]=0;
        const unsigned cost=28+4*(5+k);
        reject(cost-1);
        for (unsigned spare=0;spare<2;spare++) {
            X86 x=c;
            unsigned left=cost+spare,prev=pc;
            assert(stack_zone_00961600(&x,pc,left,prev));
            assert(prev==0x9616ea && left==spare);
            const X86 want{{h,2,b+8+(k&~3u),obj,fp-24,fp,row+4,t+8},0,0,0,1,0,1,0,0x9616fb};
            assert(!memcmp(&x,&want,sizeof x));
            assert(rd32(fp-4)==2 && rd32(fp-36)==0x9616de);
            assert(rd32(fp-32)==b+8 && rd32(fp-28)==target+8);
            wr32(fp-4,0); wr32(fp-36,0); wr32(fp-32,0); wr32(fp-28,0);
            assert(!memcmp(saved,arena,sizeof arena));
        }
    }
    assert(type_miss_count(0)==512 && type_miss_count(1)==256 && type_miss_count(2)==2048);
    arena[b+8+255]='x'; reject();
    arena[b+8]=arena[target+8]=0; arena[b+9]=1; reject();
    arena[target+8]='x';
    wr32(row+4,target); reject(); wr32(row+4,b+1); reject(); wr32(row+4,b);
    for (unsigned p=fp-39;p<fp;p++) {
        wr32(t+4,p); reject(); wr32(t+4,row+4);
        wr32(fp+20,p-8); reject(); wr32(fp+20,target);
    }
    wr32(t+4,GUEST_SIZE-3); reject(); wr32(t+4,0); reject(); wr32(t+4,row+4);
    wr32(h+8,257); reject(); wr32(h+8,0); reject(); wr32(h+8,2);
    wr32(fp-4,1); reject(); wr32(fp-4,0);
    ++c.r[6]; reject(); --c.r[6];
    ++c.r[4]; reject(); --c.r[4];
    ++c.r[0]; reject(); --c.r[0];
    c.eflags_df=1; reject(); c.eflags_df=0;
    g_watch_len=1; reject(); g_watch_len=0;
    g_dirty_count=1; reject(); g_dirty_count=0;
    recomp_frame_watch=1; reject(); recomp_frame_watch=0;
    reob_fault=1; reject(); reob_fault=0;
    g_mem=nullptr; reject();
}
"""
        with tempfile.TemporaryDirectory() as temp:
            binary = Path(temp) / 'miss'
            subprocess.run(['clang++', '-std=c++17', '-O2', '-x', 'c++', '-', '-o', binary],
                           input=code, text=True, check=True)
            subprocess.run([binary], check=True)
