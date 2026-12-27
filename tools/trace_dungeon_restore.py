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


def dungeon_restore(saved,current,magic=False):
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
    duration=650 if magic else 100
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


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',help='explicit SHA-256 of the build that wrote the checkpoint')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--magic-walk',action='store_true',help='approach the magic tutorial rat after Continue')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    key=args.from_wasm or digest(ROOT/'build/post/oblivion.wasm')
    with TemporaryDirectory(prefix='reoblivion-dungeon-') as work:
        saved=dungeon_checkpoint(ROOT/'build/passage-cache',work,key)
        current=run(work,True,REPORT if args.report else None,restore_dungeon=True,magic=args.magic_walk)
        report=dungeon_restore(saved,current,args.magic_walk)
        if args.magic_walk:
            report['magic']=magic_summary(current['build'])
        report['reopened']=reopen(work,saved)
        if args.report:
            name='passage-magic-local.json' if args.magic_walk else 'passage-dungeon-restore-local.json'
            (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
