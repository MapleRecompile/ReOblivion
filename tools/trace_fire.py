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


def crossing(leg,path,*,push=False,save=False,loot=False):
    loot=loot or save
    rows,keys,steps=leg['trail'],leg['keys'],leg['reached']
    end=2250 if loot else 2100 if push else 1050
    chest=leg.get('chest',{})
    if loot:
        require(chest.get('opened') and chest.get('closed') and chest['opened']<chest['closed'],
                'missing health chest interface')
    warnings=[]
    if loot:
        from tools.trace_camp import tutorials
        for section in ('approach','guard'):
            if section in leg:
                notices=tutorials(leg[section])
                if section=='approach':
                    require(not leg[section]['attacks'] and all(w['closed']<chest['down'] for w in notices),
                            'unexpected attack or late prompt on chest approach')
                warnings.extend(notices)
    def visible(row):
        return row['hud'] or loot and chest['opened']<=row['n']<chest['closed'] or any(
            w['opened']<=row['n']<w['closed'] for w in warnings)
    require([r['n'] for r in rows]==list(range(100,end+1)) and
            all(number(r['id'])==0x380bd and r['cg']==30 and r['mq']==82 and visible(r)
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
            all(math.dist(point,(4645,1510,-464))<165 if loot else math.dist(point,path[-1][1:])<80
                for point in pos[-50:]),'missed fire detour waypoint')
    return dict(reached=steps,walkPolls=leg['polls'],samples=len(rows),tutorials=warnings,fireActivated=False,logsTriggered=bool(rows[-1]['rolling']),
                minimumSampleDistance=round(min(math.dist(p,FIRE[:3]) for p in pos),2),
                exclusionRadius=FIRE[-1],finalPosition=[round(v,2) for v in pos[-1]])


# Locked Sound archive. A fatal blow can replace an in-flight injured
# voice with the death voice before the injured clip ends.
INJURED=((27123,27100,32137),(41803,41745,32142))
DEATH=((43903,43863,32616),(50127,49365,32768))


def effect_id(event):
    return tuple(number(event[k]) for k in ('frames','active','peak'))


def death_replacement(audio,index,end,fallen):
    play=audio[index]
    if not end or end['type']!='stop' or effect_id(play) not in INJURED:
        return False
    if not (0<number(end.get('remainingFrames',0))<=number(play['frames']) and
            play['n']<=end['n'] and any(abs(end['n']-r['dying'])<=2 for r in fallen)):
        return False
    stopped=audio.index(end,index+1)
    # DirectSound Stop, release and replacement are in the same Present.
    if stopped+2>=len(audio):
        return False
    release,death=audio[stopped+1:stopped+3]
    return (release['type']=='dispose' and release['id']==play['id'] and
            release['n']==end['n']==death['n'] and death['type']=='play' and not death['loop'] and
            death['id']!=play['id'] and effect_id(death) in DEATH)


def log_summary(build,*,live=False):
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
    survivors=[]
    impact=[r for r in changes if r['n']<=reduced]
    for index,ref in enumerate(('0x0003B518','0x0003B51A')):
        if live and all(r['dead'][index]==0 for r in impact):
            survivors.append(ref)
            continue
        dying,dead=transitions([r['dead'][index] for r in changes],[0,1,2])
        distance=max(math.dist(log['positions'][0]['actors'][index],p['actors'][index])
                     for p in log['positions'] if p['n']>=run)
        require(run<=dying<reduced and distance>50,'runner did not move before falling')
        fallen.append(dict(ref=ref,dying=dying,dead=dead,maxDisplacement=round(distance,2)))
    require(fallen and all(r['kills']==changes[0]['kills'] for r in (impact if live else changes)),
            'unexpected player kill credit or no impact')
    # Simultaneous impacts need not have distinct voices. Verify every
    # actual buffer through completion, including repeated collision sounds.
    ends={}
    plays=voices=0
    replaced=[]
    for i in reversed(range(len(audio))):
        e=audio[i]
        if e['type']=='play' and roll<=e['n']<=reduced and not e['loop']:
            end=ends.get(e['id'])
            if live and death_replacement(audio,i,end,fallen):
                replaced.append(dict(play=e['n'],stop=end['n'],frames=number(e['frames']),
                                     remaining=number(end['remainingFrames'])))
            else:
                require(end and end['type']=='ended' and end['remainingFrames']==0 and end['n']>=e['n'],
                        'interrupted log sequence sound')
                plays+=1
            if effect_id(e) in DEATH:
                require(any(abs(e['n']-a['dying'])<=2 for a in fallen),'misaligned goblin death')
                voices+=1
        ends[e['id']]=e
    require(voices,'missing goblin death audio')
    return dict(down=down,up=log['up'],range=round(log['aim'][-1]['range'],2),roll=roll,dust=dust,
                settled=settled,run=run,reduced=reduced,fallen=fallen,playerKills=impact[-1]['kills'],
                effect=effect,completedOneShots=plays,deathVoices=voices,
                **(dict(survivors=survivors,replacedInjuries=replaced) if live else {}))


def chest_loops(audio,opened,closed,*,prior_audio=()):
    # Clocks restart at each leg. Retain only the last active playback
    # for each DirectSound id without comparing earlier frame numbers.
    playing={}
    for event in prior_audio:
        if event['type']=='play':
            playing[event['id']]=event
        elif event['type'] in ('stop','dispose','ended'):
            playing.pop(event['id'],None)
    carried=dict(playing)
    paused={}
    for event in audio:
        if event['n']>closed:
            break
        key=event['id']
        if event['type']=='play':
            playing[key]=event
        elif event['type'] in ('stop','dispose','ended'):
            prior=playing.pop(key,None)
            if event['n']==opened and event['type']=='stop' and prior and prior['loop']:
                paused[key]=prior
    require(paused,'no paused chest ambience')
    audible=0
    for key,prior in paused.items():
        resumed=playing.get(key)
        require(resumed and resumed['n']==closed and resumed['loop'] and
                all(resumed[k]==prior[k] for k in ('rate','channels','bits','frames','active','peak')) and
                0<=number(resumed['offset'])<number(prior['frames']) and
                resumed.get('positionOrigin',{}).get('method')=='SetCurrentPosition',
                'lost or changed chest ambience')
        if resumed['volume']>-10000 and number(resumed['active'])>0:
            audible+=1
    require(audible,'silent chest ambience')
    result=dict(paused=len(paused),resumed=len(paused),audible=audible)
    if carried:
        result['carried']=sum(carried.get(k) is v for k,v in paused.items())
    return result


def chest_defense(leg,audio,logs):
    from tools.trace_camp import tutorials
    from tools.trace_passage import gear_sound
    guard=leg['guard']
    rows=guard['changes']
    attacks=guard['attacks']
    require(rows and rows[0]['n']==leg['chest']['closed'] and
            all(r['cg']==30 and r['mq']==82 and not r['playerState'] and 82 in r['stages'] and
                1004 in r['menus'] and not {1001,1007,1008,1009}.intersection(r['menus']) for r in rows) and
            all(a['n']<b['n'] and a['kills']<=b['kills'] for a,b in zip(rows,rows[1:])) and
            rows[0]['kills']==logs['playerKills'] and
            rows[-1]['kills']==logs['playerKills']+len(logs['survivors']),'unexpected chest defense')
    require(all(rows[0]['n']<=e['n']<2090 and 0<e['range']<154 and
                number(e['id']) in [number(ref) for ref in logs['survivors']] for e in attacks) and
            all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])), 'wrong chest target or attack timing')
    fallen=[]
    for i,ref in enumerate(('0x0003B518','0x0003B51A')):
        changes=[(r['n'],r['dead'][i]) for j,r in enumerate(rows) if not j or rows[j-1]['dead'][i]!=r['dead'][i]]
        if ref not in logs['survivors']:
            require(changes==[(rows[0]['n'],2)],'log victim returned')
            continue
        require([v for _,v in changes]==[0,1,2],'missing runner defeat')
        dying,dead=changes[1][0],changes[2][0]
        require(any(number(e['id'])==number(ref) and e['n']<dying for e in attacks),'runner fell without attack')
        clips=[effect_id(e) for e in audio if e['type']=='play' and abs(e['n']-dying)<=2 and effect_id(e) in DEATH]
        require(len(clips)==1,'missing runner death sound')
        sound=gear_sound(audio,dying-2,dying+3,clips[0])
        require(sound.get('naturalEnd'),'interrupted runner death sound')
        fallen.append(dict(ref=ref,dying=dying,dead=dead,sound=sound))
    return dict(attacks=len(attacks),defeated=fallen,tutorials=tutorials(guard),playerKills=rows[-1]['kills'])


def chest_summary(build,*,live=False,prior_audio=()):
    from tools.trace_passage import slots, gear_sound
    leg=build['fire']
    chest=leg['chest']
    down,opened,closed=chest.get('down'),chest.get('opened'),chest.get('closed')
    # Opening a container can poll DirectInput a second time within one Present.
    polls=chest['space']
    require(down and leg['reached'][-1]['n']<down and chest['aim'] and chest['aim'][-1]['n']==down and
            number(chest['aim'][-1]['target'])==0x51d72 and 0<chest['aim'][-1]['range']<142 and
            polls==sorted(polls) and set(polls)=={down,down+1} and chest.get('up')==down+2,'wrong chest input')
    probe=chest.get('probe',{})
    click=chest.get('click')
    require(opened and click and closed and down<opened<=click-16<click<closed<2105 and
            number(probe['actor'])==0x51d72 and probe['direction'] and chest['button']==32,
            'wrong chest transfer')
    changes=chest['changes']
    before=changes[0]['count']
    require(changes[0]['n']<=down and all(a['n']<b['n'] for a,b in zip(changes,changes[1:])) and
            any(r['n']==opened and 1008 in r['menus'] for r in changes) and
            any(r['n']==closed and 1008 not in r['menus'] for r in changes) and
            all((r['source'],r['count'])==((3,before) if r['n']<=click else (0,before+3))
                for r in changes),'wrong potion counts')
    if live:
        require('save' not in leg,'unexpected live chest save')
        rows=chest['samples']
    else:
        save=leg['save']
        require((save['down'],save['up'])==(2105,2107),'wrong chest save')
        rows=save['samples']
    require([r['n'] for r in rows]==[2105,2150,2250] and
            all(r['chest']==dict(rolling=2,destroyed=True,runners=[2,2],source=0,count=before+3)
                and number(r['id'])==0x380bd and r['mq']==82 and r['cg']==30 and
                r['kills']==leg['logs']['changes'][-1]['kills'] and
                math.dist(r['player'],rows[0]['player'])<2 and 1004 in r['menus'] and 1008 not in r['menus']
                for r in rows),'wrong chest checkpoint')
    audio=build['playerResult']['gate']['audio']
    effects=[gear_sound(audio,down,opened+2,(46491,43768,18550)),
             gear_sound(audio,click,closed+1,(43705,42911,30512))]
    require(all(e.get('naturalEnd') for e in effects),'incomplete chest sounds')
    # This wall-time span is between two observed audio events. It includes
    # any delay in opening the UI and is not a GPU or a network measurement.
    play=next(e for e in audio if e['type']=='play' and e['n']==effects[0]['n'] and number(e['frames'])==46491)
    pause=next(e for e in audio if e['type']=='stop' and e['n']==opened)
    elapsed=pause['ms']-play['ms']
    intervals=build['pageReuse']['firstUse']['intervals'][-2250:]
    checkpoint=dict(state=rows[0]) if live else dict(save=dict(
        down=save['down'],up=save['up'],bytes=slots(build)[True],state=rows[0]))
    return dict(effects=effects,ambience=chest_loops(audio,opened,closed,prior_audio=prior_audio),spacePolls=polls,
                openSoundToFirstStopMs=round(elapsed,2),pagesUntilMenu=sum(intervals[down:opened]),
                down=down,up=chest['up'],opened=opened,clicked=click,closed=closed,button=32,
                ref='0x00051D72',potion='0x00009310',before=before,after=before+3,source=0,
                **checkpoint)


def check(saved,current,path,work,*,push=False,save=False,loot=False):
    report=dungeon_restore(saved,current,from_tripwire=True,fire=True,push_logs=push,save_chest=save,loot_chest=loot)
    report['detour']=crossing(current['build']['fire'],path,push=push,save=save,loot=loot)
    if push:
        report['logs']=log_summary(current['build'],live=loot)
    if loot:
        b=current['build']
        report['defense']=chest_defense(b['fire'],b['playerResult']['gate']['audio'],report['logs'])
    if save or loot:
        report['chest']=chest_summary(current['build'],live=loot)
    report['reopened']=reopen(work,current if save else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source checkpoint build')
    parser.add_argument('--push-logs',action='store_true',help='push the log pile and descend to the chests')
    chest=parser.add_mutually_exclusive_group()
    chest.add_argument('--loot-chest',action='store_true',help='rehearse looting and defense without F5')
    chest.add_argument('--save-chest',action='store_true',help='push logs, loot healing chest and press F5')
    parser.add_argument('--cache-checkpoint',action='store_true',help='retain verified seventh F5 privately')
    parser.add_argument('--from-chest',action='store_true',help='Continue from the seventh F5')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    push=args.push_logs or args.save_chest or args.loot_chest
    require(not args.cache_checkpoint or args.save_chest,'cache requires --save-chest')
    require(not (push and args.from_chest),'cannot push the logs from the bottom of the ramp')
    path=None if args.from_chest else fire_path(os.environ['REOBLIVION_IMAGE'],push=push)
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-fire-') as work:
        folder=ROOT/'build/passage-cache'
        saved=dungeon_checkpoint(folder,work,key,tripwire=not args.from_chest,chest=args.from_chest)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_tripwire=not args.from_chest,
                    fire=path,push_logs=push,save_chest=args.save_chest,loot_chest=args.loot_chest,from_chest=args.from_chest)
        if args.from_chest:
            report=dungeon_restore(saved,current,from_chest=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,push=push,save=args.save_chest,loot=args.loot_chest)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,chest=True)
    if args.report:
        name='chest-restore' if args.from_chest else 'chest-loot' if args.loot_chest else 'chest-save' if args.save_chest else 'logs' if push else 'fire'
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
