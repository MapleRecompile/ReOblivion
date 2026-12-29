"""Compile just the two versions of the live flag probe and run them in Node."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.perf.live_flags import SOURCE, lower, sample


def harness():
    base=sample()
    trial=lower(base)
    header=base[:base.index('__attribute__((always_inline)) static void hot_')]
    return header+'''
static uint8_t arena[131072];
static X86 cpu;
static unsigned left,prev,observed;
unsigned reob_fault;
extern "C" {
uint8_t *g_mem=arena;
unsigned g_watch_base,g_watch_len,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(unsigned a,unsigned n,uint64_t v){observed++;}
unsigned regs(){return (unsigned)&cpu;}
unsigned guest(){return (unsigned)arena;}
unsigned bytes(){return sizeof(cpu);}
unsigned last(){return prev;}
unsigned remaining(){return left;}
unsigned watch(){return observed;}
void reset(unsigned mask){
    g_watch_len=mask==1?sizeof(arena):0;
    g_dirty_count=mask==2;
    g_dirty[0]={0,sizeof(arena),sizeof(arena),0};
    recomp_frame_watch=mask==3;
    reob_fault=mask==4;
    observed=0;
}
}
namespace base {
'''+base[len(header):]+'''
}
namespace trial {
'''+trial[len(header):]+'''
}
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned candidate){
    const unsigned eax=cpu.r[0],pc=cpu.eip;
    unsigned sum=0;
    for(unsigned i=0;i<rounds;i++){
        cpu.r[0]=eax;
        cpu.eip=prev=pc;
        left=budget;
        if(candidate) trial::zone_00933a00(&cpu,pc,left,prev);
        else base::zone_00933a00(&cpu,pc,left,prev);
        sum+=cpu.eip;
    }
    return sum;
}
'''


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench',action='store_true')
    args=cli.parse_args()
    with TemporaryDirectory() as tmp:
        out=Path(tmp)/'flags.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions',
                        '-I'+str(SOURCE/'include'),'--no-entry','-sSTANDALONE_WASM',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_remaining,_watch,_probe,_reset',
                        '-x','c++','-','-o',out],input=harness(),text=True,check=True)
        command=['node',Path(__file__).with_suffix('.mjs'),out]
        subprocess.run([*command,'check'],check=True)
        if args.bench:
            for _ in range(5):
                subprocess.run([*command,'bench'],check=True)
