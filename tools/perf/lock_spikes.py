"""Correlate two minutes of lock-player frames with Worker CPU and V8 activity."""
import argparse
import json
import os
from pathlib import Path
import secrets
import shlex
import signal
from statistics import median
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import opt_soak, quick_soak, scan_worker, worker_soak
from tools.perf.long_frames import LIMIT

FIELDS=('frame','elapsed','trace','cpu','wait','park','draws','pages','locks',
        'pollCalls','pollTurns','idle','traceMinusCpu')


def instrument(routes,prefix):
    """Install after the four-window opt_soak hooks, before async music."""
    mime,read=routes[opt_soak.SOAK]
    code=read().decode()
    require('workRows' not in code,'duplicate Worker spike probe')
    # The trace starts asynchronously at the initial checkpoint. Allow one
    # warmup for Chrome to arm, then keep every mark through the final Present.
    # pollCalls/Turns include Present only after the poll function returns.
    for old,new in [
        ('  const locks=[];', '''  const locks=[],workRows=[];
  let priorCalls=0,priorTurns=0,priorIdle=initialIdle;'''),
        ('    frame++;',f'''    frame++;
    if (frame>={opt_soak.WARMUP}) {{
      const label={json.dumps(prefix)}+frame;
      performance.mark(label);
      performance.clearMarks(label);
    }}'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const idle=rt.idleTurns();
        workRows.push([pollCalls-priorCalls,pollTurns-priorTurns,idle-priorIdle]);
        priorCalls=pollCalls;
        priorTurns=pollTurns;
        priorIdle=idle;'''),
        ('frameRows,locks:locks.splice(0)','frameRows,workRows:workRows.splice(0),locks:locks.splice(0)')]:
        require(code.count(old)==1,'unexpected Worker spike hook '+old)
        code=code.replace(old,new)
    routes[opt_soak.SOAK]=(mime,lambda:code.encode())


def clocks(marks,last):
    times={}
    worker=None
    for frame,pid,tid,ts,tts in marks:
        require(all(type(v) is int and v>0 for v in (frame,pid,tid,ts,tts)) and frame not in times,
                'invalid or duplicate Worker timestamp')
        worker=worker or (pid,tid)
        require(worker==(pid,tid),'changed game Worker')
        times[frame]=(ts,tts)
    require(len(times)==last-opt_soak.WARMUP+1 and
            all(opt_soak.WARMUP<=f<=last for f in times),'incomplete Worker trace')
    return times


def summarize(data,trace,*,v8=True):
    # opt_soak.run has verified frameRows, demand and the lock configuration.
    game=data['reload']
    samples=game['soak']
    require(data['soakSeconds']==120 and len(samples)==5 and samples[0]['frame']==0 and
            data['lockModes']=='on' and data['mergeModes']=='on' and data['asyncMusicStart'] is True,
            'expected four standalone lock windows')
    times=clocks(trace['marks'],samples[-1]['frame'])
    windows=[]
    for prev,cur in zip(samples,samples[1:]):
        begin,end=prev['frame'],cur['frame']
        work=cur['workRows']
        require(len(cur['frameRows'])==len(cur['locks'])==len(work)==end-begin>opt_soak.WARMUP and
                all(len(r)==3 and all(type(x) is int and x>=0 for x in r) for r in work) and
                all(sum(r[i] for r in work)==cur[k]-prev[k]
                    for i,k in enumerate(('pollCalls','pollTurns','idle'))),'inconsistent workload totals')
        demand={r[0]:sum(r[4:]) for r in cur['demand']['rows']}
        rows=[]
        for i,(elapsed,draws,wait,park) in enumerate(cur['frameRows']):
            frame=begin+i+1
            calls,turns,idle=work[i]
            locks=cur['locks'][i]
            require(0<calls<=turns<=2048*calls and 0<locks<=turns-idle,'invalid frame workload')
            if frame<=opt_soak.WARMUP:
                continue
            a,x=times[frame-1]
            b,y=times[frame]
            wall,cpu=b-a,y-x
            require(wall>0 and abs(elapsed-wall)<=1000 and 0<=cpu<=wall+1000,
                    f'misaligned Worker clocks for frame {frame}: {elapsed=} {wall=} {cpu=}')
            rows.append([frame,elapsed,wall,cpu,wait,park,draws,demand.get(frame,0),locks,
                         calls,turns,idle,wall-cpu])
        windows.append(dict(startFrame=begin+1,endFrame=end,rows=rows))
    report=dict(wasm=game['wasmSha256'],browser=game['browser'],resolution=game['resolution'],
                musicUnderruns=game['music']['underruns'],sidecarSha256=data['sidecarSha256'],
                timeUnit='us',fields=list(FIELDS),windows=windows,traceV8=v8,
                firstMeasuredFrame=opt_soak.WARMUP+1,warmupPerWindow=opt_soak.WARMUP,
                **{k:data[k] for k in ('scanModes','stateModes','inlineModes','mergeModes',
                                       'lockModes','asyncMusicStart')})
    if v8:
        # Union nested engine events within each Present. These spans are
        # wall time, not CPU charges, and can overlap waits or preemption.
        scan_worker.correlate(report,trace)
    spikes=[]
    for index,w in enumerate(windows,1):
        steady=[]
        for row in w['rows']:
            frame,elapsed=row[:2]
            # The first interval includes the previous checkpoint. Copies
            # for the two scene checks are initiated after Present's stamp.
            phase=('checkpoint' if frame==w['startFrame'] else
                   'warmup' if frame<w['startFrame']+opt_soak.WARMUP else
                   'capture' if frame==w['endFrame'] else 'ordinary')
            if phase=='ordinary':
                steady.append(row)
            if elapsed>LIMIT:
                spikes.append(dict(window=index,phase=phase,**dict(zip(report['fields'],row,strict=True))))
        require(steady,'missing ordinary intervals')
        w['ordinaryMedian']={name:median(r[i] for r in steady)
                             for i,name in enumerate(report['fields']) if name!='frame'}
    report['over50ms']=sorted(spikes,key=lambda row:-row['elapsed'])
    return report


def run(image,chrome,key,build,digest,*,v8=True):
    prefix=('worker-v8-' if v8 else 'worker-')+secrets.token_hex(16)+'-'
    base_probe=opt_soak.instrument
    browser=quick_soak.exterior.check_browser

    def setup(routes):
        base_probe(routes)
        instrument(routes,prefix)

    # Reuse the private trace collector. It discards arbitrary event payloads,
    # checks for buffer loss and returns only marks and game-thread V8 spans.
    def launch(*args,on_launch,progress,**kwargs):
        pid=None

        def started(index,child):
            nonlocal pid
            on_launch(index,child)
            pid=child

        def checkpoint(stage,frame,mq,status):
            if v8 and stage and status==3 and not frame:
                os.kill(pid,signal.SIGUSR2)
            progress(stage,frame,mq,status)

        return browser(*args,on_launch=started,progress=checkpoint,**kwargs)

    with TemporaryDirectory() as tmp:
        launcher=Path(tmp)/'chrome'
        out=Path(tmp)/'trace'
        command=shlex.join(['node',str(Path(worker_soak.__file__).with_suffix('.mjs')),
                            str(chrome.resolve()),str(out),prefix])
        launcher.write_text('#!/bin/sh\nexec '+command+' "$@"\n')
        launcher.chmod(0o700)
        with patch.object(opt_soak,'instrument',setup),patch.object(quick_soak.exterior,'check_browser',launch):
            data=opt_soak.run(image,launcher,key,build,digest,seconds=120)
        require(out.is_file(),'missing Worker trace')
        trace=json.loads(out.read_bytes())
        require('error' not in trace,trace.get('error','trace failure'))
        return summarize(data,trace,v8=v8)


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--clock-only',action='store_true',help='collect Worker clocks without V8 events')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
               v8=not args.clock_only)
    with args.output.open('x') as stream:
        stream.write(json.dumps(report,separators=(',',':'))+'\n')
    print(len(report['over50ms']),'frames >50 ms, longest first (us)',report['over50ms'][:5])


if __name__=='__main__':
    main()
