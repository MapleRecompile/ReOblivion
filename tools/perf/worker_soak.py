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


def instrument(routes,prefix):
    name='/tests/host/exterior_soak.mjs'
    mime,read=routes[name]
    code=read().decode()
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
        ('yieldMs:parked});','yieldMs:parked,clockRows}); clockRows=[];')]:
        require(code.count(old)==1,'missing Worker timing marker '+old)
        code=code.replace(old,new)
    routes[name]=(mime,lambda:code.encode())
    return routes


def totals(rows):
    return dict(frames=len(rows),**{k:sum(r[k] for r in rows) for k in
                ('elapsed','trace','cpu','wait','park','draws','pages')})


def summarize(result,marks):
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
        base=samples[i-1]['elapsedMs']
        for n,(frame,stop,draws,wait,park,us,offset) in enumerate(raw):
            require(frame in trace and frame==raw[0][0]+n and draws>0 and us>0 and
                    abs(stop-(base+offset)*1000)<=1,'missing or misaligned Present')
            ts,tts=trace.pop(frame)
            require(not last or ts>last[0] and tts>=last[1],'regressing trace clock')
            last=ts,tts
            if n:
                wall,cpu=ts-prev_ts,tts-prev_tts
                waited,parked=wait-prev_wait,park-prev_park
                require(abs(stop-prev_stop-us)<=1 and abs(wall-us)<=1000 and cpu<=wall+1000 and
                        min(waited,parked)>=0 and waited+parked<=us+2,'inconsistent Worker interval')
                page=demand.get(frame)
                if page:
                    require(abs(page[0]-us)<=1 and abs(page[1]-waited)<=1 and abs(page[2]-parked)<=1,
                            'different demand and Worker clocks')
                    us,waited,parked=page[:3]
                else:
                    require(us<=LIMIT and not waited,'missing frame demand')
                rows.append(dict(frame=frame,elapsed=us,trace=wall,cpu=cpu,wait=waited,park=parked,
                                 draws=draws,pages=sum(page[3:]) if page else 0,slow=us-waited-parked>LIMIT))
            prev_ts,prev_tts,prev_stop,prev_wait,prev_park=ts,tts,stop,wait,park
        slow,controls,pairs=match(rows)
        retained=[r for r in rows if r['slow']]
        output.append(dict(all=totals(rows),slow=totals(retained),pairs=pairs,matchedSlow=totals(slow),
                           control=totals(controls),unmatched=len(retained)-len(slow),
                           maxClockDifferenceUs=max(abs(r['trace']-r['elapsed']) for r in rows),
                           rows=[[r[k] for k in fields] for r in rows]))
    require(not trace,'unexpected extra Worker marks')
    return dict(wasm=data['wasmSha256'],resolution=data.get('resolution','640x480'),browser=data['browser'],
                musicUnderruns=data['music']['underruns'],timeUnit='us',fields=fields,windows=output)


def run(image,chrome,key,build,resolution):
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
        with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw),prefix)):
            result=exterior.check(image,launcher,key,soak=60,dispatch=build,poll_soak=True,
                                  frame_io=True,resolution=resolution)
        require(out.is_file(),'missing Worker trace')
        trace=json.loads(out.read_bytes())
        require('error' not in trace,trace.get('error','invalid trace'))
        return summarize(result,trace['marks'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--resolution',choices=SIZES,default='1920x1080')
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.resolution)
    with args.output.open('x') as out:
        out.write(json.dumps(result)+'\n')
    for row in result['windows']:
        print(row['matchedSlow'],row['control'],row['unmatched'])
