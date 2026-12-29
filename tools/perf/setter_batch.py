"""Build only the three local switches for the unchanged-setter differential."""
import argparse
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.zone_dot import HEADER,ZONE
from tools.perf.zone_tail import definitions

RANGES={0x6d6400:(0x6d64e0,0x6d656d),0x6dfe00:(0x6dff70,0x6dffc3),0x6e0000:(0x6e0080,0x6e00aa)}
PASSES=((0x6d64f0,0x6d654a),(0x6d6552,0x6d656d))


def insert(zone,control=False):
    for tail,(start,end) in enumerate(PASSES):
        label=f'    L_{start:08x}:\n'
        require(zone.count(label)==1 and zone.count(f'    L_{end:08x}:')==1 and
                f'--left; goto L_{end:08x};' in zone and f'hot_{start:08x}(c);' in zone,
                'missing setter path')
        guard='!setter_disabled && ' if control else ''
        count=f'                ++setter_hits[{tail}];\n' if control else ''
        zone=zone.replace(label,label+f'''        {{
            unsigned remaining=left+1;
            if ({guard}setter_batch<{str(bool(tail)).lower()}>(arena,c,remaining,prev)) {{
{count}                left=remaining;
                if (!left) return true;
                --left;
                goto L_{end:08x};
            }}
        }}
''')
    return zone


def sample(source):
    path=source/'regions.cpp'
    require(sha(path)=='aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1'
            and sha(source/'include/x86.h')=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected setter translation')
    raw=path.read_text()
    zones=definitions(raw,ZONE)
    funcs=definitions(raw,HEADER)
    text=[raw.split('#include <bit>')[0],'''
unsigned reob_fault;
static bool setter_disabled;
static unsigned setter_hits[2],prev,seen;
static X86 cpu;
static uint8_t arena[12<<20];
extern "C" {
uint8_t *g_mem=arena;
unsigned g_watch_base,g_watch_len,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(unsigned a,unsigned n,uint64_t v){seen=seen*31+a+n+(unsigned)v;}
void reset(unsigned mask){
    g_watch_len=mask&1 ? sizeof(arena) : 0;
    g_dirty_count=(mask>>1)&1;
    g_dirty[0]={0,sizeof(arena),sizeof(arena),0};
    recomp_frame_watch=mask&4;
    reob_fault=mask&8;
    prev=seen=0;
}
unsigned watch(){return seen;}
unsigned dirty(){return (unsigned)g_dirty;}
unsigned regs(){return (unsigned)&cpu;}
unsigned guest(){return (unsigned)arena;}
unsigned bytes(){return sizeof(cpu);}
unsigned last(){return prev;}
unsigned hits(unsigned tail){return setter_hits[tail&1];}
}
''',Path(__file__).with_suffix('.inc').read_text()]
    cases=[]
    for base,(lo,hi) in RANGES.items():
        zone=zones[base]
        choices=[]
        for m in re.finditer(r'    case (0x[0-9a-f]+)u:.*?        return true;\n',zone,re.S):
            pc=int(m[1],16)
            if lo<=pc<=hi:
                text.append(funcs[pc])
                choices.append(m[0])
        require(choices,'missing setter region')
        zone=zone.split('    case ')[0]+''.join(choices)+'    default: return false;\n    }\n}\n'
        text.append(zone)
        name=f'zone_{base:08x}'
        if base==0x6d6400:
            text.append(insert(zone,True).replace(name,'trial_zone'))
            name=f'(trial?trial_zone:{name})'
        cases.append(f'case {base}: ok={name}(&cpu,pc,left,prev); break;')
    text.append('''
extern "C" unsigned check(unsigned budget) {
    return setter_batch<false>(arena,&cpu,budget,prev) || setter_batch<true>(arena,&cpu,budget,prev);
}
static __attribute__((noinline)) unsigned step(unsigned left,bool trial) {
    while(left && !reob_fault) {
        const unsigned pc=cpu.eip;
        prev=pc;
        --left;
        bool ok;
        switch (pc&~511u) {
'''+'\n'.join(cases)+'''
            default:return pc;
        }
        if(!ok) return pc;
    }
    return 0;
}
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial){
    const auto initial=cpu;
    setter_hits[0]=setter_hits[1]=0;
    setter_disabled=trial==2;
    unsigned status=0;
    for(unsigned i=0;i<rounds;i++){
        cpu=initial;
        status|=step(budget,trial);
    }
    return status;
}
''')
    return ''.join(text)


def run(bench=False):
    source=ROOT/'generated/post'
    with TemporaryDirectory() as folder:
        output=Path(folder)/'setter.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions',
                        '-I'+str(source/'include'),'--no-entry','-sSTANDALONE_WASM','-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_hits,_reset,_dirty,_watch,_check',
                        '-x','c++','-','-o',output],input=sample(source),text=True,check=True)
        subprocess.run(['node',Path(__file__).with_suffix('.mjs'),output]+(['--bench'] if bench else []),check=True)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench',action='store_true')
    run(cli.parse_args().bench)
