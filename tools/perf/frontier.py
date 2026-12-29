"""Collapse a read-only prefix of the ordered candidate walk on cold dispatch."""
import argparse
from functools import partial
from hashlib import sha256
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import cold_spike
from tools.perf.stack_trial import build_trial

FRONTIER='29c0e6d9f4cb6f3e1a144d66232b20e49ba8cfd3deb527aa99c298c951434ce0'
FRONTIER_PREFIX='10fe775c7a92d4feda518e149ed401faca5ad621f04ee86bed3a8511b6019f5b'
LEAN_FRONTIER='9a1080ba89291029b44af786060bad7e34773cc67494521bb338d4826207335a'
COLD_CODE='287b2e09b2449be0d4a255195c9aeb1f049ea7c575014e3e7661609ff8855485'
ZONE='static __attribute__((noinline)) bool spike_zone_0066aa00('
LABEL='    L_0066aba8:\n'
OBSERVE='''static uint32_t frontier_groups,frontier_nodes;
extern "C" uint32_t frontier_count(uint32_t nodes) {
    return nodes ? frontier_nodes : frontier_groups;
}
'''
FAST='''extern "C" uint8_t *guest();
static inline bool frontier_span(uint32_t addr,uint32_t width) {
    return addr>=GUEST_NULL_LIMIT && addr<=GUEST_SIZE-width;
}
static inline void frontier_prefix(X86 *c,uint32_t& left) {
    // The current block has already been charged. Every accepted iteration
    // needs four more blocks, plus five for each complete predecessor.
    if (left<9 || reob_fault || g_mem!=guest() ||
        (g_watch_len|g_dirty_count|recomp_frame_watch) || !frontier_span(c->r[4],16)) return;
    const float limit=rdf32(c->r[4]+12);
    const uint32_t base=rd32(0xae500cu), count=rd16(0xae5010u);
    uint32_t node=c->r[7],last=node,remaining=left,available=left;
    // A walk can be cyclic. Never scan beyond the caller's actual budget.
    while (frontier_span(node,12)) {
        uint32_t item=rd32(node+8);
        if (!frontier_span(item,2)) break;
        uint32_t i=rd16(item);
        if (i>=count || !frontier_span(base,16*i+4)) break;
        // Strictly ordered comparisons only. Replay NaNs via original FCOM
        // so a sticky invalid-operation bit is never lost.
        if (!(rdf32(base+16*i)<limit)) break;
        last=node;
        remaining=available;
        if (available<9) break;
        available-=5;
        node=rd32(node);
    }
    // Replay the last validated node even on an invalid successor. Its
    // original five blocks overwrite EAX, ESI, EDI, flags and the x87 slot
    // touched by FLD/FCOMP, including tags, exact bits and status.
    if (remaining!=left) {
        c->r[7]=last;
        left=remaining;
    }
}
'''


def specialize(code,observe):
    require(code.count(ZONE)==1 and code.count(LABEL+'        hot_0066aba8(c);')==1 and
            'frontier_prefix' not in code,'missing candidate walk')
    first=code.index(ZONE)
    body=code[first:code.index('\n}\n',first)]
    addresses=(0x66aba8,0x66abaf,0x66abbd,0x66abe0,0x66abed)
    for pc,nxt in zip(addresses,addresses[1:]+addresses[:1]):
        expected=f'''    L_{pc:08x}:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
        if (!left || reob_fault) return true;
        if (c->eip == {nxt:#x}u) {{ --left; prev={nxt:#x}u; goto L_{nxt:08x}; }}
        return true;'''
        require(body.count(expected)==1,'changed frontier edge or step charge')
    extra=FAST
    if observe:
        extra=OBSERVE+extra.replace('        left=remaining;',
            '        ++frontier_groups; frontier_nodes+=(left-remaining)/5;\n        left=remaining;')
    return code.replace(ZONE,extra+ZONE).replace(LABEL,LABEL+'        frontier_prefix(c,left);\n')


def rewrite(source,paired,*,observe=False):
    require(paired,'expected late prefix')
    cold_spike.rewrite(source,True)
    m=snapshot(source)
    path=source/'prefix.cpp'
    raw=path.read_text()
    pos=raw.index('#include "layout.h"\n#include "x86.h"\n#include "intrinsics.h"')
    code=raw[pos:]
    require(sha256(code.encode()).hexdigest()==COLD_CODE and
            m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed walk input or x87 ABI')
    path.write_text(raw[:pos]+specialize(code,observe))
    m['files'][path.name]=sha(path)
    if observe:
        m['exports'].append('frontier_count')
    m['generator']['tools/perf/frontier.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--observe',action='store_true')
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,observe=args.observe),late_prefix=True)))
