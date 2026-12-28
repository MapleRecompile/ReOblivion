"""Try bounded user-visible music tasks on disposable outdoor Worker routes.

Pass the same arguments as worker_soak (yield detail is always on). Run with
--baseline and then without, using distinct output files. Compare soundtrack
reserve and underruns across both launches before comparing task tails. A
nested refill is already included in its outer task, never add those totals.
"""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import worker_soak
from tools.perf.hd_exterior import SIZES


def candidate(routes):
    def edit(path,changes,header=''):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected music task route '+path+' at '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:(header+code).encode())

    # The callbacks are synchronous. No extra timers, promises, fetches or
    # reads. Earlier service() callers can still omit the observer.
    edit('/web/host/media_graph.mjs',[
        ('function service()','function service(report)'),
        ('if (refill()) pending=true;', 'if (refill(report)) pending=true;'),
        ('function refill()', 'function refill(report)'),
        ('''if (file.loading) return true;
      if (file.samples/rate-position()>=refillSeconds) return false;''',
         '''const lead=file.samples/rate-position();
      if (!file.loading && lead>=refillSeconds) return false;
      report?.(lead);
      if (file.loading) return true;''')])
    routes['/tools/perf/music_task.mjs']=('text/javascript',Path(__file__).with_suffix('.mjs').read_bytes)
    for name,init in [('save_scene','let previousPresent=0,'),('exterior_soak','let previous=start,')]:
        changes=[
            (init,'const nextMusicTask=musicTask(rt.serviceMusic);\n  '+init),
            ('const reading=rt.serviceMusic?.();','const priority=nextMusicTask();'),
            ("if (reading) await scheduler.postTask(()=>{},{priority:'background'});",
             "if (priority!=='yield') await scheduler.postTask(()=>{},{priority});")]
        if name=='exterior_soak':
            changes.append(("workerTiming.step?.(reading?'background':'yield');","workerTiming.step?.(priority);"))
        edit('/tests/host/'+name+'.mjs',changes,"import {musicTask} from '/tools/perf/music_task.mjs';\n")
    return routes


def timings(report):
    out={}
    for window in report['windows']:
        for _,kind,_,wall,cpu,_ in window['yieldDetail']['spans']:
            group=out.setdefault(kind,dict(count=0,wallUs=0,cpuUs=0,maxUs=0,over10ms=0,over50ms=0))
            group['count']+=1
            group['wallUs']+=wall
            group['cpuUs']+=cpu
            group['maxUs']=max(group['maxUs'],wall)
            group['over10ms']+=wall>10000
            group['over50ms']+=wall>50000
    return out


def run(image,chrome,key,build,resolution,batch=False,baseline=False):
    instrument=worker_soak.instrument
    summarize=worker_soak.summarize

    def routes(*args):
        original=instrument(*args)
        return original if baseline else candidate(original)

    def summary(data,*args):
        report=summarize(data,*args)
        report['musicTask']='background' if baseline else 'bounded-user-visible'
        report['soundtrack']={name:data[name]['music'] for name in ('exit','reload')}
        report['taskTimings']=timings(report)
        return report

    with patch.object(worker_soak,'instrument',routes),patch.object(worker_soak,'summarize',summary):
        return worker_soak.run(image,chrome,key,build,resolution,yield_detail=True,batch=batch)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--resolution',choices=SIZES,default='1920x1080')
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--batch',action='store_true')
    cli.add_argument('--baseline',action='store_true',help='retain background priority throughout')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.resolution,
               args.batch,args.baseline)
    with args.output.open('x') as out:
        out.write(json.dumps(report)+'\n')
    print(report['musicTask'],report['soundtrack'],report['taskTimings'])
