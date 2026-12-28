"""Recheck the second F5 on a temporary copy, skipping the preceding walk."""
import argparse
import json
import math
import os
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import gear_checkpoint,dungeon_checkpoint
from tools.trace_passage import run, gear_restore, reopen, number, gear_sound, slots


def breach_summary(build):
    route=build['breach']
    reached=route['reached']
    points=[(160,3200,40),(400,3200,50),(730,3200,58),(1050,3280,62),(1370,3440,58),(1386,3675,36)]
    require(len(reached)==len(points) and route['start']>100 and
            route['start']<route['down']<reached[0]['n'] and route.get('up')==reached[-1]['n'] and
            route['polls']==route['up']-route['down'] and
            all(a['n']<b['n'] for a,b in zip(reached,reached[1:])) and
            all((row['x']-x)**2+(row['y']-y)**2<=r*r and -910<row['z']<-750
                for row,(x,y,r) in zip(reached,points)),'incomplete east passage')
    trail=route['trail']
    require(trail[0]['n']==route['start'] and trail[0]['x']<100 and
            any(360<s['x']<560 and abs(s['y']-3200)<100 for s in trail) and
            all(1004 in s['menus'] and not {1008,1009,1011}.intersection(s['menus'])
                for s in trail if s['n']<=route['up']),'missing wall crossing')
    gate=build['playerResult']['gate']
    plays=[e for e in gate['audio'] if e['type']=='play' and route['down']<=e['n']<route['up']
           and not e['loop'] and e['volume']>-10000 and number(e['active'])>number(e.get('skippedActive',0))]
    require(plays,'missing movement audio')
    aim=route.get('aim',[])
    require(aim and route['up']<route.get('activate',0)==aim[-1][0]<route.get('container',0) and
            0<=aim[-1][1]<145 and number(aim[-1][-1])==0x26be1 and
            not any(1008 in s['menus'] for s in trail if s['n']<=route['activate']) and
            any(1008 in s['menus'] and s['n']>=route['container'] and number(s['target'])==0x26be1
                for s in trail),'missing thief container')
    # DRS_Body_Open.wav from the locked Sounds.bsa, mono PCM at 44.1 kHz.
    audio=gate['audio']
    effect=gear_sound(audio,route['activate'],route['container']+1,(32594,30232,23197))
    return dict(start=route['start'],down=route['down'],up=route['up'],polls=route['polls'],
                reached=[row['n'] for row in reached],nonSilentOneShots=len(plays),
                finalPosition=[round(reached[-1][k],2) for k in ('x','y','z')],
                target='0x00026BE1',range=aim[-1][1],activate=route['activate'],
                container=route['container'],effect=effect)


def transfer_summary(loot,container,actor,audio):
    rows=loot['changes']
    click=loot.get('click',0)
    probe=loot.get('probe',{})
    require(rows and rows[0]['n']==container<click and
            all(a['n']<b['n'] for a,b in zip(rows,rows[1:])) and
            loot.get('button')==32 and probe.get('direction')==1 and
            number(probe.get('actor',0))==actor,'wrong container or button')
    # Changes are recorded on the first frame of each new state.
    count=rows[0]['count']
    moved=next((r['n'] for r in rows if r['source']==0),0)
    closed=next((r['n'] for r in rows if 1008 not in r['menus']),0)
    require(count>=0 and click<moved<=closed and
            all((r['source'],r['count'])==((1,count) if r['n']<moved else (0,count+1))
                and (1008 in r['menus'])==(r['n']<closed) for r in rows),
            'incomplete inventory transfer')
    effect=gear_sound(audio,click,closed,(43705,42911,30512))
    return dict(click=click,button=32,before=count,after=count+1,moved=moved,closed=closed,effect=effect)


def thief_summary(build):
    gate=build['playerResult']['gate']
    rows=build['thief']['changes']
    loot=transfer_summary(build['thief'],build['breach']['container'],0x26be1,gate['audio'])
    prompt=next((s['n'] for s in gate['stages'] if s['mq']==52),0)
    require(loot['closed']<=prompt and any(r['n']>=prompt and 1011 in r['menus'] for r in rows),
            'missing stage 52 prompt')
    return dict(loot,dagger='0x00047AC2',stage52=prompt)


def shaman_summary(build,thief):
    route=build['shaman']
    prompt=route.get('prompt',{})
    clicks=route['clicks']
    opened=prompt.get('n',0)
    require(opened==thief['stage52'] and number(prompt['active'])==0x1e723 and
            prompt['callback']==prompt['arg']==0 and clicks and
            opened<clicks[0][0]<=clicks[-1][0]<route.get('closed',0)<route.get('ready',0) and
            route.get('button')==1 and route.get('payloadMatches') is True,'unconfirmed stage 52 prompt')
    keys=route['keys']
    require(keys and len(keys)%2==0 and all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            route['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'incomplete corridor movement')
    rows=route['changes']
    died=next((r['n'] for r in rows if r['dead']==2),0)
    attacks=route['attacks']
    require(rows and rows[0]['dead']==0 and all(r['corpse']==2 for r in rows) and
            route['ready']<keys[0][0]<route.get('activate',0) and
            any(r['n']==route['closed'] and 52 in r['stages'] and 1011 not in r['menus'] for r in rows),
            'missing corridor actors or prompt response')
    # The rat can wander out of the corridor before the player reaches it.
    # Distinguish an uneventful walk from a fight that never finished.
    if attacks:
        # The kill is credited on the fatal hit. The dying animation can
        # finish after the container closes, while walking to the door.
        killed=next((r['n'] for r in rows if r['dead'] in (1,2) and r['kills']==rows[0]['kills']+1),0)
        # In a live cell the rat may reach the player during the prompt,
        # before the first forward input. Require a nearby sample for that hit.
        if attacks[0]<=keys[0][0]:
            require(any(abs(p['n']-attacks[0])<=5 and
                        math.dist([p['x'],p['y'],p['z']],p['rat'])<155 for p in route.get('trail',[])),
                    'unverified close encounter before walking')
        require(rows[-1]['dead']==2 and rows[-1]['kills']==rows[0]['kills']+1 and
                all(a['dead']<=b['dead'] for a,b in zip(rows,rows[1:])) and
                route['ready']<attacks[0]<=attacks[-1]<killed<route['activate'] and
                killed<=died<=route.get('door',{}).get('n',0),
                'missing corridor rat kill')
    else:
        trail=[p for p in route['trail'] if keys[0][0]<=p['n']<=route['activate']]
        require(trail and all(r['dead']==0 and r['kills']==rows[0]['kills'] for r in rows) and
                all(math.dist([p['x'],p['y'],p['z']],p['rat'])>155 for p in trail),
                'unexpected corridor combat')
    aim,door=route.get('aim',{}),route.get('door',{})
    require(number(aim.get('target',0))==0x15985a and 0<=aim['range']<145 and
            route['activate']<route.get('container',0),'missing shaman container')
    audio=build['playerResult']['gate']['audio']
    effect=gear_sound(audio,route['activate'],route['container']+1,(32594,30232,23197))
    loot=transfer_summary(route['loot'],route['container'],0x15985a,audio)
    require(loot['before']==0 and loot['closed']<=route.get('leave',0)<door.get('n',0) and
            number(door['ref'])==0x248b2 and 0<=door['range']<138 and
            (door['x']-2240)**2+(door['y']-2944)**2<138**2 and -910<door['z']<-750,
            'missing key or corridor door')
    return dict(prompt=opened,confirmed=route['closed'],ready=route['ready'],walkPolls=route['polls'],
                attacks=attacks,rat='0x00037E40',dead=died or None,kills=rows[-1]['kills'],
                target='0x0015985A',range=round(aim['range'],2),activate=route['activate'],
                container=route['container'],effect=effect,loot=dict(loot,key='0x00159826'),
                door=dict(n=door['n'],target='0x000248B2',range=round(door['range'],2),
                          position=[round(door[k],2) for k in ('x','y','z')]))


def key_message(build,shaman):
    route=build['dungeon']
    changes=route['changes']
    message=route.get('message',{})
    require(changes and changes[0]['n']==route['down']>=shaman['door']['n']+8 and
            number(changes[0]['id'])==0x1fbb9 and route.get('up')==route['down']+2 and
            all(a['n']<b['n'] for a,b in zip(changes,changes[1:])),
            'missing departure from Imperial Prison')
    require(1001 not in changes[0]['menus'] and
            any(1001 in r['menus'] and route['down']<r['n']<=message.get('n',0) for r in changes) and
            number(message.get('callback',0))==0x4ae820 and number(message.get('ref',0))==0x248b2 and
            message.get('buttons')==[4] and message.get('hover') and message.get('focus')==1 and
            message['n']==route.get('click')>route['up'],'unconfirmed key message')
    return dict(down=route['down'],up=route['up'],click=route['click'],callback='0x004AE820',button=4)


def message_effects(audio,reply):
    """The UI can retain its stereo buffers across a cell transition."""
    return stereo_effects(audio,[
        ('message',reply['down'],reply['click'],119906,0x39dac,32767),
        ('ok',reply['click'],reply['click']+12,89856,0x2b94d,32767)])


def stereo_effects(audio,clips):
    result={}
    for label,start,end,frames,active,peak in clips:
        matches=[(i,e) for i,e in enumerate(audio) if e['type']=='play' and start<=e['n']<end
                 and number(e['frames'])==frames and number(e['active'])==active and e['peak']==peak]
        require(len(matches)==1,'missing or ambiguous key effect')
        i,play=matches[0]
        require(not play['loop'] and play['offset']==0 and play['volume']>-10000 and
                (play['channels'],play['rate'],play['frequency'],play['bits'])==(2,44100,44100,16),
                'invalid key use sound')
        next_event=next((e for e in audio[i+1:] if e['id']==play['id']),None)
        result[label]=dict(n=play['n'],frames=frames,active=active,peak=peak,offset=0,endObserved=False)
        if next_event:
            elapsed=next_event['ms']-play['ms']
            if next_event['type'] in ('stop','dispose'):
                require(next_event.get('remainingFrames')==0,'key effect interrupted')
                result[label].update(endObserved=True,endedAt=next_event['n'],remainingFrames=0)
            else:
                require(elapsed>=frames/44.1,'key effect replaced before completion')
            result[label]['elapsedMs']=round(elapsed,2)
    return result


def dungeon_summary(build,shaman,*,settled_at=2100):
    reply=key_message(build,shaman)
    route=build['dungeon']
    changes,trail=route['changes'],route['trail']
    entered=next((r for r in changes if number(r['id'])==0x22ff6),None)
    require(entered and entered['n']>reply['click'] and
            math.dist([entered[k] for k in ('x','y','z')],[14.077,383.274,133.227])<2 and
            all(number(r['id'])==0x22ff6 for r in changes if r['n']>=entered['n']),
            'unexpected XTEL destination')
    loading=next((r['n'] for r in changes if r['n']>reply['click'] and 1007 in r['menus']),0)
    hud=next((r['n'] for r in changes if r['n']>loading and r['n']>=entered['n'] and 1004 in r['menus']
              and not set(r['menus']).intersection([1001,1007,1008,1009,1011])),0)
    settled=[p for p in trail if p['n']>=hud and number(p['id'])==0x22ff6 and number(p['back'])==0x2485c]
    require(loading and hud>loading and len(settled)>=6 and settled[-1]['n']==(2400 if route.get('save') else settled_at) and
            all(math.dist([p['x'],p['y'],p['z']],[14.077,383.274,133.227])<60 for p in settled[-6:]),
            'missing dungeon HUD or reverse door')
    require(entered['n']<=route.get('firstFog',0)<=hud and route.get('fogClears',0)>0,
            'missing destination fog color')
    prompt=next((r['n'] for r in changes if r['n']>hud and 1011 in r['menus']),None)
    return dict(reply,entered=entered['n'],loading=loading,hud=hud,cell='0x00022FF6',
                firstFog=route['firstFog'],fogClears=route['fogClears'],nextPrompt=prompt,
                reverseDoor='0x00025041',finalPosition=[round(settled[-1][k],2) for k in ('x','y','z')])


def dungeon_demand(build,travel):
    # firstUse records the interval ending at each Present. The route's
    # sample 0 provides the baseline, followed by intervals 1..length.
    length=build['passage']['frames'][-1]['n']
    tail=build['pageReuse']['firstUse']['intervals'][-length:]
    start,entered,hud=(travel[k] for k in ('down','entered','hud'))
    require(1<=start<entered<=hud<=length==len(tail),'missing door page intervals')
    return dict(keyToEntry=sum(tail[start-1:entered-1]),entryThroughHUD=sum(tail[entered-1:hud]),
                afterHUD=sum(tail[hud:]))


def container_summary(build):
    profile,route=build['containerProfile'],build['breach']
    require(profile['activate']==route['activate'] and profile['container']==route['container'] and
            0<=profile['waitMs']<=profile['ms'] and profile['slices']>=profile['waits']>=0 and
            number(profile['samples'])>0,'invalid container profile')
    calls=profile['calls']
    top=[dict(name=row['name'],count=number(row['count'])) for row in calls['top']]
    require(number(calls['total'])==sum(row['count'] for row in top)+number(calls['other']),
            'invalid container call counts')
    return dict(activate=profile['activate'],container=profile['container'],
                ms=round(profile['ms'],2),waitMs=round(profile['waitMs'],2),
                waits=profile['waits'],slices=profile['slices'],period=profile['period'],
                samples=number(profile['samples']),distinct=profile['distinct'],
                blocks=profile['blocks'][:12],pages=profile['pages'][:12],
                calls=dict(total=number(calls['total']),top=top,other=number(calls['other'])))


def tutorial_effects(save,dungeon,audio):
    prompt=save.get('prompt',{})
    clicks=save['clicks']
    require(prompt.get('n')==dungeon['nextPrompt'] and number(prompt.get('active',0))==0x1e723 and
            prompt['callback']==prompt['arg']==0 and {28,34,52}.issubset(prompt['stages']) and clicks and
            prompt['n']<clicks[0][0]<=clicks[-1][0]<save['closed'] and
            save['button']==1 and save['payloadMatches'] is True,
            'missing dungeon tutorial confirmation')
    return stereo_effects(audio,[
        ('prompt',prompt['n']-1,clicks[0][0],0x20670,0x3f1ca,27072),
        ('accept',clicks[-1][0],save['closed'],40000,0x10883,32397)])


def dungeon_save(build,report):
    save=build['dungeon']['save']
    effects=tutorial_effects(save,report['dungeon'],build['playerResult']['gate']['audio'])
    prompt=save['prompt']
    samples=save['samples']
    require([r['n'] for r in samples]==[save['down'],2400] and
            save['closed']==save['down']-25,'missing dungeon checkpoint samples')
    equipped=number(report['gearRestore']['equipped'])
    for row in samples:
        items=row['items']
        require(row['stages']==prompt['stages'] and row['mq']==52 and row['cg']==30 and
                row['kills']==report['shaman']['kills'] and number(row['id'])==0x22ff6 and
                number(row['back'])==0x2485c and 1004 in row['menus'] and
                not {1001,1007,1008,1009,1011}.intersection(row['menus']) and
                math.dist(row['player'],report['dungeon']['finalPosition'])<2 and
                [number(w['id']) for w in items]==[0x47abf,0x66c44,0x47ac2,0x159826] and
                all(w['count']==1 and w['equipped'] is (number(w['id'])==equipped) for w in items),
                'wrong dungeon save state')
    return dict(confirmed=save['closed'],savedAt=save['down'],rotationSwap=build['saveRotation'][1]['swap'],
                effects=effects,bytes=slots(build)[True],state=samples[0])


def restore_report(previous,current,work,breach,thief,profile,shaman=False,dungeon=False,save_dungeon=False):
    build=current['build']
    report=dict(mode='Node, simulated display, private second F5, 1.0.228',
                wasmSha256=build['wasmSha256'],gearRestore=gear_restore(previous,current,breach,shaman,dungeon,save_dungeon),
                reopened=reopen(work,current if save_dungeon else previous))
    name='passage-gear-replay'
    if breach:
        report['breach']=breach_summary(build)
        name='passage-breach'
    if thief:
        report['thief']=thief_summary(build)
        name='passage-thief'
    if shaman:
        report['shaman']=shaman_summary(build,report['thief'])
        name='passage-shaman'
    if dungeon:
        report['dungeon']=dungeon_summary(build,report['shaman'])
        report['dungeon']['effects']=message_effects(build['playerResult']['gate']['audio'],report['dungeon'])
        report['dungeon']['firstUsePages']=dungeon_demand(build,report['dungeon'])
        name='passage-dungeon'
    if save_dungeon:
        report['dungeonSave']=dungeon_save(build,report)
        name+='-save'
    if profile:
        report['containerProfile']=container_summary(build)
        name+='-profile'
    return name+'-local.json',report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--walk-breach',action='store_true',help='walk through the broken wall toward the thief')
    parser.add_argument('--take-thief',action='store_true',help='walk to the thief and use Take All')
    parser.add_argument('--profile-container',action='store_true',help='sample blocks while opening the container')
    parser.add_argument('--search-shaman',action='store_true',help='clear the corridor, take the key and approach the door')
    parser.add_argument('--enter-dungeon',action='store_true',help='use the key and verify entry into Imperial Substructure')
    parser.add_argument('--save-dungeon',action='store_true',help='confirm the next tutorial and save inside')
    parser.add_argument('--cache-checkpoint',action='store_true',help='keep verified dungeon F5 privately')
    args=parser.parse_args()
    if args.cache_checkpoint and not args.save_dungeon:
        parser.error('--cache-checkpoint requires --save-dungeon')
    if args.save_dungeon:
        args.enter_dungeon=True
    if args.enter_dungeon:
        args.search_shaman=True
    if args.search_shaman:
        args.take_thief=True
    walk=args.walk_breach or args.take_thief or args.profile_container
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    with TemporaryDirectory(prefix='reoblivion-gear-') as work:
        previous=gear_checkpoint(ROOT/'build/passage-cache',work,ROOT/'build/post/oblivion.wasm')
        current=run(work,True,REPORT if args.report else None,restore_gear=True,breach=walk,
                    thief=args.take_thief,profile_container=args.profile_container,shaman=args.search_shaman,dungeon=args.enter_dungeon,
                    save_dungeon=args.save_dungeon)
        name,report=restore_report(previous,current,work,walk,args.take_thief,args.profile_container,
                                   args.search_shaman,args.enter_dungeon,args.save_dungeon)
        if args.cache_checkpoint:
            dungeon_checkpoint(ROOT/'build/passage-cache',work,report['wasmSha256'],current)
        if args.report:
            (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
