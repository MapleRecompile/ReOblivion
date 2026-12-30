"""Measure exclusive Worker samples before and after the first programmable draw."""
import argparse
from bisect import bisect_left
from collections import Counter
import json
from math import ceil, floor
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import (chrome_cpu, lock_soak, object_list, outdoor_engine, outdoor_io,
                        slow_cpu)
from tools.perf.scalar_soak import SOAK

ENGINE = 'named-object-list'


def install(routes, host, *, base=lock_soak.install, **options):
    slow_cpu.instrument(routes)
    # Under load the sampler can miss most of a 10 ms anchor. Spend a
    # little more time there, outside the intervals used for ranking.
    anchor = '/tools/perf/spike_anchor.mjs'
    kind,load = routes[anchor]
    helper = load()
    require(helper.count(b'end-begin<10')==1,'unexpected anchor')
    routes[anchor] = kind,lambda:helper.replace(b'end-begin<10',b'end-begin<25')
    mime,read = routes[SOAK]
    code = read().decode()
    for old,new in [
        ("console.profile('walk-spike')","console.profile('walk-phases')"),
        ("console.profileEnd('walk-spike')","console.profileEnd('walk-phases')"),
        ('yieldMs:parked,spike});','spike,yieldMs:parked});'),
        ('let spike,lastWait,lastPark;', 'let spike,lastWait,lastPark,firstDraw=-1,drawAt;'),
        ('    const status=drawProgrammable.call(target,packet);','''    if (spike && !spike.last && firstDraw!==frame) {
      firstDraw=frame;
      drawAt=performance.now();
    }
    const status=drawProgrammable.call(target,packet);'''),
        ('      spike.rows.push([frame,','''      spike.rows.push([frame,Math.round((drawAt-start)*1000),''')]:
        require(code.count(old)==1,'missing phase sample hook '+old)
        code = code.replace(old,new)
    routes[SOAK] = mime,lambda:code.encode()
    base(routes,host,**options)


def capture(image,chrome,key,build,interval):
    require(type(interval) is int and 100<=interval<=1000,'invalid sampling interval')
    def run(browser):
        with patch.object(lock_soak,'install',install):
            return outdoor_io.run(image,browser,key,build,engine=ENGINE,timer=True)
    with patch.dict(outdoor_engine.ENGINES,{ENGINE:object_list.FULL}):
        data,profiles = chrome_cpu.capture(chrome,interval,run,expected=4)
    data['phaseProfiles'] = [{k:p[k] for k in ('interval','labels','ticks','elapsedUs')} for p in profiles]
    return data


def interior(profile, bounds, start, stop):
    # Retain only samples on the same side of both boundaries at every
    # feasible alignment, plus a millisecond of guard on either side.
    low,high = bounds
    left = ceil(start-low*1000+1000)
    right = floor(stop-high*1000-1000)
    if right<=left:
        return Counter()
    ticks = profile['ticks']
    a,b = bisect_left(ticks,[left]),bisect_left(ticks,[right])
    return Counter(tuple(profile['labels'][i]) for _,i in ticks[a:b])


def classify(prev,row,profile):
    spike = row['spike']
    original = spike['rows']
    compact = [[n,*rest] for n,_,*rest in original]
    demand = {r[0]:r[1:] for r in row['demand']['rows']}
    # Reuse the full Present and clock checks with the split column removed.
    frames,bounds = slow_cpu.slices(prev,dict(row,spike=dict(spike,rows=compact)),profile,demand)
    parks = {r[0] for r in row['parks']}
    start = round(spike['begin']*1000)
    retained = {}
    for n,(frame,split,end,draws,submit,wait,park) in enumerate(original):
        elapsed,programs,io,yielded = row['frameRows'][frame-prev['frame']-1]
        require(type(split) is int and start<=split<=end-submit+1 and
                programs==draws and abs(elapsed-(end-start))<=2 and
                abs(io-wait)<=1 and abs(yielded-park)<=1,'misaligned first draw')
        if n:
            check = frames[n-1]
            before = interior(profile,bounds,start,split)
            drawing = interior(profile,bounds,split,end-submit)
            require(check['frame']==frame and (before+drawing)<=check['hits'],'sample outside frame')
            retained[frame] = dict(before=before,drawing=drawing,inside=check['hits'].total(),
                                   ordinary=not (io or wait or check['pages'] or frame in parks))
        start = end
    return retained,bounds


def details(counts):
    hits = Counter()
    for (kind,_),n in counts.items():
        hits[kind]+=n
    return dict(samples=counts.total(),active=counts.total()-hits['idle'],hits=dict(hits))


def top(windows,category):
    train = windows[0]+windows[1]
    ordered = sorted((k for k in train if k[0]==category),key=lambda k:(-train[k],k))
    return [[k[1],*[window[k] for window in windows]] for k in ordered[:10]]


def summarize(data, *, first_three=False):
    """Keep the complete trial as the default. A prefix never certifies the last window."""
    profiles = data['phaseProfiles']
    with patch.dict(outdoor_engine.ENGINES,{ENGINE:object_list.FULL}):
        trial = outdoor_io.evidence(data,ENGINE)
    samples = data['reload']['soak']
    peak = data['pathTrial']['mostLocks']['frame']
    require(len(profiles)==4 and len(samples)==5 and len({p['interval'] for p in profiles})==1 and
            100<=profiles[0]['interval']<=1000,'wrong CPU windows')
    phases = dict(before=[],drawing=[])
    groups = []
    burst = None
    for prev,row,p in zip(samples[:-1],samples[1:],profiles,strict=True):
        if first_three and len(groups)==3:
            break
        frames,bounds = classify(prev,row,p)
        ordinary = [f for n,f in frames.items() if f['ordinary'] and n!=peak]
        require(ordinary,'empty phase window')
        groups.append(dict(frames=len(ordinary),boundsMs=bounds,interior=sum(f['inside'] for f in ordinary)))
        if peak in frames:
            burst = {k:details(frames[peak][k]) for k in phases}
        for key,counts in phases.items():
            c = Counter()
            for f in ordinary:
                c.update(f[key])
            require(c and any(k[0]=='zone' for k in c),'no named phase samples')
            counts.append(c)
            groups[-1][key] = details(c)
    ranking = {key:{kind:top(windows,kind) for kind in ('zone','unit','fn','js','router','wasm')}
               for key,windows in phases.items()}
    return dict(timing=trial['timing'],profileWindows=len(groups),omitted=[4] if first_three else [],
                groups=groups,peak=peak,burst=burst,ranking=ranking)


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome','build','output'):
        cli.add_argument('--'+name,type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--interval',type=int,default=500)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data = capture(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.interval)
    with args.output.open('x') as out:
        json.dump(data,out,separators=(',',':'),allow_nan=False)
    print(json.dumps(summarize(data),indent=2))
