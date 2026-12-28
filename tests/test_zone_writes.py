from collections import Counter
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.zone_writes import ARENA, HEADER, START, ZONE, anchored, generate, optimize, single


def store(addr,value='c->r[0]'):
    return f'    wr32({addr}, (uint32_t)({value}));  /* 00401010 MOV dword ptr [ESI],EAX */\n'


BASE='c->r[6]'
READ='    c->r[1] = rd32(0x10003u);  /* 00401011 MOV ECX,dword ptr [0x10003] */\n'
BODY=store(BASE)+READ+store('(c->r[6] + 0x2u)','c->r[1]')+store('(c->r[6] + 0x8u)','0x78u')


class Writes(unittest.TestCase):
    def test_preserve_order_and_fallback(self):
        stats=Counter()
        code=optimize(BODY,stats)
        self.assertEqual(stats,dict(groups=1,stores=3))
        self.assertIn('g_mem==arena && !(g_watch_len|g_dirty_count|recomp_frame_watch)',code)
        self.assertIn('c->r[6]<=GUEST_SIZE-12u',code)
        self.assertIn('    } else {\n'+BODY+'    }\n',code)
        self.assertLess(code.index('memcpy(arena+c->r[6]'),code.index('memcpy(&c->r[1]'))
        self.assertLess(code.index('memcpy(&c->r[1]'),code.index('const uint32_t v=c->r[1]'))

    def test_reject_intervening_changes_boundaries_and_non_mov(self):
        for bad in [READ.replace('r[1]','r[6]'),READ.replace('0x10003u','0x12u'),
                    READ.replace('0x10003u','0x3ffffffdu'),'L_00401011: ;\n','    call();\n']:
            s=BODY.replace(READ,bad)
            self.assertEqual(optimize(s,Counter()),s)
        for addr in ['0x3fffffffu','c->r[5]','(c->r[6] + 0xfffffffcu)']:
            s=BODY.replace('(c->r[6] + 0x8u)',addr)
            self.assertEqual(optimize(s,Counter()),s)

    def test_router_copies_only_selected_active_stack_body(self):
        head='#include "x86.h"\n'
        helper=HEADER+'00401010() {\n'+BODY+'}\n'
        zone=ZONE+'00401000() {\n hot_00401010();\n}\n'
        original=head+helper+zone
        active=head+helper.replace('0x78u','0x77u')+zone.replace('zone_','stack_zone_')
        router=START+'stack_region() {\n return stack_zone_00401000();\n}\n'
        run='uint32_t run(uint32_t budget) {\n    return stack_region();\n}\n'
        driver=ARENA+'\nuint8_t *g_mem = arena;\n'+router+'extern "C" {\n'+run+'}\n'+active
        code,prefix,stats=generate(driver,original,[0x401010])
        self.assertEqual(stats,dict(zones=1,entries=1,groups=1,stores=3))
        self.assertIn(run,code)
        self.assertIn('return arena_zone_00401000();',code)
        self.assertIn('return writes_region();',code)
        self.assertIn('if (g_watch_len || g_dirty_count || recomp_frame_watch || g_mem!=arena) return run(budget);',code)
        self.assertIn('const uint32_t v=0x77u;',prefix)
        self.assertNotIn('0x78u',prefix)
        stable=anchored(code)
        self.assertNotIn('run_prefix',stable)
        self.assertNotIn('run(budget)',stable)
        self.assertEqual(stable.count('uint32_t run('),1)
        self.assertIn('if (!(g_watch_len || g_dirty_count || recomp_frame_watch || g_mem!=arena)) {',stable)
        self.assertLess(stable.index('return writes_region();'),stable.index('return stack_region();'))
        with self.assertRaises(ValueError):
            anchored(code.replace('return run(budget);','return 0;'))
        merged=single(code,prefix,head)
        self.assertNotIn('run_prefix',merged)
        self.assertEqual(merged.count('uint32_t run('),1)
        self.assertEqual(merged.count('run_observed('),2)
        self.assertEqual(merged.count('writes_hot_00401010('),2)
        self.assertEqual(merged.count(head),1)
        self.assertIn('return run_observed(budget);',merged)
        self.assertIn('return stack_region();',merged)
        with self.assertRaises(ValueError):
            single(code.replace('return run(budget);','return 0;'),prefix,head)

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_small_observed_and_aliasing_cases(self):
        # A small stand-in makes exceptional stores and observer calls countable.
        source=r"""
#include <cassert>
#include <cstring>
#include <cstdint>
constexpr unsigned GUEST_SIZE=0x10100, GUEST_NULL_LIMIT=0x10000;
static uint8_t arena[GUEST_SIZE], other[GUEST_SIZE], expected[GUEST_SIZE];
uint8_t *g_mem;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,calls;
struct X86 { uint32_t r[8]; };
uint32_t rd32(unsigned p) { uint32_t x; memcpy(&x,g_mem+p,4); return x; }
void wr32(unsigned p,uint32_t x) {
    ++calls;
    if (p>GUEST_SIZE-4) throw 1;
    memcpy(g_mem+p,&x,4);
    if (g_watch_len && calls==2) throw 2;
}
void baseline(X86 *c) {
"""+BODY+"}\nvoid trial(X86 *c) {\n"+optimize(BODY,Counter())+r"""
}
int main() {
    const unsigned addresses[]={0x10003,0x10001,0x10000,0xfffc,GUEST_SIZE-12,GUEST_SIZE-9,0xfffffffc};
    for(unsigned p:addresses) for(unsigned mask=0;mask<16;++mask) {
        g_watch_len=mask&1; g_dirty_count=mask&2; recomp_frame_watch=mask&4;
        g_mem=(mask&8)?other:arena;
        unsigned first=0;
        X86 ref{};
        int fault=0;
        for(unsigned i=0;i<2;++i) {
            X86 c{};
            c.r[0]=0xabcdef45; c.r[6]=p;
            memset(g_mem,0x55,GUEST_SIZE);
            calls=0;
            int result=0;
            try { if(i) trial(&c); else baseline(&c); } catch(int value) { result=value; }
            if(!i) { memcpy(expected,g_mem,GUEST_SIZE); ref=c; fault=result; first=calls; }
            else {
                assert(result==fault && !memcmp(&ref,&c,sizeof(c)) && !memcmp(expected,g_mem,GUEST_SIZE));
                bool fast=!mask && p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-12;
                assert(calls==(fast?0:first));
            }
        }
    }
}
"""
        with TemporaryDirectory() as folder:
            exe=Path(folder)/'sample'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',exe],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True)
