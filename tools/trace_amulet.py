"""Continue from the Sanctum entrance and witness the last ambush."""
import argparse
import json
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.accept_sanctum_audio import GATE_PCM
from tools.analyze.interior_path import interior_grid, route
from tools.analyze.pe import REPORT, ROOT, require
from tools.image.source import open_source
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_dungeon_restore import dungeon_restore
from tools.trace_ambush import voices
from tools.trace_camp import drinking_sounds, healing
from tools.trace_passage import gear_sound, number, reopen, run
from tools.trace_sanctum import route_audio


def amulet_path(image):
    with open_source(Path(image),image=True) as source:
        form,(points,edges)=interior_grid(source,0x22282)
    require(form==0x32a71 and len(points)==183,'unexpected Sanctum grid')
    ids=route((points,edges),points[0],points[108])
    require(len(ids)==25 and ids[6]==22,'unexpected Sanctum passage')
    return [[i,*map(round,points[i])] for i in ids]


def passage(leg,path,frames):
    steps,keys,trail=leg['reached'],leg['keys'],leg['trail']
    rows=leg['changes']
    trigger=next((r for r in rows if r['cg']==70),None)
    require(trigger and trigger['emperor'] and math.dist([trigger[k] for k in 'xyz'],trigger['emperor'])<300,
            'missing stage 70 proximity')
    require(keys and len(keys)%2==0 and 100<=keys[0][0]<keys[-1][0] and
            all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            leg['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'missing Sanctum passage input')
    require(20<=len(steps)<len(path) and
            all(a['n']<b['n'] for a,b in zip(steps,steps[1:])) and
            all(s['node']==node and keys[0][0]<s['n']<=trigger['n'] and
                math.hypot(s['x']-x,s['y']-y)<54 and abs(s['z']-z)<78
                for s,(node,x,y,z) in zip(steps,path[1:])) and
            [r['n'] for r in trail]==list(range(100,frames+1,10)),
            'incomplete Sanctum passage')
    return dict(grid='0x00032A71',waypoints=len(steps),walkPolls=leg['polls'],trigger=trigger['n'],
                distance=round(math.dist([trigger[k] for k in 'xyz'],trigger['emperor']),2))


def gate_sequence(leg,trigger,audio):
    rows=leg['changes']
    stages={}
    for r in rows:
        stages.setdefault(r['cg'],r['n'])
    tutorial=next((r['n'] for r in rows if r['mq']==84),None)
    applied=leg.get('profession',{}).get('applied',{}).get('n')
    def main_quest(r):
        if not tutorial or r['n']<tutorial:
            return r['mq']==82
        if r['mq']!=84 or 84 not in r['stages']:
            return False
        if applied and r['n']>=applied:
            return r['cg'] in (87,88) and 1030 not in r['menus']
        return r['cg']==87 and 1030 in r['menus']
    require(rows[0]['n']==100 and list(stages)[:5]==[68,70,71,72,73] and trigger==stages[70] and
            all(a['n']<b['n'] and a['cg']<=b['cg'] for a,b in zip(rows,rows[1:])) and
            all(number(r['id'])==0x22282 and not r['playerState'] and
                main_quest(r) and
                r['open']==(r['n']<trigger) and 1007 not in r['menus'] and
                r['dead'][1]==0 for r in rows),'invalid final ambush progression')
    sound=gear_sound(audio,trigger-2,trigger+2,GATE_PCM)
    require(sound.get('naturalEnd') and sound['endedAt']<=stages[72],'gate did not finish closing')
    return dict(door='0x0001760F',stages=stages,closed=trigger,sound=sound)


def healing_summary(leg,audio):
    result=healing(leg)
    result['sounds']=drinking_sounds(result['clicks'],audio)
    notices=leg['notices']
    if notices:
        notice,=notices
        prompt=notice['prompt']
        require(notice['stage']==36 and 36 not in leg['changes'][0]['stages'] and
                36 in prompt['stages'] and not prompt['callback'] and not prompt['arg'] and
                number(prompt['active'])==0x1e723 and notice['button']==1 and notice['payloadMatches'] and
                result['keys'][0][0]<prompt['n']<notice['clicks'][0][0]<notice['closed']<result['hud'],
                'invalid alchemy tutorial')
        result['tutorial']=[prompt['n'],notice['closed']]
    return result


def last_words(leg,stages,audio):
    rows=leg['changes']
    events=leg['events']
    require(74 in stages and events and events[0]['n']==stages[74] and
            events[-1]['type']=='closed' and events[-1]['cg']==74 and
            all(e['type']=='menu' and number(e['speaker'])==0x32a18 for e in events[:-1]),
            'missing emperor conversation')
    opened,closed=stages[74],events[-1]['n']
    require(all(number(r['amulet']['id'])==0x250a0 and not r['amulet']['equipped'] and
                r['amulet']['count']==int(r['n']>=opened) for r in rows),'wrong Amulet of Kings transfer')
    if 'down' in leg:
        require(stages[73]<=leg['down']<opened and leg['up']==leg['down']+2 and
                (number(leg['activated'])==0x32a18 if 'activated' in leg else
                 any(0<=leg['down']-p['n']<10 and number(p['target'])==0x32a18 for p in leg['trail'])),
                'missing emperor activation')
    speech=[e for e in audio if opened<=e['n']<closed]
    clips=voices(speech,opened)
    require([c['frames'] for c in clips]==[436608,255744,233856] and
            all(c.get('end')=='ended' and c['remaining']==0 for c in clips) and
            all(a['at']<=b['n'] for a,b in zip(clips,clips[1:])),'incomplete final speech')
    return dict(speaker='0x00032A18',opened=opened,closed=closed,activation=leg.get('down'),
                item='0x000250A0',count=1,equipped=False,voices=clips)


def assassination(leg,stages,closed):
    rows=leg['changes']
    require([s for s in stages if 74<=s<=84 and s!=76]==[74,80,84],
            'incomplete assassination stages')
    require(all(r['disabled']==int(r['cg']==74) for r in rows if 73<=r['cg']<=84),
            'player controls were not restored correctly')
    transfer=next(r for r in rows if r['n']==stages[74])
    require(transfer['assassin'] and math.dist(transfer['assassin'],[3104,10369,-1389])<8,
            'assassin never reached the hidden entrance')
    def death(i):
        dying=next((r['n'] for r in rows if r['dead'][i]==1),0)
        dead=next((r['n'] for r in rows if r['dead'][i]==2),0)
        require(0<dying<dead and all(r['dead'][i]==2 for r in rows if r['n']>=dead),
                'missing actor death')
        return dict(dying=dying,dead=dead)
    glenroy,emperor,assassin=map(death,(0,2,3))
    require(closed<=emperor['dying']<=stages[80] and stages[80]<=assassin['dying'] and
            max(assassin['dead'],emperor['dead'],glenroy['dead'])<=stages[84] and
            all(r['kills']==17 for r in rows if r['n']<stages[80]) and rows[-1]['kills'] in (17,18),
            'wrong ambush timing')
    return dict(controlsDisabled=stages[74],controlsRestored=stages[80],
                glenroy=glenroy,emperor=emperor,assassin=assassin,playerKills=rows[-1]['kills'])


def defence(leg,stages,ambush,audio):
    attacks=leg['attacks']
    require(attacks and all(ambush['controlsRestored']<=a['n']<ambush['assassin']['dying'] and
            number(a['id'])==0x1e703 and 0<a['range']<154 for a in attacks) and
            all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])),'invalid final combat input')
    aimed=sum(number(a['target'])==0x1e703 for a in attacks)
    require(aimed==len(attacks),'attack outside assassin crosshair')
    guard=leg['guard']
    clicks=guard['clicks']
    require(84 in stages and 85 in stages and 86 in stages and 87 in stages and
            stages[84]<stages[85]<stages[86]<=guard['opened']<stages[87]<=guard['closed'] and
            len(clicks)==5 and all(c['kind']=='reply' and c['id']==101 and c['count']==1 for c in clicks)
            and all(number(e['speaker'])==0x32a17 for e in guard['events']),'incomplete Baurus dialogue')
    clips=voices([e for e in audio if e['n']<stages[87]],guard['opened'])
    require(len(clips)==14 and all(c.get('end')=='ended' and c['remaining']==0 for c in clips),
            'incomplete Baurus voice')
    boundaries=[guard['opened']-1]+[c['n'] for c in clicks]+[stages[87]]
    require([sum(a<c['n'] and c['at']<=b for c in clips) for a,b in zip(boundaries,boundaries[1:])]
            ==[2,5,1,2,3,1],'wrong speech order')
    screen=next((r for r in leg['changes'] if r['mq']==84),None)
    require(screen and stages[87]<=screen['n'] and {1011,1030}.issubset(screen['menus']) and
            any(r['n']==guard['closed'] and 1009 not in r['menus'] and 1030 in r['menus']
                for r in leg['changes']),'missing class tutorial')
    return dict(attacks=len(attacks),aimed=aimed,first=attacks[0]['n'],last=attacks[-1]['n'],
                guard='0x00032A17',opened=guard['opened'],closed=guard['closed'],
                replies=boundaries[1:-1],naturalEnds=len(clips),classMenu=stages[87],tutorial=screen['n'])


def profession(leg,guard):
    record=leg['profession']
    notice=record['notice']
    prompt=notice.get('prompt',{})
    require(prompt and guard['closed']<=record['opened']<=prompt['n'] and guard['tutorial']<=prompt['n']
            and 84 in prompt['stages'] and number(prompt['active']) in (0,0x1e723) and
            not prompt['callback'] and not prompt['arg'] and notice.get('button')==1 and
            notice.get('payloadMatches') and notice['clicks'] and
            all(prompt['n']<click[0]<notice['closed'] for click in notice['clicks']),
            'invalid class tutorial acknowledgement')
    clicks=record['clicks']
    require([(c['kind'],c['button']) for c in clicks]==[('done',4),('confirm',5)]
            and number(record.get('callback',0))==0x589b30,'missing class confirmation')
    done,confirm=[c['n'] for c in clicks]
    initial=record['initial']
    applied=record.get('applied')
    require(applied and initial['id'] and initial['id']==record['chosen']==applied['id'] and
            notice['closed']<initial['n']<=done<confirm<applied['n'],'wrong recommended class')
    def menus(n):
        return next(r['menus'] for r in reversed(leg['changes']) if r['n']<=n)
    require(1030 in menus(done) and not {1011,1001,1009}.intersection(menus(done)) and
            {1030,1001}.issubset(menus(confirm)) and 1030 not in menus(applied['n']),
            'class menu sequence mismatch')
    resumed=next((r['n'] for r in leg['changes'] if r['n']>applied['n'] and 1009 in r['menus']),None)
    return dict(dialogueResumed=resumed,tutorial=[prompt['n'],notice['closed']],activeQuest=prompt['active'],previous=initial['previous'],
                recommended=initial['id'],done=done,confirm=confirm,applied=applied)


def phase_pages(intervals,frames,stages,applied):
    """Include the interval ending at each observed milestone in that phase."""
    stops=[('approach',stages[70]),('meetEmperor',stages[74]),('lastWords',stages[80]),
           ('combat',stages[84]),('baurus',stages[87]),('class',applied),('afterClass',frames)]
    require(0<frames<=len(intervals),'missing route intervals')
    tail=intervals[-frames:]
    rows={}
    start=0
    for name,end in stops:
        require(start<end<=frames,'invalid route boundary')
        counts=tail[start:end]
        rows[name]=dict(through=end,pages=sum(counts),peak=max(counts))
        start=end
    return rows


def farewell(leg,stages,selection,audio):
    rows,guard=leg['changes'],leg['farewell']
    key_at=next((r['n'] for r in rows if r['key']['count']),None)
    require(key_at and 88 in stages and guard['opened']==selection['dialogueResumed'] and
            leg['guard']['clicks'][3]['n']<key_at<=leg['guard']['clicks'][4]['n']<stages[87] and
            selection['applied']['n']<guard['opened']<stages[88]<=guard['closed'] and
            guard['events'] and all(number(e['speaker'])==0x32a17 for e in guard['events']) and
            all(number(r['key']['id'])==0x1e702 and not r['key']['equipped'] and
                r['key']['count']==int(r['n']>=key_at) for r in rows),'missing CGExitKey transfer')
    require(all((r['next']==0 and not r['completed']) if r['n']<stages[88] else
                (r['next']==20 and r['completed']==[10,20] and number(r['active'])==0x1e724)
                for r in rows),'wrong MQ02 handoff')
    clicks=guard['clicks']
    replies=[c for c in clicks if c['kind']=='reply']
    require([c['count'] for c in replies]==[1,2,1] and clicks[:3]==replies and
            all(c['id']==101 for c in replies) and
            (len(clicks)==3 or len(clicks)==4 and clicks[-1]['kind']=='goodbye' and clicks[-1]['id']==3 and
             stages[88]<=clicks[-1]['n']<guard['closed']),'invalid farewell input')
    clips=voices([e for e in audio if e['n']<guard['closed']],guard['opened'])
    bounds=[guard['opened']-1]+[c['n'] for c in replies]+[stages[88]]
    require(len(clips)==5 and all(c.get('end')=='ended' and c['remaining']==0 for c in clips) and
            [sum(a<c['n'] and c['at']<=b for c in clips) for a,b in zip(bounds,bounds[1:])]==[1,1,1,2],
            'interrupted farewell voice')
    return dict(speaker='0x00032A17',opened=guard['opened'],closed=guard['closed'],clicks=clicks,
                key='0x0001E702',received=key_at,nextQuest='0x0001E724',stages=[10,20],
                handoff=stages[88],voices=clips)


def key_save(leg,selection):
    save=leg['save']
    samples=save['samples']
    down=save['down']
    require(leg['farewell']['closed']+80<=down and down%50==0 and save['up']==down+2 and
            [s['n'] for s in samples]==list(range(down,down+151,50)) and
            all(s['cg']==88 and s['mq']==84 and 84 in s['stages'] and s['next']==20 and
                s['completed']==[10,20] and number(s['active'])==0x1e724 and number(s['id'])==0x22282 and
                number(s['back'])==0x1cb91 and number(s['sign'])==0x1fd91 and
                s['profession']==selection['applied']['id'] and s['key']==leg['changes'][-1]['key'] and
                s['amulet']==leg['changes'][-1]['amulet'] and 1004 in s['menus'] and
                not {1001,1007,1008,1009,1011,1030}.intersection(s['menus']) and
                math.dist(s['player'],samples[0]['player'])<2 and s['items']==samples[0]['items']
                for s in samples),'invalid Sanctum exit save')
    return dict(down=down,up=save['up'],state=samples[0])


def check(saved,current,path,work,defend=False,choose=False,exit_key=False):
    report=dungeon_restore(saved,current,from_sanctum=True,amulet=True,defend=defend,choose_class=choose,exit_key=exit_key)
    b=current['build']
    leg=b['amulet']
    audio=b['playerResult']['gate']['audio']
    report['walk']=passage(leg,path,report['sampledFrames'])
    report['healing']=healing_summary(leg,audio)
    report['gate']=gate_sequence(leg,report['walk']['trigger'],audio)
    stages=report['gate']['stages']
    report['transfer']=last_words(leg,stages,audio)
    report['ambush']=assassination(leg,stages,report['transfer']['closed'])
    report['voices']=route_audio(audio)
    if defend:
        report['defence']=defence(leg,stages,report['ambush'],audio)
    if choose:
        report['profession']=profession(leg,report['defence'])
        report['phasePages']=phase_pages(b['pageReuse']['firstUse']['intervals'],report['sampledFrames'],
                                         stages,report['profession']['applied']['n'])
    if exit_key:
        report['farewell']=farewell(leg,stages,report['profession'],audio)
        report['save']=key_save(leg,report['profession'])
    report['reopened']=reopen(work,current if exit_key else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source checkpoint build')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--defend-sanctum',action='store_true')
    parser.add_argument('--choose-class',action='store_true',help='accept the original game recommendation')
    parser.add_argument('--exit-key',action='store_true',help='finish the second conversation and save')
    parser.add_argument('--cache-checkpoint',action='store_true',help='keep the eleventh F5 privately')
    parser.add_argument('--from-key',action='store_true',help='cold Continue from the exit key save')
    args=parser.parse_args()
    choose=args.choose_class or args.exit_key
    defend=args.defend_sanctum or choose
    require(not args.cache_checkpoint or args.exit_key,'cache requires --exit-key')
    require(not (defend and args.from_key),'conflicting Sanctum routes')
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    path=None if args.from_key else amulet_path(os.environ['REOBLIVION_IMAGE'])
    folder=ROOT/'build/passage-cache'
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-amulet-') as work:
        saved=dungeon_checkpoint(folder,work,key,sanctum=not args.from_key,exit_key=args.from_key)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_sanctum=True,amulet=path,
                    defend=defend,choose_class=choose,exit_key=args.exit_key,from_key=args.from_key)
        if args.from_key:
            report=dungeon_restore(saved,current,from_sanctum=True,from_key=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,defend,choose,args.exit_key)
        if args.cache_checkpoint:
            dungeon_checkpoint(folder,work,current['build']['wasmSha256'],current,exit_key=True)
    if args.report:
        name=('key-restore' if args.from_key else 'key' if args.exit_key else
              'class' if choose else 'defence' if defend else 'amulet')
        (REPORT/f'passage-{name}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
