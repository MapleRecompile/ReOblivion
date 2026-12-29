"""Locate paired batch tails and separate recorded pauses from remaining wall time."""
import argparse
from collections import Counter, defaultdict
import json
from math import ceil
from pathlib import Path
from statistics import median

from tools.accept_exterior import check_wakes
from tools.analyze.pe import require
from tools.perf import constant_soak, long_frames, quick_soak, reference_soak


def rank(values, percent):
    return sorted(values)[ceil(percent*len(values)/100)-1]


def arm(rows, raw):
    """Re-rank all intervals after subtraction, also keep the original tail."""
    require(len(rows)==raw['n'], 'unbalanced arm')
    residual=[r['residualUs'] for r in rows]
    size=ceil(len(rows)/100)
    slow=sorted(rows,key=lambda r:-r['us'])[:size]
    retained=sorted(rows,key=lambda r:-r['residualUs'])[:size]
    center=raw['medianMs']*1000
    for row in slow:
        # Classify excess over this arm's median, not total frame time.
        excess=row['us']-center
        row['majority']='remaining'
        pause=max(row['waitUs'],row['yieldUs'])
        if 0<excess<2*pause and row['waitUs']!=row['yieldUs']:
            row['majority']='wait' if row['waitUs']>row['yieldUs'] else 'yield'
    stats={}
    for field in ('entries','draws','pairs','stateHits','inlineHits','threadHits','planeHits','routeHits',
                  'programPasses','clears','submits','uploads','chainHits','storeHits','lockHits','directWrites','probeHits','probeMisses'):
        values=[r[field] for r in rows if field in r]
        if values:
            limit=rank(values,95)
            stats[field]=dict(median=median(values),p95=limit,
                              tailMedian=median(r[field] for r in slow),
                              tailAboveP95=sum(r[field]>limit for r in slow),
                              residualTailAboveP95=sum(r[field]>limit for r in retained))
    return dict(n=len(rows),medianMs=raw['medianMs'],p95Ms=raw['p95Ms'],p99Ms=raw['p99Ms'],
                residualP95Ms=rank(residual,95)/1000,residualP99Ms=rank(residual,99)/1000,
                rawOver50=sum(r['us']>long_frames.LIMIT for r in rows),
                residualOver50=sum(t>long_frames.LIMIT for t in residual),
                waitMs=raw['waitMs'],yieldMs=raw['yieldMs'],workload=stats,
                majority=Counter(r['majority'] for r in slow),slowest1Pct=slow,
                residualSlowest1Pct=[r['frame'] for r in retained])


def cadence(events):
    # Exploratory lag check. The anchor is selected from the observations.
    # Keep the weaker repeats too, and report the number of nearby frames.
    first=next((e for e in events if e['residualUs']>long_frames.LIMIT and not e['capture']),None)
    if not first:
        return []
    peaks=[]
    for at in range(first['elapsedUs'],events[-1]['elapsedUs']+50_001,10_000_000):
        def nearby(center):
            return [e for e in events if not e['capture'] and abs(e['elapsedUs']-center)<=50_000
                    and e['frame']>=first['frame']]
        near=nearby(at)
        if not near:
            peaks.append(dict(expectedUs=at,n=0))
            continue
        peak=max(near,key=lambda e:e['residualUs'])
        control=nearby(at+5_000_000)
        peaks.append(dict(expectedUs=at,n=len(near),deltaUs=peak['elapsedUs']-at,
                          controlN=len(control),
                          controlPeakUs=max((e['residualUs'] for e in control),default=None),
                          **{k:peak[k] for k in ('frame','mode','residualUs','entries','draws')}))
    return peaks


def paired(samples, orders):
    out={}
    events=[]
    for before,after in zip(samples,samples[1:]):
        pattern=after['paired']['pattern']
        require(pattern not in out, 'expected a single window per order')
        # long_frames checks a fixed pattern. Keep the actual start frame
        # of the second window so sparse waits join the correct interval.
        _,begin,end,demand,rows,images,_=next(long_frames.windows([before,after]))
        wake=defaultdict(list)
        if 'wakes' in after['demand']:
            check_wakes(before,after)
            info=after['demand']['wakes']
            for frame,site,us in info['slow']:
                source=info['sites'][site]
                wake[frame].append(dict(symbol=source['symbol'],site=hex(source['site']),us=us))
        arms={'A':[],'B':[]}
        elapsed=round(before['elapsedMs']*1000)
        for i,(us,entries,draws,wait,park) in enumerate(rows):
            elapsed+=us
            if not 32<=i<len(rows)//8*8:
                continue
            frame=begin+i+1
            require(wait+park<=us+2,'overlapping frame pauses')
            event=dict(frame=frame,offset=i+1,elapsedUs=elapsed,mode=pattern[i%8],
                       capture=images and frame==end,
                       us=us,residualUs=us-wait-park,waitUs=wait,yieldUs=park,
                       entries=entries,draws=draws,wakes=wake.get(frame,[]),
                       received=sum(demand.get(frame,[])[3:]))
            if 'probes' in after:
                event['probeHits'],event['probeMisses']=after['probes'][i][:2]
            if 'scanned' in after:
                event['pairs']=after['scanned'][i]
            if 'states' in after:
                event['stateHits']=after['states'][i]
            if 'inlined' in after:
                event['inlineHits']=after['inlined'][i]
            if 'threadPairs' in after:
                event['threadHits']=after['threadPairs'][i]
            if 'planes' in after:
                event['planeHits']=after['planes'][i]
            if 'routes' in after:
                event['routeHits']=after['routes'][i]
            if 'locks' in after:
                event['lockHits']=after['locks'][i]
            if 'chains' in after:
                event['chainHits']=after['chains'][i]
            if 'stores' in after:
                event['storeHits']=after['stores'][i]
            if 'passCounts' in after:
                _,passes,clears,submits,uploads,_,*direct=after['passCounts'][i]
                if direct:
                    event['directWrites'],=direct
                event.update(programPasses=passes,clears=clears,submits=submits,uploads=uploads)
            arms[pattern[i%8]].append(event)
            events.append(event)
        out[pattern]={key:arm(group,orders[pattern][key]) for key,group in arms.items()}
    return dict(orders=out,lag10s=cadence(events))


def report(data):
    run=data['reload']
    samples=run['soak']
    require(data['mathBatch'] is True and len(samples)==3 and samples[0]['frame']==0,
            'expected a 60 s math or scan report')
    if 'paired' not in samples[1]:
        # Continuous runs only retain sparse demand. Never infer per-arm
        # quantiles, entry counts or a residual P99 from these partial rows.
        require(all('paired' not in r for r in samples[1:]),'partial paired report')
        detail=long_frames.summarize([('continuous',run)])
        return dict(continuous=[{k:row['timing'][k] for k in ('p95Ms','p99Ms')}
                                for row in samples[1:]],ordinary=detail['groups']['ordinary'],
                    longestOrdinary=detail['ordinary']['longest'])
    toggle='math'
    if 'probeModes' in data:
        from tools.perf import locked_pair
        require(data['probeModes']=={'A':'off','B':'on'} and data.get('asyncMusicStart') is True and
                {k for k in data if k.endswith('Modes')}==
                {'scanModes','stateModes','inlineModes','mergeModes','lockModes','probeModes'} and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes','mergeModes','lockModes')),
                'wrong locked player modes')
        toggle=data['probe']
        orders=locked_pair.verify(samples,toggle)['orders']
    elif 'queryModes' in data:
        from tools.perf import lock_soak
        require(data['queryModes']=={'A':'off','B':'on'} and
                not any(k in data for k in ('threadModes','planeModes','routeModes','chainModes','storeModes','directModes')) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes','mergeModes','lockModes')),
                'wrong query modes')
        toggle='queries'
        orders=lock_soak.verify(samples,inline_query=True)['orders']
    elif 'storeModes' in data:
        from tools.perf import plane_soak
        require(data['storeModes']=={'A':'off','B':'on'} and data.get('mergeModes')=='on' and
                not any(k in data for k in ('threadModes','planeModes','routeModes','chainModes','lockModes','directModes')) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                'wrong store modes')
        toggle='stores'
        orders=plane_soak.verify(samples,stores=True)['orders']
    elif 'directModes' in data:
        from tools.perf import merge_soak
        require(data['directModes']=={'A':'off','B':'on'} and data.get('mergeModes')=='on' and
                not any(k in data for k in ('threadModes','planeModes','routeModes','chainModes','lockModes')) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                'wrong direct uniform modes')
        toggle='directUniforms'
        orders=merge_soak.verify(samples,direct_uniforms=True)['orders']
    elif 'lockModes' in data:
        from tools.perf import lock_soak
        require(data['lockModes']=={'A':'off','B':'on'} and data.get('mergeModes')=='on' and
                not any(k in data for k in ('threadModes','planeModes','routeModes','chainModes')) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                'wrong lock modes')
        toggle='locks'
        orders=lock_soak.verify(samples)['orders']
    elif 'chainModes' in data:
        from tools.perf import plane_soak
        require(data['chainModes']=={'A':'off','B':'on'} and data.get('mergeModes')=='on' and
                not any(k in data for k in ('threadModes','planeModes','routeModes')) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                'wrong chain modes')
        toggle='chains'
        orders=plane_soak.verify(samples,chain=True)['orders']
    elif 'mergeModes' in data:
        from tools.perf import merge_soak
        require(data['mergeModes']=={'A':'off','B':'on'} and
                not any(k in data for k in ('threadModes','planeModes','routeModes')) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                'wrong merge modes')
        toggle='merge'
        orders=merge_soak.verify(samples)['orders']
    elif 'planeModes' in data or 'routeModes' in data:
        from tools.perf import plane_soak
        route='routeModes' in data
        key='route' if route else 'plane'
        require(data[key+'Modes']=={'A':'off','B':'on'} and 'threadModes' not in data and
                not (route and 'planeModes' in data) and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                f'wrong {key} modes')
        toggle=key+'s'
        orders=plane_soak.verify(samples,route=route)['orders']
    elif 'threadModes' in data:
        require(data['threadModes']=={'A':'off','B':'on'} and
                all(data.get(k)=='on' for k in ('scanModes','stateModes','inlineModes')),
                'wrong thread modes')
        toggle='threads'
        orders=reference_soak.verify(samples,threads=True)['orders']
    elif 'inlineModes' in data:
        require(data['inlineModes']=={'A':'off','B':'on'} and data.get('scanModes')=='on' and
                data.get('stateModes')=='on','wrong inline modes')
        toggle='inline'
        orders=reference_soak.verify(samples,inline=True)['orders']
    elif 'stateModes' in data:
        require(data['stateModes']=={'A':'off','B':'on'} and data.get('scanModes')=='on','wrong state modes')
        toggle='states'
        orders=reference_soak.verify(samples,states=True)['orders']
    elif 'scanModes' in data:
        toggle='scan'
        require(data['scanModes']=={'A':'off','B':'on'},'wrong scan modes')
        orders=reference_soak.verify(samples)['orders']
    else:
        constant_soak.coverage(samples,math=True)
        orders=quick_soak.order_summaries(samples,False)
    return dict(toggle=toggle,**paired(samples,orders))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reports',type=Path,nargs='+')
    for path in cli.parse_args().reports:
        print(json.dumps(dict(report=path.name,**report(json.loads(path.read_bytes())))))
