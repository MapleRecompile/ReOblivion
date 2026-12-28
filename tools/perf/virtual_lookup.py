"""Guard whole lookup passes before the existing indirect-call fast path."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.lookup_batch_pair import insert
from tools.perf.stack_trial import build_trial
from tools.perf.zone_calls import rewrite as virtual, ZONE

CONTROL='''
// Keep control state zero-initialized. A nonzero data segment shifts
// the bytes visible through wrapping addresses just below guest zero.
static bool lookup_disabled;
static unsigned lookup_hits[2];
extern "C" void lookup_select(unsigned on){lookup_disabled=on==0;}
extern "C" unsigned lookup_count(unsigned i){return i<2 ? lookup_hits[i] : 0;}
'''


def transform(driver,inc,control):
    marker=ZONE+'006d8000('
    require(driver.count(marker)==1 and driver.count('return arena_zone_006d8000(')==1
            and 'lookup_batch<' not in driver and 'run_prefix' not in driver,'wrong lookup driver')
    start=driver.index(marker)
    end=driver.index('\n}\n',start)+3
    body=driver[start:end]
    # The fast loop returns false without writing. On a miss we must keep
    # both the original CALL instruction and its runtime target guard.
    for five,head,call,target,after in (
        ('false',0x6d8100,0x6d8117,0x6dff70,0x6d813b),
        ('true',0x6d8160,0x6d817d,0x6e03f0,0x6d81a0)):
        require(body.count(f'hot_{call:08x}(c);')==1 and
                body.count(f'if (c->eip=={target:#x}u &&')==1,'missing indirect fallback')
        body=insert(body,head,after,five,control=control,profile=control)
    signature='static inline bool lookup_batch('
    require(inc.count(signature)==1,'wrong lookup template')
    inc=inc.replace(signature,'static __attribute__((always_inline)) bool lookup_batch(uint8_t (&arena)[GUEST_SIZE],')
    return driver[:start]+(CONTROL if control else '')+inc+'\n'+body+driver[end:]


def rewrite(source,paired,*,control=False):
    require(not paired,'single run export required')
    virtual(source,False,direct=True,inline_shared=True,virtual=True,anchor_indices=True)
    m=snapshot(source)
    require(m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'
            and m['files']['include/x86.h']=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected lookup translation')
    inc=Path(__file__).with_name('lookup_batch.inc')
    driver=source/'driver.cpp'
    driver.write_text(transform(driver.read_text(),inc.read_text(),control))
    m['files']['driver.cpp']=sha(driver)
    for tool in (inc,Path(__file__),inc.with_name('lookup_batch_pair.py')):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    if control:
        m['exports'].extend(['lookup_select','lookup_count'])
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--control',action='store_true',help='export a frame switch and two hit counters')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,False,partial(rewrite,control=args.control))))
