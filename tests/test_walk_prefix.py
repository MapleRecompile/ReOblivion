"""Guard arithmetic and instrumentation paths not reachable through ordinary play."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.build_client import region_source, WALK_BODIES
from tools.export.refine import refine

ROOT=Path(__file__).resolve().parents[1]


class WalkPrefix(unittest.TestCase):
    def test_requires_verified_regions_and_helper(self):
        with self.assertRaisesRegex(ValueError,'requires walk regions'):
            refine(None,None,post=True,walk_prefix=True)
        with self.assertRaisesRegex(ValueError,'missing walk loop'):
            region_source(None,{},(0x459310,),walk_prefix=True)
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)
            (path/'walk_prefix.inc').write_text('unexpected')
            with self.assertRaisesRegex(ValueError,'unexpected walk prefix'):
                region_source(path,{},tuple(sorted(WALK_BODIES)),walk_prefix=True)

    def test_changed_guest_body_disables_specialization(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)
            shutil.copyfile(ROOT/'runtime/walk_prefix.inc',path/'walk_prefix.inc')
            (path/'shard.cpp').write_text('void reob_stop(X86*,unsigned,unsigned);\n'
                                          '__attribute__((noinline)) void fn_00459310(X86* c) {\n'
                                          '    c->eip=0;\n}\n')
            first={'guestVA':'0x00459310','unit':'shard.cpp','entry':'fn_00459310','line':2}
            with self.assertRaisesRegex(ValueError,'unexpected walk loop body'):
                region_source(path,{'0x00059310':first},tuple(sorted(WALK_BODIES)),walk_prefix=True)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_guards(self):
        src=r"""
#include <cstdint>
#include <cstring>
#include <cassert>
#include <initializer_list>
struct X86 { uint32_t r[8]; };
constexpr uint32_t GUEST_SIZE=0x20000, GUEST_NULL_LIMIT=0x10000;
unsigned char RECOMP_GUEST_BASE[GUEST_SIZE], snapshot[GUEST_SIZE];
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault,reads,writes;
uint32_t rd32(uint32_t p) {
    assert(p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4);
    uint32_t x;
    memcpy(&x,RECOMP_GUEST_BASE+p,4);
    ++reads;
    return x;
}
void wr32(uint32_t p,uint32_t x) {
    assert(p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4);
    memcpy(RECOMP_GUEST_BASE+p,&x,4);
    ++writes;
}
#include "walk_prefix.inc"
int main() {
    constexpr uint32_t sp=0x11000, src=0x13000, dst=0x15000;
    X86 c{};
    c.r[1]=40;
    c.r[2]=GUEST_SIZE-20;
    c.r[3]=1;
    uint32_t left=10;
    walk_find<false>(&c,left);
    assert(!reads && left==10 && !c.r[0]); // following head would be out of bounds
    left=8;
    walk_find<false>(&c,left);
    assert(reads==4 && !left && c.r[0]==4 && c.r[2]==GUEST_SIZE-4);
    c.r[6]=0xfffffff8;
    left=100;
    walk_find<true>(&c,left);
    assert(reads==4 && left==100);

    c.r[4]=sp;
    wr32(sp+0x24,32);
    auto unchanged=[&](uint32_t from,uint32_t to) {
        wr32(sp+0x74,from);
        wr32(sp+0x78,from+100);
        c.r[3]=to;
        X86 before=c;
        memcpy(snapshot,RECOMP_GUEST_BASE,GUEST_SIZE);
        writes=0;
        uint32_t budget=41;
        walk_copy(&c,budget);
        assert(!writes && budget==41 && !memcmp(&before,&c,sizeof c));
        assert(!memcmp(snapshot,RECOMP_GUEST_BASE,GUEST_SIZE));
    };
    unchanged(src,src+1);
    unchanged(src,src-1);
    unchanged(src,sp+0x24);
    unchanged(sp+0x74,dst);
    unchanged(src,GUEST_SIZE-19);
    unchanged(GUEST_SIZE-19,dst);
    unchanged(1,dst);
    unchanged(src,1);
    unchanged(src,0xfffffff0);
    c.r[4]=0xfffffff0;
    unchanged(src,dst);
    c.r[4]=sp;
    for (auto guard : {&g_watch_len,&g_dirty_count,&recomp_frame_watch,&reob_fault}) {
        *guard=1;
        unchanged(src,dst);
        *guard=0;
    }
    RECOMP_GUEST_BASE[src+19]=77;
    RECOMP_GUEST_BASE[src+20]=88;
    left=41;
    walk_copy(&c,left);
    assert(left==1 && writes==1 && rd32(sp+0x74)==src+20);
    assert(c.r[0]==32 && c.r[1]==src+19 && c.r[5]==20);
    assert(RECOMP_GUEST_BASE[dst+19]==77 && !RECOMP_GUEST_BASE[dst+20]);
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            exe=Path(tmp)/'check'
            subprocess.run(['clang++','-std=c++20','-O2','-I',ROOT/'runtime','-x','c++','-','-o',exe],
                           input=src,text=True,check=True)
            subprocess.run([exe],check=True)
