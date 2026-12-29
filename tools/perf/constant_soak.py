"""Compare continuing after D3D9 VS/PS constant writes on the same continuous player."""
import argparse
from hashlib import sha256
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import player_cpu, quick_soak, scalar_sidecar_soak as paired
from tools.perf.batch_coverage import DEVICE
from tools.perf.play_compact import LOOKUP, continuous_runtime

VS=DEVICE+'94.SetVertexShaderConstantF'
PS=DEVICE+'109.SetPixelShaderConstantF'


def install(routes,host,*,timing=False):
    if timing:
        player_cpu.install(routes,host,profile=False,continuous=True)
    else:
        paired.instrument(routes,host,60,False,True)

    def edit(path,pairs):
        mime,read=routes[path]
        code=read().decode()
        for old,new in pairs:
            require(code.count(old)==1,'stale constant probe '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    # The local GPU display's lost() reads a boolean. Do not opt arbitrary
    # third-party displays into consuming a call before the scheduler returns.
    edit(paired.SAVE,[('rt.attachDisplay(target);',"""Object.defineProperty(target,'lost',{writable:false,configurable:false});
    rt.attachDisplay(target,{constantReadOnly:true});""")])
    if timing:
        edit(paired.SOAK,[("return {mode:'poll',pollCalls,",
                           "return {constantHits:rt.constantCount(),mode:'poll',pollCalls,")])
        return
    edit('/web/host/startup.mjs',[
        ('  const counters=new Map();',f"""  const counters=new Map();
  completed.shaderCounts=()=>[counters.get('{VS}').count,counters.get('{PS}').count];""")])
    marker='sidecarActive:!!candidate,'
    edit('/web/host/runtime.mjs',[(marker,continuous_runtime(marker)+'shaderCounts:host.completed.shaderCounts,')])
    # Change mode only after the full Present has returned. trial.take()
    # resets the order at the checkpoint, after recording the last frame.
    edit(paired.SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         """if (!rt.continuousBatch) throw Error('expected continuous scalar batching');
  const polls=batchPoll(rt);
  rt.constantBatch(trial.enabled());
  let [beforeVS,beforePS]=rt.shaderCounts();
  let beforeHits=rt.constantCount(),beforePolls=0;
  const constants=[];"""),
        ('        if (at>=nextTurn) {',"""        const [vs,ps]=rt.shaderCounts(),hits=rt.constantCount();
        constants.push([pollCalls-beforePolls,vs-beforeVS,ps-beforePS,hits-beforeHits]);
        beforeVS=vs;beforePS=ps;beforeHits=hits;beforePolls=pollCalls;
        if (at>=nextTurn) {"""),
        ("return {mode:'poll',pollCalls,", """return {writes:rt.shaderCounts(),hits:rt.constantCount(),mode:'poll',pollCalls,"""),
        ('yieldMs:parked});','yieldMs:parked,constants:constants.splice(0)});'),
        ('      swapped=false;', '      if (swapped) rt.constantBatch(trial.enabled());\n      swapped=false;')])


def coverage(samples):
    require(len(samples)==3,'expected two 30-second windows')
    stats={}
    for (prev,cur),pattern in zip(zip(samples,samples[1:]),('ABBABAAB','BAABABBA')):
        rows=cur['paired']['rows']
        counts=cur['constants']
        require(cur['paired']['pattern']==pattern and len(rows)==len(counts)>=40,'mismatched window')
        window=stats[pattern]={k:dict(frames=0,polls=0,vs=0,ps=0,hits=0) for k in 'AB'}
        for i,(record,row) in enumerate(zip(counts,rows)):
            arm=pattern[i%8]
            require(len(record)==4 and all(type(x) is int and x>=0 for x in record),'bad counter')
            calls,vs,ps,hits=record
            require(calls and hits<=vs+ps<=row[1] and (hits==0 or arm=='B'),'wrong mode or count')
            if 32<=i<len(rows)//8*8:
                for name,n in zip(window[arm],(1,calls,vs,ps,hits)):
                    window[arm][name]+=n
        observed=[sum(x) for x in zip(*counts)]
        expected=[cur['pollCalls']-prev['pollCalls'],
                  *(b-a for a,b in zip(prev['writes'],cur['writes'],strict=True)),cur['hits']-prev['hits']]
        entries=sum(row[1] for row in rows)
        require(observed==expected and 0<cur['sideCalls']-prev['sideCalls']<=entries-observed[-1]
                and entries==cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle'],
                'inconsistent window accounting')
        require(window['B']['hits']>0 and all(min(v['vs'],v['ps'])>0 for v in window.values()),
                'missing shader coverage')
    return stats


def run(image,chrome,key,build,*,timing=False):
    from tools.perf import constant_batch
    require(quick_soak.digest(build/'oblivion.wasm')==LOOKUP,'unverified lookup engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        digest=sha256(constant_batch.prepare(host)).hexdigest()
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host,timing=timing)):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==LOOKUP,'changed engine')
    samples=data['reload']['soak']
    if timing:
        for prev,cur in zip(samples,samples[1:]):
            require(0<cur['constantHits']-prev['constantHits']<=cur['pollTurns']-prev['pollTurns'],
                    'missing or inconsistent constant coverage')
    else:
        data['summary'].update(orders=quick_soak.order_summaries(samples,False),coverage=coverage(samples))
    data.update(sidecarSha256=digest,continuousBatch=True)
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--timing',action='store_true',help='use continuous constant batching throughout')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,timing=args.timing)
    with args.output.open('x') as out:
        out.write(json.dumps(result,separators=(',',':'))+'\n')
    print(result['summary'] if args.timing else result['summary']['coverage'])
