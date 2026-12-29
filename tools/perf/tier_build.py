"""Build a switchable second dispatch tier after the lookup player's primary regions."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import region_router, region_source, sha, snapshot
from tools.perf.ordinary_tier import screen
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_lookup import rewrite as lookup
from tools.perf.walk_cpu import graph
from tools.perf.zone_split import SAMPLE, DIGEST

CONTROL='''
// Keep all new state in the late object. Off means original dispatch.
static unsigned tier_counts[3];
static bool tier_enabled;
extern "C" void tier_select(unsigned on) { tier_enabled=on!=0; }
extern "C" unsigned tier_count(unsigned i) { return i<3 ? tier_counts[i] : 0; }
bool tier_execute(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {
    if (!tier_enabled) return false;
    const uint32_t before=left;
    if (!tier_region(c,va,left,prev)) { ++tier_counts[2]; return false; }
    ++tier_counts[0];
    tier_counts[1]+=1u+before-left;
    return true;
}
'''


def insert(driver):
    site='|| dispatch(&cpu, target)'
    entry='uint32_t run(uint32_t budget) {'
    require(driver.count(entry)==driver.count('extern "C" {')==1 and
            'tier_execute' not in driver and 'run_prefix' not in driver,'unexpected driver')
    start=driver.index(entry)
    end=driver.index('\n}',start)
    body=driver[start:end]
    require(body.count(site)==body.count('calls_region(&cpu,target,budget,previous)')==1 and
            body.index('calls_region(')<body.index(site),'unexpected lookup dispatch')
    call='|| tier_execute(&cpu,target,budget,previous) '
    decl='bool tier_execute(X86*,uint32_t,uint32_t&,uint32_t&);\n'
    return driver[:start].replace('extern "C" {',decl+'extern "C" {')+body.replace(site,call+site)+driver[end:]


def generate(source,pcs,rows):
    mapping={f'0x{pc-0x400000:08X}':rows[pc] for pc in pcs}
    zones=region_source(source,mapping,pcs,indexed=True,front=True)
    # Inline copies can reorder flag updates across a trapping load. Use
    # the original compiled functions, retaining only the zone control flow.
    marker='__attribute__((noinline)) bool zone_'
    require(zones.count(marker)==len({pc>>9 for pc in pcs}),'unexpected secondary zones')
    body=zones[zones.index(marker):]
    require(body.count('hot_')==len(pcs),'unexpected secondary calls')
    decl=''.join(f'void fn_{pc:08x}(X86*);\n' for pc in pcs)
    zones='#include "layout.h"\n#include "x86.h"\nextern unsigned reob_fault;\n'+decl+body.replace('hot_','fn_')
    # A fused successor may trap before the usual post-block assignment.
    # Publish its PC before jumping, as run() does on every cold entry.
    edge=r'--left; goto L_([0-9a-f]{8});'
    require(zones.count('goto L_')==len(re.findall(edge,zones)),'unknown successor layout')
    zones=re.sub(edge,r'--left; static_cast<volatile uint32_t&>(prev)=0x\1u; goto L_\1;',zones)
    # A switch avoids adding a nonzero index array before the guest arena.
    route=region_router(pcs,indexed=False,front=True).replace('bool region(','bool tier_region(')
    return (zones+route).replace('zone_','tier_zone_')+CONTROL


def rewrite(source,paired,minimum,result):
    require(paired,'need late object')
    lookup(source,False)
    m=snapshot(source)
    profile=json.loads(SAMPLE.read_bytes())
    require(sha(SAMPLE)==DIGEST and profile['sourceMap']==m['files']['source-map.json']
            and 'prefix.cpp' not in m['sources'],'unexpected translation')
    hot={int(x,16) for x in m['sceneRegions']}
    record=profile['ordinary']
    rows=graph(source,{pc for pc,_,_ in record['counts']})
    stats=screen(record,hot,rows,minimum)
    pcs=tuple(pc for pc,a,_ in record['counts'] if a>=minimum and pc not in hot)
    require(len(hot)==9042 and len(pcs)==stats['blocks'] and not hot.intersection(pcs),
            'unexpected primary tier')
    files={'driver.cpp':insert((source/'driver.cpp').read_text()),'prefix.cpp':generate(source,pcs,rows)}
    for name,body in files.items():
        (source/name).write_text(body)
        m['files'][name]=sha(source/name)
    m['sources'].append('prefix.cpp')
    m['exports'].extend(['tier_select','tier_count'])
    for tool in (Path(__file__),Path(__file__).with_name('ordinary_tier.py')):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    result.update(pcs=pcs,selection=stats,sourceMap=profile['sourceMap'],sample=DIGEST)
    print(stats,flush=True)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--minimum',type=int,default=4)
    args=cli.parse_args()
    result={}
    wasm=build_trial(args.output,True,lambda src,pair:rewrite(src,pair,args.minimum,result),late_prefix=True)
    result.update(wasm=wasm['sha256'])
    with (args.output/'tier.json').open('x') as f:
        f.write(json.dumps(result,separators=(',',':'))+'\n')
    print(wasm)
