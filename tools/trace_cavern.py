"""Continue from the fourth F5 and walk the master grid to Natural Caverns."""
import argparse
import json
import math
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.interior_path import interior_grid, route
from tools.analyze.pe import REPORT, ROOT, require
from tools.image.source import open_source
from tools.pack.assets import PAGE, PROFILE
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_dungeon_restore import dungeon_restore, death_sound, RAT_DEATH
from tools.trace_gear_restore import dungeon_demand
from tools.trace_passage import number, reopen, run, gear_sound, slots


def cavern_path(image):
    with open_source(Path(image),image=True) as source:
        form,grid=interior_grid(source,0x22ff6)
    path=route(grid,(-2406,4024,-388),(-1998,891,-421))
    require(form==0x38177 and len(path)==59 and path[0]==145 and path[-1]==319,
            'unexpected western corridor path')
    return [[i,*map(round,grid[0][i])] for i in path]


def walk_summary(b,path):
    leg=b['cavern']
    reached=leg['reached']
    keys=leg['keys']
    require(len(path)>1 and len(reached)==len(path)-1 and
            all(p['node']==i and math.hypot(p['x']-x,p['y']-y)<=54 and abs(p['z']-z)<100
                for p,(i,x,y,z) in zip(reached,path[1:])) and
            all(a['n']<d['n'] for a,d in zip(reached,reached[1:])),
            'incomplete western corridor')
    require(leg.get('down') and keys and len(keys)%2==0 and all(down is (i%2==0) for i,(_,down) in enumerate(keys)) and
            all(a[0]<d[0] for a,d in zip(keys,keys[1:])) and
            leg['polls']==sum(d[0]-a[0] for a,d in zip(keys[::2],keys[1::2])) and
            100<keys[0][0]<reached[0]['n'] and keys[-1][0]<=leg['down'],'missing corridor movement')
    door=leg.get('door',{})
    require(number(door.get('ref',0))==0x381b8 and 0<=door['range']<145 and
            door['n']==leg['down']>=reached[-1]['n'] and leg.get('up')==leg['down']+2 and
            math.hypot(door['x']+1998,door['y']-891)<146,'missing cavern door')
    return dict(grid='0x00038177',waypoints=len(reached),walkPolls=leg['polls'],
                slope=next(p['n'] for p in reached if p['node']==241),
                door='0x000381B8',down=leg['down'],up=leg['up'],range=round(door['range'],2))


def encounters(b,down):
    leg=b['cavern']
    rows=[s for s in leg['changes'] if s['n']<=down and number(s['id'])==0x22ff6]
    ids=[0x159838,0x38174,0x159832]
    if 'actorRefs' in leg:
        ids.extend([0x38172,0x38173,0x38171,0x38175,0x38176,0x38818])
        require(list(map(number,leg['actorRefs']))==ids and rows and
                rows[0]['dead'][3:]==b['zombie']['changes'][-1]['dead'][4:],
                'wrong hall pursuers at corridor entry')
    require(rows and all(len(r['dead'])==len(ids) for r in rows),'missing corridor actors')
    attacks=leg['attacks']
    require(all(100<a['n']<down and number(a['id']) in ids and 0<=a['range']<161 for a in attacks) and
            all(d['n']-a['n']>=18 for a,d in zip(attacks,attacks[1:])), 'invalid corridor strike')
    killed=[]
    for i,ref in enumerate(ids):
        state=[s['dead'][i] for s in rows]
        require(all(v in (0,1,2) for v in state) and state==sorted(state),'invalid corridor actor change')
        if state[0] or not state[-1]:
            continue
        death=next(s['n'] for s in rows if s['dead'][i])
        strikes=[a['n'] for a in attacks if number(a['id'])==ref]
        require(strikes and strikes[-1]<death and state[-1]==2,'incomplete corridor fight')
        killed.append(dict(ref=f'0x{ref:08X}',attacks=strikes,dying=death,
                           effect=death_sound(b,death,RAT_DEATH,'rat')))
    delta=rows[-1]['kills']-rows[0]['kills']
    require(delta>=len(killed),'missing corridor kill credit')
    return dict(rats=killed,killDelta=delta)


def tutorial_summary(leg):
    return prompt_summary(leg['changes'],leg['down'],[(72,leg),(76,leg.get('hotkeys',{}))])


def prompt_summary(changes,end,stages):
    results=[]
    for stage,scope in stages:
        rows=[s for s in changes if s['mq']==stage and s['n']<end and 1011 in s['menus']]
        if not rows and stage==72:
            continue
        prompt=scope.get('prompt',{})
        clicks=scope.get('clicks',[])
        closed=scope.get('closed',0)
        require(rows and prompt.get('n')==rows[0]['n'] and stage in prompt['stages'] and
                number(prompt['active'])==0x1e723 and not prompt['arg'] and not prompt['callback'] and
                clicks and prompt['n']<clicks[0][0]<=clicks[-1][0]<closed<end and
                scope.get('button')==1 and scope.get('payloadMatches') and
                any(s['n']==closed and 1011 not in s['menus'] for s in changes),
                f'unconfirmed tutorial stage {stage}')
        results.append(dict(stage=stage,opened=prompt['n'],clicked=clicks[-1][0],closed=closed))
    return results


def travel_summary(b,walk):
    leg=b['cavern']
    changes=leg['changes']
    origin=changes[0]
    require(origin['n']==100 and number(origin['id'])==0x22ff6 and
            all(not r['playerState'] and r['cg']==30 for r in changes) and
            all(a['n']<d['n'] and a['kills']<=d['kills'] for a,d in zip(changes,changes[1:])),
            'invalid cavern departure')
    entered=next((r for r in changes if number(r['id'])==0x380bd),None)
    loading=next((r['n'] for r in changes if r['n']>walk['down'] and 1007 in r['menus']),0)
    pos=lambda row:[row[k] for k in ('x','y','z')]
    require(entered and not any(1007 in r['menus'] and r['n']<=walk['down'] for r in changes)
            and walk['down']<loading and walk['down']<entered['n'] and
            math.dist(pos(entered),[-365.909,-13.118,44.032])<2 and
            all(number(r['id'])==0x380bd for r in changes if r['n']>=entered['n']),
            'wrong cavern destination')
    hud=next((r['n'] for r in changes if r['n']>loading and r['n']>=entered['n'] and 1004 in r['menus']
              and not {1001,1007,1008,1009,1011}.intersection(r['menus'])),0)
    settled=[p for p in leg['trail'] if p['n']>=hud and number(p['id'])==0x380bd and
             number(p['back'])==0x2485c]
    require(hud>loading and 1004 in changes[-1]['menus'] and 1007 not in changes[-1]['menus'] and
            len(settled)>=6 and settled[-1]['n']==4500 and
            all(math.dist(pos(p),pos(entered))<60 for p in settled[-6:]) and
            entered['n']<=leg.get('firstFog',0)<=hud and leg.get('fogClears',0)>0,
            'missing cavern HUD, reverse door or fog')
    return dict(walk,cell='0x000380BD',reverseDoor='0x0003816D',loading=loading,
                entered=entered['n'],hud=hud,firstFog=leg['firstFog'],fogClears=leg['fogClears'],
                finalPosition=[round(v,2) for v in pos(settled[-1])])


def door_audio(b,travel):
    # CDoor03 at 000381B8 uses SNAM 00090528 and ANAM 00090527.
    audio=b['playerResult']['gate']['audio']
    start=travel['down']
    result={'open':gear_sound(audio,start,start+5,(62080,59996,23197))}
    result['close']=gear_sound(audio,travel['entered'],travel['hud']+1,(24870,24452,22932))
    return result


def save_summary(b):
    save=b['cavern']['save']
    rows=save['samples']
    final=b['cavern']['changes'][-1]
    require(save['down']==4505 and save['up']==4507 and [r['n'] for r in rows]==[4505,4550,4650] and
            all(number(r['id'])==0x380bd and number(r['back'])==0x2485c and
                r['cg']==30 and r['mq']==76 and {52,76}.issubset(r['stages']) and
                all(r[k]==final[k] for k in ('cg','mq','stages','kills')) and
                1004 in r['menus'] and not {1001,1007,1008,1009,1011}.intersection(r['menus']) and
                math.dist(r['player'],[-366,-13,44])<60 and math.dist(r['player'],rows[0]['player'])<2 and
                rows[0]['items']==r['items'] for r in rows),'invalid cavern save')
    return dict(down=save['down'],up=save['up'],state=rows[0],writes=b['saveIO']['writes'],
                bytes=slots(b)[True],rotated=True)


def door_ranges(b,counts,*,section='cavern'):
    """First-use runs from key-down through HUD. No guest paths or payloads."""
    lock=json.loads((ROOT/'profiles'/PROFILE/'inputs.lock.json').read_bytes())
    expected=counts['keyToEntry']+counts['entryThroughHUD']
    require(number(b['pageReuse']['pageBytes'])==PAGE and expected>0,'invalid door page counts')
    seen=set()
    ranges=[]
    for name,start,count in b[section]['doorRanges']:
        start,count=number(start),number(count)
        item=lock['files'].get(name)
        require(item and item['role']=='playerAssets' and 0<=start and 0<count<=expected and
                (start+count-1)*PAGE<item['bytes'],'invalid door asset range')
        for page in range(start,start+count):
            require((name,page) not in seen,'duplicate door page')
            seen.add((name,page))
        ranges.append([name,start,count])
    require(len(seen)==expected,'incomplete door ranges')
    return ranges


def cavern_report(b,path):
    report={}
    report['travel']=travel_summary(b,walk_summary(b,path))
    report['tutorials']=tutorial_summary(b['cavern'])
    report['combat']=encounters(b,report['travel']['down'])
    report['doorAudio']=door_audio(b,report['travel'])
    report['doorPages']=dungeon_demand(b,report['travel'])
    report['doorRanges']=door_ranges(b,report['doorPages'])
    return report


def check(saved,current,path,work,*,save=False):
    report=dungeon_restore(saved,current,from_hall=True,cavern=True,save_cavern=save)
    b=current['build']
    report.update(cavern_report(b,path))
    if save:
        report['save']=save_summary(b)
    report['reopened']=reopen(work,current if save else saved)
    return report


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='SHA-256 of the source F5 build')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--save-cavern',action='store_true',help='issue a fifth F5 after entering Natural Caverns')
    mode.add_argument('--from-cavern',action='store_true',help='Continue from the fifth F5')
    mode.add_argument('--repeat',action='store_true',help='record a separate door demand comparison')
    parser.add_argument('--cache-checkpoint',action='store_true',help='retain verified fifth F5 privately')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    require(not args.cache_checkpoint or args.save_cavern,'cache requires --save-cavern')
    path=None if args.from_cavern else cavern_path(os.environ['REOBLIVION_IMAGE'])
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-cavern-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,hall=not args.from_cavern,cavern=args.from_cavern)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,from_hall=not args.from_cavern,
                    cavern=path,save_cavern=args.save_cavern,from_cavern=args.from_cavern)
        if args.from_cavern:
            report=dungeon_restore(saved,current,from_cavern=True)
            report['reopened']=reopen(work,saved)
        else:
            report=check(saved,current,path,work,save=args.save_cavern)
        if args.cache_checkpoint:
            dungeon_checkpoint(ROOT/'build/passage-cache',work,current['build']['wasmSha256'],current,cavern=True)
    if args.report:
        suffix='-restore' if args.from_cavern else '-save' if args.save_cavern else '-repeat' if args.repeat else ''
        (REPORT/f'passage-cavern{suffix}-local.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))


if __name__=='__main__':
    main()
