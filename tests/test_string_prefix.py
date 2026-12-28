"""Check pinned string helpers and memory guards without a game image."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from tools.build_client import region_source, WALK_BODIES, STRING_BODIES

ROOT=Path(__file__).resolve().parents[1]


class StringPrefix(unittest.TestCase):
    def test_requires_complete_loops_and_unmodified_helper(self):
        both=tuple(sorted(WALK_BODIES.keys()|STRING_BODIES.keys()))
        with self.assertRaisesRegex(ValueError,'missing string loop'):
            region_source(None,{},both,string_prefix='batch')
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)
            shutil.copyfile(ROOT/'runtime/walk_prefix.inc',path/'walk_prefix.inc')
            with self.assertRaisesRegex(ValueError,'missing string loop'):
                region_source(path,{},both[:-1],walk_prefix=True,string_prefix='batch')
            (path/'equal_prefix.inc').write_text('unknown')
            with self.assertRaisesRegex(ValueError,'unexpected string prefix'):
                region_source(path,{},both,walk_prefix=True,string_prefix='batch')

    def test_changed_body_rejected_before_inserting_prefix(self):
        with tempfile.TemporaryDirectory() as tmp, patch.dict(WALK_BODIES,{},clear=True):
            path=Path(tmp)
            for name in ('runtime/walk_prefix.inc','tools/perf/equal_prefix.inc'):
                shutil.copyfile(ROOT/name,path/Path(name).name)
            (path/'shard.cpp').write_text('void reob_stop(X86*,unsigned,unsigned);\n'
                                          '__attribute__((noinline)) void fn_009683b0(X86* c) {\n'
                                          '    c->eip=0;\n}\n')
            first={'guestVA':'0x009683B0','unit':'shard.cpp','entry':'fn_009683b0','line':2}
            with self.assertRaisesRegex(ValueError,'unexpected string loop body'):
                region_source(path,{'0x005683B0':first},tuple(sorted(STRING_BODIES)),
                              walk_prefix=True,string_prefix='count')

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_budget_and_read_guards(self):
        src=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
struct X86 { uint32_t r[8]; };
constexpr uint32_t GUEST_SIZE=0x20000,GUEST_NULL_LIMIT=0x10000;
uint8_t RECOMP_GUEST_BASE[GUEST_SIZE];
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault,reads;
uint32_t rd32(uint32_t p) {
    assert(p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-4);
    uint32_t x;
    memcpy(&x,RECOMP_GUEST_BASE+p,4);
    ++reads;
    return x;
}
void wr32(uint32_t,uint32_t) { assert(false); }
#include "walk_prefix.inc"
#include "equal_prefix.inc"
template<bool Bytes>
void check() {
    constexpr uint32_t i=Bytes ? 6 : 2,j=Bytes ? 7 : 1, p=0x11001,q=0x12002;
    auto run=[](uint32_t a,uint32_t b,uint32_t left,unsigned advance,unsigned loads) {
        X86 c{};
        c.r[i]=a;
        c.r[j]=b;
        X86 expected=c;
        expected.r[i]+=advance;
        expected.r[j]+=advance;
        const uint32_t remaining=left-2*advance;
        reads=0;
        equal_prefix<Bytes>(&c,left);
        assert(reads==loads && left==remaining && memcmp(&c,&expected,sizeof c)==0);
    };
    memset(RECOMP_GUEST_BASE,0xff,GUEST_SIZE);
    for (uint32_t bad:{0u,0xffffu,GUEST_SIZE-4,0xffffffffu}) {
        run(p,bad,24,0,0);
        run(bad,q,24,0,0);
    }
    run(GUEST_SIZE-7,q,8,Bytes?4:0,Bytes?2:0);
    run(GUEST_SIZE-8,GUEST_SIZE-5,16,4,2);
    run(p,q,7,0,0);
    run(p,p+1,15,4,2);
    run(p,p,16,8,4);
    reob_fault=1;
    run(p,q,8,0,0);
    reob_fault=0;
    for (unsigned k=0;k<4;++k) {
        RECOMP_GUEST_BASE[p+k]=RECOMP_GUEST_BASE[q+k]=0;
        run(p,q,8,0,2);
        RECOMP_GUEST_BASE[p+k]='a';
        RECOMP_GUEST_BASE[q+k]='A';
        run(p,q,8,0,2);
        RECOMP_GUEST_BASE[p+k]=RECOMP_GUEST_BASE[q+k]=1;
    }
}
int main() { check<false>(); check<true>(); }
"""
        with tempfile.TemporaryDirectory() as tmp:
            exe=Path(tmp)/'check'
            subprocess.run(['clang++','-std=c++20','-O2','-I',ROOT/'runtime','-I',ROOT/'tools/perf',
                            '-x','c++','-','-o',exe],input=src,text=True,check=True)
            subprocess.run([exe],check=True)
