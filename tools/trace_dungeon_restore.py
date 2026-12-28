"""Reopen the underground checkpoint in a fresh game process without replaying the prison."""
import argparse
import json
import math
import os
from tempfile import TemporaryDirectory

from tools.accept_save_scene import check_reads
from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import autosave_at, digest, dungeon_checkpoint, dungeon_slot
from tools.trace_passage import run, reopen, slots, number, page_demand, gear_sound, dungeon_rotation, verify_rotation


def patrol_rotations(before,b,swap):
    """Check both independent rotations against the live snapshot at the patrol."""
    mid=b['tripwire']['beforeSave']
    save=b['tripwire']['save']
    require(mid['saveProbe']==dict(before=[2,5],after=[3,5],recovered=0) and
            mid['saveStats']['files']==4 and save['down']==4505 and save['up']==4507,
            'invalid intermediate autosave')
    return paired_rotations(before,b,swap,mid,save)


def paired_rotations(before,b,swap,mid,save):
    """Validate one guest autosave followed by an independent F5."""
    events=b['saveIO']['events']
    writes=[e for e in events if e['op']=='WriteFile']
    require(len(writes)==b['saveIO']['writes'] and any(e['quick'] for e in writes),
            'incomplete paired save log')
    # Continue reads the old quicksave. After the autosave, F5 opens and
    # closes the old slot again before it starts writing the new handle.
    require(not writes[0]['quick'],'missing scripted autosave')
    start=events.index(writes[0])+1
    cut=next(i for i in range(start,len(events)) if events[i]['quick'])
    def part(state,log,rotation):
        return dict(state,saveOpens=b['saveOpens'],saveRotation=rotation,
                    saveIO=dict(events=log,writes=sum(e['op']=='WriteFile' for e in log)))
    auto=part(mid,events[:cut],b['saveRotation'][:2])
    quick=part(b,events[cut:],b['saveRotation'][2:])
    read=verify_rotation(before,auto,swap,quick=False)
    verify_rotation(auto,quick,b['quest']['controlsAt']+save['down'],quick=True,continued=False)
    return read


def dungeon_restore(saved,current,magic=False,zombie=False,hall=False,*,save_hall=False,from_hall=False,cavern=False,
                    save_cavern=False,from_cavern=False,sneak=False,tripwire=False,save_tripwire=False,from_tripwire=False,fire=False,push_logs=False,save_chest=False,loot_chest=False,from_chest=False,camp=False,subterrane=False,save_subterrane=False,from_subterrane=False,ambush=False,meet_emperor=False,choose_sign=False,save_sign=False,from_sign=False,sanctum=False,enter_sanctum=False,
                    save_sanctum=False,from_sanctum=False,amulet=False,defend=False,choose_class=False,exit_key=False,from_key=False,sewer=False,save_sewer=False,from_sewer=False,escape=False,save_gate=False,from_gate=False):
    before,b=saved['build'],current['build']
    require(current['stop']['reason']=='player route collected' and b['newGame']['resume'] and
            b['quest']['resumedHUD'] and b['quest']['controlsAt']==120 and
            number(b['quest']['activeForm'])==(0x1e724 if from_key else 0x1e723),'dungeon Continue incomplete')
    require(not save_gate or escape and not from_gate,'missing gate approach')
    require(not from_gate or from_sewer,'gate requires Sewers')
    require(not escape or from_sewer,'escape requires ladder checkpoint')
    require(not from_sewer or from_key and not sewer,'invalid sewer restore')
    require(not save_sewer or sewer,'missing sewer route')
    require(not sewer or from_key,'sewer requires exit key restore')
    require(not exit_key or choose_class,'exit key requires class selection')
    require(not from_key or from_sanctum and not amulet,'invalid exit key restore')
    require(not choose_class or defend,'class requires the defence route')
    require(not defend or amulet,'defence requires the amulet route')
    require(not amulet or from_sanctum,'amulet needs Sanctum Continue')
    require(not from_sanctum or not (from_sign or from_subterrane or from_chest or from_cavern or
            from_tripwire or from_hall or magic),'conflicting Sanctum restore')
    require(not save_sanctum or enter_sanctum,'cannot save before entering the Sanctum')
    require(not enter_sanctum or sanctum,'missing Sanctum route')
    require(not sanctum or from_sign,'Sanctum requires birthsign checkpoint')
    require(not save_sign or choose_sign,'missing star sign choice')
    if from_sign:
        require(not from_subterrane and not ambush,'conflicting birthsign checkpoint')
        from_subterrane=True
    require(not choose_sign or meet_emperor,'birthsign requires meeting')
    require(not meet_emperor or ambush,'meeting requires ambush')
    require(not ambush or from_subterrane,'ambush needs Subterrane Continue')
    require(not save_subterrane or subterrane,'missing Subterrane transition')
    require(not from_subterrane or not (from_chest or from_tripwire or from_cavern or from_hall or magic or camp),
            'conflicting Subterrane checkpoint')
    require(not subterrane or camp,'Subterrane requires camp route')
    require(not camp or from_chest,'camp requires health chest checkpoint')
    require(not (save_chest and loot_chest) and (not (save_chest or loot_chest) or push_logs),
            'expected one chest route after logs')
    if from_chest:
        require(not (from_tripwire or fire),'conflicting chest checkpoint')
        from_tripwire=True
    require(not push_logs or fire,'missing fire route')
    require(not fire or from_tripwire,'invalid fire restore mode')
    if from_tripwire:
        require(not (from_cavern or sneak or save_cavern),'incompatible cavern checkpoint')
        from_cavern=True
    require(not from_cavern or not (magic or zombie or hall or save_hall or from_hall or cavern),
            'invalid cavern restore mode')
    _,part,step=dungeon_slot(hall=from_hall,cavern=from_cavern,tripwire=from_tripwire,chest=from_chest,
                             subterrane=from_subterrane,sign=from_sign,sanctum=from_sanctum,exit_key=from_key,sewer=from_sewer,gate=from_gate)
    revision=[autosave_at(step),step]
    require((not save_tripwire or tripwire) and (not tripwire or sneak),'wrong patrol checkpoint')
    if save_gate:
        save=b['escape'].get('save')
        require(save and 100<save['down']<=6050 and b['passage']['polls']==2 and
                b['saveProbe']==dict(before=[4,12],after=[4,13],recovered=0) and
                b['saveStats']['files']==4,'missing gate save')
        read=verify_rotation(before,b,b['quest']['controlsAt']+save['down'],quick=True)
    elif save_sewer:
        require(b['passage']['polls']==2 and b['saveProbe']==dict(before=[4,11],after=[4,12],recovered=0)
                and b['saveStats']['files']==4 and b['sewer'].get('save',{}).get('down')==2450,
                'missing sewer save')
        read=verify_rotation(before,b,b['quest']['controlsAt']+2450,quick=True)
    elif exit_key:
        leg=b['amulet']
        save,mid=leg.get('save'),leg.get('beforeSave')
        stage=next((r['n'] for r in leg['changes'] if r['cg']==88),None)
        require(stage and save and mid and save['up']==save['down']+2 and
                stage<save['down']<=21850 and b['passage']['polls']==2 and
                mid['saveProbe']==dict(before=[3,10],after=[4,10],recovered=0) and
                b['saveProbe']==dict(before=[3,10],after=[4,11],recovered=0) and
                all(v['saveStats']['files']==4 and not v['saveStats']['writers'] for v in (mid,b)),
                'missing exit key save pair')
        read=paired_rotations(before,b,b['quest']['controlsAt']+stage-1,mid,save)
    elif save_sanctum:
        require(b['passage']['polls']==2 and b['saveProbe']==dict(before=[3,9],after=[3,10],recovered=0)
                and b['saveStats']['files']==4 and b['sanctum'].get('save',{}).get('down')==4205,
                'missing Sanctum save')
        read=verify_rotation(before,b,b['quest']['controlsAt']+4205,quick=True)
    elif save_sign:
        require(b['passage']['polls']==2 and b['saveProbe']==dict(before=[3,8],after=[3,9],recovered=0)
                and b['saveStats']['files']==4 and b['ambush'].get('save',{}).get('down')==8205,
                'missing birthsign save')
        read=verify_rotation(before,b,b['quest']['controlsAt']+8205,quick=True)
    elif save_subterrane:
        require(b['passage']['polls']==2 and b['saveProbe']==dict(before=[3,7],after=[3,8],recovered=0)
                and b['saveStats']['files']==4 and b['camp'].get('save',{}).get('down')==8705,
                'missing Subterrane save')
        read=verify_rotation(before,b,b['quest']['controlsAt']+8705,quick=True)
    elif save_chest:
        require(b['passage']['polls']==2 and b['saveProbe']==dict(before=[3,6],after=[3,7],recovered=0)
                and b['saveStats']['files']==4 and b['fire'].get('save',{}).get('down')==2105,
                'missing health chest save')
        read=verify_rotation(before,b,b['quest']['controlsAt']+2105,quick=True)
    elif sneak:
        require(from_cavern and not save_cavern and b['passage']['polls']==(2 if save_tripwire else 0) and
                b['saveProbe']==dict(before=[2,5],after=[3,6 if save_tripwire else 5],recovered=0) and
                b['saveStats']['files']==4,'missing patrol autosave')
        # The script saves during the update before stage 80 is seen at Present.
        opened=b['sneak']['sneak']['prompt']['n']
        swap=b['quest']['controlsAt']+opened-1
        read=patrol_rotations(before,b,swap) if save_tripwire else verify_rotation(before,b,swap,quick=False)
    elif save_cavern:
        require(cavern and from_hall and not save_hall,'invalid cavern save source')
        read=dungeon_rotation(before,b,cavern=True)
    elif save_hall:
        require(hall and not from_hall,'invalid hall save source')
        read=dungeon_rotation(before,b,hall=True)
    else:
        require(b['saveProbe']==dict(before=revision,after=revision,recovered=0) and
                b['saveStats']==before['saveStats'] and slots(b)==slots(before) and
                b['saveDigests']==before['saveDigests'] and not b.get('saveRotation') and
                not b['passage']['polls'],'dungeon Continue modified saves')
        read=check_reads(b['saveIO'],b['saveOpens'],slots(before)[True],True)
    expected=before[part]['save']['samples'][0]
    rows=b['passage']['samples']
    gate=b['playerResult']['gate']
    duration=next((frames for enabled,frames in (
        (escape,6500),(sewer,2600),(exit_key,b['amulet']['save']['down']+150 if exit_key else 0),(defend,11200),(amulet,4300),(save_sanctum,4350),(sanctum,4200),(save_sign,8350),(choose_sign,6150),(meet_emperor,3900),(ambush,3300),(save_subterrane,8850),(subterrane,8700),(camp,6200),(loot_chest or save_chest,2250),(push_logs,2100),(fire,1050),
        (save_tripwire or save_cavern,4650),(tripwire or cavern,4500),(sneak,1100),
        (save_hall,4350),(hall,4200),(zombie,2200),(magic,650)) if enabled),100)
    require([r['n'] for r in rows]==[0,25,100] and
            [s for s in gate['stages'] if s['n']<=100]==[dict(n=0,cg=expected['cg'] if from_sanctum or from_sign else 30,mq=84 if from_key else 82 if from_sanctum or from_subterrane or from_tripwire else 76 if from_cavern else expected['mq'] if from_hall else 52)]
            and b['passage']['frames'][-1]['n']==duration,'missing dungeon observations')
    deltas=[]
    for row in rows:
        require(all(row[k]==expected[k] for k in ('id','back','cg','mq','stages','kills','items')) and
                number(row['id'])==(0x272f2 if from_sewer else 0x22282 if from_sanctum else 0x22288 if from_subterrane else 0x380bd if from_cavern else 0x22ff6) and number(row['back'])==(0x28f3e if from_sewer else 0x1cb91 if from_sanctum else 0x2485c) and
                1004 in row['menus'] and not {1001,1007,1008,1009,1011}.intersection(row['menus']),
                'dungeon state mismatch')
        if from_key:
            require(row['cg']==88 and row['mq']==84 and number(row['active'])==0x1e724 and
                    row['next']==20 and {10,20}.issubset(row['completed']) and
                    all(row[k]==expected[k] for k in ('sign','key','amulet','profession','completed','active')),
                    'invalid exit key restore')
        elif from_sanctum:
            require(58<=row['cg']<=68 and row['mq']==82 and {76,80,82}.issubset(row['stages']) and
                    number(row['sign'])==number(expected['sign'])==0x1fd91 and
                    math.dist(row['player'],[2812.34,7463.91,-1184.023])<60,'invalid Sanctum restore')
        elif from_sign:
            require(row['cg'] in (50,52) and row['mq']==82 and {76,80,82}.issubset(row['stages']) and
                    number(row['sign'])==number(expected['sign'])==0x1fd91 and
                    math.dist(row['player'],[1395,5072,-944])<775,'invalid birthsign restore')
        elif from_subterrane:
            require(row['cg']==30 and row['mq']==82 and {76,80,82}.issubset(row['stages']) and
                    math.dist(row['player'],[3200.538,3203.458,-760.789])<60,'invalid Subterrane restore')
        elif from_chest:
            state=row['chest']
            require(row['mq']==82 and state==expected['chest'] and state['count']>=3 and state['source']==0 and
                    state['runners']==[2,2] and state['rolling']==2 and state['destroyed'] and
                    math.dist(row['player'],[4645,1510,-464])<165,'invalid chest restore')
        elif from_tripwire:
            require(row['mq']==82 and {76,80,82}.issubset(row['stages']) and
                    all(row[k]==expected[k] for k in ('dead','scripts')) and
                    number(row['wire'])&0x2000 and math.dist(row['player'],[2085,1654,-292])<100,
                    'invalid trap restore')
        elif from_cavern:
            require(row['mq']==76 and {52,76}.issubset(row['stages']) and
                    math.dist(row['player'],[-366,-13,44])<60,'invalid cavern restore')
        if from_hall:
            require(row.get('dead')==expected['dead'] and len(row['dead'])==6 and
                    all(v in (0,2) for v in row['dead']) and row['mq'] in (52,72) and 52 in row['stages'] and
                    math.dist(row['player'],[-2406,4024,-388])<160,'invalid west landing restore')
        deltas.append(math.dist(row['player'],expected['player']))
    require(all(delta<2 for delta in deltas),'dungeon position mismatch')
    loops=[e for e in gate['audio'] if e['n']<=100 and e['type']=='play' and e['loop'] and e['volume']>-10000 and
           number(e['active'])>number(e.get('skippedActive',0))]
    require(loops and b['music']['packets']>0,'missing dungeon ambience')
    place='Sewers' if from_sewer else 'The Sanctum' if from_sanctum else 'Imperial Subterrane' if from_subterrane else 'Natural Caverns' if from_cavern else 'Imperial Substructure'
    return dict(mode=f'Node, simulated display, {place} Continue, 1.0.228',
                sourceWasmSha256=before['wasmSha256'],wasmSha256=b['wasmSha256'],
                quicksaveReadBytes=read,unchangedFiles=sum(v==before['saveDigests'].get(k) for k,v in b['saveDigests'].items()),sampledFrames=duration,
                maxPositionDelta=round(max(deltas),5),state=rows[-1],audibleLoopStarts=len(loops),
                musicPackets=b['music']['packets'],logicalDemand=page_demand(b))


def magic_summary(build,*,live=False):
    route=build['magic']
    keys,casts,attacks=route['keys'],route['casts'],route['attacks']
    rows=route['changes']
    trail=route['trail']
    end=route.get('handoff',650)
    extended='limit' in route
    require(extended and live and route['limit']==1250 and 'zombie' in build and
            'handoff' in route and 650<=end<=1250 and end%10==0 or
            not extended and 'handoff' not in route,'invalid magic handoff')
    require(keys and len(keys)%2==0 and all(v is (i%2==0) for i,(_,v) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            route['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'missing spell approach inputs')
    require(rows and rows[0]['n']==100 and rows[0]['mq']==52 and 34 in rows[0]['stages'] and
            rows[0]['dead']==0 and len(casts)==1 and route['castPolls']==3 and
            100<keys[0][0]<casts[0] and trail[0]['n']==100 and trail[-1]['n']==end and
            (live or max(p['x'] for p in trail)>500),'incomplete spell approach')
    target=next((p for p in trail if number(p['target'])==0x38819),None)
    killed=next((r['n'] for r in rows if r['kills']==rows[0]['kills']+1 and r['dead'] in (1,2)),0)
    died=next((r['n'] for r in rows if r['dead']==2),0)
    require(target and attacks and all(b-a>=18 for a,b in zip(attacks,attacks[1:])) and
            casts[0]+46<=attacks[0]<=attacks[-1]<killed<=died and
            rows[-1]['kills']==rows[0]['kills']+1 and rows[-1]['dead']==2 and target['n']<=killed and
            all(a['dead']<=b['dead'] for a,b in zip(rows,rows[1:])),'missing tutorial rat kill')
    if extended:
        require(end==max(650,((max(died,attacks[-1]+4)//10)+1)*10) and
                keys[-1][0]<=end and rows[-1]['n']<=end,'late or premature magic handoff')
    elif died>650:
        require('zombie' in build and killed<=650 and died<=800 and
                next(r for r in reversed(rows) if r['n']<=650)['dead']==1 and
                all(r['kills']==rows[-1]['kills'] and r['dead'] in (1,2) and r['n']<=died
                    for r in rows if r['n']>650),'unverified late rat death')
    audio=build['playerResult']['gate']['audio']
    approach={}
    if live:
        # The rat can approach during the live tutorial, before the player
        # reaches the checkpoint route's fixed X. Require an actual approach
        # and a tracked rat in melee range during the attack instead.
        def pos(p):
            return [p[k] for k in ('x','y','z')]
        sample=next((p for p in trail if attacks[0]<=p['n']<=killed and
                     number(p['target'])==0x38819 and math.dist(pos(trail[0]),pos(p))>100 and
                     math.dist(pos(p),p['rat'])<=165),None)
        require(sample,'live rat never in melee range')
        approach=dict(closeAt=sample['n'],range=round(math.dist(pos(sample),sample['rat']),2))
    if extended:
        approach['handoff']=end
    sound=gear_sound(audio,casts[0],casts[0]+5,(0x22c72,0x224fe,31270))
    return dict(walkPolls=route['polls'],cast=casts[0],castPolls=route['castPolls'],effect=sound,
                **approach,rat='0x00038819',targetedAt=target['n'],attacks=attacks,killed=killed,dead=died,
                kills=rows[-1]['kills'],finalPosition=[round(trail[-1][k],2) for k in ('x','y','z')])


# NPC_Rat_Death_01 through _04, 44.1 kHz mono.
RAT_DEATH={(21445,20962,32768),(23707,23557,32768),(32143,32020,32579),(34056,33066,32579)}


def death_sound(build,death,signatures,label):
    audio=build['playerResult']['gate']['audio']
    played=[tuple(number(e[k]) for k in ('frames','active','peak')) for e in audio
            if e['type']=='play' and death-2<=e['n']<=death+2]
    matching=[sig for sig in played if sig in signatures]
    require(len(matching)==1,f'missing {label} death sound')
    return gear_sound(audio,death-2,death+3,matching[0])


def ramp_end(build):
    # Extra live frames follow the same absolute clock used by input and audio.
    return 2800 if 'limit' in build.get('magic',{}) else 2200


def zombie_summary(build,magic):
    route=build['zombie']
    bottom_at=ramp_end(build)
    rows,trail,attacks=route['changes'],route['trail'],route['attacks']
    keys=route['keys']
    require(keys and len(keys)%2==0 and all(v is (i%2==0) for i,(_,v) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            route['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'missing ramp movement')
    require(rows and rows[0]['n']==magic.get('handoff',650)+1 and rows[0]['kills']==magic['kills'] and
            rows[0]['dead'][0]==0 and all(not r['playerState'] and r['cg']==30 for r in rows) and
            all(a['n']<b['n'] and a['dead'][0]<=b['dead'][0] and a['kills']<=b['kills']
                for a,b in zip(rows,rows[1:])), 'invalid ramp actors')
    death=next((r['n'] for r in rows if r['dead'][0]),0)
    dead=next((r['n'] for r in rows if r['dead'][0]==2),0)
    focus=next((p['n'] for p in trail if number(p['target'])==0x491fc),0)
    strikes=[a['n'] for a in attacks if number(a['id'])==0x491fc]
    require(strikes and keys[0][0]>=magic.get('dead',0) and keys[0][0]<strikes[0]<=strikes[-1]<death<=dead and keys[0][0]<focus<=death and
            all(0<=a['range']<161 for a in attacks) and
            all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])), 'missing close zombie encounter')
    # NPC_Zombie_Death_01 / _02. The game selects one of the two clips.
    sound=death_sound(build,death,{(77440,74467,31801),(64640,62145,31631)},'zombie')
    bottom=next((p for p in trail if p['n']==bottom_at),None)
    require(bottom,'missing ramp end sample')
    until=next(r for r in reversed(rows) if r['n']<=bottom_at)
    polls=sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2]) if b[0]<=bottom_at)
    return dict(walkPolls=polls,zombie='0x000491FC',targetedAt=focus,attacks=strikes,
                dying=death,dead=dead,effect=sound,killsBefore=rows[0]['kills'],killsAfter=until['kills'],
                finalPosition=[round(bottom[k],2) for k in ('x','y','z')])


def ramp_summary(build,fight,hall=False):
    route=build['zombie']
    bottom_at=ramp_end(build)
    reached=route['reached']
    goals=[(1080,340,55),(1110,760,65),(1115,1320,85),(1110,1840,75),(1030,2160,75),
           (475,2176,65),(-155,2176,55),(-160,2560,65),(-160,3060,65)]
    require(len(reached)==len(goals) and
            all(math.hypot(p['x']-x,p['y']-y)<=radius for p,(x,y,radius) in zip(reached,goals)) and
            all(a['n']<b['n'] for a,b in zip(reached,reached[1:])) and
            reached[0]['n']>build.get('magic',{}).get('handoff',650) and reached[1]['n']<fight['dying']<reached[5]['n'] and
            reached[0]['z']>80 and -130<reached[3]['z']<0 and -330<reached[-1]['z']<-210,
            'incomplete tunnel crossing')
    trail=route['trail']
    bottom=next((t for t in trail if t['n']==bottom_at),None)
    keys=[k for k in route['keys'] if k[0]<=bottom_at]
    require(bottom and trail[-1]['n']==(bottom_at+2000 if hall else bottom_at) and keys and not keys[-1][1] and
            reached[-1]['n']<=keys[-1][0]<=bottom_at-40 and
            math.dist([bottom[k] for k in ('x','y','z')],[-160,3060,-260])<160,'missing lower ramp arrival')
    return dict(top=reached[0]['n'],firstDescent=reached[2]['n'],tunnel=reached[5]['n'],
                secondDescent=reached[7]['n'],arrival=reached[-1]['n'])


def hall_summary(build):
    route=build['zombie']
    bottom_at=ramp_end(build)
    goals=[(-160,3490,60),(-130,3990,70),(-180,4410,65),(-410,4540,50),
           (-783,4625,55),(-904,4696,45),(-1039,4761,45),(-1183,4737,55),(-1298,4776,55),
           (-1430,4793,45),(-1583,4805,50),(-1761,4803,55),(-1967,4669,55),(-2198,4680,55),
           (-2404,4458,60),(-2401,4225,60),(-2406,4024,55)]
    reached=route['hall']
    require(len(reached)==len(goals) and bottom_at<reached[0]['n']<reached[-1]['n']<=bottom_at+1960 and
            all(a['n']<b['n'] for a,b in zip(reached,reached[1:])) and
            all(math.hypot(p['x']-x,p['y']-y)<=radius and -470<p['z']<-165
                for p,(x,y,radius) in zip(reached,goals)) and
            reached[9]['z']>-310 and reached[-1]['z']<-340,'incomplete lower hall')
    states=route['changes']
    initial=next(r for r in reversed(states) if r['n']<=bottom_at)
    final=states[-1]
    require(len(initial['dead'])==len(final['dead'])==10 and
            not final['playerState'] and 1004 in final['menus'] and
            not {1001,1007,1008,1009,1011}.intersection(final['menus']),'missing lower hall HUD')
    # Stage 72 only fires if health gets low. Never accept a different
    # tutorial or a menu that vanished before the click.
    warning=None
    if any(1011 in s['menus'] for s in states if s['n']>bottom_at) or route.get('prompt'):
        prompt=route.get('prompt')
        clicks=route.get('clicks')
        closed=route.get('closed',0)
        require(prompt and number(prompt['active'])==0x1e723 and not prompt['callback'] and
                not prompt['arg'] and 72 in prompt['stages'] and
                route.get('button')==1 and route.get('payloadMatches') and clicks and
                bottom_at<prompt['n']<clicks[0][0]<=clicks[-1][0]<closed<=bottom_at+1960 and
                any(s['n']==prompt['n'] and s['mq']==72 and 1011 in s['menus'] for s in states) and
                any(s['n']==closed and 1011 not in s['menus'] for s in states),
                'missing low health response')
        warning=dict(stage=72,opened=prompt['n'],clicked=clicks[-1][0],closed=closed)
    kills=[]
    for i,ref in enumerate([0x38172,0x38173,0x38171,0x38175,0x38176,0x38818],4):
        if initial['dead'][i] or not final['dead'][i]:
            continue
        strikes=[a['n'] for a in route['attacks'] if a['n']>bottom_at and number(a['id'])==ref]
        died=next(r['n'] for r in states if r['n']>bottom_at and r['dead'][i])
        require(strikes and strikes[-1]<died and final['dead'][i]==2,'unconfirmed lower hall fight')
        kills.append(dict(ref=f'0x{ref:08X}',strikes=strikes,dying=died,
                          effect=death_sound(build,died,RAT_DEATH,'rat')))
    require(kills and final['kills']>=initial['kills']+len(kills) and
            len({k['effect']['n'] for k in kills})==len(kills),'missing hall kill credit')
    last=route['trail'][-1]
    pos=[last[k] for k in ('x','y','z')]
    require(last['n']==bottom_at+2000 and math.dist(pos,[-2406,4024,-388])<160,'lost west stair landing')
    keys=[k for k in route['keys'] if k[0]>bottom_at]
    require(keys and keys[0][1] and not keys[-1][1] and keys[-1][0]<=bottom_at+1960,'missing lower hall movement')
    return dict(arrival=reached[-1]['n'],westCorner=reached[6]['n'],stairs=reached[10]['n'],
                walkPolls=sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
                lowHealth=warning,rats=kills,killDelta=final['kills']-initial['kills'],finalPosition=[round(v,2) for v in pos])


def hall_save_summary(build):
    z=build['zombie']
    save=z['save']
    rows=save.get('samples',[])
    final=z['changes'][-1]
    require(save.get('down')==4205 and save.get('up')==4207 and
            [row['n'] for row in rows]==[4205,4350] and len(final['dead'])==10 and
            all(d in (0,2) for d in final['dead'][4:]) and
            all(number(s['id'])==0x22ff6 and number(s['back'])==0x2485c and
                s['dead']==final['dead'][4:] and s['cg']==30 and s['mq'] in (52,72) and 52 in s['stages'] and
                all(s[k]==final[k] for k in ('cg','mq','stages','kills')) and
                1004 in s['menus'] and not {1001,1007,1008,1009,1011}.intersection(s['menus']) and
                math.dist(s['player'],[-2406,4024,-388])<160 for s in rows) and
            rows[0]['items']==rows[1]['items'] and math.dist(rows[0]['player'],rows[1]['player'])<2,
            'invalid west landing save')
    return dict(down=save['down'],up=save['up'],state=rows[0],writes=build['saveIO']['writes'],
                bytes=slots(build)[True],rotated=True)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='explicit SHA-256 of the build that wrote the checkpoint')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--magic-walk',action='store_true',help='approach the magic tutorial rat after Continue')
    parser.add_argument('--zombie-walk',action='store_true',help='descend the ramp after the spell tutorial')
    parser.add_argument('--hall-walk',action='store_true',help='cross the lower rat hall and descend the west stairs')
    parser.add_argument('--save-hall',action='store_true',help='make a fourth F5 on the west landing')
    parser.add_argument('--cache-checkpoint',action='store_true',help='keep a verified private --save-hall checkpoint')
    parser.add_argument('--from-hall',action='store_true',help='Continue from the fourth F5')
    args=parser.parse_args()
    require(not args.cache_checkpoint or args.save_hall,'cache requires --save-hall')
    if args.save_hall:
        args.hall_walk=True
    if args.hall_walk:
        args.zombie_walk=True
    if args.zombie_walk:
        args.magic_walk=True
    require(not args.from_hall or not args.magic_walk,'cannot replay upper ramps from the west landing')
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-dungeon-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,hall=args.from_hall)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,
                    magic=args.magic_walk,zombie=args.zombie_walk,hall=args.hall_walk,save_hall=args.save_hall,from_hall=args.from_hall)
        report=dungeon_restore(saved,current,args.magic_walk,args.zombie_walk,args.hall_walk,
                               save_hall=args.save_hall,from_hall=args.from_hall)
        if args.magic_walk:
            report['magic']=magic_summary(current['build'])
        if args.zombie_walk:
            report['zombie']=zombie_summary(current['build'],report['magic'])
            report['ramps']=ramp_summary(current['build'],report['zombie'],args.hall_walk)
        if args.hall_walk:
            report['hall']=hall_summary(current['build'])
        if args.save_hall:
            report['save']=hall_save_summary(current['build'])
        report['reopened']=reopen(work,current if args.save_hall else saved)
        if args.cache_checkpoint:
            dungeon_checkpoint(ROOT/'build/passage-cache',work,current['build']['wasmSha256'],current,hall=True)
        if args.report:
            route='hall' if args.hall_walk else 'zombie' if args.zombie_walk else 'magic' if args.magic_walk else 'dungeon-restore'
            if args.save_hall or args.from_hall:
                route='hall-save' if args.save_hall else 'hall-restore'
            name=f'passage-{route}-local.json'
            (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
