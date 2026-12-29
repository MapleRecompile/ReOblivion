"""Add two unchanged setter passes to the pinned lookup + virtual-call build."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf.setter_batch import insert
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_lookup import rewrite as lookup
from tools.perf.zone_calls import ZONE
from tools.perf.zone_dot import HEADER

CONTROL='''
// Keep the default mode in zero-initialized storage. A nonzero data segment
// can change bytes visible through wrapping accesses just before guest zero.
static bool setter_disabled;
static unsigned setter_hits[2];
extern "C" void setter_select(unsigned on){setter_disabled=on==0;}
extern "C" unsigned setter_count(unsigned i){return i<2 ? setter_hits[i] : 0;}
'''
FALLBACKS=((0x6d64f0,0x6e0080),(0x6d6501,0x6dff70),(0x6d6516,0x6dff70),
           (0x6d652b,0x6dff70),(0x6d6552,0x6e0080))


def stage_stack(driver,pc):
    # The pinned stack kernel writes the two argument words first, reads
    # [EAX+0xe0], then publishes ESP once before storing the return address.
    # An invalid vtable must trap with the incoming ESP still visible.
    marker=HEADER+f'{pc:08x}('
    require(driver.count(marker)==1,'missing setter fallback helper')
    start=driver.index('{\n',driver.index(marker))+2
    end=driver.index('\n}',start)
    code=driver[start:end]
    load='uint32_t t_ = rd32((c->r[0] + 0xe0u));'
    require(code.count(load)==1 and 'setter_sp' not in code,'unexpected setter slot')
    push,call=code.split(load)
    require(push.count('c->r[4]=addr;')==1 and push.count('c->r[4] -= 4;')==2
            and call.count('c->r[4] -= 4;')==1,'unexpected setter pushes')
    push='    uint32_t setter_sp=c->r[4];\n'+push.replace('c->r[4]','setter_sp')
    call=call.replace('c->r[4] -= 4;','c->r[4] = setter_sp-4;')
    return driver[:start]+push+load+call+driver[end:]


def transform(driver,inc,control):
    marker=ZONE+'006d6400('
    require(driver.count(marker)==1 and driver.count('return arena_zone_006d6400(')==1
            and 'setter_batch<' not in driver and 'run_prefix' not in driver
            and 'lookup_select' not in driver and 'lookup_batch<false>' in driver,
            'unexpected setter driver')
    start=driver.index(marker)
    end=driver.index('\n}\n',start)+3
    zone=driver[start:end]
    for pc,target in FALLBACKS:
        label=f'    L_{pc:08x}:\n'
        require(zone.count(label)==1,'missing setter fallback')
        body=zone.split(label,1)[1].split('    case ',1)[0]
        require(body.count(f'hot_{pc:08x}(c);')==1 and
                body.count(f'if (c->eip=={target:#x}u &&')==1,'changed virtual fallback')
    zone=insert(zone,control)
    signature='static inline bool setter_batch('
    require(inc.count(signature)==1,'unexpected setter helper')
    inc=inc.replace(signature,'static __attribute__((always_inline)) bool setter_batch(')
    return driver[:start]+(CONTROL if control else '')+inc+'\n'+zone+driver[end:]


def rewrite(source,paired,*,control=False):
    require(not paired,'single entry required')
    lookup(source,False)
    m=snapshot(source)
    inc=Path(__file__).with_name('setter_batch.inc')
    driver=source/'driver.cpp'
    code=transform(driver.read_text(),inc.read_text(),control)
    if not control:
        for pc in (0x6d64f0,0x6d6552):
            code=stage_stack(code,pc)
    driver.write_text(code)
    m['files']['driver.cpp']=sha(driver)
    for tool in (inc,inc.with_suffix('.py'),Path(__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    if control:
        m['exports'].extend(['setter_select','setter_count'])
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--control',action='store_true',help='export switch and counters for timing')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,False,partial(rewrite,control=args.control))))
