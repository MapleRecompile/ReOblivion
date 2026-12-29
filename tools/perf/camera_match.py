"""Only report candidate minus reference timing deltas for matched camera runs."""
import argparse
import json
from math import dist,isfinite
from pathlib import Path

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf import approach,opt_soak


def horizontal(a,b):
    points=[p[:2] for p in (a,b)]
    require(all(len(p)==2 and all(type(x) in (int,float) and isfinite(x) for x in p)
                for p in points),'invalid horizontal position')
    return dist(*points)


def compare(reference,candidate):
    reports=(reference,candidate)
    stats=[opt_soak.verify(data)['all'] for data in reports]
    a,b=(data['reload'] for data in reports)
    reasons=[]

    def same(left,right,fields):
        for key in fields:
            if left[key]!=right[key]:
                reasons.append(key)

    same(reference,candidate,('gate','preparedWith'))
    same(a,b,('digests','sizes','browser','resolution','mode','cell','stage','firstScene','before','after'))
    same(a['movement'],b['movement'],('down','up','polls','end'))
    if any(game['fallback'] is not False for game in (a,b)):
        reasons.append('fallback')
    if ('approach' in a)!=('approach' in b):
        reasons.append('approach')
    if len(a['soak'])!=len(b['soak']):
        reasons.append('windows')

    for data in reports:
        game=data['reload']
        if 'approach' in game:
            require(approach.verify(game)==data['summary'].get('approach'),'inconsistent approach summary')
        else:
            require('approach' not in data['summary'],'missing approach record')
        rows=game['soak']
        require(all(isfinite(r['yaw']) for r in rows),'invalid heading')
        # Input frames are relative to each run's own scene origin.
        # Keep inter-run offsets even if one run drifts within a window.
        try:
            timing=exterior.check_images(game,game['movement'],restart=True,pixels=1920*1080)
            require(timing==game['timing'],'inconsistent walk timing')
            exterior.check_soak(game,{i:{} for i in range(len(rows))},data.get('soakSeconds',60),1920*1080)
        except ValueError as error:
            reasons.append(str(error))
        if len({r['yaw'] for r in rows})==1:
            reasons.append('no camera turn')
        if [round(x,3) for x in rows[0]['position'][:2]]!=game['movement']['positions'][-1][:2]:
            reasons.append('walk end')

    start=horizontal(a['movement']['positions'][0],b['movement']['positions'][0])
    pairs=list(zip(a['soak'],b['soak']))
    if any(x['yaw']!=y['yaw'] for x,y in pairs):
        reasons.append('yaw')
    # Entry zero is the start of the timed turn, after the walk.
    xy=[horizontal(x['position'],y['position']) for x,y in pairs]
    maximum=max(start,*xy)
    if maximum>=10:
        reasons.append('horizontal drift')
    result=dict(comparable=not reasons,reasons=reasons,presets=[d['ini']['preset'] for d in reports],
                paced=['approach' in g for g in (a,b)],startXY=start,xy=xy,maxXY=maximum)
    if not reasons:
        # Pooled complete intervals, including warmup and long frames.
        result['delta']={k:stats[1][k]-stats[0][k] for k in
                         ('fps','meanMs','p95Ms','p99Ms','low1Fps','longestMs')}
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reference',type=Path)
    cli.add_argument('candidate',type=Path)
    args=cli.parse_args()
    result=compare(json.loads(args.reference.read_bytes()),json.loads(args.candidate.read_bytes()))
    print(json.dumps(result,separators=(',',':'),allow_nan=False))
