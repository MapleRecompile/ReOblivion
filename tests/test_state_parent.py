"""Synthetic checks for the 0x6d7230 parent path without a local game image."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from tools.perf.state_parent import FAST, ROUTER, transform


class StateParent(unittest.TestCase):
    def test_only_active_route_changes(self):
        route = 'case 1u: return stack_zone_006d7200(c,va,left,prev);\n'
        driver = route + ROUTER + '...) {\n' + route + '}\n'
        for control in (False, True):
            code = transform(driver, control)
            self.assertTrue(code.startswith(route))
            self.assertEqual(code.count('return stack_zone_006d7200('), 2)
            self.assertEqual(code.count('va==0x6d7230u'), 1)
            self.assertEqual('state_parent_select' in code, control)
            self.assertEqual('state_parent_count' in code, control)
            for invalid in (code, driver * 2, driver.replace(route, ''), driver.replace(route, route * 2)):
                with self.assertRaises(ValueError):
                    transform(invalid, control)

    @unittest.skipUnless(shutil.which('clang++'), 'needs clang++')
    def test_complete_stack_flags_and_fallback(self):
        code = r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
struct X86 {
    uint32_t r[8], eflags_df, eflags_cf, eflags_of, eflags_sf, eflags_zf, eflags_pf, eflags_af, eip;
};
constexpr unsigned GUEST_NULL_LIMIT=65536, GUEST_SIZE=0xb10000;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault;
uint8_t arena[GUEST_SIZE],*g_mem=arena;
template<class T> unsigned get(unsigned a) {
    assert(a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-sizeof(T));
    T x; memcpy(&x,arena+a,sizeof(T)); return x;
}
unsigned rd8(unsigned a) { return get<uint8_t>(a); }
unsigned rd16(unsigned a) { return get<uint16_t>(a); }
unsigned rd32(unsigned a) { return get<uint32_t>(a); }
unsigned parity8(unsigned v) { return !__builtin_parity(v&255); }
void put(unsigned a,unsigned v,unsigned n=4) { memcpy(arena+a,&v,n); }
""" + FAST + r"""
int main() {
    constexpr unsigned sp=0x10051,obj=0x123457,b=0x21001,self=0x33002,vt=0x44000,
        last=0x55000,lv=0x66000,k=3,eight=self+0x920+64*k,five=self+0xd20+40*k;
    X86 initial{{12,obj,33,44,sp,66,77,88},1,1,1,1,1,1,1,0x6d7230};
    put(obj,k); put(obj+12,b); put(0xaced38,8); put(0xae7196,8,2);
    put(0xae71d4,self); put(self,vt); put(0xae70f8,last); put(last,lv);
    put(vt+0xc8,0x6dff70); put(vt+0xd0,0x6e03f0); put(lv+0xc8,0x6dff70);
    for (unsigned i=0;i<8;++i) {
        put(0xae71c4+2*i,i,2); put(0xae7180+2*i,7-i,2);
        put(b+0x3c+4*i,20+i); put(eight+8*(7-i),20+i);
    }
    for (unsigned i=0;i<5;++i) {
        put(0xae716c+4*i,i+1); put(0xae7150+2*(i+1),4-i,2);
        put(b+0x90+4*i,80+i); put(five+8*(4-i),80+i); arena[b+0xa4+i]=1;
    }
    X86 c=initial;
    auto reject=[&](unsigned budget=200) {
        X86 before=c;
        uint8_t stack[80];
        memcpy(stack,arena+sp-80,80);
        unsigned left=budget,prev=c.eip;
        assert(!state_parent(&c,left,prev));
        assert(left==budget && prev==before.eip && !memcmp(&before,&c,sizeof c));
        assert(!memcmp(stack,arena+sp-80,80));
    };
    const unsigned expected[]={77,0x6d724d,0x6d723e,0,0x3457,obj,88,0,k,11,k,0x6d7058,
                               44,84,5,k,0x6d8197,b+0x7c,k,4};
    for (unsigned mask=0;mask<256;++mask) {
        for (unsigned i=0;i<8;++i) arena[b+0x5c+i]=(mask>>i)&1;
        const unsigned cost=84+6*__builtin_popcount(mask);
        for (unsigned ax:{8,9,16,0x8000,0x8008,0xffff}) {
            put(0xae7196,ax,2);
            memset(arena+sp-81,0x7a,82);
            c=initial; reject(cost-1);
            unsigned left=cost,prev=c.eip;
            assert(state_parent(&c,left,prev));
            assert(!left && prev==0x6dffc3 && c.eip==0x6d7058);
            assert(c.r[0]==ax && c.r[1]==last && c.r[2]==lv && c.r[3]==44);
            assert(c.r[4]==sp-28 && c.r[5]==66 && c.r[6]==obj && c.r[7]==88);
            assert(c.eflags_df && !c.eflags_cf && c.eflags_of==(ax>=0x8000 && ax<0x8008));
            assert(c.eflags_sf==(ax>=0x8008) && c.eflags_zf==(ax==8));
            assert(c.eflags_af==((ax&15)<8) && c.eflags_pf==parity8(ax-8));
            for (unsigned i=0;i<20;++i) assert(rd32(sp-4*(i+1))==expected[i]);
            assert(rd8(sp-81)==0x7a && rd8(sp)==0x7a);
        }
    }
    c=initial;
    for (auto p:{&g_watch_len,&g_dirty_count,&recomp_frame_watch,&reob_fault}) {
        *p=1; reject(); *p=0;
    }
    g_mem=nullptr; reject(); g_mem=arena;
    for (unsigned a:{0u,65535u,GUEST_SIZE-3,~0u,sp-1}) {
        c.r[1]=a; reject(); c=initial;
    }
    for (unsigned a:{0u,sp-2,GUEST_SIZE+1,~0u,obj+1,b+1,vt+1,eight+1,five+1,0xae7197u}) {
        c.r[4]=a; reject(); c=initial;
    }
    auto bad=[&](unsigned a,unsigned x) {
        unsigned old=rd32(a); put(a,x); reject(); put(a,old);
    };
    for (unsigned a:{obj+12,self,last,0xae70f8u,0xae71d4u}) bad(a,sp-2);
    for (unsigned a:{vt+0xc8,vt+0xd0,lv+0xc8,0xaced38u,0xae7196u,eight,five,b+0xa8}) bad(a,0);
    bad(0xae717c,65536); bad(0xae7180,8); bad(0xae715a,5);
    arena[b+0x5c]=0; arena[b+0x2c]=1; reject();
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'state-parent'
            subprocess.run(['clang++', '-std=c++17', '-O2', '-x', 'c++', '-', '-o', exe],
                           check=True, input=code, text=True)
            subprocess.run([exe], check=True)
