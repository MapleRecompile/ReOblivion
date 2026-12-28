from collections import Counter
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.zone_stack import groups

PUSH='''    {   /* 00402bb0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
'''
CALL='''    {   /* 00402bb1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x402bb6u);
        recomp_call(c, 0x401ec0u);
    }
'''
POP='''    {   /* 006dffc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
'''
RET='''    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dffc4 RET 0x10 */
'''


class Stack(unittest.TestCase):
    def test_strict_boundaries(self):
        for body,push in [(PUSH,True),(POP,False),(PUSH+'    label:\n'+CALL,True),
                          (PUSH.replace('c->r[3]','rd32(c->r[3])')+CALL,True),
                          (POP.replace('c->r[3]','c->r[4]')+RET,False),
                          (POP+'    reob_stop(c,0,0);\n'+RET,False)]:
            self.assertEqual(groups(body,push,Counter()),body)

    @unittest.skipUnless(shutil.which('c++'),'needs native C++')
    def test_reference(self):
        src='''#include <stdint.h>
#include <string.h>
#define GUEST_SIZE 128u
#define GUEST_NULL_LIMIT 32u
#define recomp_call(c,pc) do { c->eip=pc; return; } while(0)
#define recomp_return(c) return
struct X86 { uint32_t r[8],eip; };
unsigned g_watch_len,g_dirty_count,recomp_frame_watch;
struct Result { X86 regs; unsigned hooks; unsigned char memory[160]; };
Result result;
#define RECOMP_GUEST_BASE result.memory
uint64_t rd64(unsigned a) { uint64_t v; memcpy(&v,result.memory+a,8); return v; }
uint32_t rd32(unsigned a) { uint32_t v; memcpy(&v,result.memory+a,4); return v; }
void wr32(unsigned a,uint32_t v) {
    memcpy(result.memory+a,&v,4);
    if (g_watch_len|g_dirty_count|recomp_frame_watch) result.hooks++;
}
'''
        cases=[PUSH+CALL,PUSH+PUSH.replace('c->r[3]','c->r[4]')+CALL,
               PUSH*3,POP+RET,POP+POP.replace('c->r[3]','c->r[6]')+RET,POP*4]
        for i,body in enumerate(cases):
            stats=Counter()
            trial=groups(body,i<3,stats)
            self.assertEqual(stats['words'],[2,3,3,2,3,4][i])
            self.assertIn(body,trial)
            src+=f'void before{i}(X86* c) {{\n{body}}}\nvoid after{i}(X86* c) {{\n{trial}}}\n'
        src+='''int main() {
    for(unsigned sp=16;sp<=144;sp++) for(unsigned mask=0;mask<8;mask++) {
        g_watch_len=mask&1; g_dirty_count=mask&2; recomp_frame_watch=mask&4;
        Result init={};
        init.regs.r[4]=sp; init.regs.r[3]=0x87654321;
        for(unsigned i=0;i<160;i++) init.memory[i]=i*37;
        Result old;
'''
        for i in range(len(cases)):
            src+=f'''        result=init; before{i}(&result.regs); old=result;
        result=init; after{i}(&result.regs);
        if(memcmp(&old,&result,sizeof(old))) return {i+1};
'''
        src+='    }\n}\n'
        with TemporaryDirectory() as tmp:
            binary=Path(tmp)/'test'
            subprocess.run(['c++','-O2','-std=c++17','-x','c++','-','-o',binary],
                           input=src,text=True,check=True)
            subprocess.run([binary],check=True)
