"""Measure per-Present outdoor Worker thread time via Chrome user-timing marks."""
import argparse
import json
import os
from pathlib import Path
import secrets
import shlex
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require
from tools.perf.hd_exterior import SIZES
from tools.perf.long_frames import LIMIT, windows
from tools.perf.slow_cpu import match


def yield_routes(routes,prefix):
    # Both modules share the same media graph in the game Worker. Bind a
    # callback only between the first and last Present marks in each window.
    def patch_route(name,header,replacements):
        mime,read=routes[name]
        code=read().decode()
        for old,new in replacements:
            require(code.count(old)==1,'missing yield marker '+old)
            code=code.replace(old,new)
        routes[name]=(mime,lambda:(header+code).encode())

    patch_route('/web/host/media_graph.mjs','export const workerTiming={};\n',[
        ('if (track!==file) return;',"""if (track!==file) return;
        workerTiming.step?.('refill');"""),
        ('leadMs:Math.round(1000*lead)});',"""leadMs:Math.round(1000*lead)});
        workerTiming.step?.('sent');""")])
    patch_route('/tests/host/exterior_soak.mjs',"import {workerTiming} from '/web/host/media_graph.mjs';\n",[
        ('let clockRows=[];',"""let clockRows=[],stepId=1000000;
  function step(kind) {
    const id=++stepId,label="""+json.dumps(prefix)+"""+id;
    performance.mark(label);
    performance.clearMarks(label);
    clockRows.at(-1)[7].push([kind,id]);
  }"""),
        ('at-times[0]]);',"""at-times[0],[]]);
      if (clockRows.length===1) workerTiming.step=step;
      if (at-times[0]>=25000) workerTiming.step=undefined;"""),
        ('if (reading) await scheduler.postTask',"""workerTiming.step?.(reading?'background':'yield');
        if (reading) await scheduler.postTask"""),
        ('lastYield=performance.now();',"""workerTiming.step?.('resume');
        lastYield=performance.now();"""),
        ('pages?.close();',"""workerTiming.step=undefined;
    pages?.close();""")])


def instrument(routes,prefix,yield_detail=False):
    name='/tests/host/exterior_soak.mjs'
    mime,read=routes[name]
    code=read().decode()
    require('clockRows' not in code,'Worker clock already installed')
    for old,new in [
        ('let measure,swapped=false','let clockRows=[];\n  let measure,swapped=false'),
        ('    frame++;','''    frame++;
    if (at-times[0]>=10000 && (!clockRows.length || clockRows.at(-1)[6]<25000)) {
      const label='''+json.dumps(prefix)+'''+frame;
      performance.mark(label);
      performance.clearMarks(label);
      clockRows.push([frame,Math.round((at-start)*1000),programs,
        Math.round(waitMs*1000),Math.round(parked*1000),Math.round((at-previous)*1000),at-times[0]]);
    }'''),
        ('yieldMs:parked','yieldMs:parked,clockRows:clockRows.splice(0)')]:
        require(code.count(old)==1,'missing Worker timing marker '+old)
        code=code.replace(old,new)
    routes[name]=(mime,lambda:code.encode())
    if yield_detail:
        yield_routes(routes,prefix)
    return routes


def totals(rows):
    return dict(frames=len(rows),**{k:sum(r[k] for r in rows) for k in
                ('elapsed','trace','cpu','wait','park','draws','pages')})


def intervals(frame,steps,trace,begin,end):
    """Return inclusive scheduler spans and possibly nested music callbacks."""
    stack=[]
    spans=[]
    previous=begin
    for kind,key in steps:
        require(type(key) is int and key>1000000 and key in trace,'missing yield trace mark')
        ts,cpu=trace.pop(key)
        require(previous[0]<=ts<=end[0] and previous[1]<=cpu<=end[1] and
                cpu-previous[1]<=ts-previous[0]+1000,'misaligned yield clock')
        previous=ts,cpu
        if kind in ('yield','background','user-visible','refill'):
            require(not stack or (kind=='refill' and stack[-1][0]!='refill'),'overlapping yield spans')
            stack.append((kind,ts,cpu))
        else:
            require(stack and kind==('sent' if stack[-1][0]=='refill' else 'resume'),
                    'unexpected yield endpoint')
            name,start,before=stack.pop()
            require(cpu-before<=ts-start+1000,'inconsistent yield time')
            spans.append([frame,name,start-begin[0],ts-start,cpu-before,stack[-1][0] if stack else None])
    require(not stack and any(s[1]!='refill' for s in spans),'incomplete scheduler marks')
    require(end[1]-previous[1]<=end[0]-previous[0]+1000,'misaligned yield clock')
    return sorted(spans,key=lambda s:s[2])


def summarize(result,marks,yield_detail=False):
    data=result['reload']
    samples=data['soak']
    require(len(samples)==3 and marks,'expected two windows and thread timestamps')
    trace={}
    worker=None
    for frame,pid,tid,ts,tts in marks:
        require(all(type(v) is int and v>0 for v in (frame,pid,tid,ts,tts)) and
                frame not in trace,'invalid or duplicate Worker mark')
        worker=worker or (pid,tid)
        require(worker==(pid,tid),'Worker identity changed')
        trace[frame]=(ts,tts)
    output=[]
    last=None
    fields=['frame','elapsed','trace','cpu','wait','park','draws','pages']
    for i,begin,end,demand,*_ in windows(samples):
        raw=samples[i]['clockRows']
        require(len(raw)>1 and begin+32<=raw[0][0]<raw[-1][0]<end and
                raw[0][6]-raw[0][5]/1000<=10000<=raw[0][6] and
                raw[-2][6]<25000<=raw[-1][6],'incomplete 10–25 second window')
        rows=[]
        spans=[]
        pages=[]
        base=samples[i-1]['elapsedMs']
        for n,(frame,stop,draws,wait,park,us,offset,*detail) in enumerate(raw):
            require(len(detail)==int(yield_detail) and (not detail or
                    isinstance(detail[0],list) and (n<len(raw)-1 or not detail[0])),
                    'unexpected yield metadata')
            require(frame in trace and frame==raw[0][0]+n and draws>0 and us>0 and
                    abs(stop-(base+offset)*1000)<=1,'missing or misaligned Present')
            ts,tts=trace.pop(frame)
            require(not last or ts>last[0] and tts>=last[1],'regressing trace clock')
            last=ts,tts
            if n:
                wall,cpu=ts-prev_ts,tts-prev_tts
                waited,parked=wait-prev_wait,park-prev_park
                require(abs(stop-prev_stop-us)<=1 and abs(wall-us)<=1000 and cpu<=wall+1000 and
                        min(waited,parked)>=0 and waited+parked<=us+2,
                        f'inconsistent Worker interval {frame} (us) '
                        f'elapsed={us}, delta={stop-prev_stop}, trace={wall}, cpu={cpu}, '
                        f'wait={waited}, park={parked}')
                page=demand.get(frame)
                if page:
                    require(abs(page[0]-us)<=1 and abs(page[1]-waited)<=1 and abs(page[2]-parked)<=1,
                            'different demand and Worker clocks')
                    us,waited,parked=page[:3]
                else:
                    require(us<=LIMIT and not waited,'missing frame demand')
                if yield_detail:
                    parts=intervals(frame,raw[n-1][7],trace,(prev_ts,prev_tts),(ts,tts))
                    # The marks sit inside the existing park timer. Exclude nested refills.
                    scheduler=[s[3] for s in parts if s[1]!='refill']
                    require(sum(scheduler)<=parked+1000*len(scheduler),'scheduler exceeds measured park')
                    spans.extend(parts)
                    if page and any(page[3:]):
                        pages.append([frame,*page[3:]])
                rows.append(dict(frame=frame,elapsed=us,trace=wall,cpu=cpu,wait=waited,park=parked,
                                 draws=draws,pages=sum(page[3:]) if page else 0,slow=us-waited-parked>LIMIT))
            prev_ts,prev_tts,prev_stop,prev_wait,prev_park=ts,tts,stop,wait,park
        slow,controls,pairs=match(rows)
        retained=[r for r in rows if r['slow']]
        output.append(dict(all=totals(rows),slow=totals(retained),pairs=pairs,matchedSlow=totals(slow),
                           control=totals(controls),unmatched=len(retained)-len(slow),
                           maxClockDifferenceUs=max(abs(r['trace']-r['elapsed']) for r in rows),
                           rows=[[r[k] for k in fields] for r in rows]))
        if yield_detail:
            output[-1]['yieldDetail']=dict(pageFields=['frame','sound','voice','music','other'],
                pages=pages,spanFields=['frame','kind','offset','wall','cpu','inside'],spans=spans)
    require(not trace,'unexpected extra Worker marks')
    return dict(wasm=data['wasmSha256'],resolution=data.get('resolution','640x480'),browser=data['browser'],
                musicUnderruns=data['music']['underruns'],timeUnit='us',fields=fields,windows=output)


def run(image,chrome,key,build,resolution,yield_detail=False,batch=False):
    serve=exterior.server_routes
    prefix='worker-'+secrets.token_hex(16)+'-'
    with TemporaryDirectory() as temp:
        launcher=Path(temp)/'chrome'
        marker=shlex.quote(str(Path(temp)/'started'))
        out=Path(temp)/'trace'
        binary=str(chrome.resolve())
        command=shlex.join(['node',str(Path(__file__).resolve().with_suffix('.mjs')),binary,str(out),prefix])
        # Launch the first, uninstrumented browser directly. Only the second
        # launch runs the outdoor soak after Continue.
        launcher.write_text(f'#!/bin/sh\nif [ ! -e {marker} ]; then\n  : > {marker}\n'
                            f'  exec {shlex.quote(binary)} "$@"\nfi\nexec {command} "$@"\n')
        launcher.chmod(0o700)
        with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw),prefix,yield_detail)):
            result=exterior.check(image,launcher,key,soak=60,dispatch=build,poll_soak=True,
                                  frame_io=True,resolution=resolution,batch_soak=batch)
        require(out.is_file(),'missing Worker trace')
        trace=json.loads(out.read_bytes())
        require('error' not in trace,trace.get('error','invalid trace'))
        report=summarize(result,trace['marks'],yield_detail)
        samples=result['reload']['soak']
        report['soak']=exterior.soak_summary(samples)
        report['firstMusicUnderruns']=result['exit']['music']['underruns']
        if batch:
            report['batch']={k:samples[-1][k] for k in ('pollCalls','pollTurns')}
        return report


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--resolution',choices=SIZES,default='1920x1080')
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--yield-detail',action='store_true',help='trace scheduler and soundtrack callbacks')
    cli.add_argument('--batch',action='store_true',help='use play-poll.mjs for the full timed run')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.resolution,
               args.yield_detail,args.batch)
    with args.output.open('x') as out:
        out.write(json.dumps(result)+'\n')
    for row in result['windows']:
        print(row['matchedSlow'],row['control'],row['unmatched'])
