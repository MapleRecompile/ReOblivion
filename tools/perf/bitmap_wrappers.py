"""Fuse the seven-block absent case of two constant-key bitmap wrappers."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import cold_spike
from tools.perf.stack_trial import build_trial

BITMAP='f8a55c0d7ca5062d56e0a34daee9243d751621da7f606607d0a0d72213c7a8ce'
LEAN_BITMAP='1212b34e95f52d1735c205be1c9b003f3b7bad95fe962da85b5a4e3e1471a96a'
BITMAP_DRIVER='71ba1ded953fb31fb6b6ed1b0e3e48a8b9308069bbdcb10f526fd346fa2f1851'
DRIVER='fa4484b9cc5929e9eb396f628bc84af7d48352ec3f6232dd5031d2f9ef5cb595'
REGIONS='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'
WRAPPERS=((0x41d130,0x15),(0x41d410,0x12))
CONTROL="""
static unsigned bitmap_disabled,bitmap_hits,bitmap_misses;
extern "C" void bitmap_select(unsigned on) { bitmap_disabled=!on; }
extern "C" unsigned bitmap_count(unsigned i) { return i==0?bitmap_hits:i==1?bitmap_misses:0; }
"""

FAST="""
// The wrapper has been charged. Its PUSH/CALL, two saved registers,
// bitmap byte, and final return word must all be ordinary guest memory.
template<unsigned entry,unsigned key>
static inline bool absent_bitmap(X86* c,uint32_t& left,uint32_t& prev) {
    static_assert(key==0x12 || key==0x15);
    constexpr unsigned index=key&7u,mask=1u<<index;
    const unsigned sp=c->r[4],obj=c->r[1];
    if (left<6 || (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        g_mem!=arena || sp<GUEST_NULL_LIMIT+16u || sp>GUEST_SIZE-4u ||
        obj<GUEST_NULL_LIMIT || obj>GUEST_SIZE-11u) return false;
    const unsigned addr=obj+10u;
    // Both keys use byte 2 of the bitmap. If any PUSH could alter it,
    // defer to the original instructions before making any changes.
    if (addr-(sp-16u)<16u || (rd8(addr)&mask)) return false;
    const uint64_t call=(uint64_t(key)<<32)|(entry+7u);
    const uint64_t saved=(uint64_t(c->r[3])<<32)|c->r[7];
    memcpy(arena+sp-8u,&call,8);
    memcpy(arena+sp-16u,&saved,8);
    c->r[0]=0;
    c->r[1]=index;
    c->r[2]=mask;
    c->r[4]=sp+4u;
    // AF survives CMP 2,12. The last XOR supplies the remaining flags.
    c->eflags_af=c->eflags_zf=c->eflags_pf=1;
    c->eflags_cf=c->eflags_sf=c->eflags_of=0;
    c->eip=rd32(sp);
    prev=entry+15u;
    left-=6u;
    return true;
}
"""


def transform(driver,control):
    anchor='__attribute__((noinline)) bool stack_zone_0041d000('
    require(driver.count(anchor)==1 and 'absent_bitmap' not in driver and
            'bitmap_select' not in driver,'unexpected bitmap driver')
    driver=driver.replace(anchor,(CONTROL if control else '')+FAST+anchor)
    for pc,key in WRAPPERS:
        zone=f'stack_zone_{pc&~511:08x}'
        start=driver.index('bool '+zone+'(X86* c,')
        body=driver[start:driver.index('\n}\n',start)]
        marker=f'    L_{pc:08x}:\n        hot_{pc:08x}(c);'
        require(body.count(marker)==driver.count(marker)==1 and
                driver.count('return '+zone+'(c,va,left,prev);')==1 and
                all(body.count(f'    L_{pc+i:08x}:')==1 for i in (7,15)),
                'unexpected wrapper zone')
        call=f'absent_bitmap<{pc:#x}u,{key:#x}u>(c,left,prev)'
        probe=f'        if ({call}) return true;'
        if control:
            probe=f'''        if (!bitmap_disabled) {{
            if ({call}) {{ ++bitmap_hits; return true; }}
            ++bitmap_misses;
        }}'''
        driver=driver.replace(marker,marker.replace(':\n',':\n'+probe+'\n'))
    return driver


def rewrite(source,paired,*,control=False):
    cold_spike.rewrite(source,paired)
    m=snapshot(source)
    path=source/'driver.cpp'
    require(m['files']['driver.cpp']==sha(path)==DRIVER and m['files']['regions.cpp']==REGIONS and
            m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed bitmap wrapper or guest ABI')
    path.write_text(transform(path.read_text(),control))
    m['files'][path.name]=sha(path)
    if control:
        m['exports'].extend(['bitmap_select','bitmap_count'])
    m['generator']['tools/perf/'+Path(__file__).name]=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--control',action='store_true')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,control=args.control),late_prefix=True)))
