"""Fuse only the two guest blocks after the thread query in the actor flag getter."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import bitmap_wrappers, cold_spike
from tools.perf.stack_trial import build_trial


CONTROL = """
static unsigned __attribute__((address_space(1))) thread_tail_disabled,thread_tail_hits,
        thread_tail_misses,thread_tail_equal;
extern "C" void thread_tail_select(unsigned on) { thread_tail_disabled=!on; }
extern "C" unsigned thread_tail_count(unsigned i) {
    return i==0?thread_tail_hits:i==1?thread_tail_misses:i==2?thread_tail_equal:0;
}
extern "C" const uint32_t* thread_tail_watch() { return &g_watch_base; }
"""
FAST = """
// The dispatcher charged the CMP block. Leave the actual thread query,
// including its import accounting and scheduling point, entirely intact.
static inline bool thread_tail(X86* c,uint32_t& left,uint32_t& prev) {
    const unsigned sp=c->r[4],obj=c->r[6],tid=c->r[0],expected=c->r[7];
    const bool same=tid==expected;
    if (!left || (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        g_mem!=arena || sp<GUEST_NULL_LIMIT || sp>GUEST_SIZE-12u ||
        obj<GUEST_NULL_LIMIT || obj>GUEST_SIZE-(same?25u:28u)) return false;
    const unsigned target=rd32(sp+8u);
    if (target==GUEST_RETURN_SENTINEL) return false;
    const uint64_t saved=rd64(sp);
    // MOV AL preserves the upper bytes on the equal path. The other
    // branch shifts the whole register, then masks only the low byte.
    const unsigned value=same ? ((tid&0xffffff00u)|rd8(obj+24u)) : rd32(obj+24u)>>18;
    const unsigned bit=value&1u;
    c->r[0]=(value&0xffffff00u)|bit;
    c->r[4]=sp+12u;
    c->r[6]=uint32_t(saved>>32);
    c->r[7]=uint32_t(saved);
    // The translated SHR and AND preserve AF from CMP.
    c->eflags_af=((tid^expected^(tid-expected))>>4)&1u;
    c->eflags_zf=c->eflags_pf=bit^1u;
    c->eflags_cf=c->eflags_of=c->eflags_sf=0;
    c->eip=target;
    prev=same?0x4529b6u:0x4529beu;
    --left;
    return true;
}
"""


def transform(driver, control):
    zone = '__attribute__((noinline)) bool stack_zone_00452800('
    site = '    L_004529b2:\n        hot_004529b2(c);'
    require(driver.count(zone) == driver.count(site) == 1 and
            'thread_tail' not in driver, 'unexpected actor getter zone')
    start = driver.index(zone)
    body = driver[start:driver.index('\n}', start)]
    require(site in body and 'L_004529b6:' in body and
            driver.count('return stack_zone_00452800(c,va,left,prev);') == 1, 'unexpected getter dispatch')
    probe = '        if (thread_tail(c,left,prev)) return true;'
    if control:
        probe = """        if (!thread_tail_disabled) {
            if (thread_tail(c,left,prev)) {
                ++thread_tail_hits;
                thread_tail_equal+=prev==0x4529b6u;
                return true;
            }
            ++thread_tail_misses;
        }"""
    return driver.replace(zone, (CONTROL if control else '') + FAST + zone).replace(
        site, site.replace(':\n', ':\n'+probe+'\n'))


def rewrite(source, paired, *, control=False):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    path = source/'driver.cpp'
    for name, expected in (
        ('driver.cpp', bitmap_wrappers.DRIVER), ('regions.cpp', bitmap_wrappers.REGIONS),
        ('src/blocks_00050000.cpp', '3ea10952044d13a1d330b60271f4961df23b34196465f0cc08a8161dbc6a7fae'),
        ('include/x86.h', 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d')):
        require(m['files'][name] == sha(source/name) == expected, 'changed guest source '+name)
    path.write_text(transform(path.read_text(), control))
    if control:
        m['exports'].extend(['thread_tail_select', 'thread_tail_count', 'thread_tail_watch'])
    m['files'][path.name] = sha(path)
    m['generator']['tools/perf/thread_tail.py'] = sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, partial(rewrite, control=args.control), late_prefix=True)))
