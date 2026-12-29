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


def check_duration(seconds,timing,inline_query,profile_us=None):
    require(type(seconds) is int and (seconds==60 or
            (seconds==120 and timing and not inline_query and profile_us is None)),
            'expected 60 seconds or 120 seconds for standalone lock timing')


def install(routes,host,*,timing=False,inline_query=False,seconds=60):
    check_duration(seconds,timing,inline_query)

    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected lock hook '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    if timing:
        reference_soak.standalone(routes,host,inline=True,threads=inline_query,seconds=seconds)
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
    elif inline_query:
        # The thread probe already toggles only after Present and take().
        reference_soak.install(routes,host,threads=True)
        edit(SOAK,[('rt.inlineMathBatch(true);','rt.inlineMathBatch(true);\n  rt.lockBatch(true);')])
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
    if inline_query:
        # Scans consume two scalar calls, paired thread queries one. The
        # matching Enter can have completed on either side of the boundary.
        edit(SOAK,[
            ('  const locks=[];', '''  const locks=[];
  const spare=()=>rt.sidecarCalls()-2*rt.scanCount()-rt.threadPairCount();
  let lastSpare=spare();'''),
            ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const currentSpare=spare();
        if (currentSpare<lastSpare) throw Error('thread queries exceed scalar calls');
        lastSpare=currentSpare;''')])
        if timing:
            edit(SOAK,[
                ('  const locks=[];', '''  const locks=[],threadPairs=[];
  let lastQueries=rt.threadPairCount();'''),
                ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const queries=rt.threadPairCount();
        threadPairs.push(queries-lastQueries);
        lastQueries=queries;'''),
                ('locks:locks.splice(0)','locks:locks.splice(0),threadPairs:threadPairs.splice(0)')])


def verify(samples,*,timing=False,inline_query=False,seconds=60):
    check_duration(seconds,timing,inline_query)
    require(len(samples)==1+seconds//30,'unexpected number of 30-second windows')
    orders={} if timing else quick_soak.order_summaries(samples,False)
    reports,queries={},{}
    for n,(prev,cur) in enumerate(zip(samples,samples[1:]),1):
        hits=cur['locks']
        require(len(hits)==cur['timing']['intervals'] and hits and
                all(type(v) is int and 0<=v<2**53 for v in (prev['lockHits'],cur['lockHits'],*hits))
                and sum(hits)==cur['lockHits']-prev['lockHits'],'invalid lock counts')
        totals=plane_soak.fixed_batches(prev,cur)
        steps,pairs,states,_,constants,math=totals
        idle=cur['idle']-prev['idle']
        side=cur['sideCalls']-prev['sideCalls']
        lock_turns=sum(hits)
        if inline_query:
            counts=cur['threadPairs']
            require(len(counts)==len(hits) and
                    all(type(v) is int and 0<=v<2**53 for v in (prev['threadHits'],cur['threadHits'],*counts))
                    and sum(counts)==cur['threadHits']-prev['threadHits']<=side-2*pairs,
                    'invalid thread pair counts')
            # Do not charge a Wasm Enter twice, or assume every Enter hit.
            lock_turns=sum(map(max,hits,counts))
        require(idle>=0 and 2*pairs<=side and side+states+constants+math+lock_turns<=steps-idle,
                'lock hits exceed available turns')
        if timing:
            require(min(hits)>0,'inactive standalone lock frame')
            pattern='window'+str(n)
            active=hits
            if inline_query:
                selected=counts
        else:
            pattern,rows,end=plane_soak.check_paired(prev,cur,*totals)
            for i,(v,row) in enumerate(zip(hits,rows)):
                used=2*cur['scanned'][i]+cur['states'][i]+cur['inlined'][i]
                enabled=pattern[i%8]=='B'
                require((v>0)==(inline_query or enabled) and used+v<=row[1],'lock mode or frame budget')
                if inline_query:
                    q=counts[i]
                    require((q>0)==enabled and used+max(v,q)+q<=row[1],'query mode or frame budget')
            active=[hits[i] for i in range(32,end) if inline_query or pattern[i%8]=='B']
            if inline_query:
                selected=[counts[i] for i in range(32,end) if pattern[i%8]=='B']
            require(active and len(active)==orders[pattern]['B']['n']*(2 if inline_query else 1),
                    'misaligned lock frames')
        if inline_query:
            require(selected and min(selected)>0,'inactive thread pairs')
            queries[pattern]=dict(enabledFrames=len(selected),hitFrames=len(selected),calls=sum(selected),
                                  callsPerFrame=sum(selected)/len(selected))
        reports[pattern]=dict(enabledFrames=len(active),hitFrames=len(active),calls=sum(active),
                              callsPerFrame=sum(active)/len(active))
    result=dict(locks=reports)
    if inline_query:
        result['threadPairs']=queries
    if not timing:
        result['orders']=orders
    return result


def check_preset(ini,preset):
    require(preset in ini_soak.PRESETS and ini.get('preset')==preset,'unexpected graphics preset')
    # Older control summaries can lack the per-key log. An override
    # always needs positive evidence from the game's INI reads.
    if preset=='control' and 'settings' not in ini:
        return
    checked=ini_soak.report(preset,ini.get('settings'))
    require(all(ini.get(k)==checked[k]==[] for k in ('unobserved','incomplete')),
            'missing or incomplete graphics overrides')
    for row in checked['settings'].values():
        override=row['override']
        if override is not None:
            reads=[e['effective'] for e in row['events'] if 'effective' in e]
            require(str(row.get('effective'))==override and
                    len(row['events'])-row['writes']<=len(reads)<=row['reads'] and
                    all(str(value)==override for value in reads),
                    'ineffective graphics override')


def run(image,chrome,key,build,digest,*,timing=False,async_music=False,profile_us=None,inline_query=False,
        seconds=60,preset='control'):
    check_duration(seconds,timing,inline_query,profile_us)
    require(preset in ini_soak.PRESETS,'unknown graphics preset')
    require(preset=='control' or (timing and profile_us is None),'graphics overrides require standalone timing')
    record_ini=async_music or preset!='control'
    if inline_query:
        from tools.perf.play_compact import SCAN
        require(digest==SCAN,'inline query needs the pinned scan engine')
        from tools.perf import lock_query as helper
    else:
        from tools.perf import lock_cache as helper
    require(not async_music or timing,'async music requires a continuous run')

    if profile_us is not None:
        require(timing and 100<=profile_us<=2000,'profiling requires --timing and a 100-2000 us interval')

    def setup(routes,host):
        if profile_us is not None:
            soak_cpu.instrument(routes)
        install(routes,host,timing=timing,inline_query=inline_query,seconds=seconds)
        if record_ini:
            ini_soak.install(routes,preset,async_music=async_music)

    def launch(browser):
        return plane_soak.inline_run(image,browser,key,build,digest,'lock',setup,module=helper,seconds=seconds)

    if profile_us is None:
        data=launch(chrome)
    else:
        data,profiles=player_cpu.capture(chrome,profile_us,launch)
    if record_ini:
        ini_soak.record(data,preset,async_music=async_music,seconds=seconds)
        check_preset(data['ini'],preset)
    data['preset']=preset
    data['summary'].update(verify(data['reload']['soak'],timing=timing,inline_query=inline_query,seconds=seconds))
    data['mergeModes']='on'
    data['lockModes']='on' if timing or inline_query else dict(A='off',B='on')
    if inline_query:
        data['queryModes']='on' if timing else dict(A='off',B='on')
    if profile_us is not None:
        return profile_report(data,profiles,profile_us)
    return data


def profile_report(data,profiles,interval):
    # Keep sampled timings out of uninstrumented frame-budget comparisons.
    result=soak_cpu.summarize(data,profiles,interval)
    result.update({k:data[k] for k in ('continuousBatch','mathBatch','sidecarSha256',
                   'scanModes','stateModes','inlineModes','mergeModes','lockModes')})
    result['asyncMusicStart']=data.get('asyncMusicStart',False)
    result['preset']=data['preset']
    if 'queryModes' in data:
        result['queryModes']=data['queryModes']
    result['zones']=player_cpu.counts(profiles)
    rows=data['reload']['soak']
    for i,w in enumerate(result['windows']):
        require(sum(z[i+1] for z in result['zones'])==w['hits']['zone'],'missing profile zones')
        w['counts30s']={k:rows[i+1][k]-rows[i][k] for k in ('frame','pollCalls','pollTurns','pairs',
                         'stateHits','constantHits','mathHits','inlineHits','lockHits','sideCalls','idle')}
        if 'queryModes' in data:
            w['counts30s']['threadHits']=rows[i+1]['threadHits']-rows[i]['threadHits']
    return result


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--timing',action='store_true',help='enable lock batching from startup')
    cli.add_argument('--preset',choices=ini_soak.PRESETS,default='control',
                     help='temporary graphics overrides for standalone --timing')
    cli.add_argument('--inline-query',action='store_true',help='test thread queries with the lock cache always enabled')
    cli.add_argument('--async-music',action='store_true',help='verify asynchronous music with --timing')
    cli.add_argument('--profile-us',type=int,help='sample Worker CPU during --timing, replacing FPS output')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             timing=args.timing,async_music=args.async_music,profile_us=args.profile_us,
             inline_query=args.inline_query,preset=args.preset)
    with args.output.open('x') as file:
        file.write(json.dumps(data,separators=(',',':'))+'\n')
    if args.profile_us is None:
        print(data['summary'] if args.timing else data['summary']['threadPairs' if args.inline_query else 'locks'])
    else:
        for row in data['windows']:
            print(row['hits'],row['jsLocations'][:5])


if __name__=='__main__':
    main()
