"""Locate exclusive Worker samples inside the late outdoor import peak."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf.chrome_cpu import capture


def instrument(routes):
    name='/tests/host/exterior_soak.mjs'
    mime,read=routes[name]
    anchor='/tools/perf/spike_anchor.mjs'
    routes[anchor]=(mime,lambda:b'''export function sampleAnchor(start) {
  const begin=performance.now();
  let end=begin;
  while (end-begin<10) end=performance.now();
  return [begin-start,end-start];
}''')
    code="import {sampleAnchor} from '"+anchor+"';\n"+read().decode()
    changes=[
        ('let measure,swapped=false','let spike;\n  let measure,swapped=false'),
        ('    frame++;','''    frame++;
    if (!spike && at-start>=91000) {
      spike={first:frame,begin:at-start};
      console.profile('walk-spike');
      spike.armed=performance.now()-start;
      spike.leading=sampleAnchor(start);
    } else if (spike && !spike.last && at-start>=117000) {
      spike.last=frame;
      spike.end=at-start;
      spike.trailing=sampleAnchor(start);
      console.profileEnd('walk-spike');
      spike.closed=performance.now()-start;
    }'''),
        ('yieldMs:parked});','yieldMs:parked,spike});')]
    for old,new in changes:
        require(code.count(old)==1,'missing spike marker '+old)
        code=code.replace(old,new)
    routes[name]=(mime,lambda:code.encode())
    return routes


def segment(profile,lo,hi):
    require(0<=lo<hi<=profile['elapsedUs'],'slice outside CPU profile')
    hits=Counter()
    for at,index in profile['ticks']:
        if lo<=at<hi:
            require(type(index) is int and 0<=index<len(profile['labels']),'unknown sample id')
            hits[tuple(profile['labels'][index])]+=1
    require(hits.total()>0,'empty CPU slice')
    kinds=Counter()
    for (kind,_),n in hits.items():
        kinds[kind]+=n
    top=[[kind,name,n] for (kind,name),n in hits.most_common(30)]
    return dict(startUs=lo,endUs=hi,samples=hits.total(),hits=dict(kinds),top=top)


def alignment(spike,profile):
    # The console calls can include V8 bookkeeping. Use two short,
    # uniquely labelled functions inside the profile as clock anchors.
    stamps=[t/1000 for t,index in profile['ticks']
            if profile['labels'][index]==['js','spike_anchor.mjs']]
    mid=profile['elapsedUs']/2000
    limits=[]
    for field,group in [('leading',[t for t in stamps if t<mid]),
                        ('trailing',[t for t in stamps if t>=mid])]:
        begin,end=spike[field]
        require(len(group)>=3 and 0<end-begin<50 and max(group)-min(group)>=1,
                f'incomplete {field} CPU anchor ({len(group)} hits)')
        # Allow one millisecond for sampling and timer quantization.
        limits.append((begin-min(group)-1,end-max(group)+1))
    low=max(x[0] for x in limits)
    high=min(x[1] for x in limits)
    require(0<=high-low<15,f'inconsistent CPU anchors {limits}')
    return low,high


def summarize(result,profile,interval):
    data=result['reload']
    rows=data['soak']
    last=rows[-1]
    peak=last['imports']['peak']
    spike=last['spike']
    require(len(rows)==5 and profile['interval']==interval and
            rows[-2]['frame']<spike['first']<peak['frame']<=spike['last']<=last['frame'] and
            91000<=spike['begin']<=spike['armed']<117000<=spike['end']<=spike['closed'],
            'import peak outside late profile')
    low,high=alignment(spike,profile)
    frame=peak['frame']
    demand=next((row for row in last['demand']['rows'] if row[0]==frame),None)
    require(demand and abs(peak['ms']*1000-demand[1])<=1 and peak['ms']>100,'missing long import peak')
    # Use only the interior common to all feasible clock alignments.
    start=peak['endMs']-peak['ms']
    lo=round((start-low+1)*1000)
    hi=round((peak['endMs']-high-1)*1000)
    require(hi-lo>50000,'short peak interior')
    before=segment(profile,lo-1000000,lo-100000)
    during=segment(profile,lo,hi)
    after=segment(profile,hi+100000,hi+1000000)
    return dict(wasm=data['wasmSha256'],browser=data['browser'],movement=data['movement'],
                musicUnderruns=data['music']['underruns'],spike=spike,interval=interval,
                originBoundsMs=[low,high],profileUs=profile['elapsedUs'],peak=peak,demand=demand,
                before=before,during=during,after=after)


def run(image,chrome,key,build,interval):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        result,profiles=capture(chrome,interval,lambda launcher:
            exterior.check(image,launcher,key,soak=120,dispatch=build,poll_soak=True,
                           frame_io=True,import_spikes=True),expected=1)
    return summarize(result,profiles[0],interval)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--interval',type=int,choices=(100,173,500),default=100)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.interval)
    with args.output.open('x') as output:
        output.write(json.dumps(report,indent=2)+'\n')
    print(report['peak']['frame'],report['peak']['ms'],report['during']['hits'])
