"""Verify a guest F5 checkpoint and the following automatic save on Continue."""
import argparse
import json
import math
import os
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.accept_save_scene import check_reads
from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import DUNGEON_SAVES, autosave_at


def capture_unmapped(trace,resume,directory=None):
    stop=trace['stop']
    if stop['reason']!='unmapped':
        return
    pc=number(stop['pc'])
    require(0<=pc<=0xffffffff,'invalid stop address')
    b=trace['build']
    gate=b.get('playerResult',{}).get('gate') or b.get('gate') or {}
    record=dict(mode='Node, simulated display, private ESS, 1.0.228',
                phase='Continue' if resume else 'New Game',wasmSha256=b['wasmSha256'],
                sceneSwaps=b.get('sceneSwaps'),stages=gate.get('stages',[])[-8:],
                stop={k:stop[k] for k in ('reason','pc','site','siteRva','esp','thread','registers','candidates')
                      if k in stop},stack=trace.get('stack',[])[:4])
    print(json.dumps(record),flush=True)
    if directory is not None:
        digest=record['wasmSha256']
        require(re.fullmatch('[a-f0-9]{64}',digest),'invalid Wasm digest')
        phase='continue' if resume else 'new'
        path=directory/f'passage-{pc:08x}-{digest[:12]}-{phase}-stop-local.json'
        # Keep the first stop for this build and phase. Later occurrences
        # still print their own context, without replacing earlier evidence.
        try:
            with path.open('x') as output:
                output.write(json.dumps(record,indent=2)+'\n')
        except FileExistsError:
            pass
    return record


def write_tables(build,resume,folder):
    """Keep only counts and guest method/table addresses, never allocation bytes."""
    data={k:build[k] for k in ('wasmSha256','liveTables')}
    folder.mkdir(parents=True,exist_ok=True)
    phase='resume' if resume else 'new'
    path=folder/f'passage-{phase}-tables.json'
    path.write_text(json.dumps(data,indent=2)+'\n')
    return path


def run(work, resume, directory=None,scan=False,follow=False,combat=False,loot=False,gear=False,save_gear=False,restore_gear=False,breach=False,
        thief=False,profile_container=False,shaman=False,dungeon=False,save_dungeon=False,restore_dungeon=False,magic=False,zombie=False,hall=False,save_hall=False,from_hall=False,cavern=None,save_cavern=False,from_cavern=False,sneak=None,tripwire=False,save_tripwire=False,from_tripwire=False,fire=None,push_logs=False,save_chest=False,loot_chest=False,from_chest=False,camp=None,subterrane=False,save_subterrane=False,from_subterrane=False,heal_camp=False,ambush=None,meet_emperor=False,choose_sign=False,save_sign=False,from_sign=False,sanctum=None,enter_sanctum=False,
        save_sanctum=False,from_sanctum=False,amulet=None,defend=False,choose_class=False,exit_key=False,from_key=False,sewer=None,save_sewer=False,from_sewer=False,escape=None,save_gate=False,leave_sewer=False,cross_water=False,sewer_returns=0):
    cmd=['node','tools/trace.mjs','build/post','generated/post/initializers/initializers.json',
         '--trace-forms','--trace-new-game','--trace-scene','--link-scene','--follow-scene',
         '--trace-done','--trace-cubes','--trace-player','--trace-passage']
    require(not save_dungeon or dungeon,'saving inside requires dungeon entry')
    require(shaman or not dungeon,'dungeon requires shaman key')
    require(thief or not shaman,'shaman requires thief transfer')
    require(breach or not (thief or profile_container),'container trace requires breach walk')
    require(not breach or restore_gear,'breach walk requires restored gear')
    env=dict(os.environ,REOBLIVION_SAVE_PROBE=work)
    require(not from_cavern or (restore_dungeon and not from_hall and not magic),'wrong cavern checkpoint mode')
    require(not save_sign or choose_sign,'save requires birthsign')
    require(not save_sewer or sewer is not None,'missing sewer route')
    require(not save_gate or escape is not None,'missing gate approach')
    require(not leave_sewer or escape is not None and not save_gate,'invalid sewer exit mode')
    if escape is not None:
        require(from_sewer,'escape requires ladder checkpoint')
        cmd.append('--leave-sewer' if leave_sewer else '--save-gate' if save_gate else '--escape-walk')
        env['REOBLIVION_ESCAPE_PATH']=json.dumps(escape)
    if from_sewer:
        require(from_key and sewer is None,'invalid sewer restore')
        cmd.append('--from-sewer')
    if sewer is not None:
        require(from_key,'sewer requires exit key checkpoint')
        cmd.append('--save-sewer' if save_sewer else '--sewer-walk')
        env['REOBLIVION_SEWER_PATH']=json.dumps(sewer)
    require(not exit_key or choose_class,'exit key requires class selection')
    require(not from_key or from_sanctum and amulet is None,'invalid exit key restore')
    require(not choose_class or defend,'class requires the defence route')
    require(not defend or amulet is not None,'defence requires the amulet route')
    if amulet is not None:
        require(from_sanctum,'amulet needs the tenth F5')
        cmd.append('--exit-key' if exit_key else '--choose-class' if choose_class else '--defend-sanctum' if defend else '--amulet-walk')
        env['REOBLIVION_AMULET_PATH']=json.dumps(amulet)
    if from_sanctum:
        require(restore_dungeon and not (from_sign or from_subterrane or from_cavern or from_chest or
                from_tripwire or from_hall or magic),'conflicting Sanctum checkpoint')
        cmd.append('--from-sanctum')
    require(not save_sanctum or enter_sanctum,'cannot save before entering the Sanctum')
    require(not enter_sanctum or sanctum is not None,'missing Sanctum route')
    if sanctum is not None:
        require(from_sign,'Sanctum approach requires the ninth F5')
        cmd.append('--save-sanctum' if save_sanctum else '--enter-sanctum' if enter_sanctum else '--sanctum-walk')
        env['REOBLIVION_SANCTUM_PATH']=json.dumps(sanctum)
    if from_sign:
        require(not from_subterrane and ambush is None,'invalid birthsign checkpoint')
        from_subterrane=True
    require(not choose_sign or meet_emperor,'birthsign requires meeting')
    require(not meet_emperor or ambush is not None,'meeting requires ambush route')
    if ambush is not None:
        require(from_subterrane,'ambush requires the eighth F5')
        cmd.append('--save-sign' if save_sign else '--choose-sign' if choose_sign else '--meet-emperor' if meet_emperor else '--ambush-walk')
        env['REOBLIVION_AMBUSH_PATH']=json.dumps(ambush)
    if from_subterrane:
        require(restore_dungeon and not (from_chest or from_tripwire or from_cavern or from_hall or magic or camp is not None),
                'wrong Subterrane checkpoint mode')
        cmd.append('--from-sign' if from_sign else '--from-subterrane')
    require(not save_subterrane or subterrane,'saving requires Subterrane entry')
    require(not subterrane or camp is not None,'missing camp route')
    if heal_camp:
        require(camp is not None,'healing requires camp route')
        cmd.append('--heal-camp')
    if camp is not None:
        require(from_chest,'camp requires health chest checkpoint')
        cmd.append('--save-subterrane' if save_subterrane else '--enter-subterrane' if subterrane else '--camp-walk')
        env['REOBLIVION_CAMP_PATH']=json.dumps(camp)
    if from_chest:
        require(not from_tripwire and fire is None,'conflicting chest checkpoint')
        from_tripwire=True
    if from_tripwire:
        require(restore_dungeon and not (from_cavern or from_hall or magic or sneak),
                'wrong tripwire checkpoint mode')
        cmd.append('--from-chest' if from_chest else '--from-tripwire')
    require(not (save_chest and loot_chest) and (not (save_chest or loot_chest) or push_logs),
            'expected one chest route after logs')
    require(not push_logs or fire is not None,'logs require fire detour')
    if fire is not None:
        require(from_tripwire,'fire walk requires tripwire checkpoint')
        cmd.append('--save-chest' if save_chest else '--loot-chest' if loot_chest else '--push-logs' if push_logs else '--fire-walk')
        env['REOBLIVION_FIRE_PATH']=json.dumps(fire)
    if tripwire or save_tripwire:
        require(sneak is not None,'tripwire requires patrol approach')
        cmd.append('--save-tripwire' if save_tripwire else '--tripwire-walk')
    if sneak is not None:
        require(from_cavern,'patrol requires cavern checkpoint')
        env['REOBLIVION_SNEAK_PATH']=json.dumps(sneak)
        cmd.append('--sneak-walk')
    if from_cavern:
        cmd.append('--from-cavern')
    if save_cavern:
        require(cavern is not None,'saving requires cavern route')
        cmd.append('--save-cavern')
    if cavern is not None:
        require(from_hall,'cavern route requires west landing')
        env['REOBLIVION_CAVERN_PATH']=json.dumps(cavern)
        cmd.append('--cavern-walk')
    require(not from_hall or (restore_dungeon and not magic),'wrong hall checkpoint mode')
    require(not save_hall or hall,'saving requires hall walk')
    require(not hall or zombie,'hall walk requires ramp descent')
    require(not zombie or magic,'zombie walk requires magic tutorial')
    require(not magic or restore_dungeon,'magic walk requires dungeon restore')
    if cross_water or sewer_returns:
        require(not cross_water or not sewer_returns,'conflicting outdoor routes')
        require(resume and not any((restore_dungeon,restore_gear,save_gear,gear,loot,combat,follow,escape)),
                'crossing requires exterior Continue')
        cmd.extend(['--trace-continue','--restore-exterior'])
        if sewer_returns:
            require(type(sewer_returns) is int and 1<=sewer_returns<=10,'invalid return count')
            cmd.extend(['--sewer-returns',str(sewer_returns)])
        else:
            cmd.append('--cross-water')
    elif restore_dungeon:
        require(resume and not any((restore_gear,save_gear,gear,loot,combat,follow)),'invalid dungeon restore')
        cmd.extend(['--trace-continue','--restore-dungeon'])
        if from_hall:
            cmd.append('--from-hall')
        if magic:
            cmd.append('--magic-walk')
        if zombie:
            cmd.append('--zombie-walk')
        if hall:
            cmd.append('--hall-walk')
        if save_hall:
            cmd.append('--save-hall')
    elif restore_gear:
        require(resume and not save_gear,'invalid restore mode')
        cmd.extend(['--trace-continue','--restore-gear'])
        if breach:
            cmd.append('--walk-breach')
        if thief:
            cmd.append('--take-thief')
        if shaman:
            cmd.append('--search-shaman')
        if dungeon:
            cmd.append('--enter-dungeon')
        if save_dungeon:
            cmd.append('--save-dungeon')
        if profile_container:
            cmd.append('--profile-container')
    elif resume:
        cmd.extend(['--trace-continue','--walk-passage'])
        if follow:
            cmd.append('--follow-ambush')
        if combat:
            cmd.append('--pit-combat')
        if loot:
            cmd.append('--pit-loot')
        if gear:
            cmd.append('--pit-gear')
        if save_gear:
            cmd.append('--save-gear')
    if scan:
        cmd.append('--scan-vtables')
    result=subprocess.run(cmd,cwd=ROOT,env=env,
                          stdout=subprocess.PIPE,timeout=1800)
    trace=json.loads(result.stdout)
    b=trace['build']
    print('Continue' if resume else 'New Game',b.get('sceneSwaps'),trace['stop']['reason'][:120],flush=True)
    capture_unmapped(trace,resume,directory)
    if scan and 'liveTables' in b:
        print(write_tables(b,resume,ROOT/'analysis'/REPORT.name),flush=True)
    result.check_returncode()
    return trace


def check_reopen(build,stored):
    revisions=sorted(build['saveProbe']['after'])
    probe=stored['probe']
    quick=next((step for _,part,step in DUNGEON_SAVES if build.get(part,{}).get('save',{}).get('down')),
               2 if build.get('gearCheck',{}).get('down') else 1)
    # The patrol script can write its autosave independently of F5.
    if quick<6 and build.get('sneak',{}).get('down'):
        expected=[3,5]
    else:
        expected=sorted((autosave_at(quick),quick))
    names={'autosave.ess','quicksave.ess','autosave.bak'}
    if expected!=[1,2]:
        names.add('quicksave.bak')
    require(revisions==expected and sorted(probe['before'])==revisions and
            probe['before']==probe['after'] and not probe['recovered'],'wrong persisted generations')
    require(stored['visible']==['autosave.ess','quicksave.ess'] and
            stored['stats']==dict(files=len(names),used=number(build['saveStats']['used']),writers=0),
            'wrong persisted save directory')
    require(set(stored['digests'])==names and
            stored['digests']==build['saveDigests'],'persisted save content mismatch')
    return dict(revisions=revisions,verifiedFiles=len(names),visibleSlots=2,bytes=stored['stats']['used'])


def reopen(work,second):
    result=subprocess.run(['node','tools/passage_reopen.mjs',work],cwd=ROOT,
                          stdout=subprocess.PIPE,check=True,timeout=90)
    stored=json.loads(result.stdout)
    return check_reopen(second['build'],stored)|dict(headers=stored['headers'])


def number(x):
    return int(str(x),0)


def slots(b):
    sizes={row['quick']:number(row['bytes']) for row in b['slots']}
    require(len(b['slots'])==2 and set(sizes)=={True,False} and min(sizes.values())>0 and
            not b['saveStats']['writers'],'missing closed save slots')
    return sizes


def page_demand(b):
    """Logical first-use pages over the final presentation intervals, not HTTP traffic."""
    reuse=b['pageReuse']
    demand=reuse['firstUse']
    intervals=demand['intervals']
    frames=b['passage']['frames']
    start=frames[0]['n']
    length=frames[-1]['n']-start
    require(number(reuse['pageBytes'])==65536 and not demand['pending'] and
            len(intervals)==b['presents']-b['startPresent'] and
            60<=length<=len(intervals) and all(type(p) is int and p>=0 for p in intervals) and
            demand['baseline']+sum(intervals)==reuse['unique'],'invalid first-use page trace')
    tail=intervals[-length:]
    rolling=peak=sum(tail[:60])
    first=0
    for i in range(60,length):
        rolling+=tail[i]-tail[i-60]
        if rolling>peak:
            first,peak=i-59,rolling
    return dict(pageBytes=number(reuse['pageBytes']),processPages=reuse['unique'],samplePages=sum(tail),
                peakPages=max(tail),peakAt=start+1+tail.index(max(tail)),
                peak60Pages=peak,peak60Start=start+1+first,zeroDemandIntervals=tail.count(0))


def phase(b):
    g=b.get('playerResult',{}).get('gate') or b['gate']
    frames=b['passage']['frames']
    plays=[e for e in g['audio'] if e['type']=='play' and e['n']>=b['passage']['start']]
    audible=[e for e in plays if e['volume']>-10000 and
             number(e['active'])>number(e.get('skippedActive',0))]
    require(audible and b['music']['packets']>0,'missing passage audio')
    ambush=next((s['n'] for s in g['stages'] if s['cg']==23),None)
    one_shots=[e for e in audible if ambush is not None and e['n']>=ambush and e['loop'] is False]
    return dict(sceneSwaps=b['sceneSwaps'],stages=[s for s in g['stages'] if s['cg']>=19],
                sampledFrames=frames[-1]['n']-frames[0]['n'],
                sampleMs=round(frames[-1]['ms']-frames[0]['ms'],2),
                playsSinceCheckpoint=len(plays),musicPackets=b['music']['packets'],
                nonSilentPlays=len(audible),oneShotsSinceAmbush=len(one_shots),
                lastGuardPositions=g['party'][-1]['positions'])


def check(first,second,save_gear=False):
    a,b=first['build'],second['build']
    require(first['stop']['reason']=='player route collected' and
            a['saveProbe']==dict(before=[],after=[1,1],recovered=0) and
            a['passage']['polls']==2 and a['quest']['selected'],'missing F5 checkpoint')
    initial,latest=slots(a),slots(b)
    saved,loaded=(x['passage']['frames'][0] for x in (a,b))
    require(saved['n']==a['passage']['start']+4 and loaded['n']==0 and
            all(f['cg']==19 and f['mq']==10 and not f['open'] and 1004 in f['menus']
                and 1009 not in f['menus'] for f in (saved,loaded)),'wrong restore state')
    distance=math.dist(saved['player'],loaded['player'])
    require(distance<2 and b['newGame']['resume'] and b['quest']['resumedHUD'] and
            number(a['quest']['activeForm'])==number(b['quest']['activeForm'])==0x1e723
            and b['passage']['polls']==(2 if save_gear else 0),'player/quest mismatch')
    require(any(o['quick'] and o['swap']>=a['quest']['controlsAt']+saved['n']
                and number(o['result'])!=0xffffffff for o in a['saveOpens']) and
            any(e['quick'] and e.get('tes4Signature') for e in a['saveIO']['events']),
            'missing quicksave signature or open')
    # Continue must finish reading the old quicksave before the second F5.
    quick=[e for e in b['saveIO']['events'] if e['quick']]
    if save_gear:
        cut=next((i for i,e in enumerate(quick) if e['op']=='WriteFile'),None)
        require(cut is not None,'missing gear write')
        quick=quick[:cut]
    check_reads(dict(events=quick,writes=sum(e['op']=='WriteFile' for e in quick)),
                b['saveOpens'],initial[True],True)
    require(b['saveProbe']['before']==[1,1] and sorted(b['saveProbe']['after'])==([2,2] if save_gear else [1,2]) and
            not b['saveProbe']['recovered'] and b['saveStats']['files']==(4 if save_gear else 3) and
            number(b['saveStats']['used'])==sum(latest.values())+initial[False]+(initial[True] if save_gear else 0) and
            (save_gear or initial[True]==latest[True]) and any(not e['quick'] and e.get('tes4Signature')
            for e in b['saveIO']['events']),'missing automatic save replacement')
    rotations=b['saveRotation']
    require(len(rotations)==(2 if save_gear else 1) and rotations[0]['op']=='move' and rotations[0]['auto'] and
            rotations[0]['backup'] and rotations[0]['result']==1,'invalid backup rotation')
    hashes,updated=a['saveDigests'],b['saveDigests']
    require(hashes['autosave.ess']==updated['autosave.bak']!=updated['autosave.ess'] and
            hashes['quicksave.ess']==updated.get('quicksave.bak' if save_gear else 'quicksave.ess'),
            'backup or quicksave changed')
    if save_gear:
        rotation=rotations[1]
        checkpoint=b['gearCheck']
        swap=b['quest']['controlsAt']+checkpoint['down']
        require(not checkpoint['restore'] and b['pitGear']['hud']<checkpoint['down']==checkpoint['up']-2
                and rotations[0]['swap']<swap<=rotation['swap']<=b['sceneSwaps']
                and rotation['op']=='move' and rotation['quick'] and not rotation['auto']
                and rotation['backup'] and rotation['result']==1,'wrong quicksave rotation')
        writes=[e for e in b['saveIO']['events'] if e['quick'] and e['op']=='WriteFile']
        require(updated['quicksave.ess']!=hashes['quicksave.ess'] and
                any(o['quick'] and o.get('swap',-1)>=swap and o['result']==writes[0]['handle']
                    and number(o['result'])!=0xffffffff for o in b['saveOpens']) and
                writes[0].get('tes4Signature') and
                all(e['result']==1 and e['requested']==e['bytes'] for e in writes) and
                max(number(e['at'])+number(e['bytes']) for e in writes)==latest[True],'incomplete gear save')
    fresh,continued=phase(a),phase(b)
    require([s['cg'] for s in fresh['stages']]==[19,20] and
            [s['cg'] for s in continued['stages']][:3]==[19,20,22] and
            all(p and p[1]>1850 and p[2]<-600 for p in fresh['lastGuardPositions']),
            'incomplete party or quest progression')
    walk=b['passageWalk']
    require(walk['polls']>0 and len(walk['reached'])>=8 and
            any(y>1150 and z<-400 for _,x,y,z,_ in walk['trail']) and
            any(x<380 and y>1500 and z<-600 for _,x,y,z,_ in walk['trail']),
            'missing tunnel or stair movement')
    return dict(mode='Node, simulated display, private ESS, 1.0.228',
                wasmSha256=b['wasmSha256'],firstWasmSha256=a['wasmSha256'],
                first=fresh,continued=continued,positionDelta=round(distance,5),
                quicksaveReadBytes=initial[True],backupBytes=initial[False],
                newAutosaveBytes=latest[False],backupMatches=True,quickUnchanged=not save_gear,
                rotationSwap=rotations[0]['swap'],walkPolls=walk['polls'],waypoints=len(walk['reached']))


def warning_reads(reads,start,end):
    # Local offsets in the locked Voices2 BSA, not physical image addresses.
    # A sector-padded final read may extend past the member. Do not count
    # overlapping reads twice or accept a gap in the requested byte range.
    spans=sorted((number(r['offset']),number(r['size']),r['n']) for r in reads
                 if start<=r['n']<end and r['name'].lower()=='data/oblivion - voices2.bsa')
    latest=start
    for offset,size in [(660958403,3534),(661531350,21316)]:
        cursor=offset
        for pos,count,n in spans:
            if pos<=cursor<pos+count:
                latest=max(latest,n)
                cursor=pos+count
                if cursor>=offset+size:
                    break
        require(cursor>=offset+size,'incomplete warning resources')
    return latest


def pit_summary(b):
    """Require real input, a lower floor, the Baurus approach and the quest's response."""
    walk=b['passageWalk']
    leg=walk['follow']
    gate=b.get('playerResult',{}).get('gate') or b['gate']
    stages=gate['stages']
    start=next((s['n'] for s in stages if s['cg']==28),None)
    end=next((s['n'] for s in stages if s['cg']==29 and s['mq']==10),None)
    require(start is not None and end is not None and walk['up']<start<=leg['turn']<end,
            'missing Baurus stage transition')
    require(leg['polls']>0 and len(leg['reached'])==4 and
            leg['turn']<leg['down']<leg['up']==leg['reached'][-1]['n'],'incomplete pit walk')
    arrival=leg['reached'][-1]
    require(math.hypot(arrival['x']-28,arrival['y']-3148)<=52 and
            -860<arrival['z']<-800,'wrong pit landing')
    distances=[math.dist(row['player'],row['positions'][2]) for row in gate['party']
               if leg['down']<=row['n']<end and row['positions'][2]]
    require(distances and max(distances)>800>min(distances),'missing Baurus approach')
    # Check the actual INFO 00015136 reads. The DirectSound allocation
    # can be longer than the 102 MPEG frames in the compressed member.
    loaded=warning_reads(b['pitVoiceReads'],leg['down'],end)
    audio=gate['audio']
    warnings=[(i,e) for i,e in enumerate(audio) if e['type']=='play' and loaded<=e['n']<end
              and e.get('channels')==1 and e.get('bits')==16 and e.get('rate')==44100
              and number(e.get('frames',0))>=102*1152 and number(e['frames'])%1152==0
              and e.get('loop') is False]
    require(len(warnings)==1,'missing or ambiguous pit warning')
    i,voice=warnings[0]
    require(voice['volume']>-10000 and number(voice['active'])>0 and voice['offset']==0,
            'silent or late pit warning')
    stop=next((e for e in audio[i+1:] if e['id']==voice['id']),None)
    require(stop and stop['type'] in ('stop','dispose') and stop.get('remainingFrames')==0,
            'interrupted pit warning')
    mq=[row for row in stages if row['n']>=end and row['mq'] in (24,28)]
    require([e['mq'] for e in mq[:2]]==[24,28],'missing rat ambush')
    rats=[row['rats'] for row in gate['party'] if row.get('rats') and all(row['rats'])]
    require(rats and len(rats[0])==2 and all(math.dist(a,b)>30 for a,b in zip(rats[0],rats[-1])),
            'missing rat movement')
    return dict(turn=leg['turn'],polls=leg['polls'],releasedAt=leg['up'],waypoints=len(leg['reached']),
                ratMovement=[round(math.dist(a,b)) for a,b in zip(rats[0],rats[-1])],
                mainStages=mq[:2],warningReadAt=loaded,
                landing=[round(arrival[k],2) for k in ('x','y','z')],
                nearestBaurus=round(min(distances),2),stage29=end,
                voice={k:number(voice[k]) for k in ('n','frames','offset','active','peak','restoredFrames') if k in voice}
                      |dict(endedAt=stop['n'],remainingFrames=stop['remainingFrames']))


def combat_summary(b):
    """Verify the quest response, approach, camera turn and sent input. Do not infer hits."""
    action=b['pitCombat']
    gate=b['playerResult']['gate']
    samples={s['frame']-b['quest']['controlsAt']:s for s in b['player']}
    require(all(action.get(key) in samples for key in ('clicked','closed','ready')) and
            action.get('payloadMatches') and action.get('button')==1 and
            action['opened']<action['clicked']<action['closed']<action['ready'] and
            1011 in samples[action['clicked']]['menus'] and 1011 not in samples[action['closed']]['menus'],
            'missing pit quest response')
    attacks=action['attacks']
    turns={n:(dx,r) for n,dx,r in action['turns']}
    require(attacks and all(n in samples and n>action['ready'] and 1011 not in samples[n]['menus'] and n in turns and
                           abs(turns[n][0])<140 and turns[n][1]<=165 for n in attacks),
            'missing aimed attack input')
    yaw=samples[action['ready']]['yaw']
    require(any(abs(math.remainder(samples[n]['yaw']-yaw,2*math.pi))>0.2 for n in attacks),
            'no player turn')
    distances=[math.dist(row['player'],p) for row in gate['party'] if row['n']>=action['closed']
               for p in row.get('rats',[]) if p]
    require(distances and min(distances)<165<max(distances),'missing close rat encounter')
    next_menu=next((n for n,s in sorted(samples.items()) if n>action['closed'] and 1011 in s['menus']),None)
    return dict(opened=action['opened'],button=action['button'],closed=action['closed'],
                readyInput=action['ready'],attackInputs=attacks,nearestRat=round(min(distances),2),
                nextNotification=next_menu)


def loot_summary(b):
    """Cross-check the individual flags hidden behind the maximum MQ01 stage."""
    route=b['pitLoot']
    changes=route['changes']
    attack=b['pitCombat']
    require(changes and changes[0]['states']==[0,0] and 15 not in changes[0]['stages'] and
            all(a['n']<c['n'] for a,c in zip(changes,changes[1:])),'invalid initial rat state')
    before=changes[0]
    deaths=[c for c in changes if c['deadCount']-before['deadCount']==2 and
            len(c['states'])==2 and all(v in (1,2) for v in c['states'])]
    done=next((c for c in deaths if c['n']==attack.get('completed')),None)
    require(done and attack['attacks'] and attack['attacks'][-1]<deaths[0]['n'] and
            done['kills']-before['kills']==2 and 15 in done['stages'] and 18 not in done['stages'],
            'missing two player kills or MQ01 stage 15')
    prompt=route.get('prompt')
    require(prompt and not prompt['arg'] and not prompt['callback'] and
            route.get('button')==1 and route.get('payloadMatches') and route['clicks'] and
            done['n']<=prompt['n']<route['clicks'][-1][0]<route.get('closed',0),
            'missing post-combat reply')
    result=dict(deathsAt=deaths[0]['n'],stage15=done['n'],deadCountDelta=done['deadCount']-before['deadCount'],
                playerKillDelta=done['kills']-before['kills'],stages=done['stages'],
                opened=prompt['n'],closed=route['closed'],button=route['button'])
    activation=route.get('activate')
    require(activation and activation>route['closed'] and number(route['target'])==0x32a15,
            'missing captain activation')
    require(not any(18 in c['stages'] or 1008 in c['menus'] for c in changes if c['n']<=activation),
            'container already open or captain already activated')
    container=next((c for c in changes if c['n']>activation and 1008 in c['menus'] and
                    18 in c['stages']),None)
    require(container,'missing container or MQ01 stage 18')
    missed=route.get('missed',[])
    if missed:
        require(len(missed)<=3 and missed[0]>route['closed'] and
                all(b-a>=30 for a,b in zip(missed,missed[1:]+[activation])),
                'invalid missed captain interaction')
        result['missedActivations']=missed
    return result|dict(activate=activation,target='0x00032A15',container=container['n'])


def gear_sound(audio,start,end,signature,*,channels=1):
    """Check a single 1.0.228 PCM effect and its guest buffer lifetime."""
    plays=[(i,row) for i,row in enumerate(audio)
           if row['type']=='play' and start<=row['n']<end and
           tuple(number(row[k]) for k in ('frames','active','peak'))==signature]
    require(len(plays)==1,'missing or ambiguous gear effect')
    i,play=plays[0]
    require(play['loop'] is False and play['volume']>-10000 and play['offset']==0 and
            (play['rate'],play['bits'],play['channels'])==(44100,16,channels),'silent or late gear effect')
    stop=next((e for e in audio[i+1:] if e['id']==play['id']),None)
    require(stop and stop['type'] in ('stop','dispose','ended') and stop.get('remainingFrames')==0 and
            stop['n']>=play['n'],'interrupted gear effect')
    result={k:number(play[k]) for k in ('n','frames','active','peak','offset')}|dict(
        endedAt=stop['n'],remainingFrames=stop['remainingFrames'])
    if stop['type']=='ended':
        result['naturalEnd']=True
    if 'ms' in play:
        result['elapsedMs']=round(stop['ms']-play['ms'],2)
    return result


def gear_summary(b):
    """Require a real transfer from Renault and a newly worn weapon on return to the HUD."""
    action=b['pitGear']
    changes=action['changes']
    take=[e for e in action['clicks'] if e['kind']=='take']
    equip=[e for e in action['clicks'] if e['kind']=='equip']
    require(changes and len(take)==1 and len(equip)==1 and take[0]['id']==32 and equip[0]['id']>=1001,
            'missing Take All or inventory item click')
    take,equip=take[0],equip[0]
    form=number(equip['form'])
    require(form in (0x47abf,0x66c44) and
            changes[0]['n']<=take['n']<action.get('taken',0)<action.get('journal',0)<equip['n']<
            action.get('equipped',0)<action.get('leave',0)<action.get('hud',0) and
            all(a['n']<c['n'] for a,c in zip(changes,changes[1:])),'invalid gear interaction order')

    def at(n):
        return next(row for row in reversed(changes) if row['n']<=n)

    def weapon(row):
        items=[w for w in row['weapons'] if number(w['id'])==form]
        require(len(items)==1,'missing weapon sample')
        return items[0]

    source=at(take['n'])
    before,after=weapon(source),weapon(at(action['taken']))
    require(1008 in source['menus'] and 18 in source['stages'] and before['source']==1 and
            not before['count'] and not before['equipped'] and after['source']==0 and after['count']==1
            and not after['equipped'],'weapon did not transfer from captain')
    row=at(equip['n'])
    require(row['ui']['active'] and row['ui']['visible']==2 and 1011 not in row['menus'] and
            {20,22}.issubset(row['stages']) and not weapon(row)['equipped'],'inventory not ready')
    last=changes[-1]
    require(weapon(at(action['equipped']))['equipped'] and weapon(last)['equipped'] and
            weapon(last)['count']==1 and last['ui']['mode']==1 and not last['ui']['top'] and
            1008 not in last['menus'],'weapon not equipped on HUD')
    return dict(form=f'0x{form:08X}',takeInput=take['n'],transferred=action['taken'],
                journal=action['journal'],equipInput=equip['n'],equipped=action['equipped'],
                returnedToHUD=action['hud'],playerCount=weapon(last)['count'],stages=last['stages'])


def gear_audio(b,gear):
    gate=b.get('playerResult',{}).get('gate') or b['gate']
    return dict(takeAll=gear_sound(gate['audio'],gear['takeInput'],gear['journal'],(43705,42911,30512)),
                bladeUp=gear_sound(gate['audio'],gear['equipInput'],gear['returnedToHUD'],(21377,20802,32768)))


def dungeon_rotation(before,after,*,hall=False,cavern=False):
    """Require a complete Continue, followed by a single F5 replacing only the quick slot."""
    require(not (hall and cavern),'conflicting dungeon saves')
    step=5 if cavern else 4 if hall else 3
    save=after['cavern' if cavern else 'zombie' if hall else 'dungeon']['save']
    require(save.get('down') and save.get('up')==save['down']+2 and after['passage']['polls']==2 and
            after['saveProbe']==dict(before=[2,step-1],after=[2,step],recovered=0) and
            after['saveStats']['files']==4,'missing dungeon F5')
    return verify_rotation(before,after,after['quest']['controlsAt']+save['down'],quick=True)


def verify_rotation(before,after,swap,*,quick,continued=True):
    """Both F5 and scripted autosaves rotate one slot after reading the quicksave."""
    old,new=before['saveDigests'],after['saveDigests']
    slot,other=('quicksave','autosave') if quick else ('autosave','quicksave')
    require(len(old)==4 and set(new)==set(old) and
            all(old[other+k]==new[other+k] for k in ('.ess','.bak')) and
            new[slot+'.bak']==old[slot+'.ess'] and new[slot+'.ess'] not in old.values() and
            slots(before)[not quick]==slots(after)[not quick],'wrong dungeon save backup')
    changes=after.get('saveRotation',[])
    require([r['op'] for r in changes]==['delete','move'] and changes[1]['quick']==quick and
            changes[1]['auto']!=quick and changes[1]['backup'] and not changes[0]['auto'] and
            all(r['swap']==swap and r['result']==1 for r in changes),
            'wrong dungeon rotation')
    io=after['saveIO']
    events=io['events']
    writes=[e for e in events if e['op']=='WriteFile']
    handles={e['result'] for e in after['saveOpens'] if e.get('swap')==swap and e['quick']==quick
             and number(e['result'])!=0xffffffff}
    require(writes and len(writes)==io['writes'] and writes[0].get('tes4Signature') and
            all(e['handle'] in handles and e['quick']==quick and e['result']==1 and
                e['bytes']==e['requested'] for e in writes) and events[-1]['op']=='CloseHandle' and
            events[-1]['handle']==writes[-1]['handle'] and events[-1]['result']==1,'incomplete dungeon write')
    end=0
    for e in writes:
        require(number(e['at'])<=end,'gap in dungeon save')
        end=max(end,number(e['at'])+number(e['bytes']))
    require(end==slots(after)[quick],'wrong dungeon save length')
    if not continued:
        require(not any(e['op']=='ReadFile' for e in events),'unexpected read between saves')
        return end
    return check_reads(dict(events=events[:events.index(writes[0])],writes=0),
                       after['saveOpens'],slots(before)[True],True)


def gear_restore(second,third,breach=False,shaman=False,dungeon=False,save_dungeon=False):
    """Compare actual guest inventories after another independent Continue."""
    before,after=second['build'],third['build']
    require(third['stop']['reason']=='player route collected' and
            before['wasmSha256']==after['wasmSha256'] and after['newGame']['resume'] and
            after['quest']['resumedHUD'] and number(before['quest']['activeForm'])==
            number(after['quest']['activeForm'])==0x1e723,'gear Continue incomplete')
    if save_dungeon:
        require(dungeon,'saving requires dungeon entry')
        read=dungeon_rotation(before,after)
    else:
        require(after['saveProbe']==dict(before=[2,2],after=[2,2],recovered=0) and
                after['saveStats']==before['saveStats'] and slots(after)==slots(before) and
                after['saveDigests']==before['saveDigests'] and not after.get('saveRotation') and
                not after['passage']['polls'],'gear restore changed save volume')
        read=check_reads(after['saveIO'],after['saveOpens'],slots(before)[True],True)
    checkpoint=before['gearCheck']
    saved=checkpoint['samples']
    restored=after['gearCheck']['samples']
    require([r['n'] for r in saved]==[checkpoint['down'],2250] and after['gearCheck']['restore']
            and [r['n'] for r in restored]==[0,25,100],'missing equipment samples')
    original=saved[0]
    form=number(next(c['form'] for c in before['pitGear']['clicks'] if c['kind']=='equip'))
    expected={0x47abf,0x66c44}
    require(form in expected and {15,18,20,22,24,28}.issubset(original['stages']) and
            original['rats']['deadCount']>=2 and original['rats']['kills']>=2 and
            original['rats']['states']==[2,2],'invalid saved pit state')
    # The first accepted HUD is at least 120 scene swaps after loading.
    # Require exact equality at the first world swap, then check every
    # transition leading up to the HUD against the uninterrupted run.
    loading=after['gearCheck']['loading']
    require(len(loading)>=2 and loading[0]['swap']==1 and loading[-1]['swap']==120 and
            after['quest']['controlsAt']==120 and
            all(a['swap']<b['swap'] for a,b in zip(loading,loading[1:])) and
            all(row['mq']==original['mq'] for row in loading) and
            original['cg'] in (29,30) and loading[0]['cg']==original['cg'] and
            loading[-1]['cg']==restored[0]['cg'] and
            all(a['cg']<=b['cg']<=saved[-1]['cg']<=30 for a,b in zip(loading+restored,(loading+restored)[1:])),
            'restored tutorial stage mismatch')
    deltas=[]
    for row in saved+restored:
        require(row['mq']==original['mq']==28 and
                row['stages']==original['stages'] and row['rats']==original['rats'] and
                1004 in row['menus'] and not {1008,1009,1011}.intersection(row['menus']),
                'restored task, combat or HUD mismatch')
        items=row['weapons']
        require(len(items)==2 and {number(w['id']) for w in items}==expected and
                all(w['count']==1 and w['source']==0 and w['equipped'] is (number(w['id'])==form)
                    for w in items),'restored gear mismatch')
        delta=math.dist(original['player'],row['player'])
        require(delta<2,'gear position mismatch')
        deltas.append(delta)
    stage=phase(after)
    require(stage['sampledFrames']==(2400 if save_dungeon else 2100 if dungeon else 1500 if shaman else 850 if breach else 100),'incomplete restored HUD interval')
    return dict(savedAt=checkpoint['down'],rotationSwap=before['saveRotation'][1]['swap'],
                quicksaveReadBytes=read,playerWeapons=len(expected),equipped=f'0x{form:08X}',
                cg=original['cg'],uninterruptedFinalStage=saved[-1]['cg'],
                loading=loading,restoredStages=[r['cg'] for r in restored],
                mq=original['mq'],stages=original['stages'],
                deadCount=original['rats']['deadCount'],kills=original['rats']['kills'],
                maxPositionDelta=round(max(deltas),5),unchangedFiles=sum(before['saveDigests'].get(k)==v for k,v in after['saveDigests'].items()),
                sampledFrames=stage['sampledFrames'],nonSilentPlays=stage['nonSilentPlays'],
                musicPackets=stage['musicPackets'],logicalDemand=page_demand(after))


def finish(first,second,follow=False,combat=False,loot=False,gear=False,save_gear=False):
    require(not save_gear or gear,'gear save requires gear route')
    report=check(first,second,save_gear)
    require(second['stop']['reason']=='player route collected','walk stopped')
    require(report['wasmSha256']==report['firstWasmSha256'],'build changed during run')
    walk=second['build']['passageWalk']
    require(report['waypoints']==10 and walk.get('up')==walk['reached'][-1]['n'] and
            walk['polls']>0 and walk['turn']<walk['down']<walk['up'],'walk incomplete')
    expected=2250 if gear else 1800 if loot else 1550 if follow else 1100
    require(report['first']['sampledFrames']==1096 and report['continued']['sampledFrames']==expected,
            'truncated passage trace')
    require([s['cg'] for s in report['continued']['stages']][:5]==[19,20,22,23,24],
            'missing ambush')
    require(report['continued']['oneShotsSinceAmbush']>0,'missing ambush audio')
    report['releasedAt']=walk['up']
    require(not gear or loot,'gear requires loot')
    require(not loot or combat,'loot requires combat')
    require(not combat or follow,'combat requires a pit walk')
    if follow:
        report['pit']=pit_summary(second['build'])
        report['first']['logicalDemand']=page_demand(first['build'])
        report['continued']['logicalDemand']=page_demand(second['build'])
        if combat:
            report['combat']=combat_summary(second['build'])
        if loot:
            report['loot']=loot_summary(second['build'])
        if gear:
            report['gear']=gear_summary(second['build'])
            report['gearAudio']=gear_audio(second['build'],report['gear'])
    return report


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--report',action='store_true')
    cli.add_argument('--scan-vtables',action='store_true',help='sample live table candidates at passage stages')
    cli.add_argument('--follow-ambush',action='store_true',help='descend to Baurus after the first ambush')
    cli.add_argument('--pit-combat',action='store_true',help='follow Baurus and respond to the rat ambush')
    cli.add_argument('--pit-loot',action='store_true',help='check rat deaths and search the captain')
    cli.add_argument('--pit-gear',action='store_true',help='take and equip a weapon from the captain')
    cli.add_argument('--gear-roundtrip',action='store_true',help='save after equipping and verify a fresh Continue')
    cli.add_argument('--cache-checkpoint',action='store_true',
                     help='reuse the private New Game checkpoint for this Wasm in build/passage-cache')
    args=cli.parse_args()
    gear=args.pit_gear or args.gear_roundtrip
    loot=args.pit_loot or gear
    combat=args.pit_combat or loot
    follow=args.follow_ambush or combat
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    with TemporaryDirectory(prefix='reoblivion-passage-') as work:
        directory=REPORT if args.report else None
        def start():
            return run(work,False,directory,args.scan_vtables)
        reused=False
        if args.cache_checkpoint:
            from tools.passage_cache import checkpoint
            first,reused=checkpoint(ROOT/'build/passage-cache',work,ROOT/'build/post/oblivion.wasm',start)
            if reused:
                print('Using a private copy of the cached F5 checkpoint',flush=True)
        else:
            first=start()
        require(first['stop']['reason']=='player route collected','first route stopped')
        second=run(work,True,directory,args.scan_vtables,follow,combat,loot,gear,args.gear_roundtrip)
        report=finish(first,second,follow,combat,loot,gear,args.gear_roundtrip)
        if args.cache_checkpoint:
            report['reusedCheckpoint']=reused
        if args.gear_roundtrip:
            third=run(work,True,directory,restore_gear=True)
            report['gearRestore']=gear_restore(second,third)
        report['reopened']=reopen(work,second)
        if args.gear_roundtrip and args.cache_checkpoint:
            from tools.passage_cache import gear_checkpoint
            gear_checkpoint(ROOT/'build/passage-cache',work,ROOT/'build/post/oblivion.wasm',second)
        if args.report:
            name='passage-pit-local.json' if follow else 'passage-local.json'
            if args.gear_roundtrip:
                name='passage-gear-restore-local.json'
            elif args.pit_gear:
                name='passage-gear-local.json'
            elif args.pit_loot:
                name='passage-loot-local.json'
            elif args.pit_combat:
                name='passage-combat-local.json'
            (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))
