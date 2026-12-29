import shutil
import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.perf.live_flags import SOURCE, lower, sample

HARNESS=r'''
#include <cassert>
static uint8_t arena[131072], other[sizeof arena], saved[sizeof arena];
unsigned reob_fault, hits, observed;
extern "C" {
uint8_t *g_mem;
uint32_t g_watch_base, g_watch_len, g_dirty_count, recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t a,uint32_t n,uint64_t v){observed++;}
}
'''

CHECK=r'''
int main(){
    for(unsigned mask=0;mask<6;mask++)
    for(unsigned va:{0x933a40u,0x933a4eu,0x933a59u})
    for(unsigned budget=0;budget<4;budget++)
    for(unsigned obj:{0x10001u,0x1ffe0u})
    for(unsigned byte:{0u,1u,128u,255u})
    for(unsigned cmp:{0u,0xffffffffu,0x7fffffffu})
    for(unsigned alias:{0u,1u}){
        g_mem=mask==4?other:arena;
        g_watch_len=g_dirty_count=recomp_frame_watch=reob_fault=0;
        memset(g_mem,0,sizeof arena);
        X86 init{};
        init.eip=va;
        init.eflags_af=alias;
        init.eflags_pf=init.eflags_cf=init.eflags_of=1;
        init.r[6]=0x10100;
        init.r[0]=va==0x933a40u?1:obj;
        init.r[4]=(alias?obj+28:0x14100)-64;
        wr32(init.r[6]+16,0x11111);
        wr32(0x11115,obj);
        wr8(obj+8,byte);
        wr32(obj+28,cmp);
        g_watch_len=mask==1?sizeof arena:0;
        g_dirty_count=mask==2;
        recomp_frame_watch=mask==3;
        reob_fault=mask==5;
        auto a=init,b=init;
        unsigned x=budget,y=x,p=0,q=0;
        observed=0;
        assert(base::zone_00933a00(&a,va,x,p));
        const auto watch=observed;
        memcpy(saved,g_mem,sizeof arena);
        g_watch_len=g_dirty_count=0;
        wr32(init.r[4]+64,alias?cmp:0);
        g_watch_len=mask==1?sizeof arena:0;
        g_dirty_count=mask==2;
        observed=hits=0;
        assert(trial::zone_00933a00(&b,va,y,q));
        assert(observed==watch && x==y && p==q && !memcmp(&a,&b,sizeof a));
        assert(!memcmp(saved,g_mem,sizeof arena));
        unsigned first=va==0x933a40u;
        unsigned expected=(first && budget)+(va!=0x933a59u && byte && budget>first);
        assert(hits==(mask?0:expected));
    }
    // Stop at the producer: no dereference of an invalid successor address.
    g_mem=arena;
    reob_fault=0;
    for(unsigned obj:{0u,1u,0xffffu,0x1fff8u,0xfffffffcu}){
        X86 a{};
        a.r[6]=0x10100;
        wr32(0x10110,0x11111);
        wr32(0x11111,obj);
        auto b=a;
        hits=0;
        base::hot_00933a40(&a);
        trial::hot_00933a40(&b,1);
        assert(!hits && !memcmp(&a,&b,sizeof a));
    }
    X86 a{};
    a.r[0]=0x1ffe1;
    wr8(a.r[0]+8,128);
    auto b=a;
    base::hot_00933a4e(&a);
    trial::hot_00933a4e(&b,1);
    assert(!hits && !memcmp(&a,&b,sizeof a));
}
'''


@unittest.skipUnless((SOURCE/'src/blocks_005337d0.cpp').exists(),'needs generated/post')
class LiveFlags(unittest.TestCase):
    def test_rejects_changed_translation_or_route(self):
        text=sample()
        for line in ('--left; goto L_00933a59','TEST EAX,EAX','CMP ECX,-0x1','L_00933a4e:'):
            with self.assertRaises(ValueError):
                lower(text.replace(line,'changed'))

    @unittest.skipUnless(shutil.which('c++'),'needs C++20')
    def test_generated_zone(self):
        base=sample()
        trial=lower(base)
        prefix=base[:base.index('__attribute__((always_inline)) static void hot_')]
        trial=trial[len(prefix):].replace('            recomp_jump(c,','            ++hits; recomp_jump(c,')
        self.assertEqual(trial.count('++hits;'),2)
        code=('#include <initializer_list>\n'+prefix+HARNESS+
              'namespace base {\n'+base[len(prefix):]+'}\nnamespace trial {\n'+trial+'}\n'+CHECK)
        with TemporaryDirectory() as tmp:
            exe=Path(tmp)/'probe'
            subprocess.run(['c++','-std=c++20','-O2','-I',SOURCE/'include','-x','c++','-','-o',exe],
                           input=code,text=True,check=True)
            subprocess.run([exe],cwd=tmp,check=True)
