"""Walk from the eighth F5 into the second Mythic Dawn ambush."""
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
from tools.trace_dungeon_restore import dungeon_restore
from tools.trace_passage import number, reopen, run


def ambush_path(image):
    with open_source(Path(image),image=True) as source:
        form,(points,edges)=interior_grid(source,0x22288)
    require(form==0x164b3 and len(points)==297,'unexpected Subterrane grid')
    # The two one-way drops are not edges usable by walking NPCs.
    ids=[]
    for start,end in ((0,17),(18,44),(85,83)):
        ids.extend(route((points,edges),points[start],points[end]))
    require(len(ids)==24 and ids[10:12]==[17,18] and ids[18:20]==[44,85],'wrong ambush approach')
    return [[i,*map(round,points[i])] for i in ids]


def movement(leg,path):
    keys,steps,trail=leg['keys'],leg['reached'],leg['trail']
    duration=3900 if 'meeting' in leg else 3300
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=duration-50 and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'wrong ambush walking input')
    # Detection at stage 40 ends the walk anywhere inside the trigger.
    # Later nodes in the room are only needed if the guards have not seen us.
    seen=next((r for r in leg['changes'] if r['cg']==40),None)
    # Reference 000C7606 scales the TrigZone01 bounds (MODB 309.19)
    # by 2.5. Detection may interrupt steering in midair above node 85.
    require(seen and math.dist([seen[k] for k in ('x','y','z')],(1395,5072,-944))<310*2.5 and
            18<=len(steps)<len(path) and steps[-1]['n']<=seen['n'] and
            all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and keys[0][0]<s['n']<=keys[-1][0] and
                math.hypot(s['x']-x,s['y']-y)<54 and abs(s['z']-z)<78
                for s,(node,x,y,z) in zip(steps,path[1:])) and
            [p['n'] for p in trail]==list(range(100,duration+1,10)),
            'incomplete ambush route')
    drops=[]
    for top,bottom in ((17,18),(44,85)):
        a=next(p for p in steps if p['node']==top)
        b=next((p for p in steps if p['node']==bottom),seen)
        # A waypoint can be reached while still falling. Confirm landing
        # independently against the lower floor, not the steering radius.
        _,x,y,z=next(row for row in path if row[0]==bottom)
        land=next((p for p in trail if a['n']<p['n']<=b['n']+30 and
                   math.hypot(p['x']-x,p['y']-y)<115 and abs(p['z']-z)<24),None)
        require(land and a['z']-land['z']>110,'missing ledge drop')
        drops.append(dict(top=top,bottom=bottom,depart=a['n'],land=land['n'],height=round(a['z']-land['z'],2)))
    return dict(grid='0x000164B3',waypoints=len(steps),walkPolls=leg['polls'],arrival=steps[-1]['n'],drops=drops)


def encounter(leg,route):
    rows=leg['changes']
    require(rows and rows[0]['n']==100 and rows[0]['dead']==[0]*5 and
            all(number(r['id'])==0x22288 and not r['playerState'] and r['mq']==82 and
                len(r['dead'])==5 and r['dead'][2:]==[0,0,0] and 1007 not in r['menus'] and
                r['kills']==rows[0]['kills'] for r in rows) and
            all(a['n']<b['n'] and a['cg']<=b['cg'] for a,b in zip(rows,rows[1:])),
            'invalid ambush actors or cell')
    stages={}
    for r in rows:
        stages.setdefault(r['cg'],r['n'])
    # 36 and 38 need not survive a whole Present before detection.
    require([s for s in stages if s<=42 and s not in (36,38)]==[30,32,34,40,42] and
            route['drops'][0]['depart']<=stages[32]<=route['drops'][0]['land'] and
            route['drops'][1]['depart']<stages[40] and route['drops'][1]['land']<=stages[40]+30 and
            rows[-1]['dead']==[2,2,0,0,0],'incomplete ambush stages')
    deaths=[]
    for i,ident in enumerate((0x176ff,0x17708)):
        states=[r['dead'][i] for r in rows]
        require(states==sorted(states) and set(states)=={0,1,2},'invalid assassin death')
        dying,dead=[next(r['n'] for r in rows if r['dead'][i]==v) for v in (1,2)]
        require(stages[34]<=dying<dead and dying<stages[40],'wrong ambush timing')
        deaths.append(dict(actor=f'0x{ident:08X}',dying=dying,dead=dead))
    return dict(stages=stages,assassins=deaths,escortSurvivors=3,playerKills=rows[-1]['kills'])


def voices(audio,first):
    clips=[]
    for i,e in enumerate(audio):
        if e['type']!='play' or e['n']<first or e['loop'] or e['channels']!=1 or number(e['frames'])%1152:
            continue
        require(e['rate']==44100 and e['bits']==16 and e['volume']>-10000 and e['peak']>0 and
                number(e['active'])>0 and e['offset']==0,'silent or late ambush voice')
        follow=iter(a for a in audio[i+1:] if a['id']==e['id'])
        end=next(follow,None)
        item=dict(n=e['n'],frames=number(e['frames']),restoredFrames=number(e.get('restoredFrames',0)))
        if end:
            left=number(end.get('remainingFrames',0))
            require(end['type'] in ('stop','ended','dispose') and end['n']>=e['n'],'invalid voice lifetime')
            if left:
                release=next(follow,None)
                require(end['type']=='stop' and 0<left<item['frames'] and release and
                        release['type']=='dispose' and release['n']==end['n'] and release['remainingFrames']==0,
                        'voice lost before disposal')
            item.update(end=end['type'],at=end['n'],remaining=left)
        clips.append(item)
    require(any(c.get('end')=='ended' for c in clips),'no completed ambush voice')
    return clips


def meeting(leg,fight,clips):
    action=leg['meeting']
    stages=fight['stages']
    rows=leg['changes']
    require({42,43,44}.issubset(stages) and all(1008 not in r['menus'] for r in rows),
            'missing birthsign conversation or opened pickpocket inventory')
    down=action['down']
    require(number(action['ref'])==0x32a18 and 0<action['distance']<145 and
            stages[42]<=action['stand']==action['standUp']-2<down==action['up']-2 and
            action['control']==[action['stand'],action['stand']+1] and
            sorted(set(action['polls']))==[down,down+1] and leg['keys'][-1][0]<=down,
            'invalid approach to the emperor')
    events=action['events']
    clicks=[e for e in events if e['type']=='click']
    require(len(clicks)==1 and clicks[0]['id']==101 and clicks[0]['count']==3 and
            events[-1]['type']=='closed' and events[-1]['cg']==43 and
            all(a['n']<b['n'] for a,b in zip(events,events[1:])) and
            all(number(e['speaker'])==0x32a18 for e in events if e['type']=='menu'),
            'wrong birthsign dialogue choice')
    opened,clicked,closed=events[0]['n'],clicks[0]['n'],events[-1]['n']
    require(down<opened<=down+3 and opened<clicked<stages[43]<=closed<stages[44] and
            any(e['type']=='menu' and e['state']==1 and e['topics']==2 and e['n']==clicked-10 for e in events) and
            any(e['type']=='menu' and e['state']==2 and e['topics']==1 and clicked<e['n']<stages[43]
                for e in events) and
            any(r['n']==opened and 1009 in r['menus'] for r in rows) and
            any(r['n']==closed and 1009 not in r['menus'] for r in rows) and
            any(r['cg']==44 and 1032 in r['menus'] for r in rows),'unconfirmed emperor reply')
    def speech(a,b):
        group=[c for c in clips if a<=c['n']<b]
        require(len(group)==3 and all(c.get('end')=='ended' and c['n']<c['at']<=b and
                c['remaining']==0 for c in group) and
                all(x['at']<=y['n'] for x,y in zip(group,group[1:])),'incomplete emperor speech')
        return group
    return dict(stand=action['stand'],down=down,up=action['up'],ref='0x00032A18',
                distance=round(action['distance'],2),opened=opened,choice=clicks[0],
                greeting=speech(opened,clicked),reply=speech(clicked,closed),closed=closed,
                birthsignMenu=stages[44])


def check(saved,current,path,work,*,meet=False):
    report=dungeon_restore(saved,current,from_subterrane=True,ambush=True,meet_emperor=meet)
    b=current['build']
    leg=b['ambush']
    report['route']=movement(leg,path)
    fight=report['encounter']=encounter(leg,report['route'])
    audio=b['playerResult']['gate']['audio']
    clips=voices(audio,fight['stages'][32])
    require(any(c['n']<fight['stages'][34] and c.get('end')=='ended' for c in clips) and
            any(c['n']>=fight['stages'][40] and c.get('end')=='ended' for c in clips),
            'missing pre- or post-combat speech')
    report['voiceBuffers']=dict(count=len(clips),naturalEnds=sum(c.get('end')=='ended' for c in clips),
                                guestStops=[c for c in clips if c.get('remaining')],
                                restored=sum(c['restoredFrames'] for c in clips),
                                pendingAtLastFrame=sum('end' not in c for c in clips))
    if meet:
        report['meeting']=meeting(leg,fight,clips)
    else:
        require(not leg['dialogue'] and leg['changes'][-1]['cg']==42 and
                all(1004 in row['menus'] and not set(row['menus']).intersection({1001,1009,1011})
                    for row in leg['changes']),'unexpected ambush menu')
    report['reopened']=reopen(work,saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the eighth F5 build')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--meet-emperor',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=ambush_path(os.environ['REOBLIVION_IMAGE'])
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-ambush-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,subterrane=True)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_subterrane=True,
                    ambush=path,meet_emperor=args.meet_emperor)
        report=check(saved,current,path,work,meet=args.meet_emperor)
    if args.report:
        name='emperor' if args.meet_emperor else 'ambush'
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
