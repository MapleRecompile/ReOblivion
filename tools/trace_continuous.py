"""Play from New Game through the prison, pit and dungeon without restarting after F5."""
import argparse
import json
import math
import os
import subprocess
import sys
from pathlib import Path
from tempfile import NamedTemporaryFile, TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
from tools.trace_ambush import ambush_path,ambush_summary
from tools.trace_camp import camp_path,camp_summary,check_return,return_path
from tools.trace_cavern import cavern_path,cavern_report
from tools.trace_sneak import patrol_report,patrol_path
from tools.trace_tripwire import crossing,tripwire_end
from tools.trace_fire import chest_defense,chest_summary,crossing as fire_crossing,fire_path,log_summary
from tools.trace_dungeon_restore import hall_summary,magic_summary,ramp_end,ramp_summary,zombie_summary
from tools.trace_gear_restore import (breach_summary,dungeon_demand,dungeon_summary,message_effects,
                                      shaman_summary,thief_summary,tutorial_effects)
from tools.trace_passage import (capture_unmapped,combat_summary,gear_audio,gear_summary,loot_summary,
                                 number,page_demand,phase,pit_summary,slots)


STEPS=('magic','zombie','hall','cavern','sneak','tripwire','fire','logs','chest','camp','subterrane',
       'ambush','emperor','birthsign')
FLAGS={name:'--'+name+'-walk' for name in STEPS}
FLAGS.update(logs='--push-logs',chest='--loot-chest',subterrane='--enter-subterrane',
             emperor='--meet-emperor',birthsign='--choose-sign')


def includes(destination,step):
    return destination is not None and STEPS.index(destination)>=STEPS.index(step)


def cell_transition(chain,prior,leg,previous_length,durations,stages):
    require(prior in chain,f'missing {prior} before {leg}')
    previous=chain[prior]['frames'][-1]
    passage=chain[leg]
    current=passage['frames'][0]
    length=passage['frames'][-1]['n']
    require(previous['n']==previous_length and length in durations and
            not passage['resumed'] and passage['polls']==0 and current['n']==passage['start']==0 and
            chain[leg+'At']==chain[prior+'At']+previous_length+1 and previous['ms']<current['ms'] and
            math.dist(previous['player'],current['player'])<2 and previous['mq']==current['mq'] and
            all(r['cg']==30 and r['mq'] in stages and 1004 in r['menus'] and
                not {1001,1007,1008,1009,1011}.intersection(r['menus']) for r in (previous,current)),
            f'invalid live {leg} handoff')
    return length+1


def handoff(b):
    chain=b['continuous']
    prison,pit=chain['prison'],chain['pit']
    start=chain['pitAt']
    previous,current=prison['frames'][-1],pit['frames'][0]
    require(not b['newGame'].get('resume') and number(b['newGame']['entry'])==0x51e6e0 and
            b['quest']['selected'] and
            not b['quest'].get('resumedHUD') and number(b['quest']['activeForm'])==0x1e723 and
            not prison['resumed'] and not pit['resumed'] and prison['polls']==2 and pit['polls']==0 and
            start==prison['start']+1101 and current['n']==pit['start']==0 and
            start==previous['n']+1 and previous['ms']<current['ms'] and
            math.dist(previous['player'],current['player'])<2 and
            all(r['cg']==20 and r['mq']==10 and not r['open'] and 1004 in r['menus']
                for r in (previous,current)),'invalid prison handoff')
    origin=b['quest']['controlsAt']+start
    pit_end=pit.get('settled',3150)
    require(2250<=pit_end<=6400 and pit_end%25==0 and pit['frames'][-1]['n']==pit_end,
            'incomplete pit samples')
    if 'settled' in pit:
        require(pit_end==max(2250,25*math.ceil((b['pitGear']['hud']+100)/25)),'early pit handoff')
    end=origin+pit_end
    if 'wall' in chain:
        wall=chain['wall']
        previous,current=pit['frames'][-1],wall['frames'][0]
        wall_end=wall.get('settled',2100)
        require(not wall['resumed'] and not wall['polls'] and chain['wallAt']==start+pit_end+1 and
                current['n']==wall['start']==0 and 2100<=wall_end<=4800 and wall_end%50==0 and
                wall['frames'][-1]['n']==wall_end and
                previous['ms']<current['ms'] and math.dist(previous['player'],current['player'])<2 and
                all(r['cg'] in (29,30) and r['mq']==28 and not r['open'] and 1004 in r['menus']
                    for r in (previous,current)),'invalid equipment handoff')
        end+=wall_end+1
    if 'magic' in chain:
        require('wall' in chain,'missing wall before magic')
        magic=chain['magic']
        previous,current=wall['frames'][-1],magic['frames'][0]
        length=magic['frames'][-1]['n']
        require(not magic['resumed'] and not magic['polls'] and
                chain['magicAt']==chain['wallAt']+wall_end+1 and current['n']==magic['start']==0 and
                length in (650,ramp_end(b),ramp_end(b)+2000) and previous['ms']<current['ms'] and
                math.dist(previous['player'],current['player'])<2 and
                all(r['cg']==30 and r['mq']==52 and 1004 in r['menus'] and
                    not {1001,1007,1008,1009,1011}.intersection(r['menus']) for r in (previous,current)),
                'invalid live tutorial handoff')
        end+=length+1
    if 'cavern' in chain:
        end+=cell_transition(chain,'magic','cavern',ramp_end(b)+2000,(4500,),(52,72))
    if 'sneak' in chain:
        end+=cell_transition(chain,'cavern','sneak',4500,(1100,4500,5000),(76,))
    if 'fire' in chain:
        end+=cell_transition(chain,'sneak','fire',tripwire_end(b['tripwire']),(1050,2100,2250),(82,))
    if 'camp' in chain:
        end+=cell_transition(chain,'fire','camp',2250,(6200,8700,12000),(82,))
    if 'ambush' in chain:
        end+=cell_transition(chain,'camp','ambush',b['camp'].get('liveEnd',8700),(3300,3900,6150),(82,))
    require(b['sceneSwaps']==end and
            all(row['frame']==i for i,row in enumerate(b['player'],86)) and
            b['player'][-1]['frame']==b['sceneSwaps'],'missing continuous player frames')
    return origin


def before_next_segment(b,following):
    """Drop the transition to sample zero and later Presents from a demand window."""
    count=following['frames'][-1]['n']+1
    reuse=b['pageReuse']
    demand=reuse['firstUse']
    intervals=demand['intervals']
    require(0<count<len(intervals),'missing earlier page samples')
    prior=dict(reuse,unique=reuse['unique']-sum(intervals[-count:]),
               firstUse=dict(demand,intervals=intervals[:-count]))
    return dict(b,presents=b['presents']-count,pageReuse=prior)


def through(b,name):
    # The final first-use window must end at this driver's last Present.
    # Never subtract later samples from the game or mutate the raw trace.
    legs=('wall','magic','cavern','sneak','fire','camp','ambush')
    for later in reversed(legs[legs.index(name)+1:]):
        if later in b['continuous']:
            b=before_next_segment(b,b['continuous'][later])
    return b


def wall_report(b):
    b=through(b,'wall')
    wall=b['continuous']['wall']
    gate=b['playerResult']['gate']['wall']
    segment=dict(b,passage=wall,playerResult={'gate':gate})
    thief=thief_summary(segment)
    shaman=shaman_summary(segment,thief)
    arrival=dungeon_summary(segment,shaman,settled_at=wall['frames'][-1]['n'])
    arrival['effects']=message_effects(gate['audio'],arrival)
    arrival['firstUsePages']=dungeon_demand(segment,arrival)
    return dict(wallOrigin=b['quest']['controlsAt']+b['continuous']['wallAt'],
                breach=breach_summary(segment),thief=thief,shaman=shaman,dungeon=arrival,
                wallDemand=page_demand(segment))


def carried_weapons(changes,equipped):
    # The second sword need not be present when Renault is searched.
    # Require exact conservation from the corpse through Take All to HUD.
    ids=[0x47abf,0x66c44]
    first=changes[0]['weapons']
    counts=[w['source'] for w in first]
    require(equipped in ids and counts in ([1,0],[1,1]) and
            all(not w['count'] and not w['equipped'] for w in first),'unexpected captain inventory')
    for row in changes:
        items=row['weapons']
        require([number(w['id']) for w in items]==ids and
                all(w['source']>=0 and w['count']>=0 and w['source']+w['count']==total
                    for w,total in zip(items,counts)),'weapon count changed in pit')
    require(all(w['source']==0 and w['equipped'] is (number(w['id'])==equipped)
                for w in changes[-1]['weapons']),'weapon missing from pit HUD')
    return counts


def live_dungeon(b,report,destination):
    b=through(b,'magic')
    chain=b['continuous']
    passage=chain['magic']
    gate=b['playerResult']['gate']
    length={'magic':650,'zombie':ramp_end(b),'hall':ramp_end(b)+2000}[destination]
    require(passage['frames'][-1]['n']==length,'incomplete dungeon walk')
    reply=b['dungeon']['tutorial']
    effects=tutorial_effects(reply,report['dungeon'],gate['wall']['audio'])
    require('down' not in reply and reply['closed']+25<=chain['wall']['settled'] and
            b['music']['packets']>0,'unexpected save or incomplete dungeon audio')
    samples=passage['samples']
    require([r['n'] for r in samples]==[0,25,100],'missing live dungeon samples')
    equipped=number(report['gear']['form'])
    counts=carried_weapons(b['pitGear']['changes'],equipped)+[1,1]
    for r in samples:
        require(r['mq']==52 and r['cg']==30 and r['stages']==reply['prompt']['stages'] and
                r['kills']==report['shaman']['kills'] and number(r['id'])==0x22ff6 and
                number(r['back'])==0x2485c and 1004 in r['menus'] and
                not {1001,1007,1008,1009,1011}.intersection(r['menus']) and
                math.dist(r['player'],report['dungeon']['finalPosition'])<2 and
                [number(i['id']) for i in r['items']]==[0x47abf,0x66c44,0x47ac2,0x159826] and
                [i['count'] for i in r['items']]==counts and
                all(i['equipped'] is (number(i['id'])==equipped) for i in r['items']),
                'live dungeon state mismatch')
    segment=dict(b,passage=passage,playerResult={'gate':gate['magic']})
    result=dict(magicOrigin=b['quest']['controlsAt']+chain['magicAt'],
                tutorial=dict(confirmed=reply['closed'],effects=effects),state=samples[-1],
                magic=magic_summary(segment,live=True),dungeonDemand=page_demand(segment))
    if destination in ('zombie','hall'):
        result['zombie']=zombie_summary(segment,result['magic'])
        result['ramps']=ramp_summary(segment,result['zombie'],destination=='hall')
    if destination=='hall':
        result['hall']=hall_summary(segment)
    return result


def entry_samples(b,name,previous,items,*,cell,position,dead=None):
    samples=b['continuous'][name]['samples']
    require([s['n'] for s in samples]==[0,25,100],f'incomplete {name} entry samples')
    for row in samples:
        require(number(row['id'])==cell and number(row['back'])==0x2485c and
                all(row[k]==previous[k] for k in ('cg','mq','stages','kills')) and
                row['items']==items and (dead is None or row['dead']==dead) and
                math.dist(row['player'],position)<2 and 1004 in row['menus'] and
                not {1001,1007,1008,1009,1011}.intersection(row['menus']),
                f'changed {name} entry state')
    return samples[-1]


def live_cavern(b,report,path):
    b=through(b,'cavern')
    prev=b['zombie']['changes'][-1]
    state=entry_samples(b,'cavern',prev,report['state']['items'],cell=0x22ff6,
                        position=report['hall']['finalPosition'],dead=prev['dead'][4:])
    chain=b['continuous']
    segment=dict(b,passage=chain['cavern'],playerResult={'gate':b['playerResult']['gate']['cavern']})
    require('actorRefs' in b['cavern'] and 'save' not in b['cavern'] and
            b['cavern']['changes'][0]['kills']==state['kills'],
            'unexpected change before cavern approach')
    return dict(origin=b['quest']['controlsAt']+chain['cavernAt'],state=state,
                logicalDemand=page_demand(segment),**cavern_report(segment,path))


def patrol_save(b,swap):
    # MQ01 autosaves immediately before the sneak lesson is displayed.
    # Do not mistake an earlier prison autosave or the manual F5 for this one.
    changes=[r for r in b.get('saveRotation',[]) if r['swap']==swap]
    require(len(changes)==2 and [r['op'] for r in changes]==['delete','move'] and
            all(r['result']==1 and not r['quick'] for r in changes) and
            not changes[0]['auto'] and changes[1]['auto'] and changes[1]['backup'],
            'missing patrol autosave rotation')
    opens=[e for e in b['saveOpens'] if e['swap']==swap and e['auto'] and
           number(e['result'])!=0xffffffff]
    handles=[e['result'] for e in opens]
    io=b['saveIO']
    events=io['events']
    files=b['saveDigests']
    if len(opens)==2:
        # The original game creates and closes an empty file, then opens
        # that same slot for the signed payload and header fixup.
        first,writer=opens
        pair=[e for e in events if e['handle'] in handles]
        require(first['result']!=writer['result'] and first.get('creation')==2 and
                number(first['access'])==0x40000000 and writer.get('creation')==3 and
                number(writer['access'])==0xc0000000 and len(pair)>1 and
                pair[0]['handle']==first['result'] and pair[0]['op']=='CloseHandle' and
                pair[0]['result']==1 and not pair[0]['quick'] and pair[0]['at']==0 and
                all(e['handle']==writer['result'] for e in pair[1:]),'invalid patrol create/reopen')
        handles=handles[1:]
    require(len({files.get(k) for k in ('autosave.ess','autosave.bak','quicksave.ess')} - {None})==3 and
            'quicksave.bak' not in files and len(handles)==1 and
            sum(e['op']=='WriteFile' for e in events)==io['writes'],'incomplete patrol save history')
    changes=[e for e in events if e['handle'] in handles]
    writes=[e for e in changes if e['op']=='WriteFile']
    require(writes and changes[0] is writes[0] and writes[0].get('tes4Signature') and
            sum(e['op']=='CloseHandle' for e in changes)==1 and changes[-1]['op']=='CloseHandle' and
            changes[-1]['result']==1 and not any(e['op']=='ReadFile' for e in changes),
            'incomplete patrol autosave')
    end=cursor=0
    for e in changes[:-1]:
        require(not e['quick'] and number(e['at'])==cursor,'invalid patrol cursor')
        if e['op']=='SetFilePointer':
            cursor=number(e['result'])
            require(0<=cursor<=end,'invalid patrol seek')
        else:
            require(e['op']=='WriteFile' and e['result']==1 and e['bytes']==e['requested'] and
                    number(e['bytes'])>0,'invalid patrol write')
            cursor+=number(e['bytes'])
            end=max(end,cursor)
    require(end==slots(b)[False],'wrong patrol autosave size')
    return dict(swap=swap,bytes=end,writes=len(writes),rotated=True)


def live_patrol(b,report,path,tripwire):
    b=through(b,'sneak')
    chain=b['continuous']
    passage=chain['sneak']
    gate=b['playerResult']['gate']['sneak']
    segment=dict(b,passage=passage,playerResult={'gate':gate})
    origin=b['quest']['controlsAt']+chain['sneakAt']
    state=entry_samples(b,'sneak',b['cavern']['changes'][-1],report['state']['items'],cell=0x380bd,
                        position=report['cavern']['travel']['finalPosition'])
    require(passage['frames'][-1]['n']==(tripwire_end(b['tripwire']) if tripwire else 1100) and
            b['sneak']['changes'][0]['kills']==state['kills'] and 'save' not in b.get('tripwire',{}),
            'unexpected patrol duration, combat or manual save')
    trip=patrol_report(segment,path,tripwire=tripwire)
    result=dict(origin=origin,state=state,approach=trip,logicalDemand=page_demand(segment),
                autosave=patrol_save(b,origin+trip['tutorials'][0]['opened']-1))
    if tripwire:
        result['tripwire']=crossing(segment,path)
    return result


def live_fire(b,report,path,destination):
    b=through(b,'fire')
    chain=b['continuous']
    passage=chain['fire']
    gate=b['playerResult']['gate']
    segment=dict(b,passage=passage,playerResult={'gate':gate['fire']})
    previous=b['tripwire']['changes'][-1]
    state=entry_samples(b,'fire',previous,report['state']['items'],cell=0x380bd,
                        position=report['patrol']['tripwire']['finalPosition'],dead=previous['dead'])
    leg=b['fire']
    push=includes(destination,'logs')
    loot=includes(destination,'chest')
    require(all(s['wire']==previous['wire'] and s['scripts']==previous['scripts'] for s in passage['samples'])
            and passage['frames'][-1]['n']==(2250 if loot else 2100 if push else 1050)
            and ('logs' in leg)==push and ('chest' in leg)==loot and 'save' not in leg,
            'wrong live detour or trap state')
    result=dict(origin=b['quest']['controlsAt']+chain['fireAt'],state=state,
                logicalDemand=page_demand(segment),detour=fire_crossing(leg,path,push=push,loot=loot))
    if push:
        result['logs']=log_summary(segment,live=True)
        require(result['logs']['playerKills']==state['kills'],'kill count changed on log approach')
    if loot:
        result['defense']=chest_defense(leg,gate['fire']['audio'],result['logs'])
        earlier=(gate['prison'],gate,gate['wall'],gate['magic'],gate['cavern'],gate['sneak'])
        result['chest']=chest_summary(segment,live=True,prior_audio=(e for driver in earlier for e in driver['audio']))
    return result


def camp_arrival(leg,travel,items):
    final=leg['travel'][-1]
    rows=leg.get('samples',[])
    end=leg.get('liveEnd',8700)
    require(end in (8700,12000) and [r['n'] for r in rows]==[end-100,end-50,end] and travel['hud']<=end-100,
            'missing live Subterrane arrival samples')
    for row in rows:
        require(number(row['id'])==0x22288 and number(row['back'])==0x2485c and
                row['cg']==30 and row['mq']==82 and
                all(row[k]==final[k] for k in ('cg','mq','kills','stages')) and
                1004 in row['menus'] and not {1001,1007,1008,1009,1011}.intersection(row['menus']) and
                row['items'][:-1]==items and row['items']==rows[0]['items'] and
                number(row['items'][-1]['id'])==0x9310 and row['items'][-1]['count']==1 and
                math.dist(row['player'],travel['finalPosition'])<2,'changed live Subterrane state')
    return rows[-1]


def live_camp(b,report,path,subterrane,recovery):
    b=through(b,'camp')
    chain=b['continuous']
    passage=chain['camp']
    gate=b['playerResult']['gate']['camp']
    previous=b['fire']['chest']['samples'][-1]
    items=report['state']['items']
    state=entry_samples(b,'camp',previous,items,cell=0x380bd,position=previous['player'])
    leg=b['camp']
    first=leg['changes'][0]
    require(previous['chest']['count']==3 and all(r['chest']==previous['chest'] for r in passage['samples']) and
            all(first[k]==state[k] for k in ('kills','cg','mq','stages')) and
            passage['frames'][-1]['n']==(leg.get('liveEnd',8700) if subterrane else 6200) and
            ('travel' in leg)==subterrane and 'save' not in leg and 'heal' in leg,
            'unexpected camp entry, duration or save')
    segment=dict(b,passage=passage,playerResult={'gate':gate})
    result=camp_summary(segment,path,subterrane=subterrane)
    if 'recovery' in leg:
        result['pitReturn']=check_return(leg['recovery'],recovery)
        before,after=leg['reached'][20:22]
        require(before['node']==271 and before['n']<result['pitReturn']['depart'] and
                result['pitReturn']['arrival']<after['n'],'camp pit return out of order')
    result.update(origin=b['quest']['controlsAt']+chain['campAt'],state=state,
                  logicalDemand=page_demand(segment))
    if subterrane:
        result['arrival']=camp_arrival(leg,result['travel'],items)
        require(result['arrival']['kills']==state['kills']+result['combat']['killDelta'],
                'wrong kill count at Subterrane arrival')
    return result


def live_ambush(b,report,path,destination):
    previous=report['camp']['arrival']
    state=entry_samples(b,'ambush',previous,previous['items'],cell=0x22288,position=previous['player'])
    passage=b['continuous']['ambush']
    gate=b['playerResult']['gate']['ambush']
    meet=includes(destination,'emperor')
    choose=includes(destination,'birthsign')
    leg=b['ambush']
    require(passage['frames'][-1]['n']==(6150 if choose else 3900 if meet else 3300) and
            ('meeting' in leg)==meet and ('sign' in leg)==choose and 'guard' not in leg and 'save' not in leg and
            [s for s in gate['stages'] if s['n']<=100]==[dict(n=0,cg=30,mq=82)],
            'unexpected live ambush route')
    segment=dict(b,passage=passage,playerResult={'gate':gate})
    result=ambush_summary(segment,path,meet=meet,choose=choose)
    require(result['encounter']['playerKills']==state['kills'],'kill count changed on ambush handoff')
    result.update(origin=b['quest']['controlsAt']+b['continuous']['ambushAt'],state=state,
                  logicalDemand=page_demand(segment))
    return result


def verify(trace,dungeon=False,*,destination=None,paths=None):
    dungeon=dungeon or destination is not None
    b=trace['build']
    require(trace['stop']['reason']=='player route collected','continuous route stopped')
    origin=handoff(b)
    gate=b['playerResult']['gate']
    first=gate['prison']
    chain=b['continuous']
    cavern=includes(destination,'cavern')
    patrol=includes(destination,'sneak')
    tripwire=includes(destination,'tripwire')
    fire=includes(destination,'fire')
    camp=includes(destination,'camp')
    ambush=includes(destination,'ambush')
    require(('wall' in chain)==dungeon and ('magic' in chain)==(destination is not None) and
            ('cavern' in chain)==cavern and ('sneak' in chain)==patrol and
            ('tripwire' in b)==tripwire and ('fire' in chain)==fire and ('fire' in b)==fire and
            ('camp' in chain)==camp and ('camp' in b)==camp and
            ('ambush' in chain)==ambush and ('ambush' in b)==ambush,
            'wrong continuous destination')
    stages=[s['cg'] for s in first['stages'] if s['cg']>=19]
    require(stages==[19,20] and len(first['dialogue']['replies'])==4 and
            first['forwardPolls']==125,'missing prison progression')
    sizes=slots(b)
    writes=[e for e in b['saveIO']['events'] if e['quick'] and e['op']=='WriteFile']
    require(b['saveProbe']['before']==[] and not b['saveProbe']['recovered'] and
            sorted(b['saveProbe']['after'])==[1,3 if patrol else 2] and b['saveStats']['files']==3 and
            writes and writes[0].get('tes4Signature') and
            all(e['result']==1 and e['bytes']==e['requested'] for e in writes) and
            max(number(e['at'])+number(e['bytes']) for e in writes)==sizes[True] and
            not any(e['op']=='ReadFile' and e['quick'] for e in b['saveIO']['events']),
            'expected a quicksave without Continue')
    # Only the input script's frame origin changes. Retain absolute scene
    # numbers in the player samples and the raw page intervals.
    segment=dict(b,passage=chain['pit'],quest=dict(b['quest'],controlsAt=origin))
    walk=b['passageWalk']
    report=phase(segment)
    require([s['cg'] for s in report['stages']][:4]==[20,22,23,24] and
            report['oneShotsSinceAmbush'] and len(walk['reached'])==10 and
            walk['turn']<walk['down']<walk['up']==walk['reached'][-1]['n'] and walk['polls']>0,
            'missing tunnel, ambush or sound')
    gear=gear_summary(segment)
    result=dict(mode='Node, New Game without Continue, simulated display, 1.0.228',wasmSha256=b['wasmSha256'],
                prisonStages=first['stages'],dialogue=first['dialogue']['replies'],
                sceneSwaps=b['sceneSwaps'],controlsAt=b['quest']['controlsAt'],quickBytes=sizes[True],revisions=b['saveProbe']['after'],
                pitOrigin=origin,pitPhase=report,pit=pit_summary(segment),
                combat=combat_summary(segment),loot=loot_summary(segment),gear=gear,gearAudio=gear_audio(segment,gear))
    if dungeon:
        result.update(wall_report(b))
        if destination:
            result.update(live_dungeon(b,result,'hall' if cavern else destination))
        if cavern:
            paths=paths or route_paths(destination)
            result['cavern']=live_cavern(b,result,paths['cavern'])
            if patrol:
                result['patrol']=live_patrol(b,result,paths['sneak'],tripwire)
            if fire:
                result['fire']=live_fire(b,result,paths['fire'],destination)
            if camp:
                result['camp']=live_camp(b,result,paths['camp'],includes(destination,'subterrane'),paths['return'])
            if ambush:
                result['ambush']=live_ambush(b,result,paths['ambush'],destination)
    else:
        result['logicalDemand']=page_demand(segment)
    return result


def dispatch_hash(directory):
    from tools.trial_routes import compare_objects
    from tools.passage_cache import digest
    trial=json.loads((directory/'objects.json').read_bytes())
    if directory.resolve()!=(ROOT/'build/post').resolve():
        compare_objects(json.loads((ROOT/'build/post/objects.json').read_bytes()),trial)
    sha=digest(directory/'oblivion.wasm')
    require(sha==trial['wasm']['sha256'],'stale continuous trial')
    return sha


def route_paths(destination):
    if not includes(destination,'cavern'):
        return {}
    image=os.environ['REOBLIVION_IMAGE']
    paths=dict(cavern=cavern_path(image))
    if destination!='cavern':
        paths['sneak']=patrol_path(image,tripwire=includes(destination,'tripwire'))
    if includes(destination,'fire'):
        paths['fire']=fire_path(image,push=includes(destination,'logs'))
    if includes(destination,'camp'):
        paths['return']=return_path(image)
        paths['camp']=camp_path(image,subterrane=includes(destination,'subterrane'))
    if includes(destination,'ambush'):
        paths['ambush']=ambush_path(image)
    return paths


def route_stop(trace):
    """Describe a failed run without dumping saves, paths, registers or the full trace."""
    stop=trace['stop']
    build=trace.get('build',{})
    summary={k:stop[k] for k in ('reason','pc','site','symbol') if k in stop}
    summary['sceneSwaps']=build.get('sceneSwaps',0)
    for name in ('ambush','camp','fire','tripwire','sneak','cavern','zombie','magic','dungeon','pitGear','pitLoot','pitCombat'):
        leg=build.get(name,{})
        rows=leg.get('trail',[]) if name=='fire' else leg.get('changes',[])
        if not rows:
            continue
        death=next((r for r in rows if r.get('dead' if name=='fire' else 'playerState') in (1,2)),None)
        last=rows[-1]
        summary.update(section=name,lastChange={k:last[k] for k in
            ('n','id','mq','cg','playerState','kills','menus','dead') if k in last})
        if name=='pitLoot' and leg.get('aim'):
            frame,distance,_,_,target=leg['aim'][-1]
            summary['aim']=dict(n=frame,distance=distance,target=target)
            if leg.get('bend'):
                summary['bend']=[step['node'] for step in leg['bend']['steps']]
        if name=='ambush':
            summary['conversationEvents']=len(leg.get('meeting',{}).get('events',[]))
            summary['signClicks']=len(leg.get('sign',{}).get('clicks',[]))
        if name=='camp':
            if leg.get('trail'):
                point=leg['trail'][-1]
                summary['campPosition']=[round(point[k],1) for k in ('x','y','z') if k in point]
            if 'recovery' in leg:
                steps=leg['recovery']['steps']
                summary['returnSteps']=len(steps)
                if steps:
                    summary['returnNode']=steps[-1]['node']
            summary['potionCounts']=leg.get('heal',{}).get('counts',[])
            summary['tutorials']=[r['stage'] for r in leg.get('notices',[])]
            if leg.get('travel'):
                summary['lastCell']=leg['travel'][-1]['id']
        if name=='fire':
            logs=leg.get('logs',{}).get('changes',[])
            if logs:
                summary['runners']=logs[-1]['dead']
                summary['rolling']=logs[-1]['rolling']
            chest=leg.get('chest',{})
            if chest.get('changes'):
                final=chest['changes'][-1]
                summary['chest']={k:chest[k] for k in ('down','opened','click','closed') if k in chest}
                summary['chest'].update(lastChange=final['n'],remaining=final['source'],
                                        carried=final['count'],menus=final['menus'],
                                        samples=len(chest.get('samples',[])))
            guard=leg.get('guard',{})
            if guard:
                summary['attacks']=len(guard.get('attacks',[]))
                summary['tutorials']=[e['stage'] for e in guard.get('notices',[])]
        if death:
            summary['playerDownAt']=death['n']
        if leg.get('reached'):
            point=leg['reached'][-1]
            summary['waypoints']=len(leg['reached'])
            summary['lastNode']=point.get('node')
        if leg.get('attacks'):
            attack=leg['attacks'][-1]
            summary['lastAttack']=attack.get('n') if isinstance(attack,dict) else attack
        break
    return summary


def keep_trace(data):
    # Raw traces include registers and game data. Keep each attempt private
    # and separate from the small, checked-in summaries.
    with NamedTemporaryFile(dir=ROOT/'build',prefix='continuous-',suffix='.json',delete=False) as out:
        out.write(data)
    return Path(out.name)


def check_trace(path,*,dungeon=False,destination=None,dispatch=None):
    """Re-evaluate an existing capture without executing guest code or writing reports."""
    trace=json.loads(path.read_bytes())
    sha=dispatch_hash(dispatch or ROOT/'build/post')
    require(trace['build']['wasmSha256']==sha,'trace belongs to a different Wasm build')
    return verify_capture(trace,dungeon,destination,None)


def run(report=False,dungeon=False,*,destination=None,dispatch=None,progress=False,keep=False):
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    sha=dispatch_hash(dispatch) if dispatch else None
    cmd=['node','tools/trace.mjs',str(dispatch.resolve()) if dispatch else 'build/post','generated/post/initializers/initializers.json',
         '--trace-forms','--trace-new-game','--trace-scene','--link-scene','--follow-scene',
         '--trace-done','--trace-cubes','--trace-player','--trace-passage','--walk-passage',
         '--follow-ambush','--pit-combat','--pit-loot','--pit-gear','--continuous-gear']
    if progress:
        cmd.append('--trace-progress')
    if dungeon or destination:
        cmd.extend(['--walk-breach','--take-thief','--search-shaman','--enter-dungeon'])
    paths=route_paths(destination)
    env=dict(os.environ)
    for name,path in paths.items():
        env[f'REOBLIVION_{name.upper()}_PATH']=json.dumps(path)
    if destination:
        cmd.extend(FLAGS[step] for step in STEPS[:STEPS.index(destination)+1])
    if includes(destination,'camp'):
        cmd.append('--heal-camp')
    with TemporaryDirectory(prefix='reoblivion-continuous-') as work:
        result=subprocess.run(cmd,cwd=ROOT,env=dict(env,REOBLIVION_SAVE_PROBE=work),
                              stdout=subprocess.PIPE,timeout=3000 if paths else 1800)
    if keep and result.stdout:
        print(f'Private trace saved to {keep_trace(result.stdout)}',file=sys.stderr)
    trace=json.loads(result.stdout)
    capture_unmapped(trace,False,REPORT if report else None)
    if trace['stop']['reason']=='player route collected':
        result.check_returncode()
    require(not sha or trace['build']['wasmSha256']==sha,'continuous trial changed')
    return verify_capture(trace,dungeon,destination,paths)


def verify_capture(trace,dungeon,destination,paths):
    if trace['stop']['reason']!='player route collected':
        raise ValueError('continuous route stopped '+json.dumps(route_stop(trace),separators=(',',':')))
    try:
        return verify(trace,dungeon,destination=destination,paths=paths)
    except ValueError as error:
        # The last Present alone is not proof of successful progression.
        # Keep the failed condition and a small state summary together.
        raise ValueError(str(error)+' '+json.dumps(route_stop(trace),separators=(',',':'))) from error


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',action='store_true')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--keep-trace',action='store_true',help='save private Node output in build/ before validation')
    mode.add_argument('--check-trace',type=Path,help='validate a saved capture locally without replay or publication')
    parser.add_argument('--dispatch',type=Path,help='compatible directory with a trial dispatcher')
    parser.add_argument('--progress',action='store_true',help='report live input checkpoints on stderr')
    parser.add_argument('--enter-dungeon',action='store_true',help='cross the wall, take the key and enter the next cell')
    for step in STEPS:
        parser.add_argument(FLAGS[step],dest=step,action='store_true',help=f'include all steps through {step}')
    args=parser.parse_args()
    destination=next((s for s in reversed(STEPS) if getattr(args,s)),None)
    if args.check_trace:
        if args.report or args.progress:
            parser.error('--report and --progress require a live run')
        result=check_trace(args.check_trace,dungeon=args.enter_dungeon,destination=destination,dispatch=args.dispatch)
    else:
        result=run(args.report,args.enter_dungeon,destination=destination,dispatch=args.dispatch,
                   progress=args.progress,keep=args.keep_trace)
    if args.report:
        name=destination or ('dungeon' if args.enter_dungeon else 'gear')
        if args.dispatch:
            name+='-'+result['wasmSha256'][:12]
        (REPORT/f'passage-continuous-{name}-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result))
