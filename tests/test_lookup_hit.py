"""Exercise lookup guards at the post-PUSH boundary with no game data."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from tools.perf.lookup_hit import pair

ROOT=Path(__file__).resolve().parents[1]


class LookupHit(unittest.TestCase):
    def test_rejects_changed_regions(self):
        with patch('tools.perf.lookup_hit.snapshot',return_value={'files':{'regions.cpp':'other'}}):
            with self.assertRaisesRegex(ValueError,'verified 723-zone'):
                pair(None,None)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_post_push_guards(self):
        src=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
struct X86 {
    uint32_t r[8],eflags_cf,eflags_of,eflags_sf,eflags_af,eflags_zf,eflags_pf,eip;
};
constexpr unsigned GUEST_SIZE=0x20000,GUEST_NULL_LIMIT=0x10000;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault,writes;
uint8_t RECOMP_GUEST_BASE[GUEST_SIZE];
uint8_t rd8(uint32_t p) {
    assert(p>=GUEST_NULL_LIMIT && p<GUEST_SIZE);
    return RECOMP_GUEST_BASE[p];
}
uint32_t rd32(uint32_t p) {
    assert(p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4);
    uint32_t v;
    memcpy(&v,RECOMP_GUEST_BASE+p,4);
    return v;
}
void wr32(uint32_t p,uint32_t v) {
    assert(p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4);
    memcpy(RECOMP_GUEST_BASE+p,&v,4);
    ++writes;
}
#include "walk_prefix.inc"
#include "lookup_hit.inc"
int main() {
    constexpr uint32_t sp=0x14001,ptr=0x16002;
    X86 c{};
    c.r[0]=0x12340003;
    c.r[4]=sp-4;
    c.r[6]=0x4321;
    c.r[7]=0x8765;
    c.eflags_af=c.eflags_sf=c.eflags_of=c.eflags_cf=1;
    wr32(sp-4,0x1234);
    wr32(sp,0x456789);
    wr32(sp+4,1);
    wr32(sp+12,0xabcddcba);
    wr32(ptr,0xabcddcba);
    auto fallback=[&](uint32_t addr,uint32_t budget) {
        c.r[1]=addr-0x920-3*8-64;
        const auto before=c;
        uint32_t prev=0x6dff70,left=budget;
        writes=0;
        assert(!lookup_hit(&c,left,prev));
        assert(!memcmp(&before,&c,sizeof c) && !writes && left==budget && prev==0x6dff70);
    };
    for (unsigned n=0;n<4;n++) fallback(ptr,n);
    for (auto guard:{&reob_fault,&g_watch_len,&g_dirty_count,&recomp_frame_watch}) {
        *guard=1;
        fallback(ptr,4);
        *guard=0;
    }
    for (uint32_t bad:{1u,0xffffu,0xffffffffu,GUEST_SIZE-3}) {
        fallback(bad,4);
        c.r[4]=bad;
        fallback(ptr,4);
        c.r[4]=sp-4;
    }
    fallback(ptr+1,4);
    wr32(sp+16,1);
    fallback(ptr,4);
    wr32(sp+16,0);
    wr32(sp-8,rd32(ptr));
    fallback(sp-8,4);
    c.r[1]=ptr-0x920-3*8-64;
    uint32_t prev=0x6dff70,left=8;
    assert(lookup_hit(&c,left,prev));
    assert(left==4 && prev==0x6dffc3 && writes==3);
    assert(c.eip==0x456789 && c.r[4]==sp+20 && c.r[3]==0x1234 && c.r[2]==1);
    assert(c.r[0]==0xabcddc00 && rd32(sp-8)==0x4321 && rd32(sp-12)==0x8765);
    assert(c.eflags_zf && c.eflags_pf && !(c.eflags_of|c.eflags_sf|c.eflags_cf|c.eflags_af));
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            exe=Path(tmp)/'check'
            subprocess.run(['clang++','-std=c++20','-O2','-I',ROOT/'runtime','-I',ROOT/'tools/perf',
                            '-x','c++','-','-o',exe],input=src,text=True,check=True)
            subprocess.run([exe],check=True)
