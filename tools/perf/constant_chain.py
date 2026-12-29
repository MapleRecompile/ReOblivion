"""Fuse consecutive shader constant return paths without bypassing either CALL."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine
from tools.perf.plane_engine import DRIVER
from tools.perf.stack_trial import build_trial

ZONE='__attribute__((noinline)) bool stack_zone_00933a00('
HEADS=('00933ae5','00933b19')
DESTS=('00933ac4','00933af8')
API="""
bool chain_enabled;
unsigned chain_hits;
extern "C" void chain_select(unsigned on) { chain_enabled=on!=0; }
extern "C" unsigned chain_count() { return chain_hits; }
"""
DECL='extern bool chain_enabled;\nextern unsigned chain_hits;\n'
# Restore the preceding CMP site before the possibly trapping indirect CALL.
# constant_chain already charges its destination block.
FAST="""        if (chain_enabled && constant_chain(c,left)) {
            ++chain_hits;
            if (c->eip==0x933ac4u) {
                prev=0x933abcu;
                goto L_00933ac4;
            }
            prev=0x933af3u;
            goto L_00933af8;
        }
"""


def transform(driver,kernel,control=True):
    require(driver.count(ZONE)==1 and 'constant_chain(' not in driver and
            driver.count('return stack_zone_00933a00(c,va,left,prev);')==1,'unexpected chain zone')
    start=driver.index(ZONE)
    end=driver.index('\n}',start)
    body=driver[start:end]
    insert=FAST if control else FAST.replace('chain_enabled && ','').replace('            ++chain_hits;\n','')
    for pc in (*HEADS,*DESTS):
        label=f'    L_{pc}:\n'
        require(body.count(label+f'        hot_{pc}(c);\n        prev={int(pc,16):#x}u;')==1,
                'unexpected chain block '+pc)
        if pc in HEADS:
            body=body.replace(label,label+insert)
    return driver[:start]+(DECL if control else '')+kernel+'\n'+body+driver[end:]


def inline_kernel(kernel):
    signature='static inline bool constant_chain('
    require(kernel.count(signature)==1,'unexpected chain signature')
    return kernel.replace(signature,'__attribute__((always_inline)) '+signature)


def rewrite(source,paired,*,control=True,inline=False):
    require(paired,'expected late reference prefix')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==DRIVER and m['sources'][-1]=='prefix.cpp','changed reference driver')
    inc=Path(__file__).with_suffix('.inc')
    path=source/'driver.cpp'
    kernel=inc.read_text()
    path.write_text(transform(path.read_text(),inline_kernel(kernel) if inline else kernel,control))
    m['files'][path.name]=sha(path)
    if control:
        path=source/'prefix.cpp'
        path.write_text(path.read_text()+API)
        m['files'][path.name]=sha(path)
        m['exports'].extend(['chain_select','chain_count'])
    for tool in (inc,Path(__file__)):
        m['generator']['tools/perf/'+tool.name]=sha(tool)
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--fixed',action='store_true',help='omit mode switch and hit counter')
    cli.add_argument('--inline',action='store_true',help='keep later Wasm function indices stable')
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,partial(rewrite,control=not args.fixed,inline=args.inline),late_prefix=True)))
