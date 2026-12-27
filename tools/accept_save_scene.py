"""Check two Chrome launches on one private origin with no save transfer."""
import json
import math
import sys

from tools.accept_probe import check_browser
from tools.analyze.pe import require


def check_gate(result,origin,dialogue=False):
    route=result['player'].get('gate',{})
    plays=[e for e in route.get('audio',[]) if e['type']=='play']
    rendered=result.get('webAudio',[])
    require(any(e['frames']==658944 and e['rate']==44100 and e['bits']==16 and
                e['channels']==1 and e['n']>=86 and e['volume']>-10000 and e['active']>500000 for e in plays) and
            any(e['n']==0 and e['volume']>-10000 for e in plays) and
            any(e['n']>=86 and e['frames']!=658944 and e['volume']>-10000 for e in plays) and
            len(plays)==len(rendered) and route.get('forwardPolls')==125,
            'missing gate audio '+str(route.get('audio'))[:360])
    for event,clip in zip(plays,rendered):
        require(event['id']==clip['id'] and event['rate']==clip['rate'] and len(clip['channels'])==2 and
                clip['frames']==math.ceil((event['frames']-event['offset'])*event['rate']/event['frequency']) and
                (event['volume']<=-10000 or any(ch['active']>0 and ch['rms']>0 and ch['peak']>0
                 for ch in clip['channels'])),
                'silent or incomplete dialogue '+str((event,clip))[:480])
    shots=result.get('gateFrames',[])
    ticks=[72,120,210]
    if dialogue:
        conversation=route.get('dialogue',{})
        replies=conversation.get('replies',[])
        require(len(replies)==4 and all(r['clips'] for r in replies) and
                1009 not in result['menus'],'incomplete dialogue capture')
        ticks.extend(r['click']+1 for r in replies)
        require(len(shots)==7 and all(f['changed']>0 for f in shots[3:]),'missing dialogue images')
    require(len(shots)==len(ticks) and all(f['frame']==origin+tick and
            f['checked']==640*480 and f['programs']>0 for f,tick in zip(shots,ticks)),
            'missing gate frame')
    if dialogue:
        # All PCM snapshots have been checked above. Store per-reply metrics
        # and the selected images' pixel counts, without repeating the buffer log.
        route['playCount']=len(plays)
        route['audioFrames']=sum(clip['frames'] for clip in rendered)
        del route['audio'],result['webAudio']
        route['states']=[s for s in route['states'] if s['n'] in (72,210,310)]
        route['party']=[s for s in route['party'] if s['n']%100==0 or s['n']==conversation['guardInside']]
        return origin+conversation['guardInside']+3
    return origin+310


def check_pickup(result,origin):
    route=result['player'].get('pickup',{})
    states=route.get('states',[])
    frames=[*result.get('pickupFrames',[]),result['last']]
    ticks=[72,106,136]
    require(len(states)==len(frames)==len(ticks) and route.get('keys')==[106,107] and
            route.get('reference')==0x1fc19 and route.get('form')==0x1f1dc and
            route.get('moves'),'incomplete pickup route')
    for n,state,frame in zip(ticks,states,frames):
        require(state['n']==n and frame['frame']==origin+n and frame['checked']==640*480 and
                frame['programs']>0 and (n==72 or frame['changed']>0),'missing pickup capture')
    before,aim,after=states
    require(before['model'] and aim['model'] and aim['selected']==route['reference'] and
            not after['model'] and after['selected']!=route['reference'] and
            before['count']==aim['count']==after['count']-1,'pickup transfer mismatch')
    return origin+ticks[-1]


def check_contact(result,origin):
    route=result['player'].get('contact',{})
    states=route.get('samples',[])
    frames=[*result.get('contactFrames',[]),result['last']]
    ticks=[72,175,194,210,245]
    require(len(states)==len(frames)==len(ticks) and route.get('forwardPolls')==120 and
            route.get('backPolls')==20 and 72<route['firstContact']<=175 and
            route['approach']>20 and 0<=route['spread']<12 and route['retreat']>10,
            'incomplete contact route')
    for n,state,frame in zip(ticks,states,frames):
        require(state['n']==n and frame['frame']==origin+n and frame['checked']==640*480 and
                frame['programs']>0 and (n not in (175,245) or frame['changed']>0),
                'missing contact capture')
        if n in (72,245):
            require(state['ground'] and not state.get('wall'),'missing separation')
        if n in (175,194):
            require(state.get('wall',{}).get('layer')==1,'missing opposing surface')
    return origin+ticks[-1]


def check_perspective(result,origin):
    route=result['player'].get('perspective',{})
    states=route.get('states',[])
    frames=[*result.get('perspectiveFrames',[]),result['last']]
    ticks=[75,110,150,185,210]
    require(route.get('keys')==[75,115] and route.get('wheel')==[[150,-120],[190,1200]] and
            len(states)==len(frames)==len(ticks),'incomplete perspective inputs')
    for i,(n,state,frame) in enumerate(zip(ticks,states,frames)):
        require(state['n']==n and state['third']==i%2 and not state['freeLook'] and
                state['armsCulled']==i%2 and state['bodyCulled']==1-i%2,
                'unexpected player model')
        require(frame['frame']==origin+n and frame['checked']==640*480 and frame['programs']>0 and
                (not i or frame['changed']>0),'missing perspective capture')
    return origin+ticks[-1]


def check_quicksave(player,io,opens):
    quest=player['quest']
    require(quest.get('selected') and quest.get('activeForm') and player['polls'].get('f5')==2 and
            math.dist(player['atSave'],player['before'])>2,'missing F5 after movement')
    require(any(o.get('quick') and o['swap']>=quest['controlsAt']+74 and
                int(str(o['result']),0)!=0xffffffff for o in opens) and
            any(e.get('quick') and e.get('tes4Signature') for e in io['events']),
            'missing quicksave write')


def check_resume(first,player,quick):
    if quick:
        quest=player['quest']
        require(quest.get('resumedHUD') and first['quest'].get('activeForm') and
                quest.get('activeForm')==first['quest']['activeForm'],'quest not restored')
    distance=math.dist(player['before'],first['atSave' if quick else 'before'])
    require(distance<2,'unexpected player position after Continue')
    return distance


def check_reads(io,opens,size,quick):
    require(not io['writes'],'save changed after Continue')
    end=0
    for opened in opens:
        if opened.get('quick',False)!=quick or int(str(opened['result']),0)==0xffffffff:
            continue
        events=[e for e in io['events'] if e['handle']==opened['result'] and e['result']==1
                and e.get('quick',False)==quick]
        if not events or events[-1]['op']!='CloseHandle':
            continue
        end=0
        reads=sorted((int(str(e['at']),0),int(str(e['bytes']),0))
                     for e in events if e['op']=='ReadFile')
        for start,n in reads:
            if start>end:
                break
            end=max(end,start+n)
        if end==size and size>0:
            return end
    raise ValueError('incomplete read of expected save')


def verify(chrome,routes,ranges,meta,manifest_reads):
    runs=[]
    quick=meta.get('quicksave',False)
    generations=[1,1] if quick else [1]
    def audit(response,sizes):
        result=json.loads(response)
        require('error' not in result,'save scene: '+response[:600])
        resume=bool(runs)
        frames=120
        if meta.get('player'):
            require(result.get('player',{}).get('forward',0)>0,'missing player motion')
            player=result['player']
            quest=player['quest']
            require((resume and quest.get('resumedHUD') and not quest.get('opened')) or
                    (quest.get('selected') and quest.get('payloadMatches') and quest.get('button')==1),
                    'missing quest selection')
            if resume:
                result['positionDelta']=check_resume(runs[0]['player'],player,quick)
            if meta.get('gate'):
                stream=result.get('soundtrack',{})
                require(stream.get('runs',0)>0 and stream['decoded']>44100 and stream['nonzero']>0 and
                        stream['peak']>0 and stream['packets']>=2,'missing music decode '+str(stream))
                frames=check_gate(result,quest['controlsAt'],meta.get('dialogue',False))
            elif meta.get('pickup'):
                frames=check_pickup(result,quest['controlsAt'])
            elif meta.get('contact'):
                frames=check_contact(result,quest['controlsAt'])
            elif meta.get('perspective'):
                frames=check_perspective(result,quest['controlsAt'])
            elif meta.get('inventory'):
                frame=result.get('inventoryFrame',{})
                require(frame.get('frame')==quest['controlsAt']+126 and frame['checked']==640*480 and
                        frame['changed']>0 and frame['draws']>0 and player.get('inventory'),
                        'missing inventory capture')
                frames=quest['controlsAt']+162
            else:
                frames=quest['controlsAt']+(105 if quick and not resume else 72)
            require(120<=frames<=(8240 if meta.get('dialogue') else 480),'player frame limit')
        require(result['resume']==resume and result['entry']==(0x45ea00 if resume else 0x51e6e0)
                and result['before']==(generations if resume else []) and result['after']==generations
                and result['frames']==result['last']['frame']==frames and 1004 in result['menus']
                and result['last']['checked']==640*480 and result['last']['changed']>0,
                'missing save or HUD '+response[:800])
        io=result.pop('saveIO')
        opens=result.pop('saveOpens')
        if resume:
            require(result['digest']==runs[0]['digest'] and result['saveBytes']==runs[0]['saveBytes']
                    and not io['writes'],'save changed after Continue')
            result['readCoverage']=check_reads(io,opens,result['saveBytes'],quick)
        else:
            if quick:
                check_quicksave(result['player'],io,opens)
            require(io['writes'] and any(e.get('tes4Signature') for e in io['events'])
                    and any(p['variation'] for p in result['previews']),'missing ESS or preview '+response[:600])
        result.update(writes=io['writes'],opens=len(opens))
        assets=sum(n for path,_,n in sizes if path.startswith('/assets/'))
        engine=sum(n for _,_,n in sizes)-assets
        manifests=sum(n for _,n in manifest_reads)
        require(engine==(0 if resume else meta['engine']['encodedBytes']) and
                assets+engine+manifests==result['io']['arrived']['bytes'],'unexpected network totals')
        result.update(engineNetworkBytes=engine,assetEncodedBytes=assets,manifestBytes=manifests,
                      ranges=len(sizes),maxRange=max((n for _,_,n in sizes),default=0))
        runs.append(result)
        manifest_reads.clear()
        meta['restored']=True

    def progress(resume,frame,stage,choices):
        print(f'Continue={resume} frame={frame} CharacterGen={stage} choices={choices}',file=sys.stderr,flush=True)

    response,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None,
                                 progress=progress if meta.get('dialogue') else None,
                                 timeout=1800 if meta.get('dialogue') else 900,
                                 max_result_bytes=4194304 if meta.get('dialogue') else 262144 if meta.get('gate') else 65536,
                                 restart=audit,visible=meta.get('listen',False))
    audit(response,sizes)
    return dict(first=runs[0],reopened=runs[1])
