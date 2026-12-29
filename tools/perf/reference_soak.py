"""Time reference scans or D3D9 state batching in one math-enabled engine."""
import argparse
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import constant_soak,quick_soak,reference_batch,scalar_sidecar_soak as paired
from tools.perf.play_compact import continuous_runtime


def install(routes,host,*,states=False,inline=False,threads=False):
    inline=inline or threads
    paired.instrument(routes,host,60,False,True)

    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected reference probe '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    marker='sidecarActive:!!candidate,'
    edit('/web/host/runtime.mjs',[(marker,continuous_runtime(marker))])
    edit(paired.SAVE,[('rt.attachDisplay(target);',"""Object.defineProperty(target,'lost',{writable:false,configurable:false});
    rt.attachDisplay(target,{constantReadOnly:true});""")])
    counters=[('scan','scanned','pairs')]
    if states or inline:
        counters.append(('state','states','stateHits'))
    if inline:
        counters.append(('inlineMath','inlined','inlineHits'))
    if threads:
        counters.append(('threadPair','threadPairs','threadHits'))
    switch=f'rt.{counters[-1][0]}Batch(trial.enabled());'
    setup=''.join(f'rt.{key}Batch(true);\n  ' for key,_,_ in counters[:-1])+switch
    per_frame=stats=capture=''
    for key,series,total in counters:
        setup+=f'\n  let prev_{key}=rt.{key}Count();\n  const {series}=[];'
        per_frame+=f"""const now_{key}=rt.{key}Count();
        {series}.push(now_{key}-prev_{key});
        prev_{key}=now_{key};
        """
        stats+=f'{total}:rt.{key}Count(),'
        capture+=f',{series}:{series}.splice(0)'
    edit(paired.SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         """if (!rt.continuousBatch) throw Error('missing continuous batching');
  const polls=batchPoll(rt);
  rt.mathBatch(true);
  """+setup),
        ("return {mode:'poll',pollCalls,",
         "return {"+stats+"mathHits:rt.mathCount(),constantHits:rt.constantCount(),mode:'poll',pollCalls,"),
        ('        if (at>=nextTurn) {','        '+per_frame+'if (at>=nextTurn) {'),
        ('yieldMs:parked});','yieldMs:parked'+capture+'});'),
        ('      swapped=false;', '      if (swapped) '+switch+'\n      swapped=false;')])


def verify(samples,*,states=False,inline=False,threads=False):
    inline=inline or threads
    orders=quick_soak.order_summaries(samples,False)
    coverage={}
    for prev,cur in zip(samples,samples[1:]):
        pattern=cur['paired']['pattern']
        rows=cur['paired']['rows']
        steps=cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle']
        side,constants,math=(cur[k]-prev[k] for k in ('sideCalls','constantHits','mathHits'))
        values=cur['scanned']
        require(min(side,constants,math)>0 and side+constants+math<=steps==sum(r[1] for r in rows),
                'unexpected batch progress')
        require(len(values)==len(rows) and all(type(x) is int and 0<=2*x<=r[1]
                for x,r in zip(values,rows)) and sum(values)==cur['pairs']-prev['pairs']
                and 2*sum(values)<=side,'unexpected pair counts')
        if states or inline:
            counts=cur['states']
            require(len(counts)==len(rows) and all(type(n) is int and 0<=n<=r[1]-2*x
                    for n,x,r in zip(counts,values,rows)) and
                    sum(counts)==cur['stateHits']-prev['stateHits'] and
                    side+constants+math+sum(counts)<=steps,'unexpected state counts')
            require(all(any(values[i] for i in range(32,len(rows)//8*8) if pattern[i%8]==arm)
                        for arm in 'AB'),'scan inactive in state comparison')
            values=counts
        if inline:
            hits=cur['inlined']
            require(len(hits)==len(rows) and all(type(n) is int and 0<=n<=r[1]-2*x-y
                    for n,x,y,r in zip(hits,cur['scanned'],counts,rows)) and
                    sum(hits)==cur['inlineHits']-prev['inlineHits']<=math,'unexpected inline counts')
            require(all(any(counts[i] for i in range(32,len(rows)//8*8) if pattern[i%8]==arm)
                        for arm in 'AB'),'states inactive in inline comparison')
            values=hits
        if threads:
            queries=cur['threadPairs']
            # A pair consumes a lock (JS) and a thread-id query (already
            # included in sideCalls). Count the lock, not the query, again.
            require(len(queries)==len(rows) and all(type(q) is int and 0<=2*q<=r[1]-2*p-s-h
                    for q,p,s,h,r in zip(queries,cur['scanned'],counts,hits,rows)) and
                    sum(queries)==cur['threadHits']-prev['threadHits'] and
                    2*sum(cur['scanned'])+sum(queries)<=side and
                    side+constants+math+sum(counts)+sum(queries)<=steps,'unexpected thread pair counts')
            require(all(any(hits[i] for i in range(32,len(rows)//8*8) if pattern[i%8]==arm)
                        for arm in 'AB'),'inline math inactive in thread comparison')
            values=queries
        require(all(x==0 for i,x in enumerate(values) if pattern[i%8]=='A'),'hit in disabled frame')
        active=[v for i,v in enumerate(values) if 32<=i<len(rows)//8*8 and pattern[i%8]=='B']
        require(len(active)==orders[pattern]['B']['n'] and active,'misaligned scan window')
        item=dict(enabledFrames=len(active),hitFrames=sum(x>0 for x in active))
        if states or inline:
            require(sum(active)>0,'selected batch inactive')
            item.update(calls=sum(active),callsPerFrame=sum(active)/len(active))
        else:
            item.update(pairs=sum(active),pairsPerFrame=sum(active)/len(active))
        coverage[pattern]=item
    return {'orders':orders,('threads' if threads else 'inline' if inline else 'states' if states else 'scan'):coverage}


def standalone(routes,host,*,states=False,inline=False,threads=False,seconds=60):
    inline=inline or threads
    setup='    mathBatch(true);\n    scanBatch(true);'
    states=states or inline
    if states:
        setup+='\n    stateBatch(true);'
    stats='stateHits:rt.stateCount(),' if states else ''
    if inline:
        setup+='\n    inlineMathBatch(true);'
        stats+='inlineHits:rt.inlineMathCount(),'
    if threads:
        setup+='\n    threadPairBatch(true);'
        stats+='threadHits:rt.threadPairCount(),'
    constant_soak.install(routes,host,math=True,timing=True,seconds=seconds)
    for path,marker,new in [
        ('/web/host/runtime.mjs','    mathBatch(true);',setup),
        (paired.SOAK,"return {mathHits:rt.mathCount(),","return {"+stats+"pairs:rt.scanCount(),mathHits:rt.mathCount(),")
    ]:
        mime,read=routes[path]
        code=read().decode()
        require(code.count(marker)==1,'missing continuous scan hook')
        routes[path]=(mime,lambda data=code.replace(marker,new).encode():data)


def run(image,chrome,key,build,digest,*,timing=False,states=False,inline=False,threads=False):
    inline=inline or threads
    module=reference_batch
    if threads:
        from tools.perf import thread_pair
        module=thread_pair
        states=True
    elif inline:
        from tools.perf import inline_math
        module=inline_math
        states=True
    elif states:
        from tools.perf import state_batch
        module=state_batch
    require(digest==quick_soak.digest(build/'oblivion.wasm'),'unexpected engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        module.prepare(host)
        def start(routes,*_):
            if timing:
                return standalone(routes,host,states=True,inline=inline,threads=threads) if states else standalone(routes,host)
            install(routes,host,states=states,inline=inline,threads=threads)
        checked=quick_soak.checked_wasm
        late=json.loads((build/'objects.json').read_bytes()).get('latePrefix',False)
        def validate(path,paired):
            require(not paired and path==build,'expected single run')
            return checked(path,late)
        with patch.object(quick_soak,'seed',start), \
                patch.object(quick_soak,'checked_wasm',validate):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==digest,'changed reference engine')
    samples=data['reload']['soak']
    if timing:
        for before,after in zip(samples,samples[1:]):
            calls,constants,math=(after[k]-before[k] for k in ('pairs','constantHits','mathHits'))
            setters=after['stateHits']-before['stateHits'] if states else 0
            if inline:
                require(0<after['inlineHits']-before['inlineHits']<=math,'bad inline progress')
            if threads:
                queries=after['threadHits']-before['threadHits']
                require(queries>0 and 2*(calls+queries)+constants+math+setters<=
                        after['pollTurns']-before['pollTurns'],'bad thread pair progress')
            require(min(calls,constants,math)>0 and (not states or setters>0) and
                    2*calls+constants+math+setters<=after['pollTurns']-before['pollTurns'],'bad scan progress')
    else:
        data['summary'].update(verify(samples,states=states,inline=inline,threads=threads))
    if threads:
        data['threadModes']='on' if timing else {'A':'off','B':'on'}
    if inline:
        data['inlineModes']='on' if timing or threads else {'A':'off','B':'on'}
    if states:
        data['stateModes']='on' if timing or inline else {'A':'off','B':'on'}
    data.update(sidecarSha256=module.DIGEST,continuousBatch=True,mathBatch=True,
                scanModes='on' if timing or states else {'A':'off','B':'on'})
    return data


def main():

    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--states',action='store_true',help='test D3D state batching with scan always on')
    cli.add_argument('--inline-math',action='store_true',help='test six in-Wasm transforms with states always on')
    cli.add_argument('--thread-pairs',action='store_true',help='test lock/query pairs with inline math always on')
    cli.add_argument('--timing',action='store_true',help='enable the helper for the whole run')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             timing=args.timing,states=args.states,inline=args.inline_math,threads=args.thread_pairs)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary'] if args.timing else data['summary']['threads' if args.thread_pairs else 'inline' if args.inline_math else 'states' if args.states else 'scan'])


if __name__=='__main__':
    main()
