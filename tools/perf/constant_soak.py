"""Compare continuing after D3D9 constant writes or D3DX math calls on the same continuous player."""
import argparse
from hashlib import sha256
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import player_cpu, quick_soak, scalar_sidecar_soak as paired
from tools.perf.batch_coverage import DEVICE, MATH
from tools.perf.play_compact import LOOKUP, SETTERS, continuous_runtime

VS=DEVICE+'94.SetVertexShaderConstantF'
PS=DEVICE+'109.SetPixelShaderConstantF'


def install(routes,host,*,timing=False,math=False,cpu=False,seconds=60):
    require(seconds==60 or (seconds==120 and timing and not cpu),'unexpected constant soak duration')
    if timing or cpu:
        player_cpu.install(routes,host,profile=cpu,continuous=True,seconds=seconds)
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
    if timing or cpu:
        extra='mathHits:rt.mathCount(),' if math else ''
        edit(paired.SOAK,[("return {mode:'poll',pollCalls,",
                           "return {"+extra+"constantHits:rt.constantCount(),mode:'poll',pollCalls,")])
        return
    def total(names):
        return '+'.join(f'counters.get({json.dumps(n)}).count' for n in sorted(names))

    left,right={VS},{PS}
    if math:
        left={name for name in MATH if '!D3DXMatrix' in name}
        right=MATH-left
    edit('/web/host/startup.mjs',[
        ('  const counters=new Map();',f"""  const counters=new Map();
  completed.probeCounts=()=>[{total(left)},{total(right)}];""")])
    marker='sidecarActive:!!candidate,'
    edit('/web/host/runtime.mjs',[(marker,continuous_runtime(marker)+'probeCounts:host.completed.probeCounts,')])
    # Change mode only after the full Present has returned. trial.take()
    # resets the order at the checkpoint, after recording the last frame.
    mode='math' if math else 'constant'
    extra='constantHits:rt.constantCount(),' if math else ''
    edit(paired.SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         f"""if (!rt.continuousBatch) throw Error('expected continuous scalar batching');
  const polls=batchPoll(rt);
  rt.{mode}Batch(trial.enabled());
  let [beforeLeft,beforeRight]=rt.probeCounts();
  let beforeHits=rt.{mode}Count(),beforePolls=0;
  const probe=[];"""),
        ('        if (at>=nextTurn) {',f"""        const [left,right]=rt.probeCounts(),hits=rt.{mode}Count();
        probe.push([pollCalls-beforePolls,left-beforeLeft,right-beforeRight,hits-beforeHits]);
        beforeLeft=left;beforeRight=right;beforeHits=hits;beforePolls=pollCalls;
        if (at>=nextTurn) {{"""),
        ("return {mode:'poll',pollCalls,", f"""return {{writes:rt.probeCounts(),hits:rt.{mode}Count(),{extra}mode:'poll',pollCalls,"""),
        ('yieldMs:parked});','yieldMs:parked,'+('mathCalls' if math else 'constants')+':probe.splice(0)});'),
        ('      swapped=false;', f'      if (swapped) rt.{mode}Batch(trial.enabled());\n      swapped=false;')])


def coverage(samples,*,math=False):
    left,right=('matrix','vector') if math else ('vs','ps')
    require(len(samples)==3,'expected two 30-second windows')
    stats={}
    for (prev,cur),pattern in zip(zip(samples,samples[1:]),('ABBABAAB','BAABABBA')):
        rows=cur['paired']['rows']
        counts=cur['mathCalls' if math else 'constants']
        require(cur['paired']['pattern']==pattern and len(rows)==len(counts)>=40,'mismatched window')
        window=stats[pattern]={k:dict.fromkeys(('frames','polls',left,right,'hits'),0) for k in 'AB'}
        for i,(record,row) in enumerate(zip(counts,rows)):
            arm=pattern[i%8]
            require(len(record)==4 and all(type(x) is int and x>=0 for x in record),'bad counter')
            calls,a,b,hits=record
            require(calls and hits<=a+b<=row[1] and (hits==0 or arm=='B'),'wrong mode or count')
            if 32<=i<len(rows)//8*8:
                for name,n in zip(('frames','polls',left,right,'hits'),(1,*record),strict=True):
                    window[arm][name]+=n
        observed=[sum(x) for x in zip(*counts)]
        expected=[cur['pollCalls']-prev['pollCalls'],
                  *(b-a for a,b in zip(prev['writes'],cur['writes'],strict=True)),cur['hits']-prev['hits']]
        entries=sum(row[1] for row in rows)
        if math:
            constant=cur['constantHits']-prev['constantHits']
            require(0<constant<=entries-observed[-1]-(cur['sideCalls']-prev['sideCalls']),
                    'unexpected baseline constant coverage')
        require(observed==expected and 0<cur['sideCalls']-prev['sideCalls']<=entries-observed[-1]
                and entries==cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle'],
                'inconsistent window accounting')
        require(window['B']['hits']>0 and all(min(v[left],v[right])>0 for v in window.values()),
                'missing targeted calls')
    return stats


def run(image,chrome,key,build,*,timing=False,math=False,setters=False,cpu=False,interval=173):
    require(100<=interval<=2000 and (cpu or interval==173),'use --cpu for a 100–2000 us interval')
    require(not (cpu and timing),'choose either profiling or unprofiled timings')
    if math:
        from tools.perf.math_batch import prepare
    else:
        from tools.perf.constant_batch import prepare
    expected=SETTERS if setters else LOOKUP
    require(quick_soak.digest(build/'oblivion.wasm')==expected,'unverified single-entry engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        digest=sha256(prepare(host)).hexdigest()
        def launch(browser):
            return quick_soak.check(image,browser,key,build,'1920x1080',60,True)
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host,timing=timing,math=math,cpu=cpu)):
            if cpu:
                data,profiles=player_cpu.capture(chrome,interval,launch)
            else:
                data=launch(chrome)
    require(data['reload']['wasmSha256']==expected,'changed engine')
    samples=data['reload']['soak']
    if timing or cpu:
        for prev,cur in zip(samples,samples[1:]):
            hits=cur['constantHits']-prev['constantHits']
            if math:
                require(cur['mathHits']>prev['mathHits'],'no math hits')
                hits+=cur['mathHits']-prev['mathHits']
            require(0<hits<=cur['pollTurns']-prev['pollTurns'],
                    'missing or inconsistent constant coverage')
    else:
        data['summary'].update(orders=quick_soak.order_summaries(samples,False),coverage=coverage(samples,math=math))
    if cpu:
        from tools.perf import soak_cpu
        data=soak_cpu.summarize(data,profiles,interval)
        zones=player_cpu.counts(profiles)
        for i,window in enumerate(data['windows']):
            require(sum(row[i+1] for row in zones)==window['hits']['zone'],'unresolved profile zones')
            window['counts30s']={k:samples[i+1][k]-samples[i][k]
                                 for k in ('constantHits','mathHits','frame','pollCalls','pollTurns') if k in samples[i]}
        data['zones']=zones
    if math:
        data['mathBatch']=True
    data.update(sidecarSha256=digest,continuousBatch=True)
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--interval',type=int,default=173,help='CPU sample interval in microseconds')
    mode=cli.add_mutually_exclusive_group()
    mode.add_argument('--cpu',action='store_true',help='profile the middle of two 30s continuous windows')
    mode.add_argument('--timing',action='store_true',help='use continuous constant batching throughout')
    cli.add_argument('--math',action='store_true',help='compare D3DX math with constant batching always on')
    cli.add_argument('--setters',action='store_true',help='use the standalone guarded setter kernel')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,timing=args.timing,math=args.math,setters=args.setters,cpu=args.cpu,interval=args.interval)
    with args.output.open('x') as out:
        out.write(json.dumps(result,separators=(',',':'))+'\n')
    if args.cpu:
        print([w['hits'] for w in result['windows']])
    else:
        print(result['summary'] if args.timing else result['summary']['coverage'])
