"""Test the primary zone index before classifying stops in the reference engine."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine
from tools.perf.stack_trial import build_trial

DRIVER='ec452d9f2a9648b61bdc011cec6e3e49f3dbd56ae262ee758403ff7fe57f205d'
KERNEL='uint32_t run(uint32_t budget) {'
CONTROL="""
extern "C" {
unsigned route_enabled;
unsigned route_runs[2];
void route_select(unsigned on) { route_enabled=on!=0; }
unsigned route_count() { return route_runs[1]; }
}
"""
FAST="""    static_assert(image_base<=0x401000u && image_base+image_size>=0x974e00u);
    static_assert(return_sentinel<0x401000u && stub_base>=0x974e00u);
    if (reob_fault) return reob_fault;
    while (budget--) {
        const uint32_t target = cpu.eip;
        // Same unsigned subtraction as the inlined region index. A
        // successful range test excludes every sentinel and host slot.
        if ((target>>9)-8200u<11167u) {
            previous = target;
            if (calls_region(&cpu,target,budget,previous)) {
                if (reob_fault) return reason = Stop(reob_fault);
                continue;
            }
        } else {
            if (target == return_sentinel) return reason = Returned;
            if (((target >= stub_base && target < stub_end) ||
                 (target >= dynamic_base() && target < dynamic_base()+65536u)) && !(target & 15))
                return reason = NeedsHost;
            if (target < image_base || target - image_base >= image_size)
                return reason = InvalidPC;
            previous = target;
        }
        if (!dispatch(&cpu, target)) return reason = UnmappedPC;
        if (reob_fault) return reason = Stop(reob_fault);
    }
    return reason = Budget;
"""


def transform(driver,control):
    for marker in (KERNEL,'uint32_t dynamic_base() { return 0xce0000u; }',
                   'case 1u: return zone_00401000(c,va,left,prev);',
                   'case 1439u: return zone_00974c00(c,va,left,prev);',
                   'unsigned i=(va>>9)-8200u;'):
        require(marker in driver,'unexpected driver marker '+marker)
    start=driver.index(KERNEL)
    end=driver.index('\n}\n}',start)
    before=driver[:start]
    fallback=driver[start+len(KERNEL):end]
    require(driver.count(KERNEL)==1 and 'route_enabled' not in driver and
            fallback.count('calls_region(&cpu,target,budget,previous)')==1,'unknown primary route')
    setup=''
    if control:
        before+='extern unsigned route_enabled,route_runs[2];\n'
        setup=('    const bool selected = route_enabled!=0;\n'
               '    ++route_runs[selected];\n    if (!selected) {'+fallback+'\n    }\n')
    return before+KERNEL+'\n'+setup+FAST.rstrip()+driver[end:]


def rewrite(source,paired,*,control=True):
    require(paired,'expected late reference prefix')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==DRIVER and m['sources'][-1]=='prefix.cpp','unexpected reference')
    path=source/'driver.cpp'
    path.write_text(transform(path.read_text(),control))
    m['files'][path.name]=sha(path)
    if control:
        path=source/'prefix.cpp'
        path.write_text(path.read_text()+CONTROL)
        m['files'][path.name]=sha(path)
        m['exports'].extend(['route_select','route_count'])
    m['generator']['tools/perf/'+Path(__file__).name]=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--fixed',action='store_true',help='omit counters and the original branch')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,control=not args.fixed),late_prefix=True)))
