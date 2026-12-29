"""Bound truncated zone histograms or cross-check full histograms at different rates."""
import argparse
from pathlib import Path
import json

from tools.analyze.pe import REPORT, require


def bounds(w,k):
    z=w['hot']['zone']
    top={pc:a+b for pc,a,b in z['top']}
    values=list(top.values())
    left=w['hits']['zone']-sum(values)
    n=z['labels']-len(values)
    require(len(top)==len(z['top']) and values and values==sorted(values,reverse=True) and values[-1]>0
            and 0<=k<=z['labels'] and n<=left<=n*values[-1],'invalid zone histogram')
    if k<=len(values):
        total=sum(values[:k])
        return total,total
    # The flattest feasible integer tail minimizes each leading partial sum.
    # The largest packs at the cutoff but leaves one for every later label.
    q,r=divmod(left,n)
    m=k-len(values)
    return sum(values)+m*q+min(m,r),sum(values)+min(m*values[-1],left-(n-m))


def coverage(w):
    hits=w['hits']['zone']
    active=w['samples']-w['hits'].get('idle',0)
    require(sum(w['hits'].values())==w['samples'] and active>0,'bad sample total')
    def first(target):
        if target>2*hits:
            return None
        return next((n for n in range(1,w['hot']['zone']['labels']+1)
                     if 2*bounds(w,n)[1]>=target),None)
    return dict(active=active,zones=hits,top={k:bounds(w,k) for k in (10,50,100)},
                minHalfActive=first(active),minHalfZone=first(hits))


def transfer(train,held):
    pcs={pc for pc,_,_ in train['hot']['zone']['top']}
    counts={pc:a+b for pc,a,b in held['hot']['zone']['top']}
    shared=pcs&counts.keys()
    require(len(pcs)==len(counts)==10,'expected two top tens')
    floor=sum(counts[p] for p in shared)
    # The missing training labels may have no held samples. Each is capped
    # by the held cutoff. Above ten, bound by that window's own top-k.
    upper={k:bounds(held,k)[1] for k in (10,50,100)}
    upper[10]=min(upper[10],floor+len(pcs-shared)*min(counts.values()))
    return dict(shared=len(shared),top={k:(floor,v) for k,v in upper.items()})


def report():
    profile=json.loads((REPORT/'soak-cpu-173-1920x1080-d8300c31d256.json').read_bytes())
    worker=json.loads((REPORT/'worker-soak-1920x1080-d8300c31d256-local.json').read_bytes())
    require(all(profile[k]==worker[k] for k in ('wasm','resolution','browser')) and worker['timeUnit']=='us',
            'incompatible measurements')
    a,b=profile['windows']
    cpu=[r[worker['fields'].index('cpu')] for w in worker['windows'] for r in w['rows']]
    return dict(workerFrames=len(cpu),meanUs=sum(cpu)/len(cpu),train=coverage(a),held=coverage(b),
                transfer=transfer(a,b))


def compare_rates(first,second):
    """Rank once on the first window and measure the same PCs on the other three."""
    fields=('wasm','resolution','browser','sidecarSha256','continuousBatch','mathBatch')
    require(all(first[k]==second[k] for k in fields),'incompatible players')
    rows=[]
    common=None
    names=None
    for run in (first,second):
        windows=run['windows']
        require(len(windows)==2 and windows[0]['interval']==windows[1]['interval']
                and 0<windows[0]['interval'],'inconsistent sample interval')
        zones=run['zones']
        require(len(zones)>=100 and len(set(z[0] for z in zones))==len(zones)
                and all(len(z)==3 and all(type(x) is int and x>=0 for x in z) for z in zones),
                'invalid zone histogram')
        for i,w in enumerate(windows):
            hits=w['hits']
            active=w['samples']-hits.get('idle',0)
            counts={pc:n[i] for pc,*n in zones}
            require(active>0 and sum(hits.values())==w['samples'] and sum(counts.values())==hits['zone']
                    and all(type(n) is int and n>=0 for n in hits.values())
                    and 0<=w['gaps']<=w['samples'],'inconsistent profile counts')
            rank=sorted(counts,key=lambda pc:(-counts[pc],pc))
            require(counts[rank[9]]>0,'too few active zones')
            if names is None:
                names=rank[:100]
            common=set(rank[:10]) if common is None else common.intersection(rank[:10])

            def pct(n):
                return round(n*100/active,2)

            rows.append(dict(interval=w['interval'],active=active,gaps=w['gaps'],
                top={k:pct(sum(counts.get(pc,0) for pc in names[:k])) for k in (10,50,100)},
                share={k:pct(hits.get(k,0)) for k in ('zone','router','js','engine','otherWasm')},
                top10=[hex(pc) for pc in rank[:10]]))
    require(rows[0]['interval']!=rows[-1]['interval'],'same sampling rate')
    return dict(common=[hex(pc) for pc in names[:10] if pc in common],windows=rows)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--rates',type=Path,nargs=2,metavar=('FIRST','SECOND'))
    args=cli.parse_args()
    print(json.dumps(compare_rates(*(json.loads(p.read_bytes()) for p in args.rates)) if args.rates else report()))
