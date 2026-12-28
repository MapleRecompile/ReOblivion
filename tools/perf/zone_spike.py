"""Plan or build a private paired hot-zone expansion from one late-frame histogram."""
import argparse
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import WALK_BODIES, build, region_router, region_source, sha, snapshot
from tools.perf.play_dispatch import prepare, selection
from tools.perf.spike_blocks import analyze
from tools.perf.walk_cpu import graph
from tools.perf.zone_dot import ZONE
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine


def special():
    stores=json.loads((REPORT/'walk-zone-pair-store.json').read_bytes())['sites']
    return {0x716e00:'prefix_',0x749c00:'prefix_',**{int(p,16)&~511:'pair_' for p in stores}}


def choose(peak,hot,known,minimum,protected):
    require(type(minimum) is int and minimum>0,'positive training threshold required')
    analyze(peak,hot,known)
    cold=[(pc,a,b) for pc,a,b in peak['counts'] if pc not in hot]
    added=tuple(pc for pc,a,_ in cold if a>=minimum and pc&~511 not in protected)
    selected=set(added)
    changed={pc&~511 for pc in added}
    old={pc&~511 for pc in hot}
    require(all(0x401000<=pc<0x1000000 for pc in added),'unexpected executable page')
    stats=dict(minimum=minimum,added=len(added),newZones=len(changed-old),expandedZones=len(changed&old),
               blocked=sum(a>=minimum and pc&~511 in protected for pc,a,_ in cold),
               training=sum(a for pc,a,_ in cold if pc in selected),
               held=sum(b for pc,_,b in cold if pc in selected),coldHeld=sum(b for _,_,b in cold))
    return added,stats


def plan(source,report,pin,minimum):
    m=json.loads((source/'manifest.json').read_bytes())
    digest=sha(source/'source-map.json')
    require(report['wasm']==pin and report['sourceMap']==digest==m['files']['source-map.json'],
            'wrong spike module or source map')
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    hot=selection(tuple(int(k,16) for k in m['sceneRegions']),digest,reports)
    require(len(hot)==9042 and len({pc>>9 for pc in hot})==1439,'wrong store selection')
    peak=report['peak']
    known=graph(source,{pc for pc,_,_ in peak['counts']})
    protected=special().keys()|{pc&~511 for pc in WALK_BODIES}
    added,stats=choose(peak,set(hot),known.keys(),minimum,protected)
    return hot,added,stats


def router(pcs,names,trial):
    code=region_router(pcs,indexed=True,front=True,wide=True)
    for base,prefix in sorted(names.items()):
        name=f'zone_{base:08x}'
        require(code.count('return '+name+'(')==1,'missing zone in router')
        code=code.replace(name,prefix+name)
    return code.replace('bool region(','bool '+trial+'(')


def expand(source,hot,added,names):
    changed={pc&~511 for pc in added}
    require(added and not set(hot).intersection(added) and len(added)==len(set(added)) and
            not changed.intersection(names) and not any(pc&~511 in changed for pc in WALK_BODIES),
            'empty, repeated or specialized selection')
    # Each changed bucket is self-contained: keep every old PC in the bucket.
    # region_source will only link statically known targets inside that set.
    pcs=tuple(sorted((*hot,*added)))
    affected=tuple(pc for pc in pcs if pc&~511 in changed)
    rows=graph(source,set(affected))
    mapping={f'0x{pc-0x400000:08X}':row for pc,row in rows.items()}
    prefix=region_source(source,mapping,affected,indexed=True,front=True)
    require(prefix.count(ZONE)==len(changed),'unexpected number of spike zones')
    prefix=prefix.replace(ZONE,ZONE.replace('zone_','spike_zone_'))
    original=router(hot,names,'trial_region')
    active=router(pcs,{**names,**dict.fromkeys(changed,'spike_')},'spike_region')
    return original,active,prefix


def limits(pcs):
    return f'target >= {min(pcs)&~4095:#x}u && target < {(max(pcs)|4095)+1:#x}u'


def paired(driver,hot,added,original,active):
    require(driver.count(original)==1 and 'run_prefix' not in driver and
            'bool spike_region(' not in driver,'unexpected store router')
    start=driver.index('uint32_t run(uint32_t budget) {')
    end=driver.index('\n}\n}',start)+3
    run=driver[start:end]
    require(run.count(limits(hot))==run.count('trial_region(&cpu,target,budget,previous)')==1,
            'unexpected kernel or page span')
    trial=run.replace('uint32_t run(','uint32_t run_prefix(').replace('trial_region(','spike_region(')
    trial=trial.replace(limits(hot),limits((*hot,*added)))
    return (driver[:end]+trial+driver[end:]).replace(original,original+active)


def rewrite(source,hot,added,digest):
    m=snapshot(source)
    require(tuple(int(k,16) for k in m['sceneRegions'])==hot and m['files']['source-map.json']==digest,
            'changed store snapshot')
    before,after,prefix=expand(source,hot,added,special())
    driver=source/'driver.cpp'
    driver.write_text(paired(driver.read_text(),hot,added,before,after))
    (source/'prefix.cpp').write_text(prefix)
    m['exports'].append('run_prefix')
    m['sources'].append('prefix.cpp')
    for name in ('driver.cpp','prefix.cpp'):
        m['files'][name]=sha(source/name)
    for name in ('zone_spike.py','spike_blocks.py','walk_cpu.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def generate(path,minimum,output=None):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    report=json.loads(path.read_bytes())
    hot,added,stats=plan(ROOT/'generated/post',report,pins['pair-store-single'],minimum)
    if output is None:
        return stats
    require(added,'no eligible cold PCs')
    cache=ROOT/'build/obj-cache'
    base=ROOT/'build/fps-pair-store-single/candidate'
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in
                (base,cache,ROOT/'generated',ROOT/'build/post')),'provide fresh output')
    original=measured(base,pins['pair-store-single'])
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.spike-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        rewrite(src,hot,added,report['sourceMap'])
        result=build(src,target,1,cache)
        objects=[o for o in result['objects'] if o['source']!='prefix.cpp']
        require(len(objects)+1==len(result['objects']),'unexpected prefix object')
        verify_visits(original,dict(objects=objects))
        target.rename(output)
        return dict(stats,wasm=result['wasm']['sha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report',type=Path)
    cli.add_argument('--minimum',type=int,default=8)
    cli.add_argument('--output',type=Path,help='build into this fresh directory (default: plan only)')
    args=cli.parse_args()
    print(json.dumps(generate(args.report,args.minimum,args.output)))
