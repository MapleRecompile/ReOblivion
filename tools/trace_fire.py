"""Replay the detour from the sixth F5, stopping before the log trap."""
import argparse
import json
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.interior_path import interior_grid, route, intersects
from tools.analyze.pe import REPORT, ROOT, require
from tools.image.source import open_source
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_dungeon_restore import dungeon_restore
from tools.trace_passage import number, reopen, run

FIRE=(2536,1664,-237,160)


def fire_path(image):
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x380bd)
    ids=route(grid,(2085,1654,-292),(4384,6144,64),[FIRE])[:7]
    require(form==0x3b511 and ids==[11,225,226,59,227,62,65],'unexpected fire detour')
    return [[i,*map(round,grid[0][i])] for i in ids]


def crossing(leg,path):
    rows,keys,steps=leg['trail'],leg['keys'],leg['reached']
    require([r['n'] for r in rows]==list(range(100,1051)) and
            all(number(r['id'])==0x380bd and r['cg']==30 and r['mq']==82 and r['hud']
                and r['dead']==r['fire']==r['rolling']==0 for r in rows),'interrupted fire detour')
    pos=[(r['x'],r['y'],r['z']) for r in rows]
    require(all(not intersects(a,b,FIRE) for a,b in zip(pos,pos[1:])),'fire exclusion crossed')
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=1000 and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'invalid fire movement')
    require(len(steps)==len(path)-1 and all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and 100<=s['n']<1000 and
                math.dist(pos[s['n']-100][:2],(x,y))<32 and abs(pos[s['n']-100][2]-z)<65
                for s,(node,x,y,z) in zip(steps,path[1:])) and
            all(math.dist(point,path[-1][1:])<80 for point in pos[-50:]),'missed fire detour waypoint')
    return dict(reached=steps,walkPolls=leg['polls'],samples=len(rows),fireActivated=False,logsTriggered=False,
                minimumSampleDistance=round(min(math.dist(p,FIRE[:3]) for p in pos),2),
                exclusionRadius=FIRE[-1],finalPosition=[round(v,2) for v in pos[-1]])


def check(saved,current,path,work):
    report=dungeon_restore(saved,current,from_tripwire=True,fire=True)
    report['detour']=crossing(current['build']['fire'],path)
    report['reopened']=reopen(work,saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the sixth F5 build')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=fire_path(os.environ['REOBLIVION_IMAGE'])
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-fire-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,tripwire=True)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_tripwire=True,fire=path)
        report=check(saved,current,path,work)
    if args.report:
        (REPORT/'passage-fire-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
