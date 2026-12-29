"""Keep the ordinary scan index and catch measured cold paths only after a miss."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import ROOT, require
from tools.build_client import region_source, sha, snapshot
from tools.perf import reference_engine, route_engine, zone_stack_spike as training
from tools.perf.stack_trial import build_trial
from tools.perf.walk_cpu import graph
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_spike import plan


COLD='da2c52a25e886a82548443ac05416b2426a41f530e0ee150819786298b3afed9'
COLD_PREFIX='a846585b0a93c85fb883773f7c62b1f5fbec85b29469174403ff2da1139fea96'
COLD_DRIVER='42fa4aa3adb51b9e5a507a7b02b52cf6ed58cca06baef4ae6ad4c227733cb3d8'
DECL='bool cold_spike(X86*,uint32_t,uint32_t&,uint32_t&);\n'
CALL='calls_region(&cpu,target,budget,previous)) || dispatch(&cpu, target)'
EDGE=re.compile(r'--left; goto L_([0-9a-f]{8});')


def dispatch(driver):
    start=driver.index(route_engine.KERNEL)
    end=driver.index('\n}\n}',start)
    kernel=driver[start:end]
    require(kernel.count(CALL)==1 and 'cold_spike' not in driver,'unexpected cold dispatch')
    kernel=kernel.replace(CALL,CALL.replace(' || dispatch(',
                          ' || cold_spike(&cpu,target,budget,previous) || dispatch('))
    # Declare at file scope, outside the export block.
    pos=driver.rindex('extern "C" {',0,start)
    return driver[:pos]+DECL+driver[pos:start]+kernel+driver[end:]


def extension(code,added):
    require(tuple(sorted(set(added)))==added and added,'expected sorted cold addresses')
    buckets=sorted({pc&~511 for pc in added})
    require(code.count(ZONE)==len(buckets) and code.count(HEADER)==len(added)
            and all(code.count(ZONE+f'{z:08x}(')==1 for z in buckets)
            and all(code.count(f'    L_{pc:08x}:\n')==1 for pc in added),
            'unexpected cold zone set')
    # A direct link bypasses the original next iteration's pre-dispatch
    # write to previous. Publish the charged PC before the callee can trap.
    def charge(m):
        pc=int(m[1],16)
        require(pc in added,'target outside cold set')
        return f'--left; prev={pc:#x}u; goto L_{pc:08x};'
    code,links=EDGE.subn(charge,code)
    require(code.count('goto L_')==links,'unrecognized cold edge')
    code=code.replace(ZONE,'static '+ZONE.replace('zone_','spike_zone_'))
    # No indexed C++ array here. A new data segment could shift the arena.
    cases=''.join(f'    case {z>>9}u: return spike_zone_{z:08x}(c,va,left,prev);\n' for z in buckets)
    return code+'''
bool cold_spike(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {
    if (g_watch_len|g_dirty_count|recomp_frame_watch) return false;
    switch (va>>9) {
'''+cases+'''    default: return false;
    }
}
'''


def rewrite(source,paired):
    require(paired and sha(training.HISTOGRAM)==training.DIGEST,'unexpected spike selection')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    data=json.loads(training.HISTOGRAM.read_bytes())
    hot,added,stats=plan(ROOT/'generated/post',data,pins['pair-store-single'],8)
    require((len(added),stats['newZones'],stats['expandedZones'])==(559,47,30)
            and not set(added).intersection(hot),'unexpected cold set')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==route_engine.DRIVER and m['sources'][-1]=='prefix.cpp'
            and tuple(int(x,16) for x in m['sceneRegions'])==hot,
            'expected original scan and heat map')
    rows=graph(source,set(added))
    mapping={f'0x{pc-0x400000:08X}':row for pc,row in rows.items()}
    added=tuple(sorted(added))
    code=region_source(source,mapping,added,indexed=True,front=True)
    extra=extension(code,added)
    path=source/'driver.cpp'
    path.write_text(dispatch(path.read_text()))
    m['files'][path.name]=sha(path)
    tail=source/'prefix.cpp'
    tail.write_text(tail.read_text()+extra)
    m['files'][tail.name]=sha(tail)
    for name in ('cold_spike.py','zone_spike.py','zone_stack_spike.py','spike_blocks.py','walk_cpu.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    m['generator'][str(training.HISTOGRAM.relative_to(ROOT))]=training.DIGEST
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    print(json.dumps(dict(stats,directLinks=code.count('goto L_'))))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output',required=True,type=Path)
    print(json.dumps(build_trial(parser.parse_args().output,True,rewrite,late_prefix=True)))
