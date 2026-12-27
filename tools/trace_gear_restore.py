"""Recheck the second F5 on a temporary copy, skipping the preceding walk."""
import argparse
import json
import os
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
from tools.passage_cache import gear_checkpoint
from tools.trace_passage import run, gear_restore, reopen, number, gear_sound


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


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--walk-breach',action='store_true',help='walk through the broken wall toward the thief')
    args=parser.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to the original image')
    with TemporaryDirectory(prefix='reoblivion-gear-') as work:
        previous=gear_checkpoint(ROOT/'build/passage-cache',work,ROOT/'build/post/oblivion.wasm')
        current=run(work,True,REPORT if args.report else None,restore_gear=True,breach=args.walk_breach)
        report=dict(mode='Node, simulated display, private second F5, 1.0.228',
                    wasmSha256=current['build']['wasmSha256'],gearRestore=gear_restore(previous,current,args.walk_breach),
                    reopened=reopen(work,previous))
        if args.walk_breach:
            report['breach']=breach_summary(current['build'])
        if args.report:
            name='passage-breach-local.json' if args.walk_breach else 'passage-gear-replay-local.json'
            (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
        print(json.dumps(report))


if __name__=='__main__':
    main()
