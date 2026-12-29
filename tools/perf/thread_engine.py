"""Append a guarded CALL/GetCurrentThreadId continuation to the late scan prefix."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine
from tools.perf.stack_trial import build_trial


SITES=(0x6f1a3f,0x6dfb1c,0x43093c,0x444d4b)


def extension():
    # The unmodified driver exposes read-only views to JS. Its previous
    # variable is a mutable uint32_t; only this linked guest code stores it.
    sites=' && '.join(f'pc!=0x{site:x}u' for site in SITES)
    return """
extern "C" const uint32_t *last_address();
extern "C" uint32_t thread_query(uint32_t budget,uint32_t stub,uint32_t thread) {
    if (budget<2 || stub!=0xc002f0u || !thread || reob_fault ||
        g_watch_len || g_dirty_count || recomp_frame_watch || stop_reason()!=2) return 0;
    X86& c=*reinterpret_cast<X86*>(regs());
    const uint32_t pc=c.eip, dst=c.r[4]-4, slot=0x9eb0d0u;
    if ("""+sites+""") return 0;
    if (dst<65536 || dst>GUEST_SIZE-4 || (dst<slot+4 && dst+4>slot) ||
        rd32(slot)!=stub) return 0;
    // The translated indirect CALL pushes pc+6, then run() consumes
    // another iteration to recognize the fixed shim. Its stdcall return
    // pops only that word. Preserve the store and final stop metadata.
    *const_cast<uint32_t*>(last_address())=pc;
    wr32(dst,pc+6);
    c.r[0]=thread;
    c.eip=pc+6;
    return c.eip;
}
"""


def rewrite(source,paired):
    require(paired,'thread query requires a late prefix')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    path=source/'prefix.cpp'
    require(m['sources'][-1]==path.name and 'thread_query' not in m['exports'],
            'unexpected scan prefix')
    code=(source/'regions.cpp').read_text()
    for pc in SITES:
        signature=f'static void hot_{pc:08x}('
        require(code.count(signature)==1,'missing thread query entry')
        body=code.split(signature,1)[1].split('\n}',1)[0]
        require(body.count('rd32(0x9eb0d0u)')==1 and
                f'wr32(c->r[4], 0x{pc+6:x}u);' in body,'unexpected thread query block')
    path.write_text(path.read_text()+extension())
    m['files'][path.name]=sha(path)
    m['exports'].append('thread_query')
    m['generator']['tools/perf/'+Path(__file__).name]=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,rewrite,late_prefix=True)))
