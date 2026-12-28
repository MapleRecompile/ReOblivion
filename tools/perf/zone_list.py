"""Specialize the verified four-block linked-list miss path on the stack build."""
import argparse
import hashlib
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER, ZONE

BODIES={
    '0086cc50':'782727c1fbdcc54b3d0a2256da9c975710a44fe2b929fed8e5612ee1ac29eb4b',
    '0086cc54':'52437b751d273e8ff6cb8c1ade7405200c2a5d91c3c2a3a9a70b3a4a2d718e8b',
    '0086cc5f':'c1248b5e5275090a50ef9dd7a6e7b0e0db75346ba525ab0dfea2d00513b63cb6',
    '0086cc61':'e038cc10e05f5b7782bf737765031e1495584b4c9e4ccdb68e838dcc7e872c86',
}
LABEL='    L_0086cc50:\n'
NAME='stack_zone_0086cc00'
MARK=ZONE.replace('zone_','stack_zone_')
# The head has already been charged. Skip only complete four-block
# misses that would return to this same head. TEST EDX below overwrites
# CF/OF/ZF/SF/PF, but AF survives both TESTs and comes from the last CMP.
FAST="""        if (left>=4 && !c->r[2] && !reob_fault) {
            uint32_t node=c->r[0], obj=0, value=0;
            const uint32_t key=c->r[6];
            uint32_t n=left/4;
            while (n && node>=GUEST_NULL_LIMIT && node<=GUEST_SIZE-12u) {
                const uint32_t p=rd32(node+8);
                if (p<GUEST_NULL_LIMIT || p>GUEST_SIZE-4u) break;
                const uint32_t x=rd32(p);
                if (x==key) break;
                const uint32_t next=rd32(node);
                if (!next) break;
                obj=p;
                value=x;
                node=next;
                --n;
            }
            if (obj) {
                left=(left&3u)+4u*n;
                c->r[0]=node;
                c->r[1]=obj;
                c->eflags_af=((value^key^(value-key))>>4)&1u;
            }
        }
"""


def optimize(driver):
    for pc,digest in BODIES.items():
        line=HEADER+pc+'(X86 *RECOMP_CTX c) {\n'
        require(driver.count(line)==1,'missing active list body')
        i=driver.index(line)+len(line)
        body=driver[i:driver.index('\n}\n',i)+3]
        require(hashlib.sha256(body.encode()).hexdigest()==digest,'changed list body')
    require(driver.count(LABEL+'        hot_0086cc50(c);')==1 and
            driver.count('return '+NAME+'(')==1,'unexpected list zone')
    return driver.replace(LABEL,LABEL+FAST)


def paired(driver,fast,regions):
    # Only this zone needs a second implementation. Keep the old stack
    # helpers for every PC in the bucket, including unrelated entry points.
    header=regions.split(HEADER,1)[0]
    helpers=[]
    for body in fast.split(HEADER)[1:]:
        if int(body[:8],16)&~511==0x86cc00:
            helpers.append(HEADER+body[:body.index('\n}\n')+3])
    pos=fast.index(MARK+'0086cc00(')
    zone=fast[pos:fast.index('\n}\n',pos)+3]
    alias='list_zone_0086cc00'
    require(header and len(helpers)==12 and FAST in zone and zone.count('    case ')==12,
            'unexpected list bucket')
    prefix=header+''.join(helpers)+zone.replace(NAME,alias)
    start=driver.index('static __attribute__((always_inline)) bool stack_region(')
    extern=driver.index('extern "C" {',start)
    router=driver[start:extern].replace('stack_region(','list_region(').replace(NAME,alias)
    decl='bool '+alias+'(X86*,uint32_t,uint32_t&,uint32_t&);\n'
    a=driver.index('uint32_t run(uint32_t budget) {',extern)
    b=driver.index('\n}\n}',a)+3
    run=driver[a:b]
    require(run.count('stack_region(')==1 and 'run_prefix' not in driver,'unexpected kernel')
    trial=run.replace('uint32_t run(','uint32_t run_prefix(').replace('stack_region(','list_region(')
    return driver[:extern]+decl+router+driver[extern:b]+trial+driver[b:],prefix


def rewrite(source,pair):
    m=snapshot(source)
    driver=(source/'driver.cpp').read_text()
    fast=optimize(driver)
    files={'driver.cpp':fast}
    if pair:
        files['driver.cpp'],files['prefix.cpp']=paired(driver,fast,(source/'regions.cpp').read_text())
        m['sources'].append('prefix.cpp')
        m['exports'].append('run_prefix')
    for name,text in files.items():
        (source/name).write_text(text)
        m['files'][name]=sha(source/name)
    m['generator']['tools/perf/zone_list.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def generate(output,paired):
    return build_trial(output,paired,rewrite)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    cli.add_argument('--paired',action='store_true')
    args=cli.parse_args()
    print(json.dumps(generate(args.output,args.paired)))
