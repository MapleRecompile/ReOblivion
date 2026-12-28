"""Traverse the final sewer from the ladder to the character review gate."""
import argparse
import json
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.accept_sanctum_audio import EXIT_PCM
from tools.analyze.interior_path import interior_grid, route
from tools.analyze.pe import REPORT, ROOT, require
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_dungeon_restore import dungeon_restore, death_sound, RAT_DEATH
from tools.trace_passage import gear_sound, number, reopen, run, slots
from tools.trace_sewer import activation
from tools.image.source import open_source


def escape_path(image):
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x272f2)
    points,edges=grid
    require(form==0x2763a and len(points)==174,'unexpected sewer grid')
    nodes=route((points,edges),points[129],points[0])
    require(len(nodes)==61 and nodes[43:45]==[35,34],'unexpected tunnel route')
    return [[i,*map(round,points[i])] for i in nodes]

def tunnel_walk(leg,path):
    steps,keys,trail=leg['reached'],leg['keys'],leg['trail']
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=leg['exit']['down'] and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'unbalanced sewer movement')
    require(len(path)-2<=len(steps)<=len(path) and
            all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and math.hypot(s['x']-x,s['y']-y)<46 and abs(s['z']-z)<94
                for s,(node,x,y,z) in zip(steps,path)) and
            [s['n'] for s in trail]==list(range(100,6501,10)), 'incomplete sewer path')
    door=activation(leg['door'],0x66686)
    gate=activation(leg['exit'],0x4bed7)
    rows=leg['changes']
    opened=next((s['n'] for s in rows if s['open']),None)
    require(opened and steps[41]['n']<door['down']<opened<=steps[44]['n']<gate['down'] and
            all(s['open']==(s['n']>=opened) for s in rows),'wrong tunnel door sequence')
    return dict(waypoints=len(steps),walkPolls=leg['polls'],door=dict(door,opened=opened),gate=gate)


def encounters(b):
    from tools.trace_camp import DEATH
    leg=b['escape']
    rows,attacks=leg['changes'],leg['attacks']
    refs=[0x666a7,0x66a04,0x66a03,0x66a02]
    require(rows and rows[0]['n']==100 and all(a['n']<b['n'] for a,b in zip(rows,rows[1:])) and
            all(not s['playerState'] and len(s['dead'])==4 and s['passive']==0 and
                number(s['id'])==0x272f2 and s['cg']==88 and s['mq']==84 and
                number(s['amulet']['id'])==0x250a0 and s['amulet']['count']==1 for s in rows),
            'wrong actor, quest or cell state')
    require(all(number(a['id']) in refs and 0<=a['range']<154 and 100<a['n']<leg['exit']['down']
                for a in attacks) and all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])),
            'invalid sewer attack')
    fallen=[]
    for i,ref in enumerate(refs):
        states=[r['dead'][i] for r in rows]
        require(states[0]==0 and states[-1] in (0,2) and all(d in (0,1,2) for d in states) and
                states==sorted(states),'invalid sewer death progression')
        if states[-1]!=2:
            continue
        death=next(r['n'] for r in rows if r['dead'][i])
        hits=[a['n'] for a in attacks if number(a['id'])==ref]
        require(hits and hits[-1]<death,'missing sewer encounter')
        sound=death_sound(b,death,RAT_DEATH if i<2 else DEATH,'sewer')
        fallen.append(dict(ref=f'0x{ref:08X}',attacks=hits,dying=death,sound=sound))
    delta=rows[-1]['kills']-rows[0]['kills']
    require(delta==len(fallen),'wrong sewer kill count')
    return dict(fallen=fallen,killDelta=delta,passiveAlive=True)


def review(leg,extent=(640,480)):
    gate=leg['exit']
    message=leg.get('message')
    opened=next((s['n'] for s in leg['changes'] if 1001 in s['menus']),None)
    require(message and opened and gate['down']<opened<=message['n'] and
            number(message['callback'])==0x4f6a10 and [b['i'] for b in message['buttons']]==[4,5,6,7],
            'wrong exit menu')
    centers=[b['center'] for b in message['buttons']]
    require(all(0<x<extent[0] and 0<y<extent[1] for x,y in centers) and
            all(a[1]<b[1] for a,b in zip(centers,centers[1:])) and
            sum(b['hover'] and b['focus']==1 for b in message['buttons'])==1,
            'unusable exit menu')
    return dict(opened=opened,callback=message['callback'],centers=centers)


def gate_save(b):
    leg=b['escape']
    save=leg['save']
    rows=save['samples']
    before=b['passage']['samples'][0]
    down=save['down']
    require(leg['door']['up']<down and save['up']==down+2 and down+165<=leg['exit']['down'] and
            [s['n']-down for s in rows]==[0,50,150] and
            all(all(s[k]==before[k] for k in ('id','back','mq','cg','stages','items','sign','profession',
                                              'key','amulet','active','next','completed')) and
                s['kills']==leg['changes'][-1]['kills'] and
                1004 in s['menus'] and not {1001,1007,1008,1009,1011}.intersection(s['menus']) and
                math.dist(s['player'],[3735,2048,6892])<25 and math.dist(s['player'],rows[0]['player'])<8
                for s in rows),'invalid sewer gate save')
    return dict(down=down,up=down+2,state=rows[0],bytes=slots(b)[True],rotated=True)


def check(saved,current,path,work,save=False):
    report=dungeon_restore(saved,current,from_sanctum=True,from_key=True,from_sewer=True,escape=True,save_gate=save)
    b=current['build']
    leg=b['escape']
    report['walk']=tunnel_walk(leg,path)
    report['combat']=encounters(b)
    report['review']=review(leg)
    require(not leg.get('click') and 1001 in leg['changes'][-1]['menus'] and
            number(leg['trail'][-1]['target'])==0x4bed7,'unexpected gate dismissal')
    door,gate=leg['door']['down'],leg['exit']['down']
    audio=b['playerResult']['gate']['audio']
    report['effects']=dict(tunnel=gear_sound(audio,door+1,door+4,EXIT_PCM['tunnel']),
                           review=gear_sound(audio,gate-1,gate+3,EXIT_PCM['review'],channels=2))
    require(all(e.get('naturalEnd') for e in report['effects'].values()),'missing sewer sound completion')
    if save:
        report['save']=gate_save(b)
    report['reopened']=reopen(work,current if save else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the ladder checkpoint build')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--save-gate',action='store_true')
    mode.add_argument('--from-gate',action='store_true')
    parser.add_argument('--cache-checkpoint',action='store_true')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    require(not args.cache_checkpoint or args.save_gate,'cache requires --save-gate')
    path=None if args.from_gate else escape_path(os.environ['REOBLIVION_IMAGE'])
    folder=ROOT/'build/passage-cache'
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-escape-') as work:
        saved=dungeon_checkpoint(folder,work,key,sewer=not args.from_gate,gate=args.from_gate)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sanctum=True,
                    from_key=True,from_sewer=True,escape=path,save_gate=args.save_gate)
        if args.from_gate:
            report=dungeon_restore(saved,current,from_sanctum=True,from_key=True,from_sewer=True,from_gate=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,args.save_gate)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,gate=True)
    if args.report:
        suffix='-restore' if args.from_gate else '-save' if args.save_gate else ''
        (REPORT/f'passage-escape{suffix}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
