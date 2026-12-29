"""Audit a lock_spikes report and compare slow runs with adjacent draws."""
import argparse
import json
from pathlib import Path
from statistics import median,mean

from tools.analyze.pe import require
from tools.perf.lock_spikes import FIELDS,LIMIT
from tools.perf.opt_soak import WARMUP
from tools.perf.slow_cpu import match
from tools.perf.worker_budget import ENGINE,describe


def costs(rows):
    if not rows:
        return None
    out=describe(rows)
    for key in ('pollCalls','pollTurns','locks','idle'):
        out[key]=mean(row[key] for row in rows)
    return out


def analyze(report):
    fields=list(FIELDS)+(ENGINE if report['traceV8'] else [])
    require(report['fields']==fields and report['timeUnit']=='us' and
            report['firstMeasuredFrame']==WARMUP+1 and report['warmupPerWindow']==WARMUP and
            len(report['windows'])==4,'unexpected Worker format')
    windows=[]
    all_rows=[]
    ordinary=[]
    slow=[]
    control=[]
    spikes=[]
    last=0
    for index,w in enumerate(report['windows'],1):
        first,end=w['startFrame'],w['endFrame']
        rows=[dict(zip(fields,row,strict=True)) for row in w['rows']]
        require(first==last+1 and end>=first+WARMUP+1 and
                [r['frame'] for r in rows]==list(range(max(first,WARMUP+1),end+1)),
                'missing Worker intervals')
        last=end
        active=[]
        for r in rows:
            require(all(type(v) is int and (v>=0 or k=='traceMinusCpu') for k,v in r.items())
                    and abs(r['elapsed']-r['trace'])<=1000 and r['elapsed']>0 and r['trace']>0
                    and r['traceMinusCpu']==r['trace']-r['cpu']>=-1000
                    and r['wait']+r['park']<=r['elapsed']+2 and r['draws']>0
                    and 0<r['pollCalls']<=r['pollTurns']<=2048*r['pollCalls']
                    and 0<r['locks']<=r['pollTurns']-r['idle'],'bad Worker accounting')
            f=r['frame']
            phase=('checkpoint' if f==first else 'warmup' if f<first+WARMUP
                   else 'capture' if f==end else 'ordinary')
            if r['elapsed']>LIMIT:
                spikes.append(dict(window=index,phase=phase,**r))
            r['window']=index
            r['slow']=r['elapsed']-r['wait']-r['park']>LIMIT
            if phase=='ordinary':
                active.append(r)
        baseline={k:median(r[k] for r in active) for k in fields if k!='frame'}
        require(w['ordinaryMedian']==baseline,'inconsistent window median')
        lag,adjacent,pairs=match(active)
        windows.append(dict(ordinary=costs(active),pairs=pairs))
        all_rows.extend(rows)
        ordinary.extend(active)
        slow.extend(lag)
        control.extend(adjacent)
    require(report['over50ms']==sorted(spikes,key=lambda r:-r['elapsed']),'inconsistent spike list')
    return dict(windows=windows,all=costs(all_rows),ordinary=costs(ordinary),
                noPagesOrWait=costs([r for r in ordinary if not r['pages'] and not r['wait']]),
                over50AfterPauses=sum(r['slow'] for r in ordinary),
                matched=costs(slow),adjacent=costs(control))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('report',type=Path)
    print(json.dumps(analyze(json.loads(parser.parse_args().report.read_bytes())),indent=2))
