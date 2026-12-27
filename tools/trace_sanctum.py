"""Follow the escort from the birthsign save to the Sanctum door."""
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
from tools.trace_ambush import voices
from tools.trace_dungeon_restore import dungeon_restore
from tools.trace_gear_restore import dungeon_demand
from tools.trace_passage import number, reopen, run, slots


def sanctum_path(image):
    with open_source(Path(image),image=True) as source:
        form,(points,edges)=interior_grid(source,0x22288)
    require(form==0x164b3 and len(points)==297,'unexpected Subterrane grid')
    ids=route((points,edges),points[71],points[275])
    require(len(ids)==55 and ids[34:38]==[180,181,182,183],'unexpected Sanctum approach')
    # Two pairs of overlapping nodes cause a double back in the NPC grid.
    del ids[36:38]
    return [[i,*map(round,points[i])] for i in ids]


def movement(leg,path):
    keys,steps,trail=leg['keys'],leg['reached'],leg['trail']
    end=4200
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=end-50 and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'missing Sanctum walk input')
    require(len(steps)==len(path)-1 and
            all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and keys[0][0]<s['n']<=keys[-1][0] and
                math.hypot(s['x']-x,s['y']-y)<54 and abs(s['z']-z)<78
                for s,(node,x,y,z) in zip(steps,path[1:])) and
            [p['n'] for p in trail]==list(range(100,end+1,10)),
            'incomplete Sanctum route')
    last=steps[-1]
    return dict(grid='0x000164B3',waypoints=len(steps),walkPolls=leg['polls'],arrival=last['n'],
                position=[round(last[k],2) for k in ('x','y','z')])


def encounter(leg,enter=False):
    cutoff=leg['door']['down'] if enter else 4200
    rows=[r for r in leg['changes'] if r['n']<=cutoff]
    require(rows and rows[0]['n']==100 and rows[0]['cg']==50 and
            rows[0]['dead'][:3]==[0]*3 and rows[-1]['cg']==54 and
            all(a['n']<b['n'] and a['cg']<=b['cg'] for a,b in zip(rows,rows[1:])) and
            all(number(r['id'])==0x22288 and r['cg'] in (50,52,54) and r['mq']==82 and
                not r['playerState'] and r['kills']==17 and 1004 in r['menus'] and
                not {1001,1007,1008,1009,1011}.intersection(r['menus']) and len(r['dead'])==9
                for r in rows),'invalid Sanctum escort')
    stages={}
    for r in rows:
        stages.setdefault(r['cg'],r['n'])
    # The proximity script can advance from 52 to 54 in one update.
    unlock=next(r for r in rows if r['cg']==54)
    emperor=unlock.get('emperor')
    source='unlock frame'
    if not emperor:
        # Early traces sampled actors every ten frames. Only combine
        # those with the exact player position if the actor stood still.
        near=[p for p in leg['trail'] if abs(p['n']-stages[54])<10 and p.get('actors')]
        require(near and near[0]['n']<=stages[54]<=near[-1]['n'] and near[0]['actors'][2] and
                near[0]['actors'][2]==near[-1]['actors'][2],'missing emperor near unlock')
        emperor=near[0]['actors'][2]
        source='matching adjacent rounded samples'
    gap=math.dist([unlock[k] for k in 'xyz'],emperor)
    require(gap<500,'emperor out of reach')
    exits={}
    for i,actor in enumerate(('glenroy','baurus','emperor')):
        departed=None
        for r in rows:
            if r['dead'][i] is None and departed is None:
                departed=r['n']
            require((departed is None and r['dead'][i]==0) or
                    (departed is not None and r['cg']==54 and r['dead'][i] is None),'lost escort before unlock')
        exits[actor]=departed
    if not enter:
        require(all(exits.values()) and number(leg['trail'][-1]['target'])==0x226a2,
                'escort or player failed to reach exit')
    enemies=[]
    for i,ref in enumerate((0x1774a,0x17734,0x1772e,0x1770c,0x17752,0x17754),3):
        states={}
        for r in rows:
            v=r['dead'][i]
            if v in states:
                require(v==next(reversed(states)),'assassin state regressed')
            else:
                states[v]=r['n']
        # The two assassins beyond the archer can stay at their spawn
        # while the emperor already waits at the exit (stage 52).
        require(list(states) in ([2],[1,2],[0,1,2],[5,0,1,2]) or
                (i>=7 and list(states) in ([5,0],[5,0,1],[0],[0,1])),
                'invalid assassin state sequence')
        enemies.append(dict(ref=f'0x{ref:08X}',initial=rows[0]['dead'][i],
                            final=rows[-1]['dead'][i],dead=states.get(2)))
    return dict(stages=stages,distanceAtUnlock=round(gap,2),actorPositionSource=source,departedBeforePlayer=exits,
                assassins=enemies,playerKills=rows[-1]['kills'])


def transition(leg):
    door=leg['door']
    down=door['down']
    require(door['cg']==54 and number(door['id'])==0x226a2 and 0<door['range']<145 and
            math.isclose(door['range'],math.hypot(door['x']-768,door['y']-6303),abs_tol=1) and
            leg['reached'][-1]['n']<=down and leg['keys'][-1][0]<=down and
            door['up']==down+2 and door['space'] and all(down<=n<=door['up'] for n in door['space']),
            'invalid Sanctum activation')
    rows=[r for r in leg['changes'] if r['n']>down]
    loading=next((r['n'] for r in rows if 1007 in r['menus']),0)
    entered=next((r for r in rows if number(r['id'])==0x22282),None)
    def pos(r):
        return [r[k] for k in 'xyz']
    # The two interiors have the same fog RGB. The destination cell,
    # XTEL landing and reverse door must be verified independently.
    require(loading and entered and math.dist(pos(entered),(2812.34,7463.91,-1184.023))<2 and
            all(not r['playerState'] and r['kills']==17 and r['mq']==82 and
                (r['n']<entered['n'] or number(r['id'])==0x22282) for r in rows),
            'wrong Sanctum destination')
    hud=next((r['n'] for r in rows if r['n']>loading and r['n']>=entered['n'] and
              1004 in r['menus'] and not {1001,1007,1008,1009,1011}.intersection(r['menus'])),0)
    final=leg['trail'][-6:]
    require(entered['n']<=leg.get('firstFog',0)<=hud and leg.get('fogClears',0)>0 and
            1004 in rows[-1]['menus'] and 1007 not in rows[-1]['menus'] and len(final)==6 and
            all(r['n']>=hud and number(r['id'])==0x22282 and number(r['back'])==0x1cb91 and
                list(map(number,r['escort']))==[0x32a16,0x32a17,0x32a18] and
                math.dist(pos(r),pos(entered))<60 for r in final),'missing Sanctum HUD, escort or reverse door')
    require(rows[-1]['dead'][:3]==[0]*3 and rows[-1]['cg']>=58,'escort failed to regroup')
    return dict(door='0x000226A2',reverseDoor='0x00022812',cell='0x00022282',
                down=down,up=door['up'],polls=door['space'],range=round(door['range'],2),
                entered=entered['n'],loading=loading,firstFog=leg['firstFog'],fogClears=leg['fogClears'],hud=hud,
                stages={r['cg']:r['n'] for r in reversed(rows)},escortSurvivors=3,
                finalPosition=[round(v,2) for v in pos(final[-1])])


def route_audio(audio,arrival=None):
    # DirectSound can receive a Play at minimum gain, then an explicit
    # Stop and final Release one tick later. Never count it as heard.
    cancelled=[]
    audible=[]
    for i,e in enumerate(audio):
        if not (e['type']=='play' and e['n']>=100 and e['volume']==-10000 and not e['loop'] and
                e['channels']==1 and number(e['frames'])%1152==0):
            audible.append(e)
            continue
        events=[a for a in audio[i+1:] if a['id']==e['id']][:2]
        require(e['rate']==44100 and e['bits']==16 and e['offset']==0 and e['peak']>0 and
                number(e['active'])>0 and len(events)==2 and [a['type'] for a in events]==['stop','dispose'] and
                e['n']<=events[0]['n']==events[1]['n']<=e['n']+1 and
                0<number(events[0]['remainingFrames'])<number(e['frames']) and events[1]['remainingFrames']==0,
                'unexplained muted voice')
        cancelled.append(dict(play=e['n'],stop=events[0]['n'],volume=e['volume'],frames=number(e['frames'])))
    clips=voices(audible,100)
    if arrival is not None:
        require(any(c['n']>=arrival['hud'] and c.get('end')=='ended' for c in clips) and
                any(e['type']=='play' and e['n']>=arrival['entered'] and e['loop'] and e['volume']>-10000 and
                    number(e['active'])>number(e.get('skippedActive',0)) for e in audio),
                'missing Sanctum speech or ambience')
    return dict(count=len(clips),naturalEnds=sum(c.get('end')=='ended' for c in clips),
                guestStops=[c for c in clips if c.get('remaining')],cancelledAtMinimumGain=cancelled,
                restoredFrames=sum(c['restoredFrames'] for c in clips),
                pendingAtLastFrame=sum('end' not in c for c in clips))


def checkpoint(b,arrival):
    leg=b['sanctum']
    save=leg['save']
    rows=save['samples']
    state=leg['changes'][-1]
    require(save['down']==4205 and save['up']==4207 and [r['n'] for r in rows]==[4205,4250,4350] and
            all(number(r['id'])==0x22282 and number(r['back'])==0x1cb91 and 58<=r['cg']<=68 and
                r['cg']==state['cg'] and r['mq']==82 and r['kills']==17 and
                number(r['sign'])==0x1fd91 and {76,80,82}.issubset(r['stages']) and
                all(r[k]==b['passage']['samples'][-1][k] for k in ('items','stages')) and
                1004 in r['menus'] and not {1001,1007,1008,1009,1011,1032}.intersection(r['menus']) and
                math.dist(r['player'],arrival['finalPosition'])<2 for r in rows),'invalid Sanctum checkpoint')
    return dict(down=save['down'],up=save['up'],bytes=slots(b)[True],state=rows[0])


def check(saved,current,path,work,enter=False,save=False):
    report=dungeon_restore(saved,current,from_sign=True,sanctum=True,enter_sanctum=enter,save_sanctum=save)
    b=current['build']
    leg=b['sanctum']
    report['walk']=movement(leg,path)
    report['escort']=encounter(leg,enter)
    if enter:
        report['transition']=transition(leg)
        report['doorPages']=dungeon_demand(b,report['transition'])
    report['voices']=route_audio(b['playerResult']['gate']['audio'],report.get('transition'))
    if save:
        report['save']=checkpoint(b,report['transition'])
    report['reopened']=reopen(work,current if save else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source checkpoint build')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--enter-sanctum',action='store_true')
    parser.add_argument('--save-sanctum',action='store_true')
    parser.add_argument('--cache-checkpoint',action='store_true',help='keep the tenth F5 privately')
    parser.add_argument('--from-sanctum',action='store_true',help='read the tenth F5 in a new process')
    args=parser.parse_args()
    enter=args.enter_sanctum or args.save_sanctum
    require(not args.cache_checkpoint or args.save_sanctum,'cache requires --save-sanctum')
    require(not (enter and args.from_sanctum),'conflicting Sanctum modes')
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=None if args.from_sanctum else sanctum_path(os.environ['REOBLIVION_IMAGE'])
    folder=ROOT/'build/passage-cache'
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-sanctum-') as work:
        saved=dungeon_checkpoint(folder,work,key,sign=not args.from_sanctum,sanctum=args.from_sanctum)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sign=not args.from_sanctum,
                    sanctum=path,enter_sanctum=enter,save_sanctum=args.save_sanctum,from_sanctum=args.from_sanctum)
        if args.from_sanctum:
            report=dungeon_restore(saved,current,from_sanctum=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,enter,args.save_sanctum)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,sanctum=True)
    if args.report:
        name=('sanctum-restore' if args.from_sanctum else 'sanctum-save' if args.save_sanctum else
              'sanctum' if enter else 'sanctum-approach')
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
