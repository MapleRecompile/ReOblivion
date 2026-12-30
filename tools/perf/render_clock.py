"""Align game Worker CPU, first programmable draw, Present and GPU pass samples."""
import argparse
import json
from math import ceil
import os
from pathlib import Path
from statistics import mean, median
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import (gpu_passes, music_wake, outdoor_engine, path_resume, pump_clock,
                        sound_capacity, sound_stages, sound_timing, turn_delays)

DRAW = 2*pump_clock.PARK
FIELDS = ['beforeWall','beforeCpu','drawWindowWall','drawWindowCpu','presentWall','presentCpu']


def instrument(routes, prefix):
    # Work on the final, private routes. The first draw may be preceded by
    # clears or state changes; its interval is not a pure rendering cost.
    gpu_passes.instrument(routes)
    pump_clock.mark_frames(routes,prefix,music=True)
    name = path_resume.SOAK
    mime,read = routes[name]
    code = read().decode()
    for old,new in (
        ('  target.drawProgrammable=function(packet) {',
         '  let firstDrawFrame=-1;\n  target.drawProgrammable=function(packet) {'),
        ('    const status=drawProgrammable.call(target,packet);',
         f'''    if (firstDrawFrame!==frame) {{
      tag({DRAW}+2*frame);
      firstDrawFrame=frame;
    }}
    const status=drawProgrammable.call(target,packet);'''),
        ('    const status=present();',f'''    tag({DRAW+1}+2*frame);
    const status=present();''')):
        require(code.count(old)==1, 'missing render clock site '+old)
        code = code.replace(old,new)
    routes[name] = mime,lambda:code.encode()


def split(samples, marks):
    """Retain elapsed microseconds only. Every interval must partition exactly."""
    n = samples[-1]['frame']
    basic = [m for m in marks if m[0]<DRAW]
    clock = pump_clock.compact(samples,basic)
    points = {m[0]:m[1:] for m in marks}
    actual = points.keys()-{m[0] for m in basic}
    expected = set(range(DRAW,DRAW+2*n))
    require(len(points)==len(marks) and actual==expected,
            f'missing or repeated draw marks ({len(marks)-len(points)} duplicates, '
            f'missing {sorted(expected-actual)[:10]}, extra {sorted(actual-expected)[:10]})')
    stages = []
    for i in range(n):
        timeline = [points[j] for j in (i,DRAW+2*i,DRAW+2*i+1,i+1)]
        row = []
        for start,end in zip(timeline,timeline[1:]):
            require(len(end)==4 and end[:2]==start[:2] and
                    all(type(x) is int for x in end), 'changed draw Worker')
            row.extend((end[2]-start[2],end[3]-start[3]))
        stages.append(row)
    verify_rows(clock,stages)
    return clock,stages


def verify_rows(clock,rows):
    require(len(rows)==len(clock['frames'])>0,'wrong draw row count')
    for (wall,cpu),row in zip(clock['frames'],rows):
        require(len(row)==len(FIELDS) and all(type(x) is int and x>=0 for x in row)
                and sum(row[::2])==wall and sum(row[1::2])==cpu
                and all(c<=w+1000 for w,c in zip(row[::2],row[1::2])),
                'unbalanced draw clock')


def capture(image,chrome,key,build,packs):
    freeze = outdoor_engine.freeze
    def run(launcher,prefix):
        def install(routes,pinned=None):
            instrument(routes,prefix)
            return freeze(routes,pinned)
        with patch.object(outdoor_engine,'freeze',install):
            return sound_timing.run(image,launcher,key,build,packs,'object-list',pressure=True,shared=True)

    data,trace = pump_clock.trace_run(chrome,run)
    samples = data['reload']['soak']
    clock,rows = split(samples,trace['marks'])
    data['pumpClock'] = clock
    data['engineSpans'] = pump_clock.engine_spans(trace,clock)
    data['musicWake'] = music_wake.summarize(samples)
    data['renderClock'] = dict(fields=FIELDS,rows=rows)
    return data


def distribution(values):
    values = sorted(values)
    return dict(mean=mean(values),median=median(values),p95=values[ceil(.95*len(values))-1],
                p99=values[ceil(.99*len(values))-1],maximum=values[-1])


def cpu_targets(rows, ordinary):
    """How much CPU work must disappear if only the selected phase changes?"""
    targets = {}
    for name,indices in (('before',(1,)),('drawWindow',(3,)),('present',(5,)),
                         ('beforeAndDraw',(1,3))):
        needed = []
        for n in ordinary:
            row = rows[n-1]
            excess = max(0,60*sum(row[1::2])-1_000_000)
            work = 60*sum(row[i] for i in indices)
            if excess<=work:
                needed.append(100*excess/work if excess else 0)
        needed.sort()
        def percentile(q):
            rank = (q*len(ordinary)+99)//100
            return needed[rank-1] if rank<=len(needed) else None
        targets[name] = dict(unreachable=len(ordinary)-len(needed),
                             p95Percent=percentile(95),p99Percent=percentile(99))
    return targets


def phase_budget(rows, ordinary, passes):
    """Count first crossings of the serial CPU budget, independent of GPU time."""
    coverage = {row[0]:row[7] for row in passes['rows']}
    counts = dict(before=0,drawWindow=0,present=0,within=0)
    groups = dict(sampled=[],afterSampleSlot=[],other=[])
    missing = 0
    for n in ordinary:
        before,draw,present = rows[n-1][1::2]
        total = before+draw+present
        for stage,used in (('before',before),('drawWindow',before+draw),('present',total)):
            if used*60>1_000_000:
                counts[stage]+=1
                break
        else:
            counts['within']+=1
        # resolveQuerySet and the asynchronous readback are issued *after*
        # the Present mark, so their setup can charge the next frame.
        slot = (n-1)%passes['stride'] if passes['supported'] else None
        if slot==0 and n not in coverage:
            missing+=1
            continue
        group = 'sampled' if slot==0 else 'afterSampleSlot' if slot==1 else 'other'
        groups[group].append((n,total))
    result = {}
    for name,values in groups.items():
        if not values:
            continue
        item = dict(frames=len(values),cpuMs=distribution(t/1000 for _,t in values))
        if name=='sampled':
            item['coveredMs'] = distribution(coverage[n]/1e6 for n,_ in values)
            item['gpuOver'] = sum(coverage[n]*60>1_000_000_000 for n,_ in values)
            item['cpuOver'] = sum(t*60>1_000_000 for _,t in values)
        result[name] = item
    return dict(firstCpuOver=counts,groups=result,missing=missing)


def summarize(data):
    samples = data['reload']['soak']
    check = pump_clock.wall_evidence(data,'object-list')
    cpu = pump_clock.summarize(samples,data['pumpClock'],False,data['engineSpans'])
    sound_stages.analyze(data)
    require(sound_capacity.resolution(samples)==1024, 'unexpected packed audio quantum')
    render = data['renderClock']
    require(render['fields']==FIELDS,'wrong rendering fields')
    rows = render['rows']
    verify_rows(data['pumpClock'],rows)
    passes = samples[-1]['passes']
    gpu = gpu_passes.metrics(passes,len(rows))
    intervals = list(turn_delays.frames(samples))
    for frame,us,*_ in passes['rows']:
        require(abs(intervals[frame-1]['us']-us)<=1, 'GPU clock not aligned')
    ordinary = []
    for prev,sample in zip(samples,samples[1:]):
        music = {r[0] for r in sample['musicWakes']}
        for row in intervals[prev['frame']+1:sample['frame']]:
            if not row['wait'] and not sum(row['pages']) and row['frame'] not in music:
                ordinary.append(row['frame'])
    require(ordinary and len(ordinary)==cpu['ordinary']['frames'], 'different ordinary selection')
    def stats(frames):
        return {key:distribution(rows[n-1][i]/1000 for n in frames) for i,key in enumerate(FIELDS)}
    peak = pump_clock.busiest(data)
    peak['renderUs'] = rows[peak['frame']-1]
    return dict(timing=check['timing'],ordinary=cpu['ordinary'],maxClockDifferenceUs=cpu['maxClockDifferenceUs'],
                stagesMs=stats(ordinary),budget=phase_budget(rows,ordinary,passes),
                cpuTargets=cpu_targets(rows,ordinary),
                gpu=gpu,busy=passes['busy'],invalid=passes['invalid'],peak=peak)


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome','build','packs','output'):
        cli.add_argument('--'+name,type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data = capture(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.packs)
    with args.output.open('x') as out:
        json.dump(data,out,separators=(',',':'),allow_nan=False)
    print(json.dumps(summarize(data),indent=2))
