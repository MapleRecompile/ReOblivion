"""Compare plane merging, fast dispatch, chaining or stores in one inline D3DX engine."""
import argparse
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import inline_math, quick_soak, reference_soak
from tools.perf.scalar_soak import SOAK


def selection(route,chain,stores=False):
    require(sum(map(bool,(route,chain,stores)))<=1,'choose only one of stores, route or chain')
    return 'store' if stores else 'chain' if chain else 'route' if route else 'plane'


def install(routes,host,*,timing=False,route=False,chain=False,stores=False):
    mode=selection(route,chain,stores)

    def edit(path,pairs):
        mime,read=routes[path]
        code=read().decode()
        for old,new in pairs:
            require(code.count(old)==1,'unexpected plane probe '+old)
            if mode!='plane':
                # Rename only our injected hooks, never existing host code.
                new=new.replace('plane',mode).replace('Plane',mode.title())
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    runtime='/web/host/runtime.mjs'
    if timing:
        reference_soak.standalone(routes,host,inline=True)
        edit(runtime,[('    inlineMathBatch(true);','    inlineMathBatch(true);\n    w.plane_select(1);')])
    else:
        reference_soak.install(routes,host,inline=True)
        # The controller advances inside Present, and take() can change the
        # order once more. Switch after both, before starting another poll.
        switch='rt.inlineMathBatch(trial.enabled());'
        edit(SOAK,[
            ('if (swapped) '+switch,'if (swapped) rt.planeSelect(+trial.enabled());'),
            (switch,'rt.inlineMathBatch(true);\n  rt.planeSelect(+trial.enabled());')])
    marker='sidecarActive:!!candidate,'
    edit(runtime,[(marker,marker+'planeCount:()=>w.plane_count()>>>0,planeSelect:w.plane_select,')])
    edit(SOAK,[
        ('  let setupMs,readbackMs=0,progressMs;', '''  let setupMs,readbackMs=0,progressMs;
  const planes=[];
  let lastPlane=rt.planeCount();'''),
        ('mathHits:rt.mathCount(),','planeHits:rt.planeCount(),mathHits:rt.mathCount(),'),
        ('        if (at>=nextTurn) {','''        const planeTotal=rt.planeCount();
        planes.push((planeTotal-lastPlane)>>>0);
        lastPlane=planeTotal;
        if (at>=nextTurn) {'''),
        ('yieldMs:parked','yieldMs:parked,planes:planes.splice(0)')])
    if chain or stores:
        # Use one display configuration from startup through both arms.
        edit('/tests/host/exterior_worker.mjs',[('display(device,canvas,{batch:true})',
            'display(device,canvas,{batch:true,mergePasses:true})')])
    if timing and mode!='plane':
        # Standalone windows have no paired frame rows, so check the
        # per-frame upper bound here before discarding the turn count.
        bound='(pollTurns-lastTurns)*65536' if chain else 'pollTurns-lastTurns'
        last='last'+mode.title()
        edit(SOAK,[
            (f'let {last}=rt.{mode}Count();',f'let {last}=rt.{mode}Count(),lastTurns=0;'),
            (f'{last}={mode}Total;',f"""if ({mode}s.at(-1)>{bound})
          throw Error('{mode} hits exceed frame budget');
        lastTurns=pollTurns;
        {last}={mode}Total;""")])


def fixed_batches(prev,cur):
    steps=cur['pollTurns']-prev['pollTurns']
    pairs,states,inline,constants,math=(cur[k]-prev[k] for k in
        ('pairs','stateHits','inlineHits','constantHits','mathHits'))
    require(min(pairs,states,inline,constants)>0 and inline<=math and
            2*pairs+states+constants+math<=steps,'unexpected batch progress')
    return steps,pairs,states,inline,constants,math


def check_paired(prev,cur,steps,pairs,states,inline,constants,math):
    pattern=cur['paired']['pattern']
    rows=cur['paired']['rows']
    side=cur['sideCalls']-prev['sideCalls']
    require(2*pairs<=side and side+states+constants+math<=steps-cur['idle']+prev['idle']
            ==sum(row[1] for row in rows),'unexpected sidecar progress')
    end=len(rows)//8*8
    for key,total in [('scanned',pairs),('states',states),('inlined',inline)]:
        values=cur[key]
        require(len(values)==len(rows) and all(type(v) is int and v>=0 for v in values)
                and sum(values)==total and all(any(values[i] for i in range(32,end)
                if pattern[i%8]==arm) for arm in 'AB'),'inactive or invalid '+key)
    require(len(rows)==cur['timing']['intervals'] and all(2*x+y+z<=row[1] for x,y,z,row in
            zip(cur['scanned'],cur['states'],cur['inlined'],rows)),'misaligned window')
    return pattern,rows,end


def verify(samples,*,timing=False,route=False,chain=False,stores=False):
    mode=selection(route,chain,stores)
    require(len(samples)==3,'expected two 30-second windows')
    orders={} if timing else quick_soak.order_summaries(samples,False)
    reports={}
    counter=mode+'Hits'
    # A single run can test many planes or chains. Paired reference scans may
    # consume logical turns without entering run at all.
    per_turn=1 if route or stores else 65536
    for n,(prev,cur) in enumerate(zip(samples,samples[1:]),1):
        hits=cur[mode+'s']
        require(len(hits)==cur['timing']['intervals'] and hits and
                all(type(x) is int and 0<=x<2**32 for x in [prev[counter],cur[counter],*hits]) and
                (prev[counter]+sum(hits))%2**32==cur[counter],f'invalid {mode} counts')
        totals=fixed_batches(prev,cur)
        steps=totals[0]
        if timing:
            require(min(hits)>0 and max(hits)<2**31 and sum(hits)<=steps*per_turn,
                    f'missing or invalid standalone {mode} hits')
            pattern='window'+str(n)
            active=hits
        else:
            pattern,rows,end=check_paired(prev,cur,*totals)
            require(all((x>0)==(pattern[i%8]=='B') and x<=min(2**31-1,per_turn*rows[i][1])
                        for i,x in enumerate(hits)),
                    f'{mode} mode mismatch')
            active=[hits[i] for i in range(32,end) if pattern[i%8]=='B']
            require(active and len(active)==orders[pattern]['B']['n'],f'misaligned {mode} frames')
        reports[pattern]=dict(enabledFrames=len(active),hitFrames=len(active),calls=sum(active),
                              callsPerFrame=sum(active)/len(active))
    result={mode+'s':reports}
    if not timing:
        result['orders']=orders
    return result


def inline_run(image,chrome,key,build,digest,mode,setup,*,module=inline_math,seconds=60):
    require(digest==quick_soak.digest(build/'oblivion.wasm'),f'unexpected {mode} engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        module.prepare(host)
        checked=quick_soak.checked_wasm
        late=json.loads((build/'objects.json').read_bytes()).get('latePrefix',False)

        def validate(path,paired):
            require(not paired and path==build,'expected single run')
            return checked(path,late)

        with patch.object(quick_soak,'seed',lambda routes,*_:setup(routes,host)), \
                patch.object(quick_soak,'checked_wasm',validate):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',seconds,True)
    require(data['reload']['wasmSha256']==digest,f'changed {mode} engine')
    data.update(sidecarSha256=module.DIGEST,continuousBatch=True,mathBatch=True,
                scanModes='on',stateModes='on',inlineModes='on')
    return data


def run(image,chrome,key,build,digest,*,timing=False,route=False,chain=False,stores=False):
    mode=selection(route,chain,stores)
    options=dict(timing=timing,route=route,chain=chain,stores=stores)
    data=inline_run(image,chrome,key,build,digest,mode,
                    lambda routes,host:install(routes,host,**options))
    data['summary'].update(verify(data['reload']['soak'],**options))
    data[mode+'Modes']='on' if timing else {'A':'off','B':'on'}
    if chain or stores:
        data['mergeModes']='on'
    return data


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    mode=cli.add_mutually_exclusive_group()
    mode.add_argument('--route',action='store_true',help='test the fast run dispatcher')
    mode.add_argument('--chain',action='store_true',help='test chaining with WebGPU pass merging always on')
    mode.add_argument('--stores',action='store_true',help='test store guards with WebGPU pass merging always on')
    cli.add_argument('--timing',action='store_true',help='enable the selected optimization throughout')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             timing=args.timing,route=args.route,chain=args.chain,stores=args.stores)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary'] if args.timing else data['summary'][selection(args.route,args.chain,args.stores)+'s'])


if __name__=='__main__':
    main()
