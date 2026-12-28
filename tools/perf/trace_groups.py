"""Offline potential of joining static and observed dynamic edges in the same Wasm function."""
from collections import Counter
import json

from tools.analyze.pe import ROOT,REPORT,require
from tools.build_client import sha
from tools.perf.cluster_walk import cluster
from tools.perf.play_dispatch import selection
from tools.perf.walk_cpu import graph
from tools.perf.zone_ceiling import report as ceiling
from tools.perf.zone_split import SAMPLE,DIGEST


def static_edges(rows,counts):
    edges=[]
    cold=0
    for pc,a,b in counts:
        if pc not in rows:
            cold+=b
            continue
        row=rows[pc]
        if row['exit'] not in ('call','jump','fallthrough'):
            continue
        # First target of a direct call is the callee, not its continuation.
        t=int(row['targets'][0],16)+0x400000
        if t in rows and pc>>9!=t>>9:
            edges.append((pc,t,a,b))
    return edges,cold


def plan(pcs,dynamic,direct,scale,limit,width,minimum=8):
    # Scale static source hits to the dynamic window's total sample count.
    # No conditional branches: their individual destinations weren't sampled.
    edges=[(p,t,a,0) for p,t,a,_ in dynamic if t and a>=minimum and p>>9!=t>>9]
    edges.extend((p,t,a*scale,0) for p,t,a,_ in direct if a>=minimum)
    _,_,pairs=cluster(pcs,edges,limit,0,False)
    aliases=dict(pairs)
    owners={p:aliases.get(p&~511,p&~511) for p in pcs}
    links=set()
    used=Counter()
    for p,t,a,_ in sorted(dynamic,key=lambda e:(-e[2],e[0],e[1])):
        if t and a>=minimum and used[p]<width and owners[p]==owners[t]:
            links.add((p,t))
            used[p]+=1
    return owners,links


def measure(pcs,dynamic,direct,scale,cold,router_ms,limit,width):
    owners,links=plan(pcs,dynamic,direct,scale[0],limit,width)
    dyn=sum(b for p,t,a,b in dynamic if (p,t) in links)
    st=sum(b for p,t,a,b in direct if owners[p]==owners[t])
    numerator=dyn+scale[1]*st
    known=sum(b for _,t,_,b in dynamic if t)+scale[1]*sum(b for *_,b in direct)
    extra=sum(b for _,t,_,b in dynamic if not t)+scale[1]*cold
    # Two hypothetical denominators, not timing bounds. Both assume equally
    # expensive routes and free local transfers, ignoring all other categories.
    return dict(limit=limit,width=width,groups=len(set(owners.values())),guards=len(links),
                heldDynamic=dyn,heldStatic=st,
                hotPct=round(100*numerator/known,2),expandedPct=round(100*numerator/(known+extra),2),
                hotMs=round(router_ms*numerator/known,3),
                expandedMs=round(router_ms*numerator/(known+extra),3))


def main():
    source=ROOT/'generated/post'
    profile=json.loads((REPORT/'dynamic-edges-1920x1080-d8300c31d256-local.json').read_bytes())
    cpu=json.loads((REPORT/'soak-cpu-173-1920x1080-d8300c31d256.json').read_bytes())
    ordinary=json.loads(SAMPLE.read_bytes())
    require(sha(SAMPLE)==DIGEST and ordinary['wasm']==profile['wasm']==cpu['wasm'] and
            ordinary['sourceMap']==profile['sourceMap']==sha(source/'source-map.json'),
            'different builds or source maps')
    manifest=json.loads((source/'manifest.json').read_bytes())
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=set(selection(tuple(int(k,16) for k in manifest['sceneRegions']),profile['sourceMap'],reports))
    rows=graph(source,pcs)
    direct,cold=static_edges(rows,ordinary['ordinary']['counts'])
    dynamic=[]
    for kind,edges in profile['edges'].items():
        for p,t,a,b in edges:
            require(rows[p]['exit']==kind and (not t or t in rows),'wrong dynamic edge')
            dynamic.append((p,t,a,b))
    scale=[a['samples']/b['samples'] for a,b in zip(profile['windows'],ordinary['ordinary']['windows'])]
    ref=ceiling()
    router=ref['meanUs']/1000*cpu['windows'][1]['hits']['router']/ref['held']['active']
    print(json.dumps(dict(routerMs=router,neededPct=300/router,
        dynamic=sum(b for _,t,_,b in dynamic if t),zero=sum(b for _,t,_,b in dynamic if not t),
        static=sum(b for *_,b in direct),cold=cold,scale=scale,
        plans=[measure(pcs,dynamic,direct,scale,cold,router,n,k)
               for n in (48,96,192,384) for k in (1,4)])))


if __name__=='__main__':
    main()
