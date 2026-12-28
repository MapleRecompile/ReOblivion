"""Find consecutive virtual setter calls followed by one loop latch.

Diagnostic only. Count hypothetical short/equal path blocks and stack writes,
not CPU time. Calls, returns and ordinary PCs were sampled independently.
"""
from collections import defaultdict
import json
import re

from tools.analyze.pe import REPORT,ROOT,require
from tools.build_client import sha
from tools.perf.trace_pair import DYNAMIC
from tools.perf.zone_dot import HEADER
from tools.perf.zone_split import SAMPLE,DIGEST
from tools.perf.zone_tail import definitions

# Only reviewed paths that stay in the guest and do not issue a nested call.
# For 6dff70 the short path leaves both saved pointer slots untouched.
PATHS={
    0x6e0080:((0x6e0080,0x6e00aa),),
    0x6dff70:((0x6dff70,0x6dffc3),
              (0x6dff70,0x6dff83,0x6dffb2,0x6dffbf,0x6dffc3)),
    0x6dfe40:((0x6dfe40,0x6dfe67,0x6dfe7d),),
}
JUMP=re.compile(r'recomp_jump\(c, (0x[0-9a-f]+)u\)')
RETURN=re.compile(r'wr32\(c->r\[4\], (0x[0-9a-f]+)u\);\n        if \(t_ - GUEST_SHIM_BASE')
PUSH=re.compile(r'/\* [0-9a-f]{8} PUSH ')


def callee_costs(code):
    result={}
    for entry,paths in PATHS.items():
        costs=[]
        for path in paths:
            for p,t in zip(path,path[1:]):
                require(hex(t) in JUMP.findall(code[p]),'changed setter branch')
            require(path[0]==entry and 'recomp_return(c)' in code[path[-1]] and
                    all('recomp_call(' not in code[p] for p in path),'changed setter path')
            costs.append((len(path),sum(len(PUSH.findall(code[p])) for p in path)))
        result[entry]=costs
    return result


def chains(code,edges,minimum=256):
    """Use training calls only. No competing destination, including unknown."""
    targets=defaultdict(list)
    for p,t,a,b in edges['indirect-call']:
        if a:
            targets[p].append((t,a))
    calls={}
    for p,observed in targets.items():
        t,a=observed[0]
        if len(observed)!=1 or t not in PATHS or a<minimum or p not in code:
            continue
        body=code[p]
        saved=RETURN.findall(body)
        if len(saved)==1 and saved==JUMP.findall(body) and body.count('recomp_call(')==1:
            calls[p]=(t,int(saved[0],16))
    for start in sorted(calls):
        seq=[]
        p=start
        while p in calls:
            t,after=calls[p]
            if after<=p:
                break
            seq.append((p,t,after))
            p=after
        latch=code.get(p,'')
        dest=JUMP.findall(latch)
        if (len(dest)==2 and dest[0]==hex(start) and int(dest[1],16)>p and
                'recomp_call(' not in latch and 'recomp_return(' not in latch):
            yield seq


def analyze(code,ordinary,dynamic):
    costs=callee_costs(code)
    freq={p:(a,b) for p,a,b in ordinary['counts']}
    profiles={kind:{(p,t):(a,b) for p,t,a,b in rows} for kind,rows in dynamic['edges'].items()}
    for seq in chains(code,dynamic['edges']):
        steps=[]
        blocks=[1,1]  # latch
        words=[0,0]
        for p,t,after in seq:
            pushes=len(PUSH.findall(code[p]))+1  # CALL's return address
            for i in range(2):
                length,stack=costs[t][min(i,len(costs[t])-1)]
                blocks[i]+=1+length
                words[i]+=pushes+stack
            ret=PATHS[t][0][-1]
            steps.append(dict(pc=hex(p),target=hex(t),continuation=hex(after),
                              calls=profiles['indirect-call'][(p,t)],
                              returns=profiles['return'].get((ret,after),(0,0))))
        head=seq[0][0]
        latch=seq[-1][-1]
        estimates=[]
        for i,window in enumerate(ordinary['windows']):
            rate=freq[head][i]*ordinary['period']/window['frames']
            estimates.append(dict(head=freq[head][i],latch=freq[latch][i],
                                  iterations=round(rate,1),blocks=[round(rate*x) for x in blocks],
                                  stackStores=[round(rate*x) for x in words]))
        yield dict(calls=steps,latch=hex(latch),blocks=blocks,stackStores=words,windows=estimates)


def scan():
    source=ROOT/'generated/post'
    manifest=json.loads((source/'manifest.json').read_bytes())
    regions=source/'regions.cpp'
    dynamic=json.loads(DYNAMIC.read_bytes())
    ordinary=json.loads(SAMPLE.read_bytes())
    require(sha(SAMPLE)==DIGEST and
            sha(DYNAMIC)=='7548bc7172c64965d9e39a693c8af18ade9051ac234c55d4aff69826e828eb70' and
            sha(regions)=='aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            ordinary['wasm']==dynamic['wasm'] and
            ordinary['sourceMap']==dynamic['sourceMap']==manifest['files']['source-map.json'],
            'different source or samples')
    return list(analyze(definitions(regions.read_text(),HEADER),ordinary['ordinary'],dynamic))


if __name__=='__main__':
    print(json.dumps(scan(),indent=2))
