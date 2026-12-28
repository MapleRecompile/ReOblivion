"""Continue from the healing chest and follow the upper ledge of the goblin camp."""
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
from tools.trace_passage import number, reopen, run, slots
from tools.trace_tripwire import trap_effect

GOBLINS=(0x3b543,0x3b52f,0x3b52e,0x3b541)
DEATH=((43903,43863,32616),(50127,49365,32768))


def camp_path(image,*,subterrane=False):
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x380bd)
    ids=route(grid,(4538,1430,-482),(4384,6144,64))
    require(form==0x3b511 and len(ids)==39 and ids[0]==79 and ids[7]==240 and
            ids[17]==275 and ids[25]==120 and ids[-1]==199,'unexpected goblin camp route')
    if not subterrane:
        ids=ids[:26]
    return [[i,*map(round,grid[0][i])] for i in ids]


def return_path(image):
    # The western side of the staff fight overlooks the pit. The direct
    # reverse line climbs a cliff. Follow the PGRD ramp back to node 271.
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x380bd)
    ids=route(grid,grid[0][222],grid[0][271])
    require(form==0x3b511 and len(ids)==23 and ids[:3]==[222,149,148] and
            ids[-2:]==[116,271],'unexpected goblin pit return')
    return [[i,*map(round,grid[0][i])] for i in ids]


def check_return(recovery,path):
    rows=recovery['steps']
    start=recovery['start']
    at=next((i for i,p in enumerate(path[:3]) if p[0]==start['node']),None)
    require(start['z']< -600 and at is not None and
            math.dist([start[k] for k in ('x','y','z')],path[at][1:])<200 and
            len(rows)==len(path)-at and start['n']<=rows[0]['n'] and
            all(a['n']<b['n'] for a,b in zip(rows,rows[1:])) and
            all(s['node']==node and math.hypot(s['x']-x,s['y']-y)<54 and abs(s['z']-z)<80
                for s,(node,x,y,z) in zip(rows,path[at:])),'incomplete camp pit return')
    return dict(depart=start['n'],first=start['node'],arrival=rows[-1]['n'],waypoints=len(rows))


def movement(leg,path,*,subterrane=False):
    keys,steps,trail=leg['keys'],leg['reached'],leg['trail']
    end=leg.get('down',0) if subterrane else 6150
    last_frame=leg.get('liveEnd',8700) if subterrane else 6200
    require(last_frame in (8700,12000) if subterrane else 'liveEnd' not in leg,
            'invalid camp duration')
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0]<=end and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'invalid camp movement')
    require(len(steps)==len(path)-1 and all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and 100<=s['n']<=end and
                math.hypot(s['x']-x,s['y']-y)<54 and abs(s['z']-z)<80
                for s,(node,x,y,z) in zip(steps,path[1:])) and
            [r['n'] for r in trail]==list(range(100,last_frame+1,10)) and
            (subterrane or all(math.dist([r[k] for k in ('x','y','z')],path[-1][1:])<95 for r in trail[-5:])),
            'incomplete camp route')
    last=leg['door'] if subterrane else trail[-1]
    return dict(waypoints=len(steps),walkPolls=leg['polls'],arrival=steps[-1]['n'],
                finalPosition=[round(last[k],2) for k in ('x','y','z')])


def spell_effect(audio,n,warning):
    # Combat may cancel the spell. The guest issues Stop then releases that
    # buffer, distinct from the menu pause and resume or the end of its PCM.
    matches=[(i,e) for i,e in enumerate(audio) if e['type']=='play' and n<=e['n']<=n+4 and
             number(e['frames'])==0x22c72]
    if not matches:
        return None
    require(len(matches)==1,'ambiguous spell sound')
    i,play=matches[0]
    following=iter(e for e in audio[i+1:] if e['id']==play['id'])
    stop=next(following,None)
    require(play['offset']==0 and play['rate']==44100 and play['channels']==1 and play['bits']==16 and
            not play['loop'] and number(play['active'])==0x224fe and play['peak']==31270,
            'invalid camp spell signature')
    if play['volume']<=-10000:
        # An initially muted buffer is not evidence of audible spell playback.
        require(stop and stop['type']=='ended' and stop['remainingFrames']==0 and
                stop['n']>play['n'],'unfinished initially muted spell')
        first=play.get('firstNonMuted')
        require(not first or play['n']<=first['n']<=stop['n'] and first['volume']>-10000,
                'invalid spell volume change')
        return dict(n=play['n'],frames=0x22c72,mutedAtStart=True,firstNonMuted=first,
                    endedAt=stop['n'],naturalEnd=True)
    if stop and stop['type']=='stop' and stop.get('remainingFrames'):
        release=next(following,None)
        pause={}
        if release and release['type']=='play':
            offset=0x22c72-number(stop['remainingFrames'])
            require(warning and abs(stop['n']-warning['opened'])<=1 and
                    abs(release['n']-warning['closed'])<=1 and play['n']<stop['n']<release['n'] and
                    0<offset<0x22c72 and number(release['offset'])==offset and release['volume']>-10000 and
                    all(play[k]==release[k] for k in ('frames','active','peak','rate','channels','bits','loop')),
                    'invalid camp spell resume')
            pause=dict(pausedAt=stop['n'],resumedAt=release['n'],resumeOffset=offset)
            stop=next(following,None)
            if not stop or stop['type']!='stop':
                return trap_effect(audio,n,(0x22c72,0x224fe,31270),warning)
            release=next(following,None)
        if release and release['type']=='dispose':
            left=number(stop['remainingFrames'])
            require(0<left<0x22c72-pause.get('resumeOffset',0) and
                    pause.get('resumedAt',play['n'])<stop['n']==release['n'] and
                    release['remainingFrames']==0,'invalid guest spell stop')
            return dict(n=play['n'],frames=0x22c72,guestStop=stop['n'],remainingFrames=left,naturalEnd=False,**pause)
    return trap_effect(audio,n,(0x22c72,0x224fe,31270),warning)


def tutorials(leg):
    rows=leg['changes']
    opened=[(rows[i-1],r) for i,r in enumerate(rows) if i and 1011 in r['menus'] and 1011 not in rows[i-1]['menus']]
    require(1011 not in rows[0]['menus'] and len(opened)==len(leg['notices']),'unhandled camp tutorial')
    results=[]
    for (before,row),notice in zip(opened,leg['notices']):
        stage=notice['stage']
        n=row['n']
        closed=notice.get('closed')
        prompt=notice.get('prompt',{})
        clicks=notice['clicks']
        inventory=stage==36 and leg.get('heal') and leg['heal']['keys'][0][0]<n<leg['heal']['hud']
        require((inventory or stage in (72,73,74)) and set(row['stages'])-set(before['stages'])=={stage} and
                all(stage not in r['stages'] for r in rows if r['n']<n) and
                prompt.get('n')==n and prompt.get('stages')==row['stages'] and
                number(prompt['active'])==0x1e723 and not prompt['callback'] and not prompt['arg'] and
                closed and clicks and n<clicks[0][0]<=clicks[-1][0]<closed and
                notice['button']==1 and notice['payloadMatches'] and
                next((r['n'] for r in rows if r['n']>n and 1011 not in r['menus']),None)==closed,
                'wrong camp tutorial')
        results.append(dict(stage=stage,opened=n,clicked=clicks[-1][0],closed=closed))
    return results


def healing(leg):
    heal=leg['heal']
    keys,clicks,counts=heal['keys'],heal['clicks'],heal['counts']
    require([code for _,code in keys] in (['Tab','Tab'],['Tab','F2','Tab']) and
            100<keys[0][0]<keys[-1][0]==heal['leave']<heal['hud']<=460 and
            heal['hud']<=leg['keys'][0][0] and [count for _,count in counts]==[3,2,1] and
            len(clicks)==2 and counts[0][0]==100 and
            all(number(c['form'])==0x9310 and c['id']>=1001 and
                0<=c['center'][0]<640 and 0<=c['center'][1]<480 and
                max(keys[-2][0],counts[i][0])<c['n']<counts[i+1][0]<heal['leave']
                for i,c in enumerate(clicks)),'invalid healing potion transfer')
    return dict(form='0x00009310',keys=keys,scrolls=len(heal.get('scroll',[])),counts=counts,
                clicks=[c['n'] for c in clicks],hud=heal['hud'])


def drinking_sounds(clicks,audio):
    signatures=((16146,13195,21323),(17937,15539,32768),(16040,13159,22343))
    sounds=[]
    for n in clicks:
        matches=[tuple(number(e[k]) for k in ('frames','active','peak')) for e in audio
                 if e['type']=='play' and n<=e['n']<=n+4 and number(e['frames']) in (16146,17937,16040)]
        require(len(matches)==1 and matches[0] in signatures,'missing swallow sound')
        sounds.append(trap_effect(audio,n,matches[0]))
    require(len(sounds)==2 and sounds[0]['n']<sounds[1]['n'],'invalid healing audio sequence')
    return sounds


def combat(leg,audio):
    rows,attacks,casts=leg['changes'],leg['attacks'],leg['casts']
    require(rows and rows[0]['n']==100 and
            all(number(r['id'])==0x380bd and r['cg']==30 and r['mq']==82 and not r['playerState']
                and len(r['dead'])==4 and 1007 not in r['menus'] for r in rows) and
            all(a['n']<b['n'] and a['kills']<=b['kills'] for a,b in zip(rows,rows[1:])) and
            1004 in rows[-1]['menus'] and not {1001,1008,1009,1011}.intersection(rows[-1]['menus']),
            'interrupted camp battle')
    notices=tutorials(leg)
    def warning(n):
        return next((item for item in notices if item['opened']>=n),None)
    require(attacks and all(number(a['id']) in GOBLINS and 0<=a['range']<154 for a in attacks) and
            all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])),'invalid melee input')
    require(casts and leg['castPolls']==len(casts)*3 and
            all(number(c['id']) in GOBLINS and 175<=c['range']<650 for c in casts) and
            all(b['n']-a['n']>=65 for a,b in zip(casts,casts[1:])),'invalid camp casting')
    # DirectInput can accept a cast key even while the actor is busy.
    # Only a matching Play is evidence that the sound was actually issued.
    sounds=[]
    for cast in casts:
        n=cast['n']
        effect=spell_effect(audio,n,warning(n))
        if effect:
            sounds.append(effect)
    require(any(not s.get('mutedAtStart') for s in sounds),'no camp spell audio')
    fallen=[]
    for i,ref in enumerate(GOBLINS):
        states=[r['dead'][i] for r in rows]
        require(states[0]==0 and states[-1] in (0,2) and states==sorted(states) and
                all(v in (0,1,2) for v in states),'wrong camp death progression')
        if states[-1]!=2:
            continue
        dying=next(r['n'] for r in rows if r['dead'][i])
        dead=next(r['n'] for r in rows if r['dead'][i]==2)
        hits=[a['n'] for a in attacks+casts if number(a['id'])==ref]
        require(hits and min(hits)>=100 and max(hits)<dying<=dead,'missing camp engagement')
        voices=[tuple(number(e[k]) for k in ('frames','active','peak')) for e in audio
                if e['type']=='play' and dying-2<=e['n']<=dying+2 and number(e['frames']) in (43903,50127)]
        require(len(voices)==1 and voices[0] in DEATH,'missing camp death sound')
        fallen.append(dict(ref=f'0x{ref:08X}',firstInput=min(hits),dying=dying,dead=dead,
                           sound=trap_effect(audio,dying-2,voices[0],warning(dying-2))))
    delta=rows[-1]['kills']-rows[0]['kills']
    require(rows[-1]['dead'][:3]==[2,2,2] and delta==len(fallen) and
            len({r['sound']['n'] for r in fallen})==len(fallen),'missing camp kill credit')
    return dict(fallen=fallen,killDelta=delta,attacks=len(attacks),casts=len(casts),
                castPolls=leg['castPolls'],spellSounds=sounds,tutorials=notices)


def travel(leg):
    door,down=leg['door'],leg['down']
    require(number(door['id'])==0x3816c and door['n']==down==leg['up']-2 and
            leg['reached'][-1]['n']<=down and
            abs(math.hypot(door['x']-4384,door['y']-6144)-door['range'])<1 and
            0<door['range']<145,'wrong Subterrane door input')
    rows=leg['travel']
    require(rows and rows[0]['n']==down+1 and
            all(a['n']<b['n'] for a,b in zip(rows,rows[1:])) and
            all(not r['playerState'] and r['kills']==leg['changes'][-1]['kills'] for r in rows),
            'invalid camp departure')
    entered=next((r for r in rows if number(r['id'])==0x22288),None)
    loading=next((r['n'] for r in rows if 1007 in r['menus']),0)
    def pos(r):
        return [r[k] for k in ('x','y','z')]
    # XTEL on the Natural Caverns door names the reverse door and spawn coordinates.
    require(entered and loading>down and entered['n']>down and
            math.dist(pos(entered),(3200.538,3203.458,-760.789))<2 and
            all(number(r['id'])==0x22288 for r in rows if r['n']>=entered['n']),
            'wrong Subterrane destination')
    hud=next((r['n'] for r in rows if r['n']>loading and r['n']>=entered['n'] and
              1004 in r['menus'] and not {1001,1007,1008,1009,1011}.intersection(r['menus'])),0)
    final=leg['trail'][-6:]
    require(entered['n']<=leg.get('firstFog',0)<=hud and leg.get('fogClears',0)>0 and
            1004 in rows[-1]['menus'] and 1007 not in rows[-1]['menus'] and len(final)==6 and
            all(r['n']>=hud and number(r['id'])==0x22288 and number(r['back'])==0x2485c and
                math.dist(pos(r),pos(entered))<60 for r in final),'missing Subterrane HUD, fog or reverse door')
    return dict(door='0x0003816C',reverseDoor='0x00026C36',cell='0x00022288',
                down=down,up=leg['up'],range=round(door['range'],2),entered=entered['n'],loading=loading,
                firstFog=leg['firstFog'],fogClears=leg['fogClears'],hud=hud,
                finalPosition=[round(v,2) for v in pos(final[-1])])


def checkpoint(b,arrival):
    state=b['camp']['travel'][-1]
    save=b['camp']['save']
    rows=save['samples']
    require(save['down']==8705 and save['up']==8707 and [r['n'] for r in rows]==[8705,8750,8850] and
            all(number(r['id'])==0x22288 and number(r['back'])==0x2485c and r['cg']==30 and r['mq']==82 and
                all(r[k]==state[k] for k in ('cg','mq','kills','stages')) and
                1004 in r['menus'] and not {1001,1007,1008,1009,1011}.intersection(r['menus']) and
                math.dist(r['player'],arrival['finalPosition'])<2 and
                r['items']==rows[0]['items'] and number(r['items'][-1]['id'])==0x9310 and
                r['items'][-1]['count']==(1 if b['camp'].get('heal') else 3) for r in rows),'invalid Subterrane checkpoint')
    return dict(down=save['down'],up=save['up'],state=rows[0],bytes=slots(b)[True])


def camp_summary(b,path,*,subterrane=False):
    report={}
    leg=b['camp']
    report['route']=movement(leg,path,subterrane=subterrane)
    report['combat']=combat(leg,b['playerResult']['gate']['audio'])
    if 'heal' in leg:
        report['healing']=healing(leg)
        report['healing']['sounds']=drinking_sounds(report['healing']['clicks'],b['playerResult']['gate']['audio'])
    report['fixedAlpha']=leg.get('fixedAlpha',{})
    if subterrane:
        from tools.trace_cavern import door_audio, door_ranges
        from tools.trace_gear_restore import dungeon_demand
        report['travel']=travel(leg)
        report['doorAudio']=door_audio(b,report['travel'])
        report['doorPages']=dungeon_demand(b,report['travel'])
        report['doorRanges']=door_ranges(b,report['doorPages'],section='camp')
    return report


def check(saved,current,path,work,*,subterrane=False,save=False):
    report=dungeon_restore(saved,current,from_chest=True,camp=True,subterrane=subterrane,save_subterrane=save)
    b=current['build']
    report.update(camp_summary(b,path,subterrane=subterrane))
    if save:
        report['save']=checkpoint(b,report['travel'])
    report['reopened']=reopen(work,current if save else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source checkpoint build')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--enter-subterrane',action='store_true',help='follow the ledge to the loading door')
    mode.add_argument('--save-subterrane',action='store_true',help='press F5 after arrival')
    mode.add_argument('--from-subterrane',action='store_true',help='reopen the eighth F5')
    parser.add_argument('--heal-camp',action='store_true',help='drink two healing potions before leaving the chest')
    parser.add_argument('--cache-checkpoint',action='store_true',help='retain verified eighth F5 privately')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    enter=args.enter_subterrane or args.save_subterrane
    require(not args.cache_checkpoint or args.save_subterrane,'cache requires --save-subterrane')
    path=None if args.from_subterrane else camp_path(os.environ['REOBLIVION_IMAGE'],subterrane=enter)
    folder=ROOT/'build/passage-cache'
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-camp-') as work:
        saved=dungeon_checkpoint(folder,work,key,chest=not args.from_subterrane,subterrane=args.from_subterrane)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_chest=not args.from_subterrane,
                    camp=path,subterrane=enter,save_subterrane=args.save_subterrane,from_subterrane=args.from_subterrane,
                    heal_camp=args.heal_camp)
        if args.from_subterrane:
            report=dungeon_restore(saved,current,from_subterrane=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,subterrane=enter,save=args.save_subterrane)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,subterrane=True)
    if args.report:
        name=('subterrane-restore' if args.from_subterrane else 'subterrane-save' if args.save_subterrane else
              'subterrane' if enter else 'camp')
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
