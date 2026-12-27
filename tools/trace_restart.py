"""Run two fresh Wasm guests and discard the temporary private save database."""
import json
import os
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require


def run(directory,resume):
    cmd=['node','tools/trace.mjs','build/post','generated/post/initializers/initializers.json',
         '--trace-forms','--unregistered-graph','--trace-new-game','--no-world-fx',
         '--trace-scene','--link-scene','--follow-scene','--trace-done','--trace-cubes']
    if resume:
        cmd.append('--trace-continue')
    env=dict(os.environ,REOBLIVION_SAVE_PROBE=directory)
    proc=subprocess.run(cmd,cwd=ROOT,env=env,stdout=subprocess.PIPE,timeout=1200)
    trace=json.loads(proc.stdout)
    build,stop=trace['build'],trace['stop']
    summary={k:build.get(k) for k in ('wasmSha256','sceneSwaps','saveProbe','saveStats','fixedBlendCounts')}
    summary.update(reason=stop['reason'],pc=stop['pc'],symbol=stop.get('symbol'))
    if resume:
        summary['continue']=build['newGame'].get('resume',False)
    print(json.dumps(summary),flush=True)
    proc.check_returncode()
    return trace


def check(first,second):
    a,b=first['build'],second['build']
    require(a['wasmSha256']==b['wasmSha256'],'build changed between processes')
    require(a['saveProbe']==dict(before=[],after=[1],recovered=0) and
            a['saveStats']['writers']==0 and a['sceneSwaps']==120,'first save not committed')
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
    require(second['stop']['reason']=='scene swap limit' and b.get('sceneSwaps')==120 and
            1004 in b['sceneSteps'][-1]['menus'],'Continue did not reach 120 scene swaps with HUD')
    print(f'Continue read all {end} bytes. World state still requires independent validation.')


if __name__=='__main__':
    require(os.environ.get('REOBLIVION_IMAGE'),'set REOBLIVION_IMAGE to an absolute image path')
    with TemporaryDirectory(prefix='reoblivion-restart-') as work:
        first=run(work,False)
        require(first['stop']['reason']=='race done collected','did not reach the autosave checkpoint')
        second=run(work,True)
        check(first,second)
