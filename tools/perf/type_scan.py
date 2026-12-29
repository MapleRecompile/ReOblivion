"""Inline unequal aligned type-name comparisons inside two CRT scan loops."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.bitmap_wrappers import DRIVER, REGIONS
from tools.perf.stack_trial import build_trial

ZONE = '__attribute__((noinline)) bool stack_zone_00961600('
LOOPS = ((0x96162c, 0x961637, 0x961644, 0x9616a1),
         (0x9616c6, 0x9616d1, 0x9616de, 0x9616ea))
CONTROL = """
static unsigned type_scan_disabled,type_scan_hits,type_scan_misses;
extern "C" void type_scan_select(unsigned on) { type_scan_disabled=!on; }
extern "C" unsigned type_scan_count(unsigned i) {
    return i==0?type_scan_hits:i==1?type_scan_misses:0;
}
"""
FAST = """
// Run after the actual PUSH/PUSH/CALL so aliases see all three writes.
// The caller has charged CALL. Reserve a0, b0, e4, the TEST/POP/POP
// continuation and the loop tail. Execute that final block verbatim.
template<unsigned ret,unsigned tail>
static inline bool type_scan(X86* c,uint32_t& left) {
    const unsigned sp=c->r[4];
    if (left<5 || c->eip!=0x9683a0u || c->eflags_df || g_mem!=arena ||
        (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        sp<GUEST_NULL_LIMIT || sp>GUEST_SIZE-12u || rd32(sp)!=ret) return false;
    unsigned a=rd32(sp+4u);
    const unsigned arg=rd32(sp+8u);
    if (a&3u) return false;
    unsigned b=arg,remaining=left-5u;
    while (a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-4u &&
           b>=GUEST_NULL_LIMIT && b<=GUEST_SIZE-4u) {
        const unsigned x=rd32(a),y=rd32(b);
        const unsigned zeros=(x-0x01010101u)&~x&0x80808080u;
        if (x!=y) {
            // Equal bytes before the first difference each cost two
            // blocks. A shared NUL there ends strcmp before the mismatch.
            const unsigned k=__builtin_ctz(x^y)/8u;
            if (remaining<2u*k || (zeros & ((1u<<(8u*k))-1u))) return false;
            const bool less=((x>>(8u*k))&255u)<((y>>(8u*k))&255u);
            c->r[0]=less?0xffffffffu:1u;
            c->r[1]=arg;
            c->r[2]=a;
            c->r[4]=sp+12u;
            // TEST preserves AF from ADD (-2 or 0) + 1, always zero.
            c->eflags_sf=c->eflags_pf=less;
            c->eflags_cf=c->eflags_of=c->eflags_zf=c->eflags_af=0;
            c->eip=tail;
            left=remaining-2u*k;
            return true;
        }
        if (zeros || remaining<8u) return false;
        remaining-=8u;
        a+=4u;
        b+=4u;
    }
    return false;
}
"""


def transform(driver, control=False):
    require(driver.count(ZONE) == 1 and 'type_scan' not in driver and
            driver.count('return stack_zone_00961600(c,va,left,prev);') == 1,
            'unexpected type scan driver')
    start = driver.index(ZONE)
    end = driver.index('\n}\n', start)
    body = driver[start:end]
    for head, call, ret, tail in LOOPS:
        for pc in (head, call, ret, tail):
            marker = f'    L_{pc:08x}:\n        hot_{pc:08x}(c);'
            require(body.count(marker) == 1, 'unexpected type scan block')
        anchor = f'        hot_{call:08x}(c);\n        prev={call:#x}u;'
        require(body.count(anchor) == 1 and body.count(f'goto L_{head:08x};') == 1,
                'unexpected type scan edge')
        test = f'type_scan<{ret:#x}u,{tail:#x}u>(c,left)'
        # A trap in the original tail must expose the TEST/POP/POP as previous.
        jump = f'prev={ret:#x}u; goto L_{tail:08x};'
        probe = f'        if ({test}) {{ {jump} }}'
        if control:
            probe = f'''        if (!type_scan_disabled) {{
            if ({test}) {{ ++type_scan_hits; {jump} }}
            ++type_scan_misses;
        }}'''
        body = body.replace(anchor, anchor + '\n' + probe)
    return driver[:start] + (CONTROL if control else '') + FAST + body + driver[end:]


def rewrite(source, paired, *, control=False):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    driver = source / 'driver.cpp'
    require(m['files']['driver.cpp'] == sha(driver) == DRIVER and
            m['files']['regions.cpp'] == sha(source / 'regions.cpp') == REGIONS and
            m['files']['include/x86.h'] == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed type scan or guest ABI')
    driver.write_text(transform(driver.read_text(), control))
    m['files'][driver.name] = sha(driver)
    if control:
        m['exports'].extend(['type_scan_select', 'type_scan_count'])
    m['generator']['tools/perf/type_scan.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, partial(rewrite, control=args.control), late_prefix=True)))
