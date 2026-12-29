from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest


class ListScan(unittest.TestCase):
    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_budget_flags_read_boundaries_and_clean_rejection(self):
        kernel=Path(__file__).resolve().parents[1]/'tools/perf/list_scan.inc'
        source=r"""
#include <cassert>
#include <cstring>
constexpr unsigned GUEST_NULL_LIMIT=65536, size=131072;
unsigned char arena[size], *g_mem=arena;
unsigned reob_fault,g_watch_len,g_dirty_count,recomp_frame_watch,reads;
struct X86 {
    unsigned r[8],eip,eflags_cf,eflags_of,eflags_af,eflags_zf,eflags_sf,eflags_pf;
};
unsigned rd32(unsigned a) {
    assert(a>=GUEST_NULL_LIMIT && a<=size-4);
    ++reads;
    unsigned v;
    memcpy(&v,arena+a,4);
    return v;
}
void put(unsigned a,unsigned v) { memcpy(arena+a,&v,4); }
unsigned parity8(unsigned x) { return !__builtin_parity(x&255); }
#include "list_scan.inc"

constexpr unsigned head=0x6d7620,link=0x6d7624,hit=0x6d7642,tail=0x6d762b;
constexpr unsigned a=GUEST_NULL_LIMIT,b=a+17,end=size-12;
void check(unsigned node,unsigned key,unsigned left,unsigned blocks,unsigned loads) {
    X86 x;
    memset(&x,0xa5,sizeof x);
    x.r[0]=node;
    x.r[2]=key;
    x.eip=head;
    X86 ref=x;
    unsigned prev=99,budget=left;
    reads=0;
    assert(list_scan(&x,left,prev)==(blocks!=0));
    assert(reads==loads);
    if (!blocks) {
        assert(left==budget && prev==99 && !memcmp(&x,&ref,sizeof x));
        return;
    }
    assert(blocks-1<=budget && left==budget-(blocks-1));
    // Execute the original two blocks for exactly the charged prefix.
    unsigned site=0;
    for (unsigned i=0;i<blocks;++i) {
        site=ref.eip;
        unsigned r;
        if (site==head) {
            unsigned v=rd32(ref.r[0]);
            r=v-key;
            ref.eflags_cf=v<key;
            ref.eflags_of=((v^key)&(v^r))>>31;
            ref.eflags_af=((v^key^r)>>4)&1;
            ref.eip=r ? link : hit;
        } else {
            assert(site==link);
            r=ref.r[0]=rd32(ref.r[0]+8);
            ref.eflags_cf=ref.eflags_of=0;
            ref.eip=r ? head : tail;
        }
        ref.eflags_pf=parity8(r);
        ref.eflags_zf=!r;
        ref.eflags_sf=r>>31;
    }
    assert(prev==site && !memcmp(&x,&ref,sizeof x));
}
int main() {
    put(a,1); put(a+8,b); put(b,16); put(b+8,end); put(end,19); put(end+8,0);
    check(a,19,0,0,0);
    check(a,19,1,0,0);
    check(a,1,8,0,1);
    check(a,16,2,3,3);
    check(a,19,2,0,3);
    check(a,19,3,4,4);
    check(a,19,4,5,5);
    check(a,19,20,5,5);
    check(a,3,20,6,6);
    check(a,7,4,4,5);
    unsigned* flags[]={&g_watch_len,&g_dirty_count,&recomp_frame_watch,&reob_fault};
    for (auto p:flags) {
        *p=1; check(a,19,20,0,0); *p=0;
    }
    g_mem=arena+1; check(a,19,20,0,0); g_mem=arena;
    check(a-1,19,20,0,0);
    check(~0u,19,20,0,0);
    check(size-3,19,20,0,0);
    put(b+8,size-4); put(size-4,99);
    check(a,99,20,5,5); // A match needs no valid link.
    check(a,3,20,4,5);  // Resume before the dangerous link.
    put(b+8,0xffffffffu);
    check(a,3,20,4,4);
    put(a+8,0); check(a,3,20,0,2);
    put(a+8,b); put(b+8,0);
    for (unsigned low=0;low<16;++low) {
        put(b,0x80000000u+low);
        for (unsigned k=16;k<32;++k) check(a,k,20,4,4);
    }
    put(b+8,a);
    check(a,3,~0u,64,64);
    check(a,3,63,64,64);
    check(a,3,62,62,63);
}
"""
        with TemporaryDirectory() as tmp:
            exe=Path(tmp)/'test'
            subprocess.run(['clang++','-std=c++20','-O2','-I',kernel.parent,'-x','c++','-o',exe,'-'],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True,cwd=tmp)
