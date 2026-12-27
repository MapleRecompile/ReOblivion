"""Replay the detour from the sixth F5, optionally pushing the logs and following them downhill."""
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


def fire_path(image,*,push=False):
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x380bd)
    ids=route(grid,(2085,1654,-292),(4384,6144,64),[FIRE])[:7]
    require(form==0x3b511 and ids==[11,225,226,59,227,62,65],'unexpected fire detour')
    if push:
        # The main path passes the logs out of reach. Approach the top
        # of the slope at grid point 69, then return to the outer edge.
        for target in (69,79):
            ids.extend(route(grid,grid[0][ids[-1]],grid[0][target],[FIRE])[1:])
        require(ids[7:]==[68,69,70,71,72,75,76,79],'unexpected log detour')
    return [[i,*map(round,grid[0][i])] for i in ids]


def crossing(leg,path,*,push=False):
    rows,keys,steps=leg['trail'],leg['keys'],leg['reached']
    end=2100 if push else 1050
    require([r['n'] for r in rows]==list(range(100,end+1)) and
            all(number(r['id'])==0x380bd and r['cg']==30 and r['mq']==82 and r['hud']
                and r['dead']==r['fire']==0 and (push or r['rolling']==0) for r in rows),'interrupted fire detour')
    pos=[(r['x'],r['y'],r['z']) for r in rows]
    require(all(not intersects(a,b,FIRE) for a,b in zip(pos,pos[1:])),'fire exclusion crossed')
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=end-50 and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'invalid fire movement')
    require(len(steps)==len(path)-1 and all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and 100<=s['n']<end-50 and
                math.dist(pos[s['n']-100][:2],(x,y))<32 and abs(pos[s['n']-100][2]-z)<65
                for s,(node,x,y,z) in zip(steps,path[1:])) and
            all(math.dist(point,path[-1][1:])<80 for point in pos[-50:]),'missed fire detour waypoint')
    return dict(reached=steps,walkPolls=leg['polls'],samples=len(rows),fireActivated=False,logsTriggered=bool(rows[-1]['rolling']),
                minimumSampleDistance=round(min(math.dist(p,FIRE[:3]) for p in pos),2),
                exclusionRadius=FIRE[-1],finalPosition=[round(v,2) for v in pos[-1]])


def log_summary(build):
    leg=build['fire']
    log=leg['logs']
    changes=log['changes']
    down=log.get('down')
    require(down and log.get('up')==down+2 and len(log['space'])==2 and
            log['space'][1]==log['space'][0]+1 and log['space'][0] in (down,down+1) and
            log['aim'] and log['aim'][-1]['n']==down and number(log['aim'][-1]['target'])==0x3b49e and
            0<log['aim'][-1]['range']<145,'wrong log activation input')
    require(changes and changes[0]['n']==100 and
            all(a['n']<b['n'] for a,b in zip(changes,changes[1:])) and
            all(r['destroyed']==bool(r['rolling']) for r in changes),'invalid log sequence')
    def transitions(values,expected):
        events=[(r['n'],v) for i,(r,v) in enumerate(zip(changes,values)) if not i or values[i-1]!=v]
        require([v for _,v in events]==expected,'incomplete log sequence')
        return [n for n,_ in events[1:]]
    roll,reduced=transitions([r['rolling'] for r in changes],[0,1,2])
    dust,settled=transitions([r['dust'] for r in changes],[0,2,3])
    run,=transitions([r['run'] for r in changes],[0,1])
    require(down<roll<=down+4 and roll<dust<settled<=run<reduced and
            all(r['rolling']==int(r['n']>=roll)+int(r['n']>=reduced) for r in leg['trail']) and
            leg['reached'][7]['n']<=down and reduced<leg['reached'][8]['n'],'wrong log chain order')
    audio=build['playerResult']['gate']['audio']
    from tools.trace_passage import gear_sound
    effect=gear_sound(audio,roll,roll+12,(253873,248221,32768))
    require(effect.get('naturalEnd'),'missing log sound completion')
    fallen=[]
    for index,ref in enumerate(('0x0003B518','0x0003B51A')):
        dying,dead=transitions([r['dead'][index] for r in changes],[0,1,2])
        distance=max(math.dist(log['positions'][0]['actors'][index],p['actors'][index])
                     for p in log['positions'] if p['n']>=run)
        require(run<=dying<reduced and distance>50,'runner did not move before falling')
        fallen.append(dict(ref=ref,dying=dying,dead=dead,maxDisplacement=round(distance,2)))
    require(all(r['kills']==changes[0]['kills'] for r in changes),'unexpected player kill credit')
    # Simultaneous impacts need not have distinct voices. Verify every
    # actual buffer through completion, including repeated collision sounds.
    ends={}
    plays=voices=0
    for e in reversed(audio):
        if e['type']=='play' and roll<=e['n']<=reduced and not e['loop']:
            end=ends.get(e['id'])
            require(end and end['type']=='ended' and end['remainingFrames']==0 and end['n']>=e['n'],
                    'interrupted log sequence sound')
            plays+=1
            if tuple(number(e[k]) for k in ('frames','active','peak')) in ((43903,43863,32616),(50127,49365,32768)):
                require(any(abs(e['n']-a['dying'])<=2 for a in fallen),'misaligned goblin death')
                voices+=1
        ends[e['id']]=e
    require(voices,'missing goblin death audio')
    return dict(down=down,up=log['up'],range=round(log['aim'][-1]['range'],2),roll=roll,dust=dust,
                settled=settled,run=run,reduced=reduced,fallen=fallen,playerKills=changes[-1]['kills'],
                effect=effect,completedOneShots=plays,deathVoices=voices)


def check(saved,current,path,work,*,push=False):
    report=dungeon_restore(saved,current,from_tripwire=True,fire=True,push_logs=push)
    report['detour']=crossing(current['build']['fire'],path,push=push)
    if push:
        report['logs']=log_summary(current['build'])
    report['reopened']=reopen(work,saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the sixth F5 build')
    parser.add_argument('--push-logs',action='store_true',help='push the log pile and descend to the chests')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=fire_path(os.environ['REOBLIVION_IMAGE'],push=args.push_logs)
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-fire-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,tripwire=True)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_tripwire=True,fire=path,push_logs=args.push_logs)
        report=check(saved,current,path,work,push=args.push_logs)
    if args.report:
        name='logs' if args.push_logs else 'fire'
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
