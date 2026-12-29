"""Renumber the cold-spike engine's single direct switch by dynamic arrivals."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_calls import DIGEST, PROFILE
from tools.perf.zone_priority import ARGS, ROUTE
from tools.perf.zone_tail import ROUTER


COLD_SOURCE='fa4484b9cc5929e9eb396f628bc84af7d48352ec3f6232dd5031d2f9ef5cb595'
START=ROUTER+'calls_region('+ARGS+') {\n'
TABLE='    static constexpr unsigned short ids[]={'
END='    default: return false;\n    }\n}'
CASE=re.compile(r'    case ([1-9][0-9]*)u: '+ROUTE.pattern+r'\n')


def rank(pcs,edges):
    train,held=Counter(),Counter()
    for group in edges.values():
        for _,pc,a,b in group:
            if not pc:
                continue  # Unknown destinations have no primary zone.
            require(pc in pcs and min(a,b)>=0,'invalid dynamic target')
            train[pc>>9]+=a
            held[pc>>9]+=b
    original=sorted({pc>>9 for pc in pcs})
    order=sorted(original,key=lambda z:(-train[z],z))
    width=min(128,len(order))
    return order,dict(zones=len(order),heldKnown=held.total(),
                      heldFirst128=sum(held[z] for z in order[:width]),
                      heldBestOriginal128=max(sum(held[z] for z in original[i:i+width])
                                              for i in range(len(order)-width+1)))


def decode(router,zones):
    """Check the entire router grammar, including the unsigned out-of-range guard."""
    lo,hi=min(zones),max(zones)
    body=router.removeprefix(START+TABLE)
    ids,sep,cases=body.partition('};\n'+f'    unsigned i=(va>>9)-{lo}u;\n'
                                '    if(i>=sizeof(ids)/sizeof(ids[0])) return false;\n'
                                '    switch(ids[i]) {\n')
    require(body!=router and sep and cases.endswith(END),'unexpected dispatch guard')
    cases=cases.removesuffix(END)
    rows=list(CASE.finditer(cases))
    require(''.join(m[0] for m in rows)==cases and len(rows)==len(zones)
            and {int(m[1]) for m in rows}==set(range(1,len(zones)+1)),
            'unexpected dispatch cases')
    names={int(m[1]):m[2] for m in rows}
    values=list(map(int,ids.split(',')))
    require(len(values)==hi-lo+1 and ids==','.join(map(str,values))
            and all(0<=v<=len(names) for v in values),'invalid dispatch ids')
    # Every possible uint32 PC is either outside the guarded range or in
    # one of these slots. The low nine bits always pass through unchanged.
    resolved={}
    for z,index in enumerate(values,lo):
        if index:
            name=names[index]
            require(int(name[-8:],16)==z<<9,'misdirected dispatch slot')
            resolved[z]=name
    require(resolved.keys()==zones,'missing or spurious dispatch slot')
    return resolved


def transform(driver,order):
    zones=set(order)
    require(len(zones)==len(order) and 0<len(order)<=65535 and driver.count(START)==1,
            'invalid primary dispatch')
    begin=driver.index(START)
    end=driver.index('\n}',begin)+2
    router=driver[begin:end]
    targets=decode(router,zones)
    ids={z:i for i,z in enumerate(order,1)}
    table=','.join(str(ids.get(z,0)) for z in range(min(zones),max(zones)+1))
    cases=''.join(f'    case {ids[z]}u: return {targets[z]}(c,va,left,prev);\n' for z in order)
    changed=START+TABLE+table+router[router.index('};'):router.index('    case ')]+cases+END
    require(decode(changed,zones)==targets,'changed active zone implementation')
    return driver[:begin]+changed+driver[end:]


def rewrite(source,paired):
    require(sha(PROFILE)==DIGEST,'changed dynamic profile')
    profile=json.loads(PROFILE.read_bytes())
    cold_spike.rewrite(source,paired)
    m=snapshot(source)
    require(m['files']['driver.cpp']==COLD_SOURCE and m['sources'][-1]=='prefix.cpp'
            and profile['sourceMap']==m['files']['source-map.json'],'unexpected cold engine')
    pcs={int(k,16) for k in m['sceneRegions']}
    order,stats=rank(pcs,profile['edges'])
    require(len(pcs)==9042 and len(order)==1439,'unexpected primary zone set')
    path=source/'driver.cpp'
    path.write_text(transform(path.read_text(),order))
    m['files'][path.name]=sha(path)
    m['generator'][str(PROFILE.relative_to(ROOT))]=DIGEST
    for name in ('rank_dispatch.py','zone_priority.py','zone_tail.py','virtual_calls.py'):
        m['generator']['tools/perf/'+name]=sha(Path(__file__).with_name(name))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    print(json.dumps(stats))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    print(json.dumps(build_trial(cli.parse_args().output,True,rewrite,late_prefix=True)))
