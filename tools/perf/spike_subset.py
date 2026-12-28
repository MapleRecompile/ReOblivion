"""Offline spike-zone selection. Cold function bytes are a proxy, not linked growth."""
import argparse
from collections import Counter,defaultdict
import json
import mmap
from pathlib import Path

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.zone_spike import plan


def uleb(data,pos):
    n=0
    for shift in range(0,35,7):
        b=data[pos]
        pos+=1
        n|=(b&127)<<shift
        if b<128:
            return n,pos
    raise ValueError('invalid Wasm length')


def bodies(data,wanted):
    """Measure the existing non-inlined cold fn_* bodies, omitting names and lengths."""
    require(data[:8]==b'\0asm\1\0\0\0','expected a Wasm module')
    labels={f'fn_{pc:08x}(X86*)'.encode():pc for pc in wanted}
    selected={}
    pos=8
    code=None
    while pos<len(data):
        section=data[pos]
        length,start=uleb(data,pos+1)
        pos=start+length
        require(pos<=len(data) and section!=2,'expected an import-free engine')
        if section==10:
            code=start
        if section!=0 or data[start:start+5]!=b'\4name':
            continue
        i=start+5
        while i<pos:
            kind=data[i]
            size,j=uleb(data,i+1)
            i=j+size
            if kind==1:
                count,j=uleb(data,j)
                for _ in range(count):
                    idx,j=uleb(data,j)
                    n,j=uleb(data,j)
                    if n==17 and (pc:=labels.get(data[j:j+n])) is not None:
                        selected[idx]=pc
                    j+=n
    require(code is not None and set(selected.values())==wanted,'missing named cold bodies')
    count,i=uleb(data,code)
    result={}
    for idx in range(count):
        n,i=uleb(data,i)
        if idx in selected:
            result[selected[idx]]=n
        i+=n
    require(result.keys()==wanted,'missing code')
    return result


def pack(groups,train,cost,cap,budget):
    # Exact 0/1 selection, one item per touched 512-byte zone. Dominance
    # pruning holds only for the same number of zones already consumed.
    states=[{} for _ in range(cap+1)]
    states[0][0]=(0,())
    for base,pcs in sorted(groups.items()):
        size=sum(cost[p] for p in pcs)
        hits=sum(train[p] for p in pcs)
        for k in range(cap,0,-1):
            current=states[k]
            for used,(score,chosen) in states[k-1].items():
                total=used+size
                if total<=budget and score+hits>current.get(total,(-1,))[0]:
                    current[total]=(score+hits,chosen+(base,))
            best=-1
            for total in sorted(current):
                if current[total][0]<=best:
                    del current[total]
                else:
                    best=current[total][0]
    return max((score,-used,chosen) for state in states for used,(score,chosen) in state.items())[2]


def evaluate(rows,old,cost,cap,percent):
    require(1<=cap<=77 and 1<=percent<=100,'invalid zone or size cap')
    train={pc:n for pc,n,_ in rows}
    held={pc:n for pc,_,n in rows}
    groups=defaultdict(list)
    for pc in sorted(train):
        groups[pc&~511].append(pc)
    budget=sum(cost.values())*percent//100
    def summary(bases):
        pcs=[pc for base in bases for pc in groups[base]]
        return dict(zones=len(bases),newZones=sum(b not in old for b in bases),
                    existingPCs=sum(old[b] for b in bases),added=len(pcs),
                    coldBodyBytes=sum(cost[p] for p in pcs),train=sum(train[p] for p in pcs),
                    held=sum(held[p] for p in pcs))
    plans={'all':summary(groups)}
    ranked=sorted(groups,key=lambda b:(-sum(train[p] for p in groups[b]),b))
    # For a pure cardinality constraint, these prefixes are the shortest
    # possible. The percentages refer to the 559 additions, not all samples.
    for target in (50,75):
        selected=[]
        for base in ranked:
            selected.append(base)
            item=summary(selected)
            if 100*item['train']>=target*plans['all']['train']:
                plans[f'minZones{target}']=dict(item,bases=list(map(hex,selected)))
                break
    for label,subset in [('compact',groups),('newOnly',{b:g for b,g in groups.items() if b not in old}),
                         ('existingOnly',{b:g for b,g in groups.items() if b in old})]:
        chosen=pack(subset,train,cost,cap,budget)
        plans[label]=dict(summary(chosen),bases=list(map(hex,chosen)))
    return dict(zoneCap=cap,coldBodyByteCap=budget,plans=plans)


def run(cap,percent):
    def load(name):
        return json.loads((REPORT/(name+'.json')).read_bytes())
    spike=load('spike-blocks-d9d2d7b2943e-128')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    hot,added,_=plan(ROOT/'generated/post',spike,pins['pair-store-single'],8)
    wanted=set(added)
    visits=load('walk-visits')
    selection=visits['selection']
    require(len(wanted)==559 and visits['strategy']=='block-visits' and selection['minimum']==2 and
            visits['sourceMap']==spike['sourceMap'] and
            all(min(hot)>>12<=pc>>12<=max(hot)>>12 for pc in wanted),'unexpected visit filter')
    module=ROOT/'build/fps-stack-single/candidate/oblivion.wasm'
    require(sha(module)==pins['stack-single'],'unmeasured cold bodies')
    with module.open('rb') as stream,mmap.mmap(stream.fileno(),0,access=mmap.ACCESS_READ) as data:
        cost=bodies(data,wanted)
    old=Counter(pc&~511 for pc in hot)
    rows=[r for r in spike['peak']['counts'] if r[0] in wanted]
    # The visit selector kept *all* in-page cold sources with >=2 training
    # hits. Its discarded PCs have no individual held-out histogram on disk.
    def overlap(pcs):
        return sorted(map(hex,wanted.intersection(int(x,16) for x in pcs)))
    ordinary=dict(intervals=visits['intervals'],samples=visits['samples'],maxTrainPerPC=1,
                  trainSamples=visits['samples']//2,maxTrainAll=len(wanted),
                  unselectedColdHeld=selection['coldSamples'][1]-selection['covered'][1],
                  selected={name:overlap(load('walk-'+name)['selection']['added'])
                            for name in ('steady','wide','visits')},
                  clusterEndpoints=overlap(load('walk-cluster')['added']),
                  transitionEndpoints=overlap(load('walk-blocks')['coverage']['added']))
    return dict(baseline=pins['stack-single'],ordinary=ordinary,**evaluate(rows,old,cost,cap,percent))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--zones',type=int,default=12)
    cli.add_argument('--percent',type=int,default=25,help='cap on aggregate cold body bytes')
    args=cli.parse_args()
    print(json.dumps(run(args.zones,args.percent),indent=2))
