"""Extract only four hot switches and run the local lookup-loop comparison."""
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.build_client import sha

ZONES={0x6d8000:(0x6d8100,0x6d81a0),0x6dfe00:(0x6dff70,0x6dffc3),
       0x6e0200:(0x6e03f0,0x6e03f0),0x6e0400:(0x6e0403,0x6e0446)}


def sample(source):
    path=source/'regions.cpp'
    require(sha(path)=='aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1',
            'different original lookup translation')
    raw=path.read_text()
    text=[raw.split('#include <bit>')[0],'''
unsigned reob_fault,seen;
extern "C" {
static X86 cpu;
static uint8_t arena[12<<20];
uint8_t *g_mem=arena;
unsigned g_watch_base,g_watch_len,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(unsigned a,unsigned n,uint64_t v){seen=seen*31+a+n+(unsigned)v;}
void reset(unsigned mask){
    g_watch_len=mask&1 ? sizeof(arena) : 0;
    g_dirty_count=(mask>>1)&1;
    g_dirty[0]={0,sizeof(arena),sizeof(arena),0};
    recomp_frame_watch=mask&4;
    seen=reob_fault=0;
}
unsigned watch(){return seen;}
unsigned dirty(){return (unsigned)g_dirty;}
unsigned regs(){return (unsigned)&cpu;}
unsigned guest(){return (unsigned)arena;}
unsigned bytes(){return sizeof(cpu);}
}
''',Path(__file__).with_suffix('.inc').read_text()]
    dispatch=[]
    for base,(lo,hi) in ZONES.items():
        name=f'zone_{base:08x}'
        start=raw.index('__attribute__((noinline)) bool '+name+'(')
        zone=raw[start:raw.index('\n}',start)+2]
        cases=[]
        for m in re.finditer(r'    case (0x[0-9a-f]+)u:.*?        return true;\n',zone,re.S):
            pc=int(m[1],16)
            if not lo<=pc<=hi:
                continue
            begin=raw.index('__attribute__((always_inline)) static void hot_'+f'{pc:08x}(')
            text.append(raw[begin:raw.index('\n}',begin)+2]+'\n')
            cases.append(m[0])
        require(cases,'no original cases')
        text.append(zone.split('    case ')[0]+''.join(cases)+'    default: return false;\n    }\n}\n')
        dispatch.append(f'case {base}: ok={name}(&cpu,pc,left,prev); break;')
    text.append('''
static unsigned prev,hits;
extern "C" unsigned last(){return prev;}
extern "C" unsigned fast(){return hits;}
static __attribute__((noinline)) unsigned step(unsigned left,bool trial){
    if(trial && (lookup_batch<false>(&cpu,left,prev)||lookup_batch<true>(&cpu,left,prev))) ++hits;
    while(left && !reob_fault){
        const unsigned pc=cpu.eip;
        prev=pc;
        --left;
        bool ok;
        switch(pc&~511u){
'''+'\n'.join(dispatch)+'''
            default:return pc;
        }
        if(!ok) return pc;
    }
    return 0;
}
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial){
    const auto initial=cpu;
    hits=prev=0;
    unsigned status=0;
    for(unsigned i=0;i<rounds;i++){
        cpu=initial;
        status|=step(budget,trial);
    }
    return status;
}
''')
    return ''.join(text)


def run():
    source=ROOT/'generated/post'
    with TemporaryDirectory() as folder:
        output=Path(folder)/'batch.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions',
                        '-I'+str(source/'include'),'--no-entry','-sSTANDALONE_WASM',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_fast,_reset,_dirty,_watch',
                        '-x','c++','-','-o',output],input=sample(source),text=True,check=True)
        subprocess.run(['node',Path(__file__).with_suffix('.mjs'),output],check=True)


if __name__=='__main__':
    run()
