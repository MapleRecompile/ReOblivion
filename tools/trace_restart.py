"""Run two fresh Wasm guests and discard the temporary private save database."""
import argparse
import json
import math
import os
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, PROFILE, require


def run(directory,resume,scan=False,player=False):
    cmd=['node','tools/trace.mjs','build/post','generated/post/initializers/initializers.json',
         '--trace-forms','--unregistered-graph','--trace-new-game','--no-world-fx',
         '--trace-scene','--link-scene','--follow-scene','--trace-done','--trace-cubes']
    if player:
        cmd.append('--trace-player')
    if scan:
        cmd.append('--scan-vtables')
    if resume:
        cmd.append('--trace-continue')
    env=dict(os.environ,REOBLIVION_SAVE_PROBE=directory)
    proc=subprocess.run(cmd,cwd=ROOT,env=env,stdout=subprocess.PIPE,timeout=1200)
    trace=json.loads(proc.stdout)
    build,stop=trace['build'],trace['stop']
    summary={k:build.get(k) for k in ('wasmSha256','sceneSwaps','saveProbe','saveStats','fixedBlendCounts')}
    summary.update(reason=stop['reason'],pc=stop['pc'],symbol=stop.get('symbol'))
    if player:
        summary['player']=build.get('playerResult',build.get('quest'))
    if resume:
        summary['continue']=build['newGame'].get('resume',False)
    print(json.dumps(summary),flush=True)
    proc.check_returncode()
    return trace


def check(first,second,player=False):
    a,b=first['build'],second['build']
    require(a['wasmSha256']==b['wasmSha256'],'build changed between processes')
    if player:
        for trace in (first,second):
            bld=trace['build']
            require(trace['stop']['reason']=='player route collected' and
                    bld['playerResult']['quest']['controlsAt']+72==bld['sceneSwaps'] and
                    bld['playerResult']['forward']>2,'incomplete movement')
        distance=math.dist(a['playerResult']['before'],b['playerResult']['before'])
        require(distance<2,'unexpected position on Continue')
        print(f'Player position delta on Continue: {distance:.4f}')
    require(a['saveProbe']==dict(before=[],after=[1],recovered=0) and
            a['saveStats']['writers']==0 and (player or a['sceneSwaps']==120),'first save not committed')
    require(b['saveProbe']['before']==[1] and not b['saveProbe']['recovered'] and
            b['newGame'].get('resume') and b['newGame']['entry']=='0x45ea00','Continue not reached')
    reads=[(int(str(e['at']),0),int(str(e['bytes']),0)) for e in b['saveIO']['events']
           if e['op']=='ReadFile' and e['result']==1 and e['handle']==b['saveOpens'][0]['result']]
    end=0
    for start,size in sorted(reads):
        require(start<=end,'gap in save reads')
        end=max(end,start+size)
    require(end==int(str(a['saveStats']['used']),0),'incomplete file read')
    require(b['saveIO']['writes']==0 and b['saveProbe']==dict(before=[1],after=[1],recovered=0)
            and a['saveStats']==b['saveStats'] and any(e['op']=='CloseHandle' and e['result']==1 and
            e['handle']==b['saveOpens'][0]['result'] for e in b['saveIO']['events']),'read handle or generation mismatch')
    if not player:
        require(second['stop']['reason']=='scene swap limit' and b.get('sceneSwaps')==120 and
                1004 in b['sceneSteps'][-1]['menus'],'Continue did not reach 120 scene swaps with HUD')
    print(f'Continue read all {end} bytes. World state still requires independent validation.')


def record_tables(trace,previous=None,folder=ROOT/'analysis'/PROFILE):
    build,stop=trace['build'],trace['stop']
    digest=build['wasmSha256']
    data=build['liveTables']
    name='resume' if previous else 'newGame'
    result=previous or {'wasmSha256':digest}
    require(result['wasmSha256']==digest,'mixed live table builds')
    result[name]=data
    print(f"{name}: {data['seenTargets']} candidate targets, {data['headTargets']} at allocation starts")
    # Keep usable evidence even if the following acceptance check fails.
    # Never persist the full stack, guest paths or player data.
    if stop['reason']=='unmapped':
        event=dict(reason='unmapped',pc=stop['pc'],
                   candidates=[{'base':row['base']} for row in stop.get('candidates',[])])
        result['stop']=event
        result['stack']=trace.get('stack',[])[:1]
    (folder/'live-tables.json').write_text(json.dumps(result,indent=2)+'\n')
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--scan-vtables',action='store_true',help='rank static AOT candidates observed in live heap allocations')
    cli.add_argument('--player',action='store_true',help='drive the initial quest notification, turn and walk')
    args=cli.parse_args()
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to an absolute image path')
    with TemporaryDirectory(prefix='reoblivion-restart-') as work:
        first=run(work,False,args.scan_vtables,args.player)
        if args.scan_vtables:
            evidence=record_tables(first)
        require(first['stop']['reason']==('player route collected' if args.player else 'race done collected'),'did not reach the autosave checkpoint')
        second=run(work,True,args.scan_vtables,args.player)
        if args.scan_vtables:
            record_tables(second,evidence)
        check(first,second,args.player)
