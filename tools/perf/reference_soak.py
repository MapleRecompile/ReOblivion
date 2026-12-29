"""Time reference pairs in one lookup engine with math batching always active."""
import argparse
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import constant_soak,quick_soak,reference_batch,scalar_sidecar_soak as paired
from tools.perf.play_compact import continuous_runtime


def install(routes,host):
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
    edit(paired.SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         """if (!rt.continuousBatch) throw Error('missing continuous batching');
  const polls=batchPoll(rt);
  rt.mathBatch(true);
  rt.scanBatch(trial.enabled());
  let startScan=rt.scanCount();
  const scanned=[];"""),
        ("return {mode:'poll',pollCalls,",
         "return {pairs:rt.scanCount(),mathHits:rt.mathCount(),constantHits:rt.constantCount(),mode:'poll',pollCalls,"),
        ('        if (at>=nextTurn) {',"""        const currentScan=rt.scanCount();
        scanned.push(currentScan-startScan);
        startScan=currentScan;
        if (at>=nextTurn) {"""),
        ('yieldMs:parked});','yieldMs:parked,scanned:scanned.splice(0)});'),
        ('      swapped=false;', '      if (swapped) rt.scanBatch(trial.enabled());\n      swapped=false;')])


def verify(samples):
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
        require(all(x==0 for i,x in enumerate(values) if pattern[i%8]=='A'),'pairs in disabled frame')
        active=[v for i,v in enumerate(values) if 32<=i<len(rows)//8*8 and pattern[i%8]=='B']
        require(len(active)==orders[pattern]['B']['n'] and active,'misaligned scan window')
        coverage[pattern]=dict(enabledFrames=len(active),hitFrames=sum(x>0 for x in active),
                               pairs=sum(active),pairsPerFrame=sum(active)/len(active))
    return dict(orders=orders,scan=coverage)


def standalone(routes,host):
    constant_soak.install(routes,host,math=True,timing=True)
    for path,marker,new in [
        ('/web/host/runtime.mjs','    mathBatch(true);','    mathBatch(true);\n    scanBatch(true);'),
        (paired.SOAK,"return {mathHits:rt.mathCount(),","return {pairs:rt.scanCount(),mathHits:rt.mathCount(),")
    ]:
        mime,read=routes[path]
        code=read().decode()
        require(code.count(marker)==1,'missing continuous scan hook')
        routes[path]=(mime,lambda data=code.replace(marker,new).encode():data)


def run(image,chrome,key,build,digest,*,timing=False):
    require(digest==quick_soak.digest(build/'oblivion.wasm'),'unexpected engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        reference_batch.prepare(host)
        start=standalone if timing else install
        checked=quick_soak.checked_wasm
        late=json.loads((build/'objects.json').read_bytes()).get('latePrefix',False)
        def validate(path,paired):
            require(not paired and path==build,'expected single run')
            return checked(path,late)
        with patch.object(quick_soak,'seed',lambda routes,*_:start(routes,host)), \
                patch.object(quick_soak,'checked_wasm',validate):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==digest,'changed reference engine')
    samples=data['reload']['soak']
    if timing:
        for before,after in zip(samples,samples[1:]):
            calls,constants,math=(after[k]-before[k] for k in ('pairs','constantHits','mathHits'))
            require(min(calls,constants,math)>0 and
                    2*calls+constants+math<=after['pollTurns']-before['pollTurns'],'bad scan progress')
    else:
        data['summary'].update(verify(samples))
    data.update(sidecarSha256=reference_batch.DIGEST,continuousBatch=True,mathBatch=True,
                scanModes='on' if timing else {'A':'off','B':'on'})
    return data


def main():

    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--timing',action='store_true',help='enable the helper for the whole run')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,timing=args.timing)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary'] if args.timing else data['summary']['scan'])


if __name__=='__main__':
    main()
