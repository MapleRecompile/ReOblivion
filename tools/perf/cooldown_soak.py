"""Test skipping the seven-window cooldown while retaining the same yield and input checks."""
import argparse
import hashlib
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import quick_soak, scalar_sidecar, scalar_sidecar_soak
from tools.perf.play_compact import SIDECAR, LOOKUP

POLL='/web/play-poll.mjs'
SOAK=scalar_sidecar_soak.SOAK


def probe(source):
    # Run the same shadow cooldown for both choices. In B windows still
    # call pollBatch while cooling, without feeding those bursts into A.
    for old,new in [
        ('function batchPoll(rt)', 'function batchPoll(rt,force)'),
        ('if (skip) {','if (skip && !force()) {'),
        ('      bursts++;','''      if (skip) {
        if (progress.count===limit) skip--;
        return stop;
      }
      bursts++;''')]:
        require(source.count(old)==1,'unexpected controller '+old)
        source=source.replace(old,new)
    return source


def install(routes,trial):
    scalar_sidecar_soak.instrument(routes,trial,60,False,True)
    mime,read=routes[POLL]
    poll=probe(read().decode()).encode()
    routes[POLL]=(mime,lambda:poll)

    def edit(path,items):
        mime,read=routes[path]
        text=read().decode()
        for old,new in items:
            require(text.count(old)==1,'unexpected marker '+old)
            text=text.replace(old,new)
        routes[path]=(mime,lambda:text.encode())

    edit('/web/host/startup.mjs',[
        ('  const counters=new Map();','''  const counters=new Map();
  function jsRefs() {
    return counters.get('kernel32.dll!InterlockedIncrement').count+
           counters.get('kernel32.dll!InterlockedDecrement').count;
  }'''),
        ('importGaps, completed, ready };','importGaps, completed, ready, jsRefs };')])
    edit('/web/host/runtime.mjs',[
        ('sidecarActive:!!candidate,','''sidecarActive:!!candidate, jsRefs:host.jsRefs,
    wasmRefs:()=>Number(candidate.stats(0)+candidate.stats(1)),''')])
    edit(SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         '''const polls=batchPoll(rt,trial.enabled);
  let beforeJS=rt.jsRefs(),beforeWasm=rt.wasmRefs(),beforeCalls=0,turnFrame=-100;
  const coverage=[];'''),
        ('        if (at>=nextTurn) {','''        const js=rt.jsRefs(),wasm=rt.wasmRefs();
        coverage.push([pollCalls-beforeCalls,js-beforeJS,wasm-beforeWasm,frame-turnFrame]);
        beforeJS=js;beforeWasm=wasm;beforeCalls=pollCalls;
        if (at>=nextTurn) {
          turnFrame=frame;'''),
        ('yieldMs:parked});','yieldMs:parked,coverage:coverage.splice(0)});')])


def summarize(samples):
    result={}
    for prev,cur in zip(samples,samples[1:]):
        rows=cur['paired']['rows']
        pattern=cur['paired']['pattern']
        cov=cur['coverage']
        require(len(cov)==len(rows) and sum(x[0] for x in cov)==cur['pollCalls']-prev['pollCalls']
                and sum(x[2] for x in cov)<=cur['sideCalls']-prev['sideCalls']
                and sum(x[1] for x in rows)==cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle'],
                'inconsistent window totals')
        stats=result[pattern]={}
        for i,((calls,js,wasm,offset),row) in enumerate(zip(cov,rows)):
            require(all(type(x) is int for x in (calls,js,wasm,offset)) and calls>0
                    and offset>0 and min(js,wasm)>=0 and js+wasm<=row[1],'invalid counters')
            if i<32 or i>=len(rows)//8*8:
                continue
            arm=pattern[i%8]
            for group in [arm]+([arm+'+'+str(offset)] if offset in (3,11) else []):
                item=stats.setdefault(group,dict(frames=0,polls=0,js=0,wasm=0))
                item['frames']+=1
                item['polls']+=calls
                item['js']+=js
                item['wasm']+=wasm
        require(stats['A']['frames']==stats['B']['frames'] and
                min(stats[arm]['wasm'] for arm in 'AB')>0,'missing measured sidecar coverage')
    return result


def run(image,chrome,key,build):
    require(quick_soak.digest(build/'oblivion.wasm')==LOOKUP,'wrong engine')
    with TemporaryDirectory() as tmp:
        host=Path(tmp)
        require(hashlib.sha256(scalar_sidecar.prepare(host)).hexdigest()==SIDECAR,'wrong helper')
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host)):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==LOOKUP,'changed engine')
    samples=data['reload']['soak']
    data['summary'].update(orders=quick_soak.order_summaries(samples,False),coverage=summarize(samples))
    data['sidecarSha256']=SIDECAR
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['coverage'])
