"""Walk the assassin's passage to the bottom of the Imperial Sewers ladder."""
import argparse
import json
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.accept_sanctum_audio import SEWER_PCM
from tools.analyze.interior_path import interior_grid, route
from tools.analyze.pe import REPORT, ROOT, require
from tools.image.source import open_source
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_cavern import door_ranges
from tools.trace_dungeon_restore import dungeon_restore
from tools.trace_gear_restore import dungeon_demand
from tools.trace_passage import gear_sound, number, reopen, run, slots


def sewer_path(image):
    with open_source(Path(image),image=True) as source:
        form,(points,edges)=interior_grid(source,0x22282)
    require(form==0x32a71 and len(points)==183,'unexpected Sanctum grid')
    # The shortest linked route hits the barred gate. The secret wall
    # opened during the assassination. Test the gap between the two grids
    # on foot, without adding an edge to the original navigation graph.
    first=route((points,edges),points[108],points[182])
    second=route((points,edges),points[116],points[144])
    require(first==[108,109,181,182] and 116 not in edges[182] and len(second)==20 and
            second[13:15]==[135,139],'unexpected secret passage')
    return [[i,*map(round,points[i])] for i in first+second]


def passage(leg,path):
    steps,keys,trail=leg['reached'],leg['keys'],leg['trail']
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=2550 and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'incomplete passage movement')
    require(21<=len(steps)<=len(path) and
            all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and math.hypot(s['x']-x,s['y']-y)<48 and abs(s['z']-z)<78
                for s,(node,x,y,z) in zip(steps,path)) and
            [r['n'] for r in trail]==list(range(100,2601,10)),'incomplete secret passage')
    jumps=leg['jumps']
    require(len(jumps)<=3 and all(steps[2]['n']<j['down']<steps[3]['n'] and j['up']==j['down']+2 and
            j['polls']==[j['down'],j['down']+1] for j in jumps),'wrong jump input at the sill')
    return dict(waypoints=len(steps),walkPolls=leg['polls'],jumps=[j['down'] for j in jumps],
                secretWall=steps[3]['n'],corridor=steps[4]['n'])


def activation(action,reference,*,limit=140):
    require(action and number(action['id'])==reference and action['up']==action['down']+2 and
            action['space']==[action['down'],action['down']+1] and 0<action['range']<limit,
            'invalid sewer door input')
    return dict(id=f'0x{reference:08X}',down=action['down'],range=round(action['range'],2))


def exit_door(leg):
    door=activation(leg.get('door'),0x2282e)
    rows=leg['changes']
    used=next((r['n'] for r in rows if not r['key']['count']),None)
    opened=next((r['n'] for r in rows if r['open']),None)
    prompt=leg['door'].get('message')
    require(used and opened and prompt and door['down']<used<=prompt['n']==leg['door'].get('click')<opened and
            number(prompt['callback'])==0x4ae820 and number(prompt['ref'])==0x2282e and
            prompt['buttons']==[4] and prompt['hover'] and prompt['focus']==1 and
            any(r['n']==used and 1001 in r['menus'] for r in rows) and
            all(number(r['key']['id'])==0x1e702 and r['key']['count']==int(r['n']<used) and
                not r['key']['equipped'] for r in rows),'wrong sewer key usage')
    return dict(door,consumed=used,confirmed=prompt['n'],opened=opened)


def transition(leg,door):
    hatch=activation(leg.get('hatch'),0x270e2)
    rows=leg['changes']
    loading=next((r['n'] for r in rows if 1007 in r['menus']),None)
    entered=next((r for r in rows if number(r['id'])==0x272f2),None)
    # The new cell can own the player one Present before the loading screen.
    require(loading and entered and door['opened']<hatch['down']<min(loading,entered['n']) and
            loading<=entered['n']+1 and
            math.dist([entered[k] for k in 'xyz'],[-2595.823,1077.309,6877.335])<2,
            'wrong sewer destination')
    hud=next((r for r in rows if r['n']>loading and r['n']>=entered['n'] and 1004 in r['menus'] and
              not {1001,1007,1008,1009,1011}.intersection(r['menus'])),None)
    require(hud and number(hud['ladder'])==0x28f3e and
            entered['n']<=leg.get('firstFog',0)<=hud['n'] and leg.get('fogClears',0)>0 and
            all(a['n']<b['n'] for a,b in zip(rows,rows[1:])) and
            all(r['cg']==88 and r['mq']==84 and r['next']==20 and r['completed']==[10,20] and
                r['kills']==rows[0]['kills'] for r in rows) and
            all(not r['playerState'] and number(r['amulet']['id'])==0x250a0 and
                r['amulet']['count']==1 and not r['amulet']['equipped'] and
                (r['n']<entered['n'] or number(r['id'])==0x272f2) for r in rows) and
            all(number(r['id'])==0x272f2 for r in leg['trail'][-6:]),'missing sewer HUD or return ladder')
    return dict(hatch,loading=loading,entered=entered['n'],hud=hud['n'],cell='0x000272F2',
                ladder='0x000666B7',firstFog=leg['firstFog'],fogClears=leg['fogClears'],position=[round(entered[k],3) for k in 'xyz'])


def sewer_audio(audio,door,hatch):
    start=hatch['down']
    effects={
        'key':gear_sound(audio,door['down']-1,door['down']+2,SEWER_PCM['key']),
        'enter':gear_sound(audio,start-1,start+2,SEWER_PCM['enter']),
        'arrive':gear_sound(audio,hatch['entered'],hatch['hud']+1,SEWER_PCM['arrive'])}
    loops=[e for e in audio if e['n']>=hatch['entered'] and e['type']=='play' and e['loop'] and
           e['volume']>-10000 and number(e['active'])>number(e.get('skippedActive',0))]
    require(loops and all(e.get('naturalEnd') for e in effects.values()),'missing sewer effects or ambience')
    return dict(effects=effects,audibleLoopStarts=len(loops))


def checkpoint(b):
    save=b['sewer']['save']
    rows=save['samples']
    initial=b['passage']['samples'][0]
    require(save['down']==2450 and save['up']==2452 and [s['n'] for s in rows]==[2450,2500,2600] and
            all(number(s['id'])==0x272f2 and number(s['back'])==0x28f3e and
                1004 in s['menus'] and not {1001,1007,1008,1009,1011}.intersection(s['menus']) and
                number(s['key']['id'])==0x1e702 and not s['key']['count'] and not s['key']['equipped'] and
                all(s[k]==initial[k] for k in ('mq','cg','sign','profession','next','active','completed',
                                              'amulet','items','stages','kills')) and
                math.dist(s['player'],[-2596,1077,6875])<8 and math.dist(s['player'],rows[0]['player'])<2
                for s in rows),'invalid sewer save')
    return dict(down=save['down'],up=save['up'],state=rows[0],writes=b['saveIO']['writes'],
                bytes=slots(b)[True],rotated=True)


def check(saved,current,path,work,save=False):
    report=dungeon_restore(saved,current,from_sanctum=True,from_key=True,sewer=True,save_sewer=save)
    b=current['build']
    leg=b['sewer']
    report['walk']=passage(leg,path)
    report['door']=exit_door(leg)
    report['hatch']=transition(leg,report['door'])
    report['doorPages']=dungeon_demand(b,report['hatch'])
    report['audio']=sewer_audio(b['playerResult']['gate']['audio'],report['door'],report['hatch'])
    report['doorRanges']=door_ranges(b,report['doorPages'],section='sewer')
    if save:
        report['save']=checkpoint(b)
    report['reopened']=reopen(work,current if save else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source checkpoint build')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--save-sewer',action='store_true')
    mode.add_argument('--from-sewer',action='store_true')
    mode.add_argument('--repeat',action='store_true',help='record a separate door demand comparison')
    parser.add_argument('--cache-checkpoint',action='store_true')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    require(not args.cache_checkpoint or args.save_sewer,'cache requires --save-sewer')
    path=None if args.from_sewer else sewer_path(os.environ['REOBLIVION_IMAGE'])
    folder=ROOT/'build/passage-cache'
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-sewer-') as work:
        saved=dungeon_checkpoint(folder,work,key,exit_key=not args.from_sewer,sewer=args.from_sewer)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sanctum=True,
                    from_key=True,sewer=path,save_sewer=args.save_sewer,from_sewer=args.from_sewer)
        if args.from_sewer:
            report=dungeon_restore(saved,current,from_sanctum=True,from_key=True,from_sewer=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,args.save_sewer)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,sewer=True)
    if args.report:
        suffix='-restore' if args.from_sewer else '-save' if args.save_sewer else '-repeat' if args.repeat else ''
        (REPORT/f'passage-sewer{suffix}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
