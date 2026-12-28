"""Guarded bitmap and list prefixes for the 1,439-zone store dispatcher."""
import argparse
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, sha, snapshot
from tools.perf.play_dispatch import prepare
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_dot_single import specialize_visits, measured, verify_visits
from tools.perf.zone_pair_store_single import combine


def specialize(code):
    header,body=code.split(HEADER,1)
    hot,*zones=body.split(ZONE)
    group=[z for z in zones if z.startswith('0041cc00(')]
    require(len(group)==1,'missing bitmap zone')
    zone=ZONE.replace('zone_','bitmap_zone_')+group[0]
    entries=[HEADER+item for item in hot.split(HEADER) if int(item[:8],16)&~511==0x41cc00]
    head='        hot_0041cd10(c);'
    walk='        hot_0041cd95(c);'
    require(zone.count(head)==zone.count(walk)==zone.count('    L_0041cd48:')==1,
            'invalid bitmap entries')
    zone=zone.replace(head,'''        if (bitmap_head(c,left,prev)) {
            if (prev==0x41cd41u) return true;
            --left;
            goto L_0041cd48;
        }
'''+head).replace(walk,'        bitmap_walk(c,left);\n'+walk)
    return header,Path(__file__).with_suffix('.inc').read_text()+''.join(entries)+zone


def route(driver,paired):
    start=driver.index('static __attribute__((always_inline)) bool trial_region(')
    end=driver.index('extern "C" {',start)
    proto='bool bitmap_zone_0041cc00(X86*,uint32_t,uint32_t&,uint32_t&);\n'
    router=driver[start:end]
    require(router.count('return zone_0041cc00(')==1 and 'run_prefix' not in driver,'wrong bitmap router')
    idx=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',idx)+3
    run=driver[idx:stop]
    require(run.count('trial_region(')==1,'wrong bitmap kernel')
    selected=router.replace('return zone_0041cc00(','return bitmap_zone_0041cc00(')
    if not paired:
        return driver[:start]+proto+selected+driver[end:]
    alt=selected.replace('trial_region(','bitmap_region(')
    alternate=run.replace('uint32_t run(','uint32_t run_prefix(').replace('trial_region(','bitmap_region(')
    return driver[:end]+proto+alt+driver[end:stop]+alternate+driver[stop:]


def rewrite(source,paired):
    m=snapshot(source)
    require(m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'expected measured 1439-zone code')
    driver=source/'driver.cpp'
    header,extra=specialize((source/'regions.cpp').read_text())
    code=route(driver.read_text(),paired)
    require(code.count(header)==1,'missing shared helpers')
    if paired:
        (source/'prefix.cpp').write_text(header+extra)
        m['sources'].append('prefix.cpp')
        m['files']['prefix.cpp']=sha(source/'prefix.cpp')
        m['exports'].append('run_prefix')
    else:
        code+='\n'+extra
    driver.write_text(code)
    m['files']['driver.cpp']=sha(driver)
    for path in (Path(__file__),Path(__file__).with_suffix('.inc')):
        m['generator']['tools/perf/'+path.name]=sha(path)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def generate(output,paired):
    base=ROOT/'build/fps-pair-store-single/candidate'
    cache=ROOT/'build/obj-cache'
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(base,pins['pair-store-single'])
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve()) for p in
                (base,cache,ROOT/'generated',ROOT/'build/post')),'provide fresh output')
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.bitmap-') as tmp:
        src,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',src,'visits')
        specialize_visits(src,json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
        combine(src)
        rewrite(src,paired)
        result=build(src,target,1,cache)
        objects=[o for o in result['objects'] if o['source']!='prefix.cpp']
        require(len(objects)+int(paired)==len(result['objects']),'unexpected prefix object')
        verify_visits(original,dict(objects=objects))
        target.rename(output)
        return result['wasm']['sha256']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--paired',action='store_true')
    args=cli.parse_args()
    print(generate(args.output,args.paired))
