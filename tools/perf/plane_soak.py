"""Compare plane merging in a single engine with inline D3DX always enabled."""
import argparse
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import inline_math, quick_soak, reference_soak
from tools.perf.scalar_soak import SOAK


def install(routes,host,*,timing=False):
    def edit(path,pairs):
        mime,read=routes[path]
        code=read().decode()
        for old,new in pairs:
            require(code.count(old)==1,'unexpected plane probe '+old)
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


def verify(samples,*,timing=False):
    require(len(samples)==3,'expected two 30-second windows')
    orders={} if timing else quick_soak.order_summaries(samples,False)
    reports={}
    for n,(prev,cur) in enumerate(zip(samples,samples[1:]),1):
        hits=cur['planes']
        require(len(hits)==cur['timing']['intervals'] and hits and
                all(type(x) is int and 0<=x<2**32 for x in [prev['planeHits'],cur['planeHits'],*hits]) and
                (prev['planeHits']+sum(hits))%2**32==cur['planeHits'],'invalid plane counts')
        steps=cur['pollTurns']-prev['pollTurns']
        pairs,states,inline,constants,math=(cur[k]-prev[k] for k in
            ('pairs','stateHits','inlineHits','constantHits','mathHits'))
        require(min(pairs,states,inline,constants)>0 and inline<=math and
                2*pairs+states+constants+math<=steps,'unexpected batch progress')
        if timing:
            require(min(hits)>0 and max(hits)<2**31 and sum(hits)<=steps*65536,
                    'missing or invalid standalone plane hits')
            pattern='window'+str(n)
            active=hits
        else:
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
            require(len(hits)==len(rows) and all(2*x+y+z<=row[1] for x,y,z,row in
                    zip(cur['scanned'],cur['states'],cur['inlined'],rows)),'misaligned window')
            # Plane tests are internal guest work, not extra scheduler turns.
            require(all((x>0)==(pattern[i%8]=='B') and x<=min(2**31-1,65536*rows[i][1])
                        for i,x in enumerate(hits)),
                    'plane mode mismatch')
            active=[hits[i] for i in range(32,end) if pattern[i%8]=='B']
            require(active and len(active)==orders[pattern]['B']['n'],'misaligned plane frames')
        reports[pattern]=dict(enabledFrames=len(active),hitFrames=len(active),calls=sum(active),
                              callsPerFrame=sum(active)/len(active))
    return dict(planes=reports) if timing else dict(orders=orders,planes=reports)


def run(image,chrome,key,build,digest,*,timing=False):
    require(digest==quick_soak.digest(build/'oblivion.wasm'),'unexpected plane engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        inline_math.prepare(host)
        checked=quick_soak.checked_wasm
        late=json.loads((build/'objects.json').read_bytes()).get('latePrefix',False)

        def validate(path,paired):
            require(not paired and path==build,'expected single run')
            return checked(path,late)

        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host,timing=timing)), \
                patch.object(quick_soak,'checked_wasm',validate):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==digest,'changed plane engine')
    data['summary'].update(verify(data['reload']['soak'],timing=timing))
    data.update(sidecarSha256=inline_math.DIGEST,continuousBatch=True,mathBatch=True,
                scanModes='on',stateModes='on',inlineModes='on',
                planeModes='on' if timing else {'A':'off','B':'on'})
    return data


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--timing',action='store_true',help='enable plane merging throughout')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             timing=args.timing)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary'] if args.timing else data['summary']['planes'])


if __name__=='__main__':
    main()
