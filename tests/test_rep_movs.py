"""Exercise the sealed driver's REP MOVS hook without any game data."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


class RepMovs(unittest.TestCase):
    def test_driver_template(self):
        from tools.export.refine import add_bulk_movs, refine
        with self.assertRaisesRegex(ValueError,'bulk MOVS requires'):
            refine(None,None,bulk_movs=True)
        stub='int recomp_rep_bulk(X86 *, uint32_t, int) { return 0; }'
        self.assertEqual(add_bulk_movs('before\n'+stub+'\nafter','hook'),'before\nhook\nafter')
        for bad in ('',stub+'\n'+stub):
            with self.assertRaisesRegex(ValueError,'unexpected REP bulk hook'):
                add_bulk_movs(bad,'hook')

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_bulk_and_fallback(self):
        # Check the hook directly. A fallback must not change any guest byte
        # or CPU state before the element loop handles the instruction.
        source=r"""
#include <cassert>
#include <cstdint>
#include <cstring>
#include <initializer_list>
constexpr unsigned GUEST_SIZE=0x30000, GUEST_NULL_LIMIT=0x10000, RECOMP_REP_BULK_MIN=32;
constexpr unsigned R_ECX=1, R_ESI=6, R_EDI=7;
struct X86 { unsigned r[8], eflags_df, flags; };
unsigned g_watch_len, g_dirty_count, recomp_frame_watch;
uint8_t mem[GUEST_SIZE], expected[GUEST_SIZE];
#define RECOMP_GUEST_BASE mem
#include "runtime/rep_movs.inc"

void check(bool copy, unsigned src, unsigned dst, unsigned count, unsigned width,
           unsigned df=0, int stos=0) {
    for(unsigned i=0;i<GUEST_SIZE;i++) expected[i]=mem[i]=(i*13+i/7)%251;
    X86 c={{19,count,3,4,5,6,src,dst},df,0x246}, ref=c;
    if (copy) {
        for (unsigned i=0;i<count*width;i++) expected[dst+i]=expected[src+i];
        ref.r[R_ECX]=0;
        ref.r[R_ESI]+=count*width;
        ref.r[R_EDI]+=count*width;
    }
    assert(recomp_rep_bulk(&c,width,stos)==int(copy));
    assert(!memcmp(&c,&ref,sizeof(c)));
    assert(!memcmp(mem,expected,sizeof(mem)));
}

int main() {
    constexpr unsigned a=0x10000,b=0x20001;
    for(unsigned w:{1u,2u,4u}) {
        check(true,a,b,32/w,w);
        check(true,a+3,b,101,w);
        check(true,b,a,101,w);
        check(true,a,GUEST_SIZE-32,32/w,w);
        check(true,GUEST_SIZE-32,a,32/w,w);
        check(true,a,a+32,32/w,w);
        check(false,a,b,0,w);
        check(false,a,b,32/w-1,w);
        check(false,a,b,128,w,1);
        check(false,a,b,128,w,0,1);
        check(false,a,a,128,w);
        check(false,a,a+31,32/w,w);
        check(false,a+31,a,32/w,w);
        check(false,a-1,b,128,w);
        check(false,b,a-1,128,w);
        check(false,GUEST_SIZE-31,a,32/w,w);
        check(false,a,GUEST_SIZE-31,32/w,w);
        check(false,0xffffffff,b,32/w,w);
        check(false,a,0xffffffff,32/w,w);
        check(false,a,b,0xffffffff,w);
        check(false,a,b,0x80000040,w);
        for(auto ptr:{&g_watch_len,&g_dirty_count,&recomp_frame_watch}) {
            *ptr=1;
            check(false,a,b,128,w);
            *ptr=0;
        }
    }
    for(unsigned w:{0u,3u,8u,0xffffffffu}) check(false,a,b,128,w);
}
"""
        root=Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory() as tmp:
            exe=Path(tmp)/'rep'
            subprocess.run(['clang++','-std=c++20','-O2','-I',str(root),'-x','c++','-','-o',exe],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True)
