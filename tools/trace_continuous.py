"""Play from New Game through the prison and pit without restarting after F5."""
import argparse
import json
import math
import os
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, REPORT, require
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
    require(b['sceneSwaps']==origin+3150 and pit['frames'][-1]['n']==3150 and
            all(row['frame']==i for i,row in enumerate(b['player'],86)) and
            b['player'][-1]['frame']==b['sceneSwaps'],'missing continuous player frames')
    return origin


def verify(trace):
    b=trace['build']
    require(trace['stop']['reason']=='player route collected','continuous route stopped')
    origin=handoff(b)
    gate=b['playerResult']['gate']
    first=gate['prison']
    chain=b['continuous']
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
    return dict(mode='Node, New Game without Continue, simulated display, 1.0.228',wasmSha256=b['wasmSha256'],
                prisonStages=first['stages'],dialogue=first['dialogue']['replies'],
                controlsAt=b['quest']['controlsAt'],quickBytes=sizes[True],revisions=b['saveProbe']['after'],
                pitOrigin=origin,pitPhase=report,logicalDemand=page_demand(segment),pit=pit_summary(segment),
                combat=combat_summary(segment),loot=loot_summary(segment),gear=gear,gearAudio=gear_audio(segment,gear))


def run(report=False):
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE')
    cmd=['node','tools/trace.mjs','build/post','generated/post/initializers/initializers.json',
         '--trace-forms','--trace-new-game','--trace-scene','--link-scene','--follow-scene',
         '--trace-done','--trace-cubes','--trace-player','--trace-passage','--walk-passage',
         '--follow-ambush','--pit-combat','--pit-loot','--pit-gear','--continuous-gear']
    with TemporaryDirectory(prefix='reoblivion-continuous-') as work:
        result=subprocess.run(cmd,cwd=ROOT,env=dict(os.environ,REOBLIVION_SAVE_PROBE=work),
                              stdout=subprocess.PIPE,timeout=1800)
    trace=json.loads(result.stdout)
    capture_unmapped(trace,False,REPORT if report else None)
    require(trace['stop']['reason']=='player route collected',str(trace['stop'])[:500])
    result.check_returncode()
    return verify(trace)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    result=run(args.report)
    if args.report:
        (REPORT/'passage-continuous-gear-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result))
