"""Time uncontended lock batches on the merged-pass inline exterior player."""
import argparse
import json
import os
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import ini_soak,plane_soak,player_cpu,quick_soak,reference_soak,soak_cpu
from tools.perf.scalar_soak import SOAK

CRITICAL='/web/host/critical.mjs'
RUNTIME='/web/host/runtime.mjs'
WORKER='/tests/host/exterior_worker.mjs'


def install(routes,host,*,timing=False):
    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected lock hook '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    if timing:
        reference_soak.standalone(routes,host,inline=True)
        # Start at runtime initialization. Include the same five scalar
        # counters as the paired controller. Lock hits are counted separately.
        edit(RUNTIME,[
            ('    inlineMathBatch(true);','    inlineMathBatch(true);\n    lockBatch(true);'),
            ('sidecarActive:!!candidate,','''sidecarActive:!!candidate,
    sidecarCalls:()=>[0,1,2,3,4].reduce((n,i)=>n+Number(candidate.stats(i)),0),''')])
        edit(SOAK,[
            ('const polls=batchPoll(rt);','const polls=batchPoll(rt);\n  const initialIdle=rt.idleTurns();'),
            ('pollCalls,pollTurns,frame,',
             'pollCalls,pollTurns,idle:rt.idleTurns()-initialIdle,sideCalls:rt.sidecarCalls(),frame,')])
    else:
        reference_soak.install(routes,host,inline=True)
        # Keep inline math in both arms. The existing selector runs only
        # after the Present has returned and the checkpoint has changed order.
        switch='rt.inlineMathBatch(trial.enabled());'
        edit(SOAK,[
            ('if (swapped) '+switch,'if (swapped) rt.lockBatch(trial.enabled());'),
            (switch,'rt.inlineMathBatch(true);\n  rt.lockBatch(trial.enabled());')])

    routes[CRITICAL]=(routes[CRITICAL][0],(host/CRITICAL[1:]).read_bytes)
    edit(WORKER,[('display(device,canvas,{batch:true})',
                  'display(device,canvas,{batch:true,mergePasses:true})')])
    # Compare deltas so menu calls in timing mode do not consume a frame's
    # budget. Scans already count twice in sidecarCalls and inline in math.
    edit(SOAK,[
        ('  let setupMs,readbackMs=0,progressMs;', '''  let setupMs,readbackMs=0,progressMs;
  const locks=[];
  const remaining=()=>pollTurns-(rt.idleTurns()-initialIdle)-rt.sidecarCalls()-
    rt.stateCount()-rt.constantCount()-rt.mathCount();
  let lastAvailable=remaining(),lastLocks=rt.lockCount();'''),
        ('mathHits:rt.mathCount(),','lockHits:rt.lockCount(),mathHits:rt.mathCount(),'),
        ('        if (at>=nextTurn) {','''        const available=remaining(),totalLocks=rt.lockCount();
        if (totalLocks<lastLocks || totalLocks-lastLocks>available-lastAvailable)
          throw Error('lock count outside frame budget');
        locks.push(totalLocks-lastLocks);
        lastAvailable=available;
        lastLocks=totalLocks;
        if (at>=nextTurn) {'''),
        ('yieldMs:parked','yieldMs:parked,locks:locks.splice(0)')])


def verify(samples,*,timing=False):
    require(len(samples)==3,'expected two 30-second windows')
    orders={} if timing else quick_soak.order_summaries(samples,False)
    reports={}
    for n,(prev,cur) in enumerate(zip(samples,samples[1:]),1):
        hits=cur['locks']
        require(len(hits)==cur['timing']['intervals'] and hits and
                all(type(v) is int and 0<=v<2**53 for v in (prev['lockHits'],cur['lockHits'],*hits))
                and sum(hits)==cur['lockHits']-prev['lockHits'],'invalid lock counts')
        totals=plane_soak.fixed_batches(prev,cur)
        steps,pairs,states,_,constants,math=totals
        idle=cur['idle']-prev['idle']
        side=cur['sideCalls']-prev['sideCalls']
        require(idle>=0 and 2*pairs<=side and side+states+constants+math+sum(hits)<=steps-idle,
                'lock hits exceed available turns')
        if timing:
            require(min(hits)>0,'inactive standalone lock frame')
            pattern='window'+str(n)
            active=hits
        else:
            pattern,rows,end=plane_soak.check_paired(prev,cur,*totals)
            for i,(v,row) in enumerate(zip(hits,rows)):
                used=2*cur['scanned'][i]+cur['states'][i]+cur['inlined'][i]
                require((v>0)==(pattern[i%8]=='B') and used+v<=row[1],'lock mode or frame budget')
            active=[hits[i] for i in range(32,end) if pattern[i%8]=='B']
            require(active and len(active)==orders[pattern]['B']['n'],'misaligned lock frames')
        reports[pattern]=dict(enabledFrames=len(active),hitFrames=len(active),calls=sum(active),
                              callsPerFrame=sum(active)/len(active))
    result=dict(locks=reports)
    if not timing:
        result['orders']=orders
    return result


def run(image,chrome,key,build,digest,*,timing=False,async_music=False,profile_us=None):
    from tools.perf import lock_cache
    require(not async_music or timing,'async music requires a continuous run')

    if profile_us is not None:
        require(timing and 100<=profile_us<=2000,'profiling requires --timing and a 100-2000 us interval')

    def setup(routes,host):
        if profile_us is not None:
            soak_cpu.instrument(routes)
        install(routes,host,timing=timing)
        if async_music:
            ini_soak.install(routes,'control',async_music=True)

    def launch(browser):
        return plane_soak.inline_run(image,browser,key,build,digest,'lock',setup,module=lock_cache)

    if profile_us is None:
        data=launch(chrome)
    else:
        data,profiles=player_cpu.capture(chrome,profile_us,launch)
    if async_music:
        ini_soak.record(data,'control',async_music=True)
    data['summary'].update(verify(data['reload']['soak'],timing=timing))
    data['mergeModes']='on'
    data['lockModes']='on' if timing else dict(A='off',B='on')
    if profile_us is not None:
        return profile_report(data,profiles,profile_us)
    return data


def profile_report(data,profiles,interval):
    # Keep sampled timings out of uninstrumented frame-budget comparisons.
    result=soak_cpu.summarize(data,profiles,interval)
    result.update({k:data[k] for k in ('continuousBatch','mathBatch','sidecarSha256',
                   'scanModes','stateModes','inlineModes','mergeModes','lockModes')})
    result['asyncMusicStart']=data.get('asyncMusicStart',False)
    result['zones']=player_cpu.counts(profiles)
    rows=data['reload']['soak']
    for i,w in enumerate(result['windows']):
        require(sum(z[i+1] for z in result['zones'])==w['hits']['zone'],'missing profile zones')
        w['counts30s']={k:rows[i+1][k]-rows[i][k] for k in ('frame','pollCalls','pollTurns','pairs',
                         'stateHits','constantHits','mathHits','inlineHits','lockHits','sideCalls','idle')}
    return result


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--timing',action='store_true',help='enable lock batching from startup')
    cli.add_argument('--async-music',action='store_true',help='verify asynchronous music with --timing')
    cli.add_argument('--profile-us',type=int,help='sample Worker CPU during --timing, replacing FPS output')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             timing=args.timing,async_music=args.async_music,profile_us=args.profile_us)
    with args.output.open('x') as file:
        file.write(json.dumps(data,separators=(',',':'))+'\n')
    if args.profile_us is None:
        print(data['summary'] if args.timing else data['summary']['locks'])
    else:
        for row in data['windows']:
            print(row['hits'],row['jsLocations'][:5])


if __name__=='__main__':
    main()
