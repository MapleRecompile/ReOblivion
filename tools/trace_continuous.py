"""Play from New Game through the prison, pit and dungeon without restarting after F5."""
import argparse
import json
import math
import os
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
from tools.trace_dungeon_restore import hall_summary,magic_summary,ramp_summary,zombie_summary
from tools.trace_gear_restore import (breach_summary,dungeon_demand,dungeon_summary,message_effects,
                                      shaman_summary,thief_summary,tutorial_effects)
from tools.trace_passage import (capture_unmapped,combat_summary,gear_audio,gear_summary,loot_summary,
                                 number,page_demand,phase,pit_summary,slots)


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
                length in (650,2200,4200) and previous['ms']<current['ms'] and
                math.dist(previous['player'],current['player'])<2 and
                all(r['cg']==30 and r['mq']==52 and 1004 in r['menus'] and
                    not {1001,1007,1008,1009,1011}.intersection(r['menus']) for r in (previous,current)),
                'invalid live tutorial handoff')
        end+=length+1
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


def wall_report(b):
    if 'magic' in b['continuous']:
        b=before_next_segment(b,b['continuous']['magic'])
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


def live_dungeon(b,report,destination):
    chain=b['continuous']
    passage=chain['magic']
    gate=b['playerResult']['gate']
    length={'magic':650,'zombie':2200,'hall':4200}[destination]
    require(passage['frames'][-1]['n']==length,'incomplete dungeon walk')
    reply=b['dungeon']['tutorial']
    effects=tutorial_effects(reply,report['dungeon'],gate['wall']['audio'])
    require('down' not in reply and reply['closed']+25<=chain['wall']['settled'] and
            b['music']['packets']>0,'unexpected save or incomplete dungeon audio')
    samples=passage['samples']
    require([r['n'] for r in samples]==[0,25,100],'missing live dungeon samples')
    equipped=number(report['gear']['form'])
    for r in samples:
        require(r['mq']==52 and r['cg']==30 and r['stages']==reply['prompt']['stages'] and
                r['kills']==report['shaman']['kills'] and number(r['id'])==0x22ff6 and
                number(r['back'])==0x2485c and 1004 in r['menus'] and
                not {1001,1007,1008,1009,1011}.intersection(r['menus']) and
                math.dist(r['player'],report['dungeon']['finalPosition'])<2 and
                [number(i['id']) for i in r['items']]==[0x47abf,0x66c44,0x47ac2,0x159826] and
                all(i['count']==1 and i['equipped'] is (number(i['id'])==equipped) for i in r['items']),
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


def verify(trace,dungeon=False,*,destination=None):
    dungeon=dungeon or destination is not None
    b=trace['build']
    require(trace['stop']['reason']=='player route collected','continuous route stopped')
    origin=handoff(b)
    gate=b['playerResult']['gate']
    first=gate['prison']
    chain=b['continuous']
    require(('wall' in chain)==dungeon and ('magic' in chain)==(destination is not None),
            'wrong continuous destination')
    stages=[s['cg'] for s in first['stages'] if s['cg']>=19]
    require(stages==[19,20] and len(first['dialogue']['replies'])==4 and
            first['forwardPolls']==125,'missing prison progression')
    sizes=slots(b)
    writes=[e for e in b['saveIO']['events'] if e['quick'] and e['op']=='WriteFile']
    require(b['saveProbe']['before']==[] and not b['saveProbe']['recovered'] and
            sorted(b['saveProbe']['after'])==[1,2] and b['saveStats']['files']==3 and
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
            result.update(live_dungeon(b,result,destination))
    else:
        result['logicalDemand']=page_demand(segment)
    return result


def dispatch_hash(directory):
    from tools.accept_gate_cache import compare_objects
    from tools.passage_cache import digest
    trial=json.loads((directory/'objects.json').read_bytes())
    compare_objects(json.loads((ROOT/'build/post/objects.json').read_bytes()),trial)
    sha=digest(directory/'oblivion.wasm')
    require(sha==trial['wasm']['sha256'],'stale continuous trial')
    return sha


def run(report=False,dungeon=False,*,destination=None,dispatch=None,progress=False):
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
    if destination:
        for step in ('magic','zombie','hall'):
            cmd.append(f'--{step}-walk')
            if step==destination:
                break
    with TemporaryDirectory(prefix='reoblivion-continuous-') as work:
        result=subprocess.run(cmd,cwd=ROOT,env=dict(os.environ,REOBLIVION_SAVE_PROBE=work),
                              stdout=subprocess.PIPE,timeout=1800)
    trace=json.loads(result.stdout)
    capture_unmapped(trace,False,REPORT if report else None)
    require(trace['stop']['reason']=='player route collected',str(trace['stop'])[:500])
    result.check_returncode()
    require(not sha or trace['build']['wasmSha256']==sha,'continuous trial changed')
    return verify(trace,dungeon,destination=destination)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--dispatch',type=Path,help='compatible directory with a trial dispatcher')
    parser.add_argument('--progress',action='store_true',help='report live input checkpoints on stderr')
    parser.add_argument('--enter-dungeon',action='store_true',help='cross the wall, take the key and enter the next cell')
    for step in ('magic','zombie','hall'):
        parser.add_argument(f'--{step}-walk',action='store_true',help=f'include all steps through {step}')
    args=parser.parse_args()
    destination=next((s for s in ('hall','zombie','magic') if getattr(args,s+'_walk')),None)
    result=run(args.report,args.enter_dungeon,destination=destination,dispatch=args.dispatch,
               progress=args.progress)
    if args.report:
        name=destination or ('dungeon' if args.enter_dungeon else 'gear')
        if args.dispatch:
            name+='-'+result['wasmSha256'][:12]
        (REPORT/f'passage-continuous-{name}-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result))
