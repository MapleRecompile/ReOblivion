"""Continue from the fifth F5 and verify both MQ01 patrol tutorials and the scripted save."""
import argparse
import json
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.interior_path import interior_grid, route
from tools.analyze.pe import REPORT, ROOT, require
from tools.image.source import open_source
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_cavern import prompt_summary
from tools.trace_dungeon_restore import dungeon_restore
from tools.trace_passage import gear_sound, number, reopen, run, slots


def patrol_path(image,*,tripwire=False):
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x380bd)
    path=route(grid,(-366,-13,44),(4384,6144,64))[:31 if tripwire else 10]
    require(form==0x3b511 and path[0]==19 and path[9]==31 and len(path)==(31 if tripwire else 10) and
            (not tripwire or path[-1]==11),'wrong patrol grid')
    return [[i,*map(round,grid[0][i])] for i in path]


def approach(leg,path):
    reached,keys=leg['reached'],leg['keys']
    rows,trail=leg['changes'],leg['trail']
    require(4<=len(reached)<len(path) and
            all(p['node']==i and math.hypot(p['x']-x,p['y']-y)<=48 and abs(p['z']-z)<100
                for p,(i,x,y,z) in zip(reached,path[1:])) and
            all(a['n']<b['n'] for a,b in zip(reached,reached[1:])),'wrong patrol approach')
    require(keys and len(keys)%2==0 and all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])) and
            100<keys[0][0]<reached[0]['n'] and reached[-1]['n']<=keys[-1][0],'invalid patrol movement')
    require(rows[0]['n']==100 and rows[0]['mq']==76 and rows[-1]['mq']==82 and
            all(number(r['id'])==0x380bd and not r['playerState'] and not r['patrolState'] and
                r['cg']==30 and r['kills']==rows[0]['kills'] and r['mq'] in (76,80,82) and
                r['mq'] in r['stages'] for r in rows) and
            all(a['n']<b['n'] and a['mq']<=b['mq'] for a,b in zip(rows,rows[1:])) and
            1004 in rows[-1]['menus'] and not {1001,1007,1008,1009,1011}.intersection(rows[-1]['menus']),
            'patrol interrupted')
    require(trail[0]['n']==100 and trail[-1]['n']==1100 and
            math.dist(trail[0]['patrol'],[147,883,-287])<20 and
            math.dist(trail[0]['patrol'],trail[-1]['patrol'])>100 and
            math.dist([trail[-1][k] for k in ('x','y','z')],[755,300,-292])<175,'missing patrol motion')
    prompts=prompt_summary(rows,1100,[(80,leg['sneak']),(82,leg['eye'])])
    require(keys[-1][0]<=prompts[0]['opened'] and prompts[0]['closed']<leg['down'] and
            leg['up']==leg['down']+2 and leg['crouchPolls']==2 and leg['up']<prompts[1]['opened'],
            'invalid sneak toggle')
    return dict(grid='0x0003B511',patrol='0x0003B526',waypoints=len(reached),walkPolls=leg['polls'],
                tutorials=prompts,down=leg['down'],up=leg['up'],crouchPolls=leg['crouchPolls'],
                finalPosition=[round(trail[-1][k],2) for k in ('x','y','z')])


def patrol_report(b,path,*,tripwire=False):
    trip=approach(b['sneak'],path[:10])
    gate=b['playerResult']['gate']
    require([r for r in gate['stages'] if not tripwire or r['n']<=1100]==[dict(n=0,cg=30,mq=76)]+[
        dict(n=p['opened'],cg=30,mq=p['stage']) for p in trip['tutorials']],'unexpected patrol stages')
    for prompt in trip['tutorials']:
        effect=gear_sound(gate['audio'],prompt['clicked'],prompt['closed']+1,(40000,0x10883,32397),channels=2)
        require(effect.get('naturalEnd'),'missing tutorial audio completion')
        prompt['effect']=effect
    return trip


def check(saved,current,path,work,*,tripwire=False,save=False):
    b=current['build']
    report=dungeon_restore(saved,current,from_cavern=True,sneak=True,tripwire=tripwire,save_tripwire=save)
    trip=patrol_report(b,path,tripwire=tripwire)
    report['approach']=trip
    writes=[r for r in b['saveIO']['events'] if r['op']=='WriteFile']
    report['autosave']=dict(swap=b['saveRotation'][1]['swap'],bytes=slots(b)[False],
                            writes=sum(not r['quick'] for r in writes),rotated=True)
    if tripwire:
        from tools.trace_tripwire import crossing
        report['tripwire']=crossing(b,path)
    if save:
        from tools.trace_tripwire import saved_state
        report['save']=saved_state(b,writes)
    report['reopened']=reopen(work,current)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the fifth F5 build')
    parser.add_argument('--from-tripwire',action='store_true',help='Continue from the sixth F5')
    parser.add_argument('--tripwire-walk',action='store_true',help='continue past the chained mace trap')
    parser.add_argument('--save-tripwire',action='store_true',help='press F5 beyond the swinging maces')
    parser.add_argument('--cache-checkpoint',action='store_true',help='retain verified sixth quicksave privately')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    require(not args.cache_checkpoint or args.save_tripwire,'cache requires --save-tripwire')
    tripwire=args.tripwire_walk or args.save_tripwire
    require(not (args.from_tripwire and tripwire),'cannot replay the entrance from the far side')
    path=None if args.from_tripwire else patrol_path(os.environ['REOBLIVION_IMAGE'],tripwire=tripwire)
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-patrol-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,cavern=not args.from_tripwire,
                                 tripwire=args.from_tripwire)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_cavern=not args.from_tripwire,
                    sneak=path,tripwire=tripwire,save_tripwire=args.save_tripwire,from_tripwire=args.from_tripwire)
        if args.from_tripwire:
            report=dungeon_restore(saved,current,from_tripwire=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,tripwire=tripwire,save=args.save_tripwire)
        if args.cache_checkpoint:
            dungeon_checkpoint(ROOT/'build/passage-cache',work,current['build']['wasmSha256'],current,tripwire=True)
    if args.report:
        name='tripwire-restore' if args.from_tripwire else 'tripwire-save' if args.save_tripwire else 'tripwire' if tripwire else 'sneak'
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
