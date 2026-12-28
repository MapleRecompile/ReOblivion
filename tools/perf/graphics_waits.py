"""Separate guest graphics wakeups from the acceptance runner's own readbacks."""
import argparse
from collections import Counter
import json
from pathlib import Path
from statistics import median

from tools.accept_exterior import wake_summary
from tools.analyze.pe import require
from tools.perf.long_frames import add_boundary, windows


def analyze(reloads):
    counts=Counter()
    sites={}
    checkpoints=[]
    for reload in reloads:
        samples=reload['soak']
        require(reload['resolution']=='1920x1080','expected 1080p exterior reports')
        counts['trials']+=1
        for i,start,end,demand,_,_,boundary in windows(samples):
            counts.update(windows=1,frames=end-start)
            if not boundary:
                continue
            add_boundary(Counter(),boundary,demand.get(start+1))
            if i==1:
                require(boundary['readbackMs']==0,'initial checkpoint cannot include a prior readback')
                continue
            # The cost of verifying images at the previous checkpoint belongs
            # to the first interval here. The last readback is outside timing.
            counts.update(measuredFrames=end-start,measuredMs=samples[i]['timing']['ms'])
            checkpoints.append(boundary)
        for wake in wake_summary(samples):
            symbol=wake['symbol']
            if symbol.startswith('@com!IDirect3D'):
                label=symbol+' @ '+hex(wake['site'])
                sites.setdefault(label,Counter()).update(count=wake['count'],us=wake['totalUs'])
    require(counts['frames']>0,'empty reports')
    us=sum(site['us'] for site in sites.values())
    result=dict(totals=counts,graphicsWakeSites=sites,graphicsWakeUsPerFrame=us/counts['frames'])
    if checkpoints:
        frames,ms=counts['measuredFrames'],counts['measuredMs']
        total=sum(b['readbackMs'] for b in checkpoints)
        def first(exclude=None):
            values=[b['firstMs']-(b[exclude] if exclude else 0) for b in checkpoints]
            return dict(medianMs=median(values),over50=sum(x>50 for x in values))
        result['boundary']=dict(windows=len(checkpoints),readbackMs=total,
            readbackMedianMs=median(b['readbackMs'] for b in checkpoints),
            fps=frames*1000/ms,withoutReadbackFps=frames*1000/(ms-total),
            raw=first(),withoutReadback=first('readbackMs'),withoutProgress=first('progressMs'),
            withoutSetup=first('setupMs'))
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reports',type=Path,nargs='+')
    paths=cli.parse_args().reports
    require(len({p.resolve() for p in paths})==len(paths),'duplicate reports')
    print(json.dumps(analyze(json.loads(p.read_bytes())['reload'] for p in paths),indent=2))
