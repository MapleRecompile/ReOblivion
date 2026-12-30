"""Alternate verified music page delivery in the same isolated 1080p turn."""
import argparse
import json
import os
from pathlib import Path
from statistics import mean, median
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import (music_wake, outdoor_engine, path_resume, pump_clock,
                        sound_capacity, sound_stages, sound_timing, turn_delays)

ORDER = 'ABBABAAB'*5
SPAN = 3000
WORKER = '/web/worker-assets.mjs'


def instrument(routes,prefix):
    pump_clock.mark_frames(routes,prefix,music=True)
    def edit(path,pairs):
        mime,read = routes[path]
        code = read().decode()
        for old,new in pairs:
            require(code.count(old)==1,'missing music crossover hook '+old)
            code = code.replace(old,new)
        routes[path] = mime,lambda:code.encode()

    # Never cancel or redirect a page that has already left the game Worker.
    # Both arms have the same instrumentation and cross-origin isolation.
    edit(WORKER,[
        ('  let issued=0,early=0;', '''  let issued=0,early=0;
  let sharing=false,asked=0,activeMusic=0;'''),
        (r'if (mailboxes && mailboxes.size<2 && /^data[\\/]music[\\/].+\.mp3$/i.test(path)) {',
         r'''if (/^data[\\/]music[\\/].+\.mp3$/i.test(path)) {
          job.musicPage=true;
          asked++;
          activeMusic++;
        }
        if (job.musicPage && sharing && mailboxes && mailboxes.size<2) {'''),
        ('    pending.delete(data.id);','''    if (job.musicPage) activeMusic--;
    pending.delete(data.id);'''),
        ('  if (mailboxes) {','''  source.testMusicIdle=()=>!activeMusic;
  source.testMusicArm=next=>{
    if (!mailboxes) throw Error('shared delivery unavailable');
    const previous=sharing;
    sharing=next;
    return [previous,asked,issued,early,activeMusic,mailboxes.size];
  };
  if (mailboxes) {''')])
    edit(path_resume.SOAK,[
        ('  const start=tag(0),times=[start];',f'''  const pattern='{ORDER}',period={SPAN},arms=[];
  const start=tag(0),times=[start];
  function select(next,elapsed) {{
    arms.push([frame,Math.round(elapsed*1000),...source.testMusicArm(next==='B')]);
  }}
  select(pattern[0],0);'''),
        ('    frame++;','''    frame++;
    if (arms.length<pattern.length && at-start>=period*arms.length && source.testMusicIdle())
      select(pattern[arms.length],at-start);'''),
        ('    return samples;','''    select('A',at-start);
    samples.at(-1).musicPair=arms;
    return samples;''')])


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
    data['pumpClock'] = pump_clock.compact(samples,trace['marks'])
    data['engineSpans'] = pump_clock.engine_spans(trace,data['pumpClock'])
    data['musicWake'] = music_wake.summarize(samples)
    return data


def slots(boundaries,frames,order=ORDER):
    """Validate slot selection and charge in-flight work to the initiating arm."""
    require(len(boundaries)==len(order)+1 and boundaries[0][:3]==[0,0,False]
            and boundaries[-1][0]==len(frames),'wrong crossover extent')
    elapsed = [0]
    for row in frames:
        elapsed.append(elapsed[-1]+row['us'])
    for i,b in enumerate(boundaries):
        require(len(b)==8 and type(b[2]) is bool and
                all(type(v) is int and v>=0 for v in b[:2]+b[3:]),'invalid crossover fields')
        n,us,shared,asked,issued,early,active,mail = b
        require(n<len(elapsed) and elapsed[n]-n-1<=us<=elapsed[n]+1 and
                early<=issued<=asked and mail<=min(active,2) and active<=asked and
                (not i or i==len(order) or not active),'inconsistent crossover clock or pending page')
        if not i:
            require(issued==early==0,'unexpected shared preroll')
            continue
        prev = boundaries[i-1]
        arm = order[i-1]
        require(shared==(arm=='B') and prev[0]<n and
                i*SPAN*1000<=us<(i+1)*SPAN*1000,'wrong crossover schedule')
        requests = asked-prev[3]
        sent = issued-prev[4]
        delivered = early-prev[5]
        require(0<=delivered<=sent<=requests and (shared or not sent),'misattributed music request')
        yield dict(arm=arm,start=prev[0],end=n,us=us-prev[1],requests=requests,
                   shared=sent,early=delivered)


def metrics(group):
    frames = [f for slot in group for f in slot['frames']]
    regular = [f for f in frames if f['ordinary']]
    require(regular,'empty ordinary samples')
    elapsed = sum(s['us'] for s in group)
    return dict(frames=len(frames),fps=len(frames)*1e6/elapsed,meanMs=elapsed/len(frames)/1000,
                meanCpuMs=mean(f['cpu'] for f in frames)/1000,
                waitMs=sum(f['wait'] for f in frames)/1000,
                yieldMs=sum(f['park'] for f in frames)/1000,
                musicMs=sum(f['music'] for f in frames)/1000,
                longestMusicMs=max(f['music'] for f in frames)/1000,
                longFrames=sum(f['us']>100000 for f in frames),
                requests=sum(s['requests'] for s in group),shared=sum(s['shared'] for s in group),
                early=sum(s['early'] for s in group),ordinary=len(regular),
                ordinaryMs=mean(f['us'] for f in regular)/1000,
                ordinaryCpuMs=mean(f['cpu'] for f in regular)/1000,
                ordinaryMedianCpuMs=median(f['cpu'] for f in regular)/1000,
                draws=mean(f['draws'] for f in regular))


def paired(groups):
    require(len(groups)==len(ORDER) and ''.join(s['arm'] for s in groups)==ORDER,
            'wrong pair sequence')
    pairs = []
    for a,b in zip(groups[::2],groups[1::2],strict=True):
        x,y = sorted((a,b),key=lambda item:item['arm'])
        left,right = metrics([x]),metrics([y])
        pairs.append(dict(order=a['arm']+b['arm'],bothRead=bool(x['requests'] and y['shared']),
                          **{k:right[k]-left[k] for k in
                             ('meanMs','meanCpuMs','ordinaryMs','ordinaryCpuMs','ordinaryMedianCpuMs','musicMs')}))
    def stats(rows):
        if not rows:
            return None
        return dict(count=len(rows),**{k:dict(median=median(r[k] for r in rows),
                    mean=mean(r[k] for r in rows),lower=sum(r[k]<0 for r in rows))
                    for k in pairs[0] if k not in ('order','bothRead')})
    def arms(sample):
        return {arm:metrics([s for s in sample if s['arm']==arm]) for arm in 'AB'}
    # Repeat the comparison inside each 24-second cycle. Do not treat
    # adjacent frames as independent observations of the two policies.
    cycles = []
    for i in range(0,len(groups),8):
        a,b = arms(groups[i:i+8]).values()
        cycles.append({k:[a[k],b[k]] for k in ('fps','ordinaryCpuMs','draws','requests','musicMs')})
    return dict(arms=arms(groups),cycles=cycles,
                allPairs=stats(pairs),bothRead=stats([r for r in pairs if r['bothRead']]),
                byOrder={order:stats([r for r in pairs if r['order']==order]) for order in ('AB','BA')})


def summarize(data):
    samples = data['reload']['soak']
    trial = pump_clock.wall_evidence(data,'object-list')
    clocks = pump_clock.summarize(samples,data['pumpClock'],False,data['engineSpans'])
    sound = sound_stages.analyze(data)
    require(sound_capacity.resolution(samples)==1024,'unexpected packed pacing')
    frames = turn_delays.frames(samples)
    for f,(_,cpu) in zip(frames,data['pumpClock']['frames'],strict=True):
        f.update(cpu=cpu,music=0)
    checkpoints = {w['frame']+1 for w in samples[:-1]}
    music = set()
    for sample in samples[1:]:
        for n,us,_ in sample['parks']:
            music.add(n)
            frames[n-1]['music']+=us
    for f in frames:
        f['ordinary'] = not (f['wait'] or sum(f['pages']) or f['frame'] in checkpoints or f['frame'] in music)
    require(sum(f['ordinary'] for f in frames)==clocks['ordinary']['frames'],'ordinary frames differ')
    groups = list(slots(samples[-1]['musicPair'],frames))
    for s in groups:
        s['frames'] = frames[s['start']:s['end']]
    result = paired(groups)
    box = data['reload']['musicMailbox']
    shared = result['arms']['B']
    require(result['arms']['A']['requests'] and shared['shared']==box['issued'] and
            shared['early']==box['early'] and not box['pending'],'unmatched music totals')
    return dict(timing=trial['timing'],audioBytes=sound['bytes'],peak=pump_clock.busiest(data),**result)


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
