"""Verify the patrol trigger, tripwire and three chained swinging maces in Natural Caverns."""
from math import dist, hypot

from tools.analyze.pe import require
from tools.trace_passage import number, slots


def mechanisms(rows):
    # GetDestroyed at 004ED694 tests bit 13 of the reference flags.
    scripts=[r['scripts'] for r in rows]
    require(scripts and scripts[0]==[0,0,[0,0],[0,0],[0,0]] and
            all(len(s)==5 and s[0] in (0,1) and s[1] in (0,1) and
                bool(number(row['wire'])&0x2000)==bool(s[1])
                for s,row in zip(scripts,rows)),'wrong tripwire state')
    def transitions(values,expected):
        changes=[(r['n'],v) for i,(r,v) in enumerate(zip(rows,values)) if not i or values[i-1]!=v]
        require([v for _,v in changes]==expected,'incomplete trap sequence')
        return [n for n,_ in changes[1:]]
    zone,=transitions([s[0] for s in scripts],[0,1])
    wire,=transitions([s[1] for s in scripts],[0,1])
    chain=[]
    for index,ref in enumerate(('0x00051ACB','0x00051ACC','0x00051ACA'),2):
        start,forward,reduced=transitions([s[index] for s in scripts],[[0,0],[1,20],[2,20],[3,5]])
        chain.append(dict(ref=ref,start=start,forward=forward,reduced=reduced))
    require(zone<wire<=chain[0]['start'] and
            all(a['forward']<=b['start']<a['reduced'] for a,b in zip(chain,chain[1:])),
            'wrong activation chain')
    return dict(zone=zone,wire=wire,maces=chain)


def tripwire_end(leg):
    if 'liveEnd' not in leg:
        return 4500
    require(leg['liveEnd']==5000 and 'save' not in leg and leg['reached'] and
            leg['reached'][-1]['node']==11 and 4460<leg['reached'][-1]['n']<=4960 and
            leg['trail'] and leg['trail'][-1]['n']==5000,'invalid extended tripwire route')
    return 5000


def crossing(b,path):
    leg=b['tripwire']
    rows,keys,trail=leg['changes'],leg['keys'],leg['trail']
    require(rows and rows[0]['n']==1101 and
            all(number(r['id'])==0x380bd and r['cg']==30 and not r['playerState'] and
                82 in r['stages'] and 1007 not in r['menus'] for r in rows) and
            all(a['n']<d['n'] and a['kills']<=d['kills'] for a,d in zip(rows,rows[1:])),
            'interrupted tripwire crossing')
    result=mechanisms(rows)
    warning=warning_summary(leg)
    if warning:
        result['warning']=warning
    audio=b['playerResult']['gate']['audio']
    result['snap']=trap_effect(audio,result['wire'],(28115,26583,32768),warning)
    for mace in result['maces']:
        mace['sound']=trap_effect(audio,mace['start'],(62876,62470,32767),warning)
    require(len({m['sound']['n'] for m in result['maces']})==3,'missing distinct mace sounds')
    result['combat']=combat_summary(leg,result['zone'],audio,warning)
    reached=b['sneak']['reached']+leg['reached']
    require(len(path)==31 and len(reached)==30 and
            all(p['node']==i and hypot(p['x']-x,p['y']-y)<=55 and abs(p['z']-z)<100
                for p,(i,x,y,z) in zip(reached,path[1:])) and
            all(a['n']<d['n'] for a,d in zip(reached,reached[1:])), 'incomplete tripwire route')
    end=tripwire_end(leg)
    require(keys and len(keys)%2==0 and keys[0][0]>1100 and keys[-1][0]<=end-40 and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<d[0] for a,d in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'invalid tripwire movement')
    pos=lambda row:[row[k] for k in ('x','y','z')]
    require(trail and trail[-1]['n']>=end and dist(pos(trail[-1]),path[-1][1:])<100 and
            dist(trail[0]['actors'][1],trail[-1]['actors'][1])>100 and
            1004 in rows[-1]['menus'] and not {1001,1007,1008,1009,1011}.intersection(rows[-1]['menus']),
            'missing runner or destination HUD')
    return dict(result,waypoints=len(reached),walkPolls=leg['polls'],attacks=len(leg['attacks']),
                dead=rows[-1]['dead'],killDelta=rows[-1]['kills']-rows[0]['kills'],
                finalPosition=[round(v,2) for v in pos(trail[-1])])


def saved_state(b,writes):
    leg=b['tripwire']
    save,final=leg['save'],leg['changes'][-1]
    rows=save['samples']
    require([r['n'] for r in rows]==[4505,4550,4650] and
            all(number(r['back'])==0x2485c and r['items']==rows[0]['items'] and
                all(r[k]==final[k] for k in ('id','cg','mq','stages','kills','dead','wire','scripts')) and
                dist(r['player'],[2085,1654,-292])<100 and dist(r['player'],rows[0]['player'])<2
                for r in rows),'invalid tripwire save')
    return dict(down=save['down'],up=save['up'],state=rows[0],writes=sum(r['quick'] for r in writes),
                bytes=slots(b)[True],rotated=True)


def trap_effect(audio,start,signature,warning=None):
    """A modal notice may pause the buffer. A later Play must resume the exact sample."""
    def sound(e):
        return e['type']=='play' and tuple(number(e[k]) for k in ('frames','active','peak'))==signature and (
            e['channels'],e['rate'],e['bits'],e['loop'])==(1,44100,16,False) and e['volume']>-10000
    hits=[(i,e) for i,e in enumerate(audio) if start<=e['n']<=start+4 and sound(e) and not e['offset']]
    require(len(hits)==1,'missing or ambiguous trap effect')
    i,play=hits[0]
    events=iter(e for e in audio[i+1:] if e['id']==play['id'])
    end=next(events,None)
    result=dict(n=play['n'],frames=signature[0])
    if end and end['type']=='stop' and end.get('remainingFrames'):
        resume=next(events,None)
        offset=signature[0]-number(end['remainingFrames'])
        require(warning and abs(end['n']-warning['opened'])<=1 and resume and sound(resume) and
                0<offset<signature[0] and number(resume['offset'])==offset and
                abs(resume['n']-warning['closed'])<=1,'interrupted trap effect')
        result.update(pausedAt=end['n'],resumedAt=resume['n'],resumeOffset=offset)
        end=next(events,None)
    require(end and end['type']=='ended' and end['remainingFrames']==0 and
            end['n']>=result.get('resumedAt',play['n']),'missing trap audio completion')
    return dict(result,endedAt=end['n'],naturalEnd=True)


def warning_summary(leg):
    rows=leg['changes']
    opened=next((r for r in rows if 1011 in r['menus']),None)
    if not opened:
        require(not leg.get('warning') and not leg['clicks'],'unexpected health input')
        return None
    prompt=leg.get('prompt',{})
    n=opened['n']
    closed=leg.get('closed',0)
    require(leg.get('warning')==prompt.get('n')==n and 72 in opened['stages'] and
            all(72 not in r['stages'] for r in rows if r['n']<n) and
            opened['mq']==82 and prompt['stages']==opened['stages'] and
            number(prompt['active'])==0x1e723 and not prompt['callback'] and not prompt['arg'] and
            leg.get('button')==1 and leg.get('payloadMatches') and leg['clicks'] and
            n<leg['clicks'][0][0]<=leg['clicks'][-1][0]<closed and
            any(r['n']==closed and 1011 not in r['menus'] for r in rows),'invalid late health warning')
    return dict(stage=72,highest=82,opened=n,clicked=leg['clicks'][-1][0],closed=closed)


def combat_summary(leg,zone,audio,warning):
    casts,attacks,rows=leg['casts'],leg['attacks'],leg['changes']
    require(leg['castPolls']==3*len(casts) and all(zone<=c['n']<zone+225 and 175<=c['range']<=700
            for c in casts) and all(b['n']-a['n']>=65 for a,b in zip(casts,casts[1:])),'wrong trap cast')
    effects=[trap_effect(audio,c['n'],(0x22c72,0x224fe,31270),warning) for c in casts]
    require(all(a['n']>1100 and number(a['id']) in (0x3b526,0x3b513) and 0<=a['range']<154 for a in attacks) and
            all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])),'invalid goblin strike')
    fallen=[]
    for i,ref in enumerate(('0x0003B526','0x0003B513')):
        states=[r['dead'][i] for r in rows]
        require(states[0]==0 and states[-1] in (0,2) and all(v in (0,1,2) for v in states) and
                states==sorted(states),'unexpected patrol death state')
        if not states[-1]:
            continue
        n=next(r['n'] for r in rows if r['dead'][i])
        # NPC_Goblin_Death_01 and _02 from the local Sounds archive.
        matches=[tuple(number(e[k]) for k in ('frames','active','peak')) for e in audio
                 if e['type']=='play' and n-2<=e['n']<=n+2 and number(e['frames']) in (43903,50127)]
        require(len(matches)==1 and matches[0] in ((43903,43863,32616),(50127,49365,32768)),
                'missing goblin death sound')
        fallen.append(dict(ref=ref,dying=n,effect=trap_effect(audio,n-2,matches[0],warning)))
    return dict(castPolls=leg['castPolls'],spellSounds=effects,fallen=fallen)
