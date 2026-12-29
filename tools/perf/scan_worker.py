"""Correlate scan-player Present gaps with game Worker CPU and V8 trace spans."""
import argparse
import json
import os
from pathlib import Path
import secrets
import shlex
import signal
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import lock_soak,quick_soak,reference_soak,worker_soak
from tools.perf.play_compact import SCAN


def union(ranges):
    total=end=0
    for start,stop in sorted(ranges):
        total+=max(0,stop-max(start,end))
        end=max(end,stop)
    return total


def after_send(spans):
    """Return one disjoint tail per background task after its last packet."""
    active=None
    for frame,kind,offset,wall,_,inside in spans:
        if kind!='refill':
            if active and active[1] is not None:
                yield active
            active=(frame,None,offset+wall) if kind=='background' else None
            begin=offset
        elif inside=='background':
            require(active and active[0]==frame and begin<=offset<=offset+wall<=active[2],
                    'misaligned soundtrack callback')
            active=(frame,offset+wall,active[2])
            begin=offset+wall
    if active and active[1] is not None:
        yield active


def correlate(summary,trace):
    marks={f:(pid,tid,t) for f,pid,tid,t,_ in trace['marks'] if f<1000000}
    require(marks and len(set((p,i) for p,i,_ in marks.values()))==1,'expected one game worker')
    pid,tid,_=next(iter(marks.values()))
    kinds=('gc','wasm','jit')
    events=trace['spans']
    require(all((p,i)==(pid,tid) and type(a) is int and type(b) is int and 0<a<b and k in kinds
                for p,i,a,b,k in events),'unexpected trace span')
    events=sorted((a,b,k) for p,i,a,b,k in events)
    cursor=0
    open_spans=[]
    previous=0
    for window in summary['windows']:
        detail=window.get('yieldDetail')
        refills={}
        if detail is not None:
            detail['afterSendFields']=['frame','offset','wall','gc','wasm','jit','engineUnion']
            detail['afterSend']=[]
            for frame,start,end in after_send(detail['spans']):
                refills.setdefault(frame,[]).append((start,end))
        for row in window['rows']:
            f=row[0]
            a,b=marks[f-1][2],marks[f][2]
            require(previous<=a<b and b-a==row[2],'unexpected frame boundary')
            previous=b
            while cursor<len(events) and events[cursor][0]<b:
                open_spans.append(events[cursor])
                cursor+=1
            open_spans=[e for e in open_spans if e[1]>a]
            spans=[(max(a,x),min(b,y),k) for x,y,k in open_spans]
            row.extend(union((x,y) for x,y,k in spans if k==kind) for kind in kinds)
            row.append(union((x,y) for x,y,_ in spans))
            for start,end in refills.pop(f,[]):
                require(0<=start<=end<=b-a,'outside Present interval')
                clipped=[(max(a+start,x),min(a+end,y),k) for x,y,k in spans
                         if x<a+end and y>a+start]
                detail['afterSend'].append([f,start,end-start,
                    *(union((x,y) for x,y,k in clipped if k==kind) for kind in kinds),
                    union((x,y) for x,y,_ in clipped)])
        require(not refills,'unmatched post-send interval')
    summary['fields'].extend([*kinds,'engineUnion'])
    summary['eventCounts']={kind:sum(k==kind for a,b,k in events) for kind in kinds}


def music_resume(routes):
    path='/web/host/media_graph.mjs'
    mime,read=routes[path]
    helper=Path(__file__).with_name('music_resume.mjs').read_text()
    graph=helper+'\n'+read().decode()
    for old,new in [
        ('  const playing=new Set();',"""  const playing=new Set();
  const resume=musicResume(globalThis.scheduler);
  service.park=resume.park;"""),
        ('if (track===file) schedule(true);','if (track===file) { resume.ready(); schedule(true); }')]:
        require(graph.count(old)==1,'missing music graph hook '+old)
        graph=graph.replace(old,new)
    routes[path]=(mime,lambda:graph.encode())
    path='/tests/host/exterior_soak.mjs'
    mime,read=routes[path]
    soak=read().decode()
    marker="if (reading) await scheduler.postTask(()=>{},{priority:'background'});"
    require(soak.count(marker)==1,'missing music yield hook')
    soak=soak.replace(marker,'if (reading) await rt.serviceMusic.park();')
    routes[path]=(mime,lambda:soak.encode())


def attach_locks(window,before,after):
    """Keep 30 s counters separate from the inner trace's frame-aligned hits."""
    batch={k:after[k]-before[k] for k in
           ('pollCalls','pollTurns','lockHits','inlineHits','pairs','switches','frame')}
    hits=after['locks']
    indices=[row[0]-before['frame']-1 for row in window['rows']]
    require(min(batch.values())>=0 and batch['frame']==len(hits) and sum(hits)==batch['lockHits']
            and indices and 0<=indices[0]<=indices[-1]<len(hits)
            and indices==list(range(indices[0],indices[-1]+1)),'misaligned lock trace')
    window.update(batch=batch,lockHits=[hits[i] for i in indices])


def run(image,chrome,key,build,resume=False,inline_pair=False,*,lock_cache=False):
    require(not (lock_cache and inline_pair),'lock cache needs fixed player settings')
    player=lock_soak if lock_cache else reference_soak
    prefix='worker-v8-'+secrets.token_hex(16)+'-'
    route='install' if inline_pair or lock_cache else 'standalone'
    original=getattr(player,route)
    def install(routes,host,**options):
        original(routes,host,**options)
        worker_soak.instrument(routes,prefix,True)
        if resume:
            music_resume(routes)
    with TemporaryDirectory() as tmp:
        out=Path(tmp)/'trace'
        launcher=Path(tmp)/'launch'
        command=shlex.join(['node',str(Path(worker_soak.__file__).with_suffix('.mjs')),
                            str(chrome.resolve()),str(out),prefix])
        launcher.write_text('#!/bin/sh\nexec '+command+' "$@"\n')
        launcher.chmod(0o700)
        # Avoid recording startup compilation and loading. Signal the private
        # launcher at the first outdoor checkpoint, before the first window.
        browser=quick_soak.exterior.check_browser
        def launch(*args,on_launch,progress,**kwargs):
            def started(index,pid):
                nonlocal launcher_pid
                on_launch(index,pid)
                launcher_pid=pid
            def checkpoint(stage,frame,mq,status):
                if stage and status==3 and not frame:
                    os.kill(launcher_pid,signal.SIGUSR2)
                progress(stage,frame,mq,status)
            launcher_pid=None
            return browser(*args,on_launch=started,progress=checkpoint,**kwargs)
        with patch.object(player,route,install), \
                patch.object(quick_soak.exterior,'check_browser',launch):
            if lock_cache:
                result=lock_soak.run(image,launcher,key,build,SCAN,timing=True,async_music=True)
            else:
                result=reference_soak.run(image,launcher,key,build,SCAN,timing=not inline_pair,inline=inline_pair)
        trace=json.loads(out.read_bytes())
        require('error' not in trace,trace.get('error','trace failure'))
        samples=result['reload']['soak']
        # reference_soak already checked both orders, per-frame counters and
        # attempts. The common clock validator expects one fixed order.
        checked=result
        if inline_pair:
            stripped=[{k:v for k,v in s.items() if k!='paired'} for s in samples]
            checked=dict(reload=dict(result['reload'],soak=stripped))
        summary=worker_soak.summarize(checked,trace['marks'],True)
        correlate(summary,trace)
        summary.update(musicResume=resume,music=result['reload']['music'],
                       soak=result['summary'],sidecarSha256=result['sidecarSha256'],
                       pairs=result['reload']['soak'][-1]['pairs'])
        if lock_cache:
            summary.update({k:result[k] for k in ('lockModes','mergeModes','asyncMusicStart','inlineModes','ini')})
            # Cumulative counters include menu work. Retain only window deltas.
            for window,before,after in zip(summary['windows'],samples[:-1],samples[1:],strict=True):
                attach_locks(window,before,after)
        if inline_pair:
            for window,before,after in zip(summary['windows'],samples[:-1],samples[1:],strict=True):
                window.update(firstFrame=before['frame']+1,pattern=after['paired']['pattern'])
                window['inlineHits']=[after['inlined'][row[0]-window['firstFrame']] for row in window['rows']]
        return summary


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--music-resume',action='store_true',
                     help='restore ordinary task priority after a music page arrives')
    cli.add_argument('--lock-cache',action='store_true',help='trace merged passes, lock cache and async music')
    cli.add_argument('--inline-pair',action='store_true',help='trace alternating Wasm and JS D3DX calls')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.music_resume,args.inline_pair,
             lock_cache=args.lock_cache)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['eventCounts'],data['soak'])
