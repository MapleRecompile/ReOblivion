"""Fuse a bounded successful 0x41cd8e list scan inside the existing lock."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.bitmap_wrappers import DRIVER, REGIONS
from tools.perf.lookup_clear import CALL, ROUTER
from tools.perf.stack_trial import build_trial


FAST = """
// Entry 8e is already charged. The original zone resumes at cc, after
// the store, so it observes even a next pointer changed by that store.
static inline bool lookup_match(X86* c,uint32_t& left,uint32_t& prev) {
    const unsigned obj=c->r[3],sp=c->r[4],tls=c->r[6];
    if (left<5u || c->r[5] || c->eflags_df || g_mem!=arena ||
        (g_watch_len|g_dirty_count|recomp_frame_watch|reob_fault) ||
        obj<GUEST_NULL_LIMIT || obj>GUEST_SIZE-8u ||
        sp<GUEST_NULL_LIMIT || sp>GUEST_SIZE-21u ||
        tls<GUEST_NULL_LIMIT || tls>GUEST_SIZE-(16u+256u*4u)) return false;
    unsigned node=rd32(obj+4u);
    const unsigned key=rd8(sp+20u);
    // Charge 95,99,a2,bf,cc plus 95,99,cc per miss. Keep all changes
    // local until the match and the optional aa block both fit.
    unsigned cost=5u;
    for (;;) {
        if (node<GUEST_NULL_LIMIT || node>GUEST_SIZE-12u) return false;
        if (rd8(node+4u)==key) break;
        cost+=3u;
        if (cost>left || cost>=5u+3u*32u) return false;
        node=rd32(node+8u);
    }
    const unsigned owner=rd32(tls+12u);
    if (owner!=obj) {
        if (++cost>left) return false;
        __builtin_memset(arena+tls+16u,0,372u);
        memcpy(arena+tls+12u,&obj,4);
        c->r[0]=0;
        c->r[7]=tls+388u;
    } else {
        c->r[0]=(c->r[0]&0xffffff00u)|key;
    }
    // The owner's write or the clear can alias the byte tag. Validate
    // the entire byte-indexed range above and reload, as bf does.
    const unsigned tag=rd8(node+4u);
    memcpy(arena+tls+16u+tag*4u,&node,4);
    c->r[1]=tag;
    c->r[2]=c->r[5]=node;
    // XOR EAX,EAX retains AF from CMP. An equal owner yields AF=0.
    c->eflags_af=((obj^owner^(obj-owner))>>4)&1u;
    c->eflags_cf=c->eflags_of=c->eflags_sf=0;
    c->eflags_pf=c->eflags_zf=1;
    left-=cost;
    prev=0x41cdbfu;
    c->eip=0x41cdccu;
    return true;
}
"""


def transform(driver):
    require(driver.count(ROUTER) == 1 and 'lookup_match' not in driver, 'unexpected lookup driver')
    start = driver.index(ROUTER)
    end = driver.index('\n}\n', start)
    body = driver[start:end]
    require(body.count(CALL) == 1, 'unexpected lookup route')
    probe = """if (va==0x41cd8eu && lookup_match(c,left,prev)) va=0x41cdccu;
        """
    return driver[:start] + FAST + body.replace(CALL, probe + CALL) + driver[end:]


def rewrite(source, paired):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    driver = source / 'driver.cpp'
    require(m['files']['driver.cpp'] == sha(driver) == DRIVER and
            m['files']['regions.cpp'] == REGIONS and
            m['files']['include/x86.h'] == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed lookup or guest ABI')
    driver.write_text(transform(driver.read_text()))
    m['files'][driver.name] = sha(driver)
    m['generator']['tools/perf/lookup_match.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    print(json.dumps(build_trial(parser.parse_args().output, True, rewrite, late_prefix=True)))
