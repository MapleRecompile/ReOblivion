"""Route one stack-single zone through optional whole-pass lookup hits."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.zone_arena import START,collect
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import DEF,ROUTE,definitions


def insert(body,pc,end,five,*,control=False,profile=True):
    label=f'    L_{pc:08x}:\n'
    require(body.count(label)==1 and body.count(f'    L_{end:08x}:')==1 and
            f'--left; goto L_{end:08x};' in body,'expected local epilogue')
    # Original caller or zone switch has charged one block at the loop head.
    # On success resume at the original local label, even for its trap behavior.
    enabled=' && !lookup_disabled' if control else ''
    hit=f'                ++lookup_hits[{int(five=="true")}];\n' if profile else ''
    return body.replace(label,label+f'''        if (!c->r[6]{enabled}) {{
            unsigned remaining=left+1;
            if (lookup_batch<{five}>(arena,c,remaining,prev)) {{
{hit}                left=remaining;
                if (!left) return true;
                --left;
                goto L_{end:08x};
            }}
        }}
''')


def transform(driver,regions,pcs,inc):
    start=driver.index(START)
    ext=driver.index('extern "C" {',start)
    begin=driver.index('uint32_t run(uint32_t budget) {',ext)
    end=driver.index('\n}\n}',begin)+3
    kernel=driver[begin:end]
    router=driver[start:ext]
    require(kernel.count('stack_region(&cpu,target,budget,previous)')==1 and
            driver.count('alignas(16) static uint8_t arena[GUEST_SIZE];')==1 and
            driver.count('uint8_t *g_mem = arena;')==1 and
            'run_prefix' not in driver,'expected stack kernel')
    active=collect(regions,driver[end+1:].lstrip(),router,pcs)
    base=0x6d8000
    names={int(h,16):name for name,h in ROUTE.findall(router)}
    marker=f'return {names[base]}('
    require(router.count(marker)==1 and inc.count('lookup_batch(X86')==1,'wrong lookup route')
    zone=definitions(active,DEF+'arena_zone_')[base]
    zone=insert(zone,0x6d8100,0x6d813b,'false')
    zone=insert(zone,0x6d8160,0x6d81a0,'true')
    helpers=definitions(active,HEADER)
    arg='uint8_t (&arena)[GUEST_SIZE],'
    prefix=regions.split(HEADER)[0]+'''
static unsigned lookup_hits[2];
extern "C" unsigned lookup_count(unsigned i){return i<2 ? lookup_hits[i] : 0;}
'''+inc.replace('lookup_batch(X86','lookup_batch('+arg+'X86')
    prefix+=''.join(helpers[p] for p in pcs if p&~511==base)
    prefix+=zone.replace('arena_zone_006d8000(','lookup_zone('+arg)
    route='bool lookup_zone('+arg+'X86*,uint32_t,uint32_t&,uint32_t&);\n'
    route+=router.replace(marker,'return lookup_zone(arena,').replace('stack_region(','lookup_region(')
    alt=kernel.replace('stack_region(','lookup_region(').replace('uint32_t run(','uint32_t run_prefix(')
    return driver[:ext]+route+driver[ext:end]+alt+driver[end:],prefix


def rewrite(source,paired):
    m=snapshot(source)
    require(paired and m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'
            and m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'wrong stack snapshot')
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    inc=Path(__file__).with_name('lookup_batch.inc')
    driver,prefix=transform((source/'driver.cpp').read_text(),(source/'regions.cpp').read_text(),
                            pcs,inc.read_text())
    m['sources'].append('prefix.cpp')
    m['exports'].extend(['run_prefix','lookup_count'])
    for name,text in [('driver.cpp',driver),('prefix.cpp',prefix)]:
        (source/name).write_text(text)
        m['files'][name]=sha(source/name)
    for tool in (inc,Path(__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    print(json.dumps(build_trial(cli.parse_args().output,True,rewrite)))
