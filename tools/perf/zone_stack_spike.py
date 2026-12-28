"""Add the frozen late-frame selection to the verified stack dispatcher."""
import argparse
import hashlib
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, sha, snapshot
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine
from tools.perf.zone_spike import expand, limits, plan, special
from tools.perf.zone_stack_single import rewrite as stack

HISTOGRAM=REPORT/'spike-blocks-d9d2d7b2943e-128.json'
DIGEST='640033a76c768d1c32b4788b3e58aa70be1c8e731c4cc807495536bca796707e'
SPIKE=ZONE.replace('zone_','spike_zone_')


def helpers(driver,prefix,overlap,paired):
    # An enlarged zone gets new edges, but its old guarded instruction bodies
    # must stay identical. Reuse their definitions in the single-unit build.
    head,rest=prefix.split(HEADER,1)
    bodies,zones=rest.split(SPIKE,1)
    existing={}
    for part in driver.split(HEADER)[1:]:
        pc=int(part[:8],16)
        require(pc not in existing,'duplicate driver helper')
        existing[pc]=part[:part.index('\n}\n')+3]
    require(head and driver.count(head)==1,'unexpected spike header')
    seen=set()
    out=[head] if paired else []
    for part in bodies.split(HEADER):
        pc=int(part[:8],16)
        require(pc not in seen and (pc in existing)==(pc in overlap),'unexpected helper overlap')
        seen.add(pc)
        if pc not in overlap:
            out.append(HEADER+part)
        elif paired:
            out.append(HEADER+existing[pc])
    require(overlap<=seen,'missing stacked helper')
    return ''.join(out)+SPIKE+zones


def merge(driver,hot,added,before,after,prefix,paired):
    decl='static __attribute__((always_inline)) bool '
    old=before[before.index(decl+'trial_region('):].replace('trial_region(','stack_region(')
    bases={int(h,16) for h in re.findall(r'return stack_zone_([0-9a-f]{8})\(',driver)}
    def stacked(m):
        return 'return stack_'+m[1] if int(m[2],16) in bases else m[0]
    pattern=r'return (zone_([0-9a-f]{8})\()'
    old=re.sub(pattern,stacked,old)
    active=re.sub(pattern,stacked,after)
    changed={pc&~511 for pc in added}
    stacked_changes=bases&changed
    overlap={pc for pc in hot if pc&~511 in stacked_changes}
    require(driver.count(old+'extern "C" {')==1 and 'run_prefix' not in driver and
            'bool spike_region(' not in driver and old.count('return stack_zone_')==len(bases) and
            active.count('return stack_zone_')==len(bases-changed) and
            active.count('return spike_zone_')==prefix.count(SPIKE)==len(changed),
            'unexpected stack or spike router')
    extra=helpers(driver,prefix,overlap,paired)
    start=driver.index('uint32_t run(uint32_t budget) {')
    end=driver.index('\n}\n}',start)+3
    original=driver[start:end]
    require(original.count('stack_region(&cpu,target,budget,previous)')==original.count(limits(hot))==1,
            'unexpected stack kernel')
    trial=original.replace('stack_region(','spike_region(').replace(limits(hot),limits((*hot,*added)))
    if paired:
        trial=original+trial.replace('uint32_t run(','uint32_t run_prefix(')
        active=old+active
    code=driver[:start].replace(old,active)+trial+driver[end:]
    return (code,extra,len(overlap)) if paired else (code+'\n'+extra,None,len(overlap))


def rewrite(source,hot,added,digest,paired):
    m=snapshot(source)
    require(tuple(int(k,16) for k in m['sceneRegions'])==hot and m['files']['source-map.json']==digest,
            'changed stack snapshot')
    driver=source/'driver.cpp'
    code,extra,count=merge(driver.read_text(),hot,added,*expand(source,hot,added,special()),paired)
    driver.write_text(code)
    m['files']['driver.cpp']=sha(driver)
    if paired:
        (source/'prefix.cpp').write_text(extra)
        m['exports'].append('run_prefix')
        m['sources'].append('prefix.cpp')
        m['files']['prefix.cpp']=sha(source/'prefix.cpp')
    for name in ('zone_stack_spike.py','zone_spike.py','spike_blocks.py','walk_cpu.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    m['generator'][str(HISTOGRAM.relative_to(ROOT))]=DIGEST
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    return count


def generate(output,paired):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    data=HISTOGRAM.read_bytes()
    require(hashlib.sha256(data).hexdigest()==DIGEST,'unexpected training histogram')
    report=json.loads(data)
    hot,added,stats=plan(ROOT/'generated/post',report,pins['pair-store-single'],8)
    require((len(added),stats['newZones'],stats['expandedZones'])==(559,47,30),'changed spike selection')
    cache=ROOT/'build/obj-cache'
    base=ROOT/'build/fps-stack-single/candidate'
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in
                (base,cache,ROOT/'generated',ROOT/'build/post')),'provide fresh output')
    original=measured(base,pins['stack-single'])
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.stack-spike-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        counts=stack(src,'both')
        require(counts['entries']==1642 and counts['zones']==778,'changed stack selection')
        overlap=rewrite(src,hot,added,report['sourceMap'],paired)
        require(overlap==157,'changed stack overlap')
        result=build(src,target,1,cache)
        objects=[o for o in result['objects'] if o['source']!='prefix.cpp']
        require(len(objects)+int(paired)==len(result['objects']),'unexpected prefix object')
        verify_visits(original,dict(objects=objects))
        target.rename(output)
        return dict(stats,stackOverlap=overlap,wasm=result['wasm']['sha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--paired',action='store_true')
    args=cli.parse_args()
    print(json.dumps(generate(args.output,args.paired)))
