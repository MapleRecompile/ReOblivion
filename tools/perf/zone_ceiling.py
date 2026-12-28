"""Offline bounds on exclusive zone coverage from the two truncated Chrome histograms."""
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


if __name__=='__main__':
    print(json.dumps(report()))
