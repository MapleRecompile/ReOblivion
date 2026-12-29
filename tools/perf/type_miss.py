"""Prove both RTTI scans miss with one read-only pass over the table."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.bitmap_wrappers import DRIVER, REGIONS
from tools.perf.stack_trial import build_trial
from tools.perf.type_scan import ZONE

CONTROL = """
static unsigned type_miss_disabled,type_miss_hits,type_miss_fallbacks,type_miss_comparisons;
extern "C" void type_miss_select(unsigned on) { type_miss_disabled=!on; }
extern "C" unsigned type_miss_count(unsigned i) {
    return i==0?type_miss_hits:i==1?type_miss_fallbacks:i==2?type_miss_comparisons:0;
}
"""
FAST = """
static inline bool type_miss(X86* c,uint32_t& left,uint32_t& prev) {
    const unsigned fp=c->r[5],obj=c->r[3],header=c->r[0],table=c->r[6];
    if (left<14u || c->eip!=0x96162cu || c->eflags_df || g_mem!=arena ||
        (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        fp<GUEST_NULL_LIMIT+36u || fp>GUEST_SIZE-24u ||
        c->r[4]!=fp-24u || rd32(fp-4u)!=0) return false;
    // Exclude the entire frame, including the three transient CALL words.
    // Thus no skipped store can affect a later load in either pass.
    auto readable=[fp](unsigned p,unsigned n) {
        return p>=GUEST_NULL_LIMIT && p<=GUEST_SIZE-n &&
               (p+n<=fp-36u || p>=fp);
    };
    if (!readable(obj,20u) || rd32(obj+16u)!=header ||
        !readable(header,16u) || rd32(header+12u)!=table) return false;
    const unsigned n=rd32(header+8u),target=rd32(fp+20u);
    if (!n || n>256u || !readable(table,4u*n) || !readable(target,12u)) return false;

    // Each row costs head, call, a0, b0, e4, continuation and tail,
    // plus two blocks per equal byte. The already charged first head
    // cancels the single 9616b6 block between the passes.
    if (left<14u*n) return false;
    unsigned remaining=left-14u*n;
    unsigned row=0,name=0,edx=0;
    for (unsigned i=0;i<n;i++) {
        row=rd32(table+4u*i);
        if (!readable(row,4u)) return false;
        const unsigned type=rd32(row);
        if (type==target || (type&3u) || !readable(type,12u)) return false;
        name=type+8u;
        for (unsigned off=0;;off+=4u) {
            edx=name+off;
            const unsigned b=target+8u+off;
            if (off>=256u || !readable(edx,4u) || !readable(b,4u)) return false;
            const unsigned x=rd32(edx),y=rd32(b);
            const unsigned zeros=(x-0x01010101u)&~x&0x80808080u;
            if (x!=y) {
                const unsigned k=__builtin_ctz(x^y)/8u;
                if ((zeros&((1u<<(8u*k))-1u)) || remaining<4u*k) return false;
                remaining-=4u*k;
                break;
            }
            if (zeros || remaining<16u) return false;
            remaining-=16u;
        }
    }
    // Last PUSH/PUSH/CALL, final index and CMP n,n at 9616f6.
    wr32(fp-28u,target+8u);
    wr32(fp-32u,name);
    wr32(fp-36u,0x9616deu);
    wr32(fp-4u,n);
    c->r[1]=n;
    c->r[2]=edx;
    c->r[6]=row;
    c->r[7]=table+4u*n;
    c->eflags_cf=c->eflags_of=c->eflags_af=c->eflags_sf=0;
    c->eflags_zf=c->eflags_pf=1;
    c->eip=0x9616fbu;
    prev=0x9616eau;
    left=remaining;
    return true;
}
"""

ENTRY = '    case 0x96162cu:\n'
HEAD = '    L_0096162c:\n        hot_0096162c(c);'


def transform(driver, control=False):
    require(driver.count(ZONE) == 1 and 'type_miss' not in driver, 'unexpected type miss driver')
    start = driver.index(ZONE)
    end = driver.index('\n}\n', start)
    body = driver[start:end]
    require(body.count(ENTRY + HEAD) == 1 and body.count('goto L_0096162c;') == 1,
            'unexpected type miss entry')
    # Keep the ordinary loop backedge below the probe.
    probe = '        if (type_miss(c,left,prev)) return true;\n'
    if control:
        probe = """        if (!type_miss_disabled) {
            if (type_miss(c,left,prev)) {
                ++type_miss_hits;
                type_miss_comparisons+=2u*c->r[1];
                return true;
            }
            ++type_miss_fallbacks;
        }
"""
    body = body.replace(ENTRY + HEAD, ENTRY + probe + HEAD)
    return driver[:start] + (CONTROL if control else '') + FAST + body + driver[end:]


def rewrite(source, paired, *, control=False):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    driver = source / 'driver.cpp'
    pins = {
        'driver.cpp': DRIVER, 'regions.cpp': REGIONS,
        'include/x86.h': 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
        'prefix.cpp': '5a56a133c35ebcffd1c65caaca1d2d2731b08439d08e59c72781cf9ea88d7fc6',
        'src/blocks_00560000.cpp': '254e36d8ae6f991be8fac49af28c4e2949868030765f7b57e3efa8338fef9f9a',
        'src/blocks_00564d36.cpp': '3bc9c65716120b8755155419e8c2876986deb395e99b00323e3e936a871cc68c',
    }
    require(all(m['files'].get(name) == digest == sha(source / name)
                for name, digest in pins.items()), 'changed type miss code or guest ABI')
    driver.write_text(transform(driver.read_text(), control))
    m['files'][driver.name] = sha(driver)
    if control:
        m['exports'].extend(['type_miss_select', 'type_miss_count'])
    m['generator']['tools/perf/type_miss.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, partial(rewrite, control=args.control), late_prefix=True)))
