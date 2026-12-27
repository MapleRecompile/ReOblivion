"""Reopen the underground checkpoint in a fresh game process without replaying the prison."""
import argparse
import json
import math
import os
from tempfile import TemporaryDirectory

from tools.accept_save_scene import check_reads
from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_passage import run, reopen, slots, number, page_demand, gear_sound


def dungeon_restore(saved,current,magic=False,zombie=False):
    before,b=saved['build'],current['build']
    require(current['stop']['reason']=='player route collected' and b['newGame']['resume'] and
            b['quest']['resumedHUD'] and b['quest']['controlsAt']==120 and
            number(b['quest']['activeForm'])==0x1e723,'dungeon Continue incomplete')
    require(b['saveProbe']==dict(before=[2,3],after=[2,3],recovered=0) and
            b['saveStats']==before['saveStats'] and slots(b)==slots(before) and
            b['saveDigests']==before['saveDigests'] and not b.get('saveRotation') and
            not b['passage']['polls'],'dungeon Continue modified saves')
    read=check_reads(b['saveIO'],b['saveOpens'],slots(before)[True],True)
    expected=before['dungeon']['save']['samples'][0]
    rows=b['passage']['samples']
    gate=b['playerResult']['gate']
    duration=2200 if zombie else 650 if magic else 100
    require([r['n'] for r in rows]==[0,25,100] and
            [s for s in gate['stages'] if s['n']<=100]==[dict(n=0,cg=30,mq=52)]
            and b['passage']['frames'][-1]['n']==duration,'missing dungeon observations')
    deltas=[]
    for row in rows:
        require(all(row[k]==expected[k] for k in ('id','back','cg','mq','stages','kills','items')) and
                number(row['id'])==0x22ff6 and number(row['back'])==0x2485c and
                1004 in row['menus'] and not {1001,1007,1008,1009,1011}.intersection(row['menus']),
                'dungeon state mismatch')
        deltas.append(math.dist(row['player'],expected['player']))
    require(all(delta<2 for delta in deltas),'dungeon position mismatch')
    loops=[e for e in gate['audio'] if e['n']<=100 and e['type']=='play' and e['loop'] and e['volume']>-10000 and
           number(e['active'])>number(e.get('skippedActive',0))]
    require(loops and b['music']['packets']>0,'missing dungeon ambience')
    return dict(mode='Node, simulated display, Imperial Substructure Continue, 1.0.228',
                sourceWasmSha256=before['wasmSha256'],wasmSha256=b['wasmSha256'],
                quicksaveReadBytes=read,unchangedFiles=len(b['saveDigests']),sampledFrames=duration,
                maxPositionDelta=round(max(deltas),5),state=rows[-1],audibleLoopStarts=len(loops),
                musicPackets=b['music']['packets'],logicalDemand=page_demand(b))


def magic_summary(build):
    route=build['magic']
    keys,casts,attacks=route['keys'],route['casts'],route['attacks']
    rows=route['changes']
    trail=route['trail']
    require(keys and len(keys)%2==0 and all(v is (i%2==0) for i,(_,v) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            route['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'missing spell approach inputs')
    require(rows and rows[0]['n']==100 and rows[0]['mq']==52 and 34 in rows[0]['stages'] and
            rows[0]['dead']==0 and len(casts)==1 and route['castPolls']==3 and
            100<keys[0][0]<casts[0] and trail[0]['n']==100 and trail[-1]['n']==650 and
            max(p['x'] for p in trail)>500,'incomplete spell approach')
    target=next((p for p in trail if number(p['target'])==0x38819),None)
    killed=next((r['n'] for r in rows if r['kills']==rows[0]['kills']+1 and r['dead'] in (1,2)),0)
    died=next((r['n'] for r in rows if r['dead']==2),0)
    require(target and attacks and all(b-a>=18 for a,b in zip(attacks,attacks[1:])) and
            casts[0]+46<=attacks[0]<=attacks[-1]<killed<=died and
            rows[-1]['kills']==rows[0]['kills']+1 and rows[-1]['dead']==2 and target['n']<=killed and
            all(a['dead']<=b['dead'] for a,b in zip(rows,rows[1:])),'missing tutorial rat kill')
    audio=build['playerResult']['gate']['audio']
    sound=gear_sound(audio,casts[0],casts[0]+5,(0x22c72,0x224fe,31270))
    return dict(walkPolls=route['polls'],cast=casts[0],castPolls=route['castPolls'],effect=sound,
                rat='0x00038819',targetedAt=target['n'],attacks=attacks,killed=killed,dead=died,
                kills=rows[-1]['kills'],finalPosition=[round(trail[-1][k],2) for k in ('x','y','z')])


def zombie_summary(build,magic):
    route=build['zombie']
    rows,trail,attacks=route['changes'],route['trail'],route['attacks']
    keys=route['keys']
    require(keys and len(keys)%2==0 and all(v is (i%2==0) for i,(_,v) in enumerate(keys)) and
            all(a[0]<b[0] for a,b in zip(keys,keys[1:])) and
            route['polls']==sum(b[0]-a[0] for a,b in zip(keys[::2],keys[1::2])),
            'missing ramp movement')
    require(rows and rows[0]['n']==651 and rows[0]['kills']==magic['kills'] and
            rows[0]['dead'][0]==0 and all(not r['playerState'] and r['cg']==30 for r in rows) and
            all(a['n']<b['n'] and a['dead'][0]<=b['dead'][0] and a['kills']<=b['kills']
                for a,b in zip(rows,rows[1:])), 'invalid ramp actors')
    death=next((r['n'] for r in rows if r['dead'][0]),0)
    dead=next((r['n'] for r in rows if r['dead'][0]==2),0)
    focus=next((p['n'] for p in trail if number(p['target'])==0x491fc),0)
    strikes=[a['n'] for a in attacks if number(a['id'])==0x491fc]
    require(strikes and keys[0][0]<strikes[0]<=strikes[-1]<death<=dead and keys[0][0]<focus<=death and
            all(0<=a['range']<161 for a in attacks) and
            all(b['n']-a['n']>=18 for a,b in zip(attacks,attacks[1:])), 'missing close zombie encounter')
    # NPC_Zombie_Death_01 / _02. The game selects one of the two clips.
    audio=build['playerResult']['gate']['audio']
    signatures={(77440,74467,31801),(64640,62145,31631)}
    played=[tuple(number(e[k]) for k in ('frames','active','peak')) for e in audio
            if e['type']=='play' and death-2<=e['n']<=death+2]
    matching=[sig for sig in played if sig in signatures]
    require(len(matching)==1,'missing zombie death sound')
    sound=gear_sound(audio,death-2,death+3,matching[0])
    return dict(walkPolls=route['polls'],zombie='0x000491FC',targetedAt=focus,attacks=strikes,
                dying=death,dead=dead,effect=sound,killsBefore=rows[0]['kills'],killsAfter=rows[-1]['kills'],
                finalPosition=[round(trail[-1][k],2) for k in ('x','y','z')])


def ramp_summary(build,fight):
    route=build['zombie']
    reached=route['reached']
    goals=[(1080,340,55),(1110,760,65),(1115,1320,85),(1110,1840,75),(1030,2160,75),
           (475,2176,65),(-155,2176,55),(-160,2560,65),(-160,3060,65)]
    require(len(reached)==len(goals) and
            all(math.hypot(p['x']-x,p['y']-y)<=radius for p,(x,y,radius) in zip(reached,goals)) and
            all(a['n']<b['n'] for a,b in zip(reached,reached[1:])) and
            reached[0]['n']>650 and reached[1]['n']<fight['dying']<reached[5]['n'] and
            reached[0]['z']>80 and -130<reached[3]['z']<0 and -330<reached[-1]['z']<-210,
            'incomplete tunnel crossing')
    trail=route['trail']
    require(trail[-1]['n']==2200 and reached[-1]['n']<=route['keys'][-1][0]<=2160 and
            math.dist(fight['finalPosition'],[-160,3060,-260])<160,'missing lower ramp arrival')
    return dict(top=reached[0]['n'],firstDescent=reached[2]['n'],tunnel=reached[5]['n'],
                secondDescent=reached[7]['n'],arrival=reached[-1]['n'])


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='explicit SHA-256 of the build that wrote the checkpoint')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--magic-walk',action='store_true',help='approach the magic tutorial rat after Continue')
    parser.add_argument('--zombie-walk',action='store_true',help='descend the ramp after the spell tutorial')
    args=parser.parse_args()
    if args.zombie_walk:
        args.magic_walk=True
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-dungeon-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,
                    magic=args.magic_walk,zombie=args.zombie_walk)
        report=dungeon_restore(saved,current,args.magic_walk,args.zombie_walk)
        if args.magic_walk:
            report['magic']=magic_summary(current['build'])
        if args.zombie_walk:
            report['zombie']=zombie_summary(current['build'],report['magic'])
            report['ramps']=ramp_summary(current['build'],report['zombie'])
        report['reopened']=reopen(work,saved)
        if args.report:
            route='zombie' if args.zombie_walk else 'magic' if args.magic_walk else 'dungeon-restore'
            name=f'passage-{route}-local.json'
            (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
