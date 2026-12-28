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
from tools.trace_passage import gear_sound, number, reopen, run, slots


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
    duration=8200 if 'guard' in leg else 6150 if 'sign' in leg else 3900 if 'meeting' in leg else 3300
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
    events=action['events']
    require(events and stages[42]<=action['stand']==action['standUp']-2<events[0]['n'] and
            action['control']==[action['stand'],action['stand']+1],'invalid stand input')
    down=action.get('down')
    if down is None:
        # His greeting package can start before the next steering tick.
        frame=next(p for p in leg['trail'] if p['n']>=events[0]['n'])
        distance=math.dist([frame[k] for k in ('x','y','z')],frame['actors'][4])
        require(not action['polls'] and 'up' not in action and distance<250 and
                leg['keys'][-1][0]<=events[0]['n'],'unconfirmed automatic greeting')
    else:
        distance=action['distance']
        require(number(action['ref'])==0x32a18 and 0<distance<145 and
                action['standUp']<down==action['up']-2 and down<events[0]['n']<=down+3 and
                sorted(set(action['polls']))==[down,down+1] and leg['keys'][-1][0]<=down,
                'invalid approach to the emperor')
    clicks=[e for e in events if e['type']=='click']
    close=next((r for r in rows if r['n']>events[0]['n'] and 1009 not in r['menus']),None)
    require(len(clicks)==1 and clicks[0]['id']==101 and clicks[0]['count']==3 and
            close and close['cg']==43 and (events[-1]['type']!='closed' or events[-1]['n']==close['n']) and
            all(a['n']<b['n'] for a,b in zip(events,events[1:])) and
            all(number(e['speaker'])==0x32a18 for e in events if e['type']=='menu'),
            'wrong birthsign dialogue choice')
    opened,clicked,closed=events[0]['n'],clicks[0]['n'],close['n']
    require(opened<clicked<stages[43]<=closed<stages[44] and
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
    return dict(stand=action['stand'],down=down,up=action.get('up'),ref='0x00032A18',
                distance=round(distance,2),opened=opened,choice=clicks[0],
                greeting=speech(opened,clicked),reply=speech(clicked,closed),closed=closed,
                birthsignMenu=stages[44])


def birthsign(leg,fight):
    sign=leg['sign']
    clicks=sign['clicks']
    stages=fight['stages']
    require([c['kind'] for c in clicks]==['select','done','confirm'] and
            [c['id'] for c in clicks]==[99,4,5] and
            len(sign['forms'])==13 and {number(v) for v in sign['forms']}==set(range(0x1fd91,0x1fd9e)) and
            number(sign['chosen'])==number(sign['selected'])==number(sign['applied']['id']) and
            sign['chosen'] in sign['forms'] and number(sign['callback'])==0x5c6470,
            'wrong birthsign selection')
    select,done,confirm=(c['n'] for c in clicks)
    rows=leg['changes']
    require(stages[44]<=sign['opened']<select<done<confirm<sign['applied']['n'] and
            any(done<r['n']<=confirm and {1032,1001}.issubset(r['menus']) for r in rows) and
            rows[-1]['cg']>=45 and 1004 in rows[-1]['menus'] and
            not {1001,1008,1032}.intersection(rows[-1]['menus']),'incomplete birthsign confirmation')
    return dict(form=f"0x{number(sign['chosen']):08X}",options=13,opened=sign['opened'],
                select=select,done=done,confirm=confirm,applied=sign['applied']['n'],stage=rows[-1]['cg'])


def after_sign(leg,fight,clips):
    events=leg['sign']['events']
    clicks=[e for e in events if e['type']=='click']
    stages=fight['stages']
    require([c['count'] for c in clicks]==[1,2,1,1] and all(c['id']==101 for c in clicks) and
            all(number(e['speaker'])==0x32a18 for e in events if e['type']=='menu') and
            all(a['n']<b['n'] for a,b in zip(events,events[1:])) and
            events[-1]['type']=='closed' and events[-1]['cg']==45 and 45 in stages and 50 in stages and
            leg['sign']['applied']['n']<events[0]['n']<clicks[0]['n']<stages[45]<=clicks[1]['n'] and
            events[-1]['n']<stages[50],'unconfirmed post-birthsign dialogue')
    bounds=[events[0]['n'],*[e['n'] for e in clicks],events[-1]['n']]
    groups=[]
    for a,b,expected in zip(bounds,bounds[1:],(1,1,3,4,2)):
        group=[c for c in clips if a<=c['n']<b]
        require(len(group)==expected and all(c.get('end')=='ended' and c['n']<c['at']<=b and
                c['remaining']==0 for c in group),'incomplete post-birthsign speech')
        groups.append([c['frames'] for c in group])
    return dict(opened=bounds[0],replies=bounds[1:-1],closed=bounds[-1],voiceFrames=groups,
                escortStage50=stages[50])


def sign_audio(sign,audio):
    # The two panel transitions have a shared longer stereo effect.
    # Identify each button by its own sample signature and click time.
    signatures={'select':(37248,61822,32393),'done':(40000,67715,32397),
                'confirm':(89856,178509,32767)}
    return {key:gear_sound(audio,sign[key],sign[key]+6,sig,channels=2)
            for key,sig in signatures.items()}


def guard_summary(leg,clips):
    guard=leg['guard']
    events,clicks=guard['events'],guard['clicks']
    require([(c['kind'],c['id']) for c in clicks]==[('reply',101),('goodbye',3)] and
            all(number(e['speaker'])==0x32a17 for e in events),'unexpected guard conversation')
    opened,closed=guard['opened'],guard['closed']
    reply,leave=[c['n'] for c in clicks]
    require(events and opened==events[0]['n'] and leg['sign']['events'][-1]['n']<opened<reply<leave<closed and
            any(r['n']==opened and r['cg']==50 and 1009 in r['menus'] for r in leg['changes']) and
            any(r['n']==closed and 1009 not in r['menus'] for r in leg['changes']) and
            any(opened<e['n']<=reply and e['state']==1 and e['topics']==2 and e['count']==2 for e in events) and
            any(reply<e['n']<=leave and e['state']==1 and e['topics']==2 and e['exit'] for e in events),
            'unconfirmed Baurus response')
    speech=[c for c in clips if opened<=c['n']<closed]
    require([c['frames'] for c in speech]==[200448,173952,137088] and
            all(c.get('end')=='ended' and c['remaining']==0 and c['n']<c['at']<=closed for c in speech) and
            speech[0]['at']<=reply<speech[1]['n'] and speech[-1]['at']<=leave,'interrupted Baurus dialogue')
    start=next(p for p in leg['trail'] if p['n']>=opened)
    final=leg['trail'][-1]
    distances=[round(math.dist(start['actors'][i],final['actors'][i]),2) for i in (2,3,4)]
    require(final['n']>closed and min(distances)>300,'escort did not leave the ambush room')
    return dict(speaker='0x00032A17',opened=opened,reply=reply,goodbye=leave,closed=closed,
                speech=speech,escortDisplacements=distances)


def sign_checkpoint(b):
    leg=b['ambush']
    save=leg['save']
    rows=save['samples']
    final=leg['changes'][-1]
    require(save['down']==8205 and save['up']==8207 and [r['n'] for r in rows]==[8205,8250,8350] and
            all(r['cg'] in (50,52) and r['mq']==82 and number(r['id'])==0x22288 and number(r['back'])==0x2485c
                and number(r['sign'])==number(leg['sign']['applied']['id'])==0x1fd91 and
                all(r[k]==final[k] for k in ('cg','mq','kills','stages')) and r['items']==rows[0]['items'] and
                math.dist(r['player'],rows[0]['player'])<2 and math.dist(r['player'],[1395,5072,-944])<775 and
                1004 in r['menus'] and not {1001,1007,1008,1009,1011,1032}.intersection(r['menus'])
                for r in rows),'invalid ninth quicksave')
    return dict(down=save['down'],up=save['up'],bytes=slots(b)[True],state=rows[0])


def check(saved,current,path,work,*,meet=False,choose=False,save=False):
    report=dungeon_restore(saved,current,from_subterrane=True,ambush=True,meet_emperor=meet,choose_sign=choose,save_sign=save)
    report.update(ambush_summary(current['build'],path,meet=meet,choose=choose,save=save))
    report['reopened']=reopen(work,current if save else saved)
    return report


def ambush_summary(b,path,*,meet=False,choose=False,save=False):
    report={}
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
    if choose:
        report['birthsign']=birthsign(leg,fight)
        report['signAudio']=sign_audio(report['birthsign'],audio)
        report['afterSign']=after_sign(leg,fight,clips)
    if save:
        report['guard']=guard_summary(leg,clips)
        report['save']=sign_checkpoint(b)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source checkpoint build')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--meet-emperor',action='store_true')
    parser.add_argument('--choose-sign',action='store_true',help='select the first listed birthsign and confirm')
    parser.add_argument('--save-sign',action='store_true',help='save after choosing a birthsign')
    parser.add_argument('--cache-checkpoint',action='store_true',help='keep the ninth F5 privately')
    parser.add_argument('--from-sign',action='store_true',help='verify the ninth F5 in a new process')
    args=parser.parse_args()
    choose=args.choose_sign or args.save_sign
    meet=args.meet_emperor or choose
    require(not args.cache_checkpoint or args.save_sign,'cache requires --save-sign')
    require(not (meet and args.from_sign),'invalid birthsign resume mode')
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=None if args.from_sign else ambush_path(os.environ['REOBLIVION_IMAGE'])
    folder=ROOT/'build/passage-cache'
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-ambush-') as work:
        saved=dungeon_checkpoint(folder,work,key,subterrane=not args.from_sign,sign=args.from_sign)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_subterrane=not args.from_sign,
                    ambush=path,meet_emperor=meet,choose_sign=choose,save_sign=args.save_sign,from_sign=args.from_sign)
        if args.from_sign:
            report=dungeon_restore(saved,current,from_sign=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,meet=meet,choose=choose,save=args.save_sign)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,sign=True)
    if args.report:
        name=('birthsign-restore' if args.from_sign else 'birthsign-save' if args.save_sign else
              'birthsign' if choose else 'emperor' if meet else 'ambush')
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
