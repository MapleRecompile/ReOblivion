"""Measure entry-state specialization of four original x87 translations in small Wasm."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.build_client import sha
from tools.perf.walk_cpu import graph

PINS={
    0x708901:'4c7fd8004bec2273091f3067e520c0a84ed18bd5a3cd09c922b9417730555761',
    0x4763a0:'9dfa8f937e6d6bb9de8dbcf9d0f73c5b21b65a838d8ed149b46de0d77a2f47ff',
    0x7170c0:'66284def6fcc6b3669eabfd27a44776fb4cbc23ef429c2b64037d9025a8b4f72',
    0x717120:'0d4c5b5ee85bd51b4739a0ecf0c8f15c3cbc4e6d2107512b950be3002ff3c4ae',
}
GUARDS={
    0x708901:'span(c->r[7]-4u,16) && span(c->r[3],0x118)',
    0x4763a0:'span(sp,8) && span(rd32(sp+4),16) && span(c->r[1],16)',
    0x7170c0:'span(sp,12) && span(c->r[1],36) && span(rd32(sp+8),12) && span(rd32(sp+4),12)',
    0x717120:'span(sp,16) && span(rd32(sp+12),36) && span(rd32(sp+8),12) && span(rd32(sp+4),12)',
}
HEAD='''
extern "C" {
static uint8_t arena[1<<20];
static X86 cpu;
uint8_t *g_mem=arena;
uint32_t g_watch_base,g_watch_len,g_dirty_count,recomp_frame_watch;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t,uint32_t,uint64_t){__builtin_trap();}
unsigned regs(){return (unsigned)&cpu;}
unsigned bytes(){return sizeof(cpu);}
unsigned guest(){return (unsigned)arena;}
void arm(unsigned mode){
    g_mem=arena+(mode&8);
    g_watch_len=mode&1;
    g_dirty_count=(mode>>1)&1;
    recomp_frame_watch=mode&4;
    g_dirty[0]={0x10000,0x10000,0xffffffffu,0};
}
unsigned dirty(){return (unsigned)g_dirty;}
}
static inline bool span(unsigned a,unsigned n){
    return a>=GUEST_NULL_LIMIT && a<=sizeof(arena)-n;
}
'''


def specialization(pc,body,top,cw):
    require(sha256(body.encode()).hexdigest()==PINS[pc],'different guest block')
    require(0<=top<=7 and 0<=cw<=65535,'invalid x87 state')
    old=f'fn_{pc:08x}'
    marker=f'void {old}(X86 *RECOMP_CTX c) {{'
    require(body.count(marker)==1,'wrong block')
    # No rewritten arithmetic. Explicit constants let LLVM fold physical slots,
    # status masks and rounding tests. Keep read/write order for overlapping operands.
    fast=body.replace(marker,f'''void fast_{pc:08x}(X86 *RECOMP_CTX c) {{
    c->fpu_top={top}u;
    c->fpu_cw={cw}u;''')
    return fast+f'''static inline bool guarded_{pc:08x}(X86* c){{
    const unsigned sp=c->r[4];
    return c->fpu_top=={top}u && c->fpu_cw=={cw}u && g_mem==arena &&
        !(g_watch_len|g_dirty_count|recomp_frame_watch) && {GUARDS[pc]};
}}
'''


def generate(pc,body,top,cw):
    old=f'fn_{pc:08x}'
    return body+specialization(pc,body,top,cw)+f'''extern "C" unsigned run_{pc:08x}(unsigned n,unsigned mode){{
    unsigned hits=0;
    const unsigned sp=cpu.r[4],top=cpu.fpu_top;
    for (unsigned i=0;i<n;i++) {{
        cpu.r[4]=sp; cpu.fpu_top=top;
        if (mode && guarded_{pc:08x}(&cpu)) {{
            ++hits;
            fast_{pc:08x}(&cpu);
        }} else {old}(&cpu);
    }}
    return hits;
}}
'''


def modes(profile):
    # Absent top-32 entries use the global training mode, with no per-PC
    # prediction about their frequency. Never tune using held-out counts.
    summary=profile['summary']
    local={int(r['pc'],16):r for r in summary['top32']}
    result={}
    for pc in PINS:
        r=local.get(pc,summary['globalMode'])
        result[pc]=(r['top'],int(r['cw'],16))
    return result


def sample(states):
    source=ROOT/'generated/post'
    m=json.loads((source/'manifest.json').read_bytes())
    def read(name):
        raw=(source/name).read_bytes()
        require(sha256(raw).hexdigest()==m['files'][name],'stale translation')
        return raw.decode()
    require(sha(source/'include/x86.h')=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected x87 ABI')
    text=[read('regions.cpp').split('extern unsigned reob_fault;')[0],HEAD]
    for pc,row in graph(source,set(PINS)).items():
        lines=read(row['unit']).splitlines()
        start=row['line']-1
        body='\n'.join(lines[start:lines.index('}',start+1)+1])+'\n'
        text.append(generate(pc,body,*states[pc]))
    return ''.join(text)


def run(states):
    exports='_regs,_guest,_bytes,_arm,_dirty'+''.join(f',_run_{pc:08x}' for pc in PINS)
    with TemporaryDirectory() as tmp:
        path=Path(tmp)/'trial.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions',
                        '-I'+str(ROOT/'generated/post/include'),'--no-entry','-sSTANDALONE_WASM',
                        '-sEXPORTED_FUNCTIONS='+exports,'-x','c++','-','-o',path],
                       input=sample(states),text=True,check=True)
        subprocess.run(['node',Path(__file__).with_suffix('.mjs'),path,json.dumps(states)],check=True)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--profile',type=Path)
    cli.add_argument('--top',type=int)
    cli.add_argument('--cw',type=lambda s:int(s,0))
    args=cli.parse_args()
    if args.profile:
        require(args.top is None and args.cw is None,'use either profile or explicit state')
        profile=json.loads(args.profile.read_bytes())
        pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
        require(profile['wasm']==pins['stack-single'] and
                profile['sourceMap']==sha(ROOT/'generated/post/source-map.json'),'wrong profile')
        run(modes(profile))
    else:
        require(args.top is not None and args.cw is not None,'provide --profile or --top and --cw')
        run({pc:(args.top,args.cw) for pc in PINS})
