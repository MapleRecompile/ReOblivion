"""Drive a private sewer Continue through the original exit menu in Chrome."""
import argparse
import base64
import json
import math
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.accept_probe import check_browser
from tools.perf.hd_exterior import SIZES, instrument as hd_display
from tools.trial_routes import compare_objects,pace_routes,check_worker,io_routes
from tools.accept_save_scene import check_reads
from tools.analyze.pe import CONFIG, ROOT, REPORT, require
from tools.image.source import open_source
from tools.pack.assets import selected, PAGE
from tools.passage_cache import dungeon_checkpoint, digest
from tools.trace_escape import escape_path
from tools.trace_exterior import transition, movement, check_water_route, check_sewer_returns, check_return_saves

PAGE_HTML=b'<!DOCTYPE html><script type=module src="/tests/host/exterior_audio.mjs"></script>'
SLOTS="""import {DatabaseSync} from 'node:sqlite';
import {deserialize} from 'node:v8';
const db=new DatabaseSync(process.argv[1],{readOnly:true});
const rows=db.prepare('SELECT data FROM slots ORDER BY revision').all().map(({data})=>deserialize(data));
for (const row of rows) for (const part of [row.latest,row.previous])
  if (part) part.bytes=Buffer.from(part.bytes).toString('base64');
db.close();
process.stdout.write(JSON.stringify(rows));"""


def server_routes(source,path,checkpoint,preview):
    lock=json.loads((CONFIG/'inputs.lock.json').read_bytes())
    files=list(selected(source,lock))
    layout=json.loads((ROOT/'generated/post/initializers/initializers.json').read_bytes())['layout']
    profile=json.dumps(dict(layout=layout,imports=json.loads((CONFIG/'imports.json').read_bytes()),
                            files=[item for _,item in files],path=path,preview=preview)).encode()
    routes={'/':('text/html',lambda:PAGE_HTML),'/profile':('application/json',lambda:profile),
            '/checkpoint':('application/json',lambda:checkpoint),
            '/vendor/d9wg.js':('text/javascript',(ROOT.parent/'v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js').read_bytes)}
    modules=[*ROOT.glob('web/host/*.mjs'),*ROOT.glob('web/vfs/*.mjs'),*ROOT.glob('web/gpu/*.mjs')]
    for folder,names in [('web','audio music play-assets telemetry'),('third_party/RecompCore/web','managed com wait'),
                         ('tests/host','save_scene scene_sequence test_plugin scene_memory exterior_worker exterior_audio exterior_soak'),
                         ('tools','graph_fixture bink_fixture hud_snapshot new_game_input race_input menu_input save_trace '
                                  'player_input gate_input escape_input exterior_walk exterior_return passage_input player_items dungeon_input '
                                  'inventory_input dialogue_input perf/metrics')]:
        modules.extend(ROOT/folder/(name+'.mjs') for name in names.split())
    for module in modules:
        require(module.resolve()==module and module.is_file(),'invalid module '+str(module))
        routes['/'+module.relative_to(ROOT).as_posix()]=('text/javascript',module.read_bytes)
    for i,(name,item) in enumerate(files):
        for offset in range(0,item['bytes'],PAGE):
            routes[f'/asset/{i}/{offset//PAGE}']=('application/octet-stream',
                lambda n=name,p=offset:source.read_at(n,p,PAGE))
    return routes


def process_tree_rss(pid,listing):
    """Sum RSS for our disposable browser and descendants, in KiB."""
    children={}
    resident={}
    for line in listing.splitlines():
        if line.strip():
            child,parent,kib=map(int,line.split())
            children.setdefault(parent,[]).append(child)
            resident[child]=kib
    require(pid in resident,'Chrome process unavailable')
    work=[pid]
    seen=set()
    while work:
        child=work.pop()
        if child not in seen:
            seen.add(child)
            work.extend(children.get(child,()))
    return dict(processes=len(seen),rssKiB=sum(resident[p] for p in seen))


def check_boundary(timing,boundary,initial=False):
    first,setup,readback,progress=(boundary[k] for k in ('firstMs','setupMs','readbackMs','progressMs'))
    rest=boundary['continuous']
    require(0<=readback and 0<=progress and readback+progress<=setup+.001 and
            0<=setup<=first and (not initial or readback==0) and
            rest['intervals']==timing['intervals']-1 and rest['ms']>0 and
            abs(rest['ms']+first-timing['ms'])<.001 and
            abs(rest['fps']*rest['ms']/1000-rest['intervals'])<.001 and
            max(first,rest['longestMs'])==timing['longestMs'] and
            rest['overMs'].keys()==timing['overMs'].keys() and
            all(rest['overMs'][limit]+int(first>float(limit))==count
                for limit,count in timing['overMs'].items()),'invalid soak checkpoint timing')


def check_soak(data,rss,seconds,pixels=640*480):
    rows=data['soak']
    require(len(rows)==seconds//30+1 and set(rss)==set(range(len(rows))) and
            rows[0]['frame']==rows[0]['elapsedMs']==0 and data['clock']['seconds']>=seconds,
            'missing outdoor soak samples')
    for i,row in enumerate(rows):
        row.update(rss[i])
        gpu=row['gpu']
        drift=math.dist(row['position'][:2],rows[0]['position'][:2])
        require(row['cell']==0x5e3d and row['stage']==100 and drift<10,
                f'invalid outdoor soak sample {i} cell={row["cell"]} stage={row["stage"]} drift={drift}')
        require(gpu['total']==gpu['buffers']+gpu['images']+gpu['depth']>0,
                f'invalid outdoor soak sample {i} GPU accounting')
        for key in ('files','objects','threads','rssKiB'):
            require(row[key]>0,f'invalid outdoor soak sample {i} {key}={row[key]}')
        require(0<=row['elapsedMs']-i*30000<10000,
                f'invalid outdoor soak sample {i} elapsedMs={row["elapsedMs"]}')
        if not i:
            continue
        last=rows[i-1]
        t=row['timing']
        require(t['intervals']==row['frame']-last['frame']>1 and
                abs(t['ms']-(row['elapsedMs']-last['elapsedMs']))<0.001 and
                abs(t['fps']*t['ms']/1000-t['intervals'])<0.001 and t['longestMs']<=10000 and
                row['received']>=last['received'] and row['switches']>=last['switches'] and
                0<=row['waitMs']+row['yieldMs']<=t['ms']+1,'incomplete outdoor timing')
        if 'boundary' in row:
            check_boundary(t,row['boundary'],i==1)
        images=row['images']
        require([r['frame'] for r in images]==[row['frame']-1,row['frame']] and
                all(r['checked']==pixels and r['visible']>0 and r['programs']>0 and
                    r['returnPC']==0x6d22f1 for r in images) and images[-1]['changed']>0,
                'invalid soak image pair')


def soak_summary(rows):
    """Aggregate validated windows by elapsed time, not by averaging FPS."""
    frames=rows[-1]['frame']-rows[0]['frame']
    elapsed=rows[-1]['elapsedMs']-rows[0]['elapsedMs']
    windows=[row['timing'] for row in rows[1:]]
    return dict(mode=rows[0].get('mode','step'),intervals=frames,ms=elapsed,
                fps=1000*frames/elapsed,meanMs=elapsed/frames,
                longestMs=max(w['longestMs'] for w in windows),
                overMs={key:sum(w['overMs'][key] for w in windows) for key in windows[0]['overMs']},
                waitMs=sum(r['waitMs'] for r in rows[1:]),yieldMs=sum(r['yieldMs'] for r in rows[1:]),
                switches=rows[-1]['switches']-rows[0]['switches'])


def without_prefix(trial):
    others=[o for o in trial['objects'] if o['source']!='prefix.cpp']
    require(len(others)+1==len(trial['objects']),'expected one paired prefix object')
    return {**trial,'objects':others}


def check_pairs(samples,expected=None):
    if expected is None and len(samples)>1:
        expected=samples[1]['paired']['pattern']
    require(expected in ('ABBABAAB','BAABABBA'),'invalid paired order')
    for sample in samples[1:]:
        pair=sample['paired']
        rows=pair['rows']
        require(pair['pattern']==expected and len(rows)==sample['timing']['intervals']>=40 and
                all(len(row)==5 and all(type(n) is int and n>=0 for n in row) and min(row[:3])>0 for row in rows),
                'missing paired intervals')
        for i,ms in [(0,sample['timing']['ms']),(3,sample['waitMs']),(4,sample['yieldMs'])]:
            require(abs(sum(row[i] for row in rows)-1000*ms)<=len(rows),'inconsistent paired timing')


def check_wakes(previous, sample):
    """Account for every scheduler wait, including those below the detail threshold."""
    demand=sample['demand']
    wakes=demand.get('wakes',{})
    sites=wakes.get('sites',[])
    count=total=0
    for i,site in enumerate(sites):
        require(site['index']==i and site['reason'] in ('io','wait') and
                type(site['thread']) is int and site['thread']>0 and
                isinstance(site['symbol'],str) and site['symbol'] and
                type(site['site']) is int and 0<=site['site']<2**32 and
                previous['frame']<site['frame']<=sample['frame'] and
                type(site['count']) is int and site['count']>0 and
                type(site['totalUs']) is int and type(site['maxUs']) is int and
                0<=site['maxUs']<=site['totalUs']<=site['maxUs']*site['count'],
                'invalid wake site')
        count+=site['count']
        total+=site['totalUs']
    require(abs(total-sample['waitMs']*1000)<=count*.5+.01,'missing scheduler waits')
    by_frame={r[0]:r[2]+.5 for r in demand['rows']}
    detail=[[] for _ in sites]
    last=previous['frame']
    for frame,index,us in wakes.get('slow',[]):
        require(all(type(n) is int for n in (frame,index,us)) and last<=frame<=sample['frame']
                and 0<=index<len(sites) and 8000<=us<=sites[index]['maxUs'] and
                us-.5<=by_frame.get(frame,0),'invalid slow wake')
        last=frame
        by_frame[frame]-=us-.5
        detail[index].append((us,frame))
    for site,events in zip(sites,detail):
        rest=site['count']-len(events)
        require(rest>=0 and 0<=site['totalUs']-sum(n for n,_ in events)<=7999*rest and
                (site['maxUs']<8000 or (site['maxUs'],site['frame']) in events),
                'incomplete slow wakes')


def wake_summary(samples):
    """Rank suspended wall time by the operation that released the scheduler."""
    totals={}
    for prev,sample in zip(samples,samples[1:]):
        check_wakes(prev,sample)
        for row in sample['demand'].get('wakes',{}).get('sites',[]):
            key=tuple(row[name] for name in ('thread','symbol','site','reason'))
            if key not in totals:
                totals[key]={k:v for k,v in row.items() if k!='index'}
                continue
            group=totals[key]
            group['count']+=row['count']
            group['totalUs']+=row['totalUs']
            if row['maxUs']>group['maxUs']:
                group.update(frame=row['frame'],maxUs=row['maxUs'])
    return sorted(totals.values(),key=lambda row:-row['totalUs'])


def frame_io_summary(samples):
    """Correlate game-side page completions and foreground waits, not network bytes."""
    from collections import Counter
    counts=Counter()
    for prev,sample in zip(samples,samples[1:]):
        rows=sample['demand']['rows']
        frame=prev['frame']
        received=waited=long_frames=0
        for row in rows:
            require(len(row)==8 and all(type(n) is int and n>=0 for n in row) and
                    frame<row[0]<=sample['frame'] and row[2]+row[3]<=row[1]+2,'invalid frame demand')
            frame,elapsed,wait,_,sound,voices,music,other=row
            received+=sum(row[4:])
            waited+=wait
            if elapsed<=100000:
                continue
            long_frames+=1
            counts.update(longFrames=1,longUs=elapsed,waitUs=wait,soundBytes=sound,
                          voiceBytes=voices,musicBytes=music,otherBytes=other)
            if sound:
                counts['soundFrames']+=1
                if wait*2>=elapsed:
                    counts['soundAndMajorityWait']+=1
            if elapsed-wait>100000:
                counts['stillLongWithoutWait']+=1
        require(received==sample['demand']['received'] and
                abs(waited-sample['waitMs']*1000)<=len(rows)+1 and
                long_frames==sample['timing']['overMs']['100'],'inconsistent frame demand')
    return dict(counts)


def pair_summary(samples):
    """Summarize adjacent eight-frame groups after per-window warmup."""
    from statistics import mean, median
    check_pairs(samples)
    frames={'A':[],'B':[]}
    deltas=[]
    residuals=[]
    for sample in samples[1:]:
        pattern=sample['paired']['pattern']
        rows=sample['paired']['rows']
        # First 32 intervals include readback / checkpoint and tiering.
        # Never join across windows or include an unbalanced tail.
        for start in range(32,len(rows)-7,8):
            block=rows[start:start+8]
            timings={}
            residual={}
            for kernel in frames:
                selected=[row for name,row in zip(pattern,block) if name==kernel]
                frames[kernel].extend(selected)
                timings[kernel]=mean(row[0] for row in selected)
                # Keep raw frame times primary. Removing explicit waits and
                # yields does not account for preemption or measure CPU time.
                residual[kernel]=mean(r[0]-r[3]-r[4] for r in selected)
            deltas.append((timings['A']-timings['B'])/1000)
            residuals.append((residual['A']-residual['B'])/1000)
    def stats(rows):
        times=sorted(row[0] for row in rows)
        # Use the same nearest-rank and slowest-one-percent definitions as
        # frameMetrics. The two subsets are not contiguous 10s timelines.
        slow=times[-math.ceil(len(times)/100):]
        return dict(n=len(rows),meanMs=mean(times)/1000,medianMs=median(times)/1000,
                    p95Ms=times[math.ceil(.95*len(rows))-1]/1000,
                    p99Ms=times[math.ceil(.99*len(rows))-1]/1000,
                    low1Fps=1e6*len(slow)/sum(slow),longestMs=times[-1]/1000,
                    over100=sum(t>100000 for t in times),
                    entries=sum(r[1] for r in rows),draws=sum(r[2] for r in rows),
                    waitMs=sum(r[3] for r in rows)/1000,yieldMs=sum(r[4] for r in rows)/1000)
    return dict(groups=len(deltas),bFaster=sum(d>0 for d in deltas),medianSavedMs=median(deltas),
                residual=dict(medianAMinusBMs=median(residuals),aFaster=sum(d<0 for d in residuals),
                              bFaster=sum(d>0 for d in residuals)),
                **{name:stats(rows) for name,rows in frames.items()})


def import_spike_routes(routes):
    """Install bounded call-site probes on the temporary server only."""
    name='/tools/perf/import_spikes.mjs'
    routes[name]=('text/javascript',(ROOT/name[1:]).read_bytes)
    def patch(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected import probe source '+path)
            code=code.replace(old,new)
        data=("import {spikes} from '"+name+"';\n"+code).encode()
        routes[path]=(mime,lambda:data)
    patch('/web/host/startup.mjs',[
        ('binding.counter.count++;','binding.counter.count++; spikes.commit(site,symbol,next);')])
    patch('/tests/host/exterior_soak.mjs',[
        ('await checkpoint(sample());','await checkpoint(sample()); spikes.start();'),
        ('pages?.record(frame,','spikes.present(frame,at-previous,programs,at-start); pages?.record(frame,'),
        ('...sample(),timing,images:rows','...sample(),imports:spikes.take(),timing,images:rows')])


def check_import_spikes(samples):
    for prev,row in zip(samples,samples[1:]):
        peak=row['imports']['peak']
        top=peak['top']
        require(prev['frame']<peak['frame']<=row['frame'] and peak['draws']>0 and
                0<peak['ms']<=row['timing']['longestMs']+.001 and not peak['dropped'] and
                0<peak['count']<=row['imports']['total']<=peak['count']*row['timing']['intervals'] and
                0<len(top)<=20 and all(0<x['site']<2**32 and x['symbol'] and x['hits']>0 for x in top) and
                sum(x['hits'] for x in top)<=peak['count'],'invalid peak import record')
        if 'enterReturns' in peak:
            callers=peak['enterReturns']
            enters=next((t['hits'] for t in top if t['site']==0x401010 and
                         t['symbol']=='kernel32.dll!EnterCriticalSection'),None)
            require(0<len(callers)<=20 and all(type(pc) is int and 0x400000<=pc<2**32 and
                    type(n) is int and n>0 for pc,n in callers) and
                    len(set(pc for pc,_ in callers))==len(callers) and
                    sum(n for _,n in callers)<=(enters if enters is not None else peak['count']),
                    'invalid critical section return data')
        if 'paired' in row:
            us,calls,draws,*_=row['paired']['rows'][peak['frame']-prev['frame']-1]
            require(abs(us-peak['ms']*1000)<1 and peak['count']<=calls and draws==peak['draws'],
                    'peak does not match paired frame')


def poll_soak_routes(routes):
    """Use the player's poll loop but retain the original Present assertions."""
    def patch(path,changes):
        mime,read=routes[path]
        code=read()
        for old,new in changes:
            require(code.count(old)==1,'unexpected poll probe source '+path)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code)
    # Precompute at bind time. No extra symbol lookup on the hot import path.
    patch('/web/host/startup.mjs',[
        (b'invokeFrame,yielding:',b"invokeFrame,present:symbol==='@com!IDirect3DDevice9#17.Present',yielding:"),
        (b'const event=brief??',b'const event=(binding.present?undefined:brief)??')])
    patch('/tests/host/exterior_soak.mjs',[
        (b'const stop=rt.step(65536);',b'const stop=rt.poll(65536);'),
        (b'return {frame,cell,',b"return {mode:'poll',frame,cell,")])


def batch_soak_routes(routes):
    """Use the playable Worker's batch controller, including low-hit fallback."""
    js='/web/play-poll.mjs'
    routes[js]=('text/javascript',(ROOT/js[1:]).read_bytes)
    path='/tests/host/exterior_soak.mjs'
    mime,read=routes[path]
    code=read().decode()
    for old,new in [
        ('  const start=performance.now(),times=[start];',
         '''  const polls=batchPoll(rt);
  let pollCalls=0,pollTurns=0;
  const start=performance.now(),times=[start];'''),
        ('const stop=rt.poll(65536);','''const stop=polls.next(i);
      pollCalls++;
      pollTurns+=polls.count;
      i+=polls.count-1;'''),
        ("return {mode:'poll',frame,", "return {mode:'poll',pollCalls,pollTurns,frame,")]:
        require(code.count(old)==1,'unexpected playable batch loop')
        code=code.replace(old,new)
    routes[path]=(mime,lambda:("import {batchPoll} from '/web/play-poll.mjs';\n"+code).encode())


def check_batches(samples):
    require(len(samples)>=2 and samples[0].get('pollCalls')==samples[0].get('pollTurns')==0,
            'missing initial batch counts')
    for prev,row in zip(samples,samples[1:]):
        require(all(type(row.get(k)) is int for k in ('pollCalls','pollTurns')),'missing batch counts')
        calls=row['pollCalls']-prev['pollCalls']
        turns=row['pollTurns']-prev['pollTurns']
        require(0<row['frame']-prev['frame']<=calls<=turns<=2048*calls,'invalid batch counts')


def check(image,chrome,key,preview=False,restart=False,cross=False,returns=0,soak=0,*,
          dispatch=None,balanced_io3=False,recovery_io3=False,profile_threads=False,
          poll_soak=False,batch_soak=False,paired_soak=False,reverse_pair=False,frame_io=False,import_spikes=False,audio_window=False,
          cached_reads=False,persistent_io3=False,packs=None,resolution=None):
    poll_soak |= batch_soak
    require(not batch_soak or not (import_spikes or profile_threads),'batch polling cannot observe individual steps')
    require(not packs or persistent_io3,'use --persistent-io3 with --packs')
    require(not reverse_pair or paired_soak,'reverse order requires paired soak')
    require(not paired_soak or (dispatch and poll_soak and not packs and 0<soak<=120),
            'paired timing requires a private poll soak build and 30 to 120 seconds')
    require(not import_spikes or 0<soak<=120,'import spike probe requires a soak up to 120 seconds')
    require(not frame_io or 0<soak<=120,'frame transfers require a soak up to 120 seconds')
    require(not poll_soak or soak,'poll mode requires outdoor soak')
    require(not profile_threads or soak,'thread timing requires outdoor soak')
    require(sum((balanced_io3,recovery_io3,persistent_io3))<=1,'conflicting page worker profiles')
    require(not audio_window or (persistent_io3 and not packs),'audio window requires persistent raw pages')
    pace='balanced-recovery' if recovery_io3 else 'balanced' if balanced_io3 or persistent_io3 else None
    if audio_window:
        pace='balanced-audio'
    cached_reads |= persistent_io3
    require(type(soak) is int and 0<=soak<=1800 and not soak%30 and
            not (soak and (cross or returns)),'invalid soak duration or route')
    require(type(returns) is int and 0<=returns<=10 and not (cross and returns),'invalid exterior route')
    restart=bool(restart or cross or returns or soak)
    wasm=(dispatch or ROOT/'build/post')/'oblivion.wasm'
    if dispatch:
        trial=json.loads((dispatch/'objects.json').read_bytes())
        if paired_soak:
            trial=without_prefix(trial)
        compare_objects(json.loads((ROOT/'build/post/objects.json').read_bytes()),trial)
    sha=digest(wasm)
    require(sha==json.loads((wasm.parent/'objects.json').read_bytes())['wasm']['sha256'],'stale Wasm')
    with TemporaryDirectory() as tmp:
        info=dungeon_checkpoint(ROOT/'build/passage-cache',tmp,key,gate=True)
        checkpoint=subprocess.check_output(['node','--input-type=module','-e',SLOTS,str(Path(tmp)/'probe.sqlite')])
    path=escape_path(image)
    with open_source(image,image=True) as source,TemporaryDirectory(prefix='exterior-engine-') as engine_tmp:
        routes=server_routes(source,path,checkpoint,preview)
        pixels=640*480
        if resolution:
            pixels=hd_display(routes,resolution)
        if poll_soak:
            poll_soak_routes(routes)
        if batch_soak:
            batch_soak_routes(routes)
        if import_spikes:
            import_spike_routes(routes)
        if profile_threads:
            from tools.perf.soak_threads import instrument
            instrument(routes)
        if pace:
            pace_routes(routes,pace)
            io_routes(routes,True,3)
        if cached_reads:
            config=json.loads(routes['/profile'][1]())
            config['cachedReads']=True
            if packs:
                config['expectedEngine']=sha
            elif persistent_io3:
                config['persistent']=True
                routes['/web/play-page-cache.mjs']=('text/javascript',(ROOT/'web/play-page-cache.mjs').read_bytes)
            routes['/profile']=('application/json',lambda:json.dumps(config).encode())
        ranges={}
        if packs:
            from tools.accept_play_engine import engine_routes,pack_routes
            metadata=dict(catalog=0,indexes=[])
            release,ranges=engine_routes(routes,engine_tmp,dispatch)
            pack_routes(routes,ranges,packs,metadata)
        first=None
        rss={}
        browser=None
        def launched(launch,pid):
            nonlocal browser
            if launch:
                browser=pid

        def progress(stage,frame,mq,status):
            if browser and stage and (returns and status==2 or soak and status==3):
                listing=subprocess.check_output(['ps','-Ao','pid=,ppid=,rss='],text=True)
                rss[frame]=process_tree_rss(browser,listing)
                print('residency',frame,rss[frame],flush=True)
            else:
                print('scene',stage,frame,mq,status,flush=True)

        def reboot(raw,_sizes):
            nonlocal first
            data=json.loads(raw)
            require('error' not in data,raw[:1700])
            data.pop('preview',None)
            if pace:
                if packs:
                    check_packed_worker(data,_sizes,metadata,release,False)
                    metadata.update(catalog=0,indexes=[])
                else:
                    check_balanced_worker(data,pace,persistent_io3)
            check_resident(data,cached_reads)
            if resolution:
                data['resolution']=resolution
            first=verify(data,sha,info['build'],pixels=pixels)
            print('verified exit, restarting Chrome for autosave',first['sizes']['autosave.ess'],flush=True)
            # Only the origin's own database survives. Do not serve or import
            # a checkpoint on the second launch.
            del routes['/checkpoint']
            profile=json.loads(routes['/profile'][1]())
            profile['restart']=True
            profile['cross']=cross
            profile['returns']=returns
            profile['soakSeconds']=soak
            if frame_io:
                profile['frameIO']=True
            if paired_soak:
                profile['pairedSoak']=True
                profile['reversePair']=reverse_pair
            del profile['path']
            routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
        raw,sizes=check_browser(None if packs else wasm,chrome,routes=routes,ranges=ranges,expected=None,timeout=600+returns*90+soak,autoplay=True,
                            restart=reboot if restart else None,
                            progress=progress,max_result_bytes=max(2500000,6*pixels if preview else 0),on_launch=launched if returns or soak else None)
    data=json.loads(raw)
    require('error' not in data,raw[:1700])
    if packs:
        check_packed_worker(data,sizes,metadata,release,restart)
    elif pace:
        check_balanced_worker(data,pace,persistent_io3,persistent_io3 and restart)
    check_resident(data,cached_reads)
    if resolution:
        data['resolution']=resolution
    if preview:
        name='exterior-soak.png' if soak else 'exterior-returns.png' if returns else 'exterior-water.png' if cross else 'exterior-restart.png' if restart else 'exterior-preview.png'
        (ROOT/'build'/name).write_bytes(base64.b64decode(data.pop('preview'),validate=True))
    require(digest(wasm)==sha,'build changed during capture')
    if soak:
        check_soak(data,rss,soak,pixels)
        if batch_soak:
            check_batches(data['soak'])
        if import_spikes:
            check_import_spikes(data['soak'])
        if frame_io:
            frame_io_summary(data['soak'])
            wake_summary(data['soak'])
        if paired_soak:
            check_pairs(data['soak'],'BAABABBA' if reverse_pair else 'ABBABAAB')
        require(all(row.get('mode')==('poll' if poll_soak else None) for row in data['soak']),
                'wrong outdoor polling mode')
        if profile_threads:
            from tools.perf.soak_threads import validate
            validate(data['soak'])
    if returns:
        samples=data['leg']['crossing']['samples']
        require(set(rss)=={row['n'] for row in samples},'missing Chrome memory samples')
        for row in samples:
            row.update(rss[row['n']])
    if restart:
        return dict(exit=first,reload=verify_reload(data,first,cross,returns,pixels=pixels))
    return verify(data,sha,info['build'],pixels=pixels)


def check_resident(data,enabled):
    assets=data['assets']
    resident=assets.get('resident')
    require(bool(resident)==enabled,'unexpected resident reads')
    if enabled:
        require(0<resident['reads']<=assets['hits'] and
                resident['reads']<=resident['bytes']<=131072*resident['reads'],'invalid resident read counts')


def check_asset_catalog(metadata,disk,warm):
    fetched=metadata['catalog']
    restored=disk.get('restoredCatalogBytes',0)
    expected=metadata.get('catalogBytes',fetched)
    require(all(type(v) is int for v in (fetched,restored,expected)) and 0<expected<=65536 and
            ((fetched,restored)==(expected,0) or warm and (fetched,restored)==(0,expected)),
            'invalid asset catalog traffic')


def check_packed_worker(data,sizes,metadata,release,warm,*,expected='balanced'):
    assets=data['assets']
    check_worker(assets,True)
    pace=assets['pace']
    engine=pace['engine']
    stored=pace['packed']['disk']
    encoded=[n for url,_,n in sizes if url.startswith('/packs/assets/')]
    wasm=[n for url,_,n in sizes if url.startswith('/stream/engine/')]
    check_asset_catalog(metadata,stored,warm)
    catalog=metadata['catalog']
    index=sum(metadata['indexes'])
    if expected=='balanced-audio':
        require(pace['requestPeak100ms']<=262144 and pace['requestPeak1s']<=2097152,
                'audio scheduling exceeded the packed request budget')
    require(assets['readWindow']['width']==3 and assets['readWindow']['overlapped']>0 and
            engine['raw']==release['wasmBytes'] and engine['requested']==512+release['catalogBytes']+sum(wasm) and
            sum(wasm)==(0 if warm else engine['encoded']) and engine['cached']==(engine['encoded'] if warm else 0)
            and len(wasm)+len(encoded)==len(sizes) and max(encoded,default=0)<=65536 and
            pace['profile']==expected and pace['rate']==2097152 and pace['requestPeak1s']<=2097152+262144 and
            not pace['cancelled'] and not pace['flight'] and not pace['packed']['inFlight'] and
            pace['requested']==pace['arrived']==engine['requested']+catalog+index+sum(encoded) and
            not stored['queued'] and stored['used']<=320*1024**2 and
            (stored['restoredPages']>0 and stored['restoredIndexes']>0 if warm else encoded and stored['written']>0),
            'invalid compressed exterior traffic '+str(pace))
    assets['ranges']=dict(engine=len(wasm),pages=len(encoded),payload=sum(encoded),index=index,catalog=catalog)


def check_balanced_worker(data,expected='balanced',persistent=False,warm=False):
    assets=data['assets']
    check_worker(assets,True)
    pace=assets['pace']
    disk=pace.get('disk')
    require(bool(disk)==persistent,'unexpected disk cache mode')
    if persistent:
        require(disk['available'] and not disk['invalid'] and not disk['queued'] and
                0<=disk['hits']<=assets['ioWorker']['responses'] and
                disk['hits']<=disk['bytes']<=65536*disk['hits'] and
                (disk['hits']>0 if warm else disk['written']>0),
                'invalid persistent page cache '+str({k:disk.get(k) for k in
                    ('available','queued','written','hits','bytes','invalid','dropped','evicted')}))
    if expected=='balanced-audio':
        require(pace['requestPeak100ms']<=262144 and pace['requestPeak1s']<=2097152,
                'audio scheduling exceeded the request budget')
    require(assets['readWindow']['width']==3 and assets['readWindow']['overlapped']>0 and
            pace['profile']==expected and pace['rate']==2*1024**2 and not pace['cancelled'] and
            pace['arrived']+pace['cachedBytes']+(disk['bytes'] if disk else 0)==assets['received'] and pace['requested']==pace['arrived']
            and pace['requestPeak1s']<=pace['rate']+262144,'invalid balanced page worker')


def check_images(data,step,restart=False,cross=False,returns=0,*,pixels=640*480):
    origin=data['origin']
    ticks=[86 if restart else 1,origin+100,origin+step['down'],origin+step['up'],origin+step['end']]
    if returns:
        ticks.extend(origin+d['hud']+40 for d in data['leg']['crossing']['doors'])
    if cross or returns:
        ticks.append(origin+data['leg']['crossing']['end'])
    images=data['images']
    require(data['frames']==ticks[-1] and [r['frame'] for r in images]==ticks and
            all(r['checked']==pixels and r['visible'] and r['colorBins']>1 and r['largestBin']<pixels-1000 and r['programs']>0 and
                r['returnPC']==0x6d22f1 for r in images) and
            all(r['changed']>0 for r in images[2:]),'missing or unchanged exterior WebGPU image')
    intervals=data['intervals']
    require(len(intervals)==step['end']-step['down']==44 and all(type(t) is int and t>0 for t in intervals),
            'missing exterior Present intervals')
    return dict(intervals=len(intervals),meanMs=round(sum(intervals)/len(intervals)/1000,3),
                fps=round(1e6*len(intervals)/sum(intervals),2),within60=sum(t<=1e6/60 for t in intervals))


def check_audio(data,restart=False):
    clock,music=data['clock'],data['music']
    require(clock['state']=='running' and clock['seconds']>0 and clock['rate']>0 and
            music['packets']>1 and music['runs'] and music['decoded']>0 and music['nonzero']>0 and
            music['peak']>0 and music['underruns']==0,'missing or starved real-time music')
    if restart:
        require(any(e['loop'] and e['frames']>0 for e in data['plays']),'missing exterior ambience')
        return
    require(any(e['frames']==119906 and e['rate']==44100 and e['channels']==2
                for e in data['plays']),'missing gate review sound')


def check_rotation(data,checkpoint,*,restored_ess=False):
    old,new=checkpoint['saveDigests'],data['digests']
    quick=('quicksave.ess',) if restored_ess else ('quicksave.ess','quicksave.bak')
    require(set(new)=={'autosave.ess','autosave.bak',*quick} and all(old[s]==new[s] for s in quick) and
            new['autosave.bak']==old['autosave.ess'] and new['autosave.ess'] not in old.values(),
            'wrong autosave rotation on IndexedDB reopen')
    events=data['saveIO']['events']
    writes=[e for e in events if e['op']=='WriteFile']
    require(writes and len(writes)==data['saveIO']['writes'] and writes[0].get('tes4Signature') and
            all(not e['quick'] and e['result']==1 and e['bytes']==e['requested'] and
                e['handle']==writes[0]['handle'] for e in writes) and
            max(e['at']+e['bytes'] for e in writes)==data['sizes']['autosave.ess'] and
            any(e['op']=='CloseHandle' and e['handle']==writes[0]['handle'] and e['result']==1
                for e in events[events.index(writes[-1])+1:]),'incomplete exit autosave')


def check_phases(phases,ticks,intervals,received,restart=False):
    total=0
    names=('restored','settle','walk') if restart else ('loading','scene','settle','walk')
    require(len(ticks)==len(names)+1 and set(phases)==set(names),'missing exterior phase')
    for name,first,last in zip(names,ticks,ticks[1:]):
        p=phases[name]
        require(first==p['first']<p['last']==last and p['ms']>0 and
                0<=p['waitMs']<=p['ms']+1 and p['bytes']>=0,'invalid exterior phase '+name)
        total+=p['bytes']
    require(total<=received and abs(phases['walk']['ms']-sum(intervals)/1000)<1,'inconsistent exterior samples')


def verify(data,sha,checkpoint,*,restored_ess=False,pixels=640*480):
    route=transition(data['leg'],SIZES.get(data.get('resolution'),(640,480)))
    hud=route.get('exteriorHUD')
    before,after=([1,1],[2,1]) if restored_ess else ([4,13],[5,13])
    require(hud and hud==data['leg']['hud'] and data['entry']==0x45ea00 and
            data['before']==before and data['after']==after and 1004 in data['menus'] and 1007 not in data['menus'],
            'missing sewer checkpoint or exterior HUD')
    step=movement(data['leg']['exterior'],hud)
    timing=check_images(data,step,pixels=pixels)
    check_audio(data)
    size=next(int(r['bytes'],0) for r in checkpoint['slots'] if r['quick'])
    quick=[e for e in data['saveIO']['events'] if e['quick']]
    read=check_reads(dict(events=quick,writes=sum(e['op']=='WriteFile' for e in quick)),data['opens'],size,True)
    require(hud<data['firstScene']==step['down']-8,'movement before exterior rendering')
    check_rotation(data,checkpoint,restored_ess=restored_ess)
    check_phases(data['phases'],[route['review']['click'],hud,data['firstScene'],step['down'],step['end']],
                 data['intervals'],data['assets']['received'])
    return dict(mode='Chrome WebGPU, private ESS, muted real-time Web Audio, local image, 1.0.228',
                wasmSha256=sha,sourceWasm=checkpoint['wasmSha256'],**route,movement=step,quickBytes=read,
                timing=timing,
                **{k:v for k,v in data.items() if k not in ('leg','saveIO','opens')})


def check_water(data,step):
    route=data['leg']['crossing']
    check_water_route(route,step,data['frames']-data['origin'])
    travel=data['travel']
    p,times,demand=travel['phase'],travel['intervals'],travel['demand']
    n=len(times)
    require(route['start']['n']==p['first'] and route['end']==p['last'] and
            n==len(demand)==p['last']-p['first'] and all(type(t) is int and t>0 for t in times) and
            all(type(x) is int and x>=0 for x in demand) and sum(demand)==p['bytes'] and
            0<=p['waitMs']<=p['ms']+1 and abs(sum(times)/1000-p['ms'])<=0.5+n/2000 and
            sum(s['bytes'] for s in data['phases'].values())+p['bytes']<=data['assets']['received'],
            'inconsistent crossing samples')
    slow=sorted(times,reverse=True)[:math.ceil(n/100)]
    return dict(phase=p,cells=route['cells'],polls=len(route['polls']),rest=route['rest'],
                intervals=n,fps=round(n*1e6/sum(times),2),within60=sum(t<=1e6/60 for t in times),
                low1=round(len(slow)*1e6/sum(slow),2),worstMs=max(times)/1000,
                worstAt=p['first']+1+times.index(max(times)),worstBytes=demand[times.index(max(times))],
                peakBytes=max(demand),peakAt=p['first']+1+demand.index(max(demand)),
                peakMs=times[demand.index(max(demand))]/1000,nonempty=sum(x>0 for x in demand))


def verify_reload(data,first,cross=False,returns=0,*,pixels=640*480):
    leg=data['leg']
    require(data['entry']==0x45ea00 and data['before']==first['after']==[5,13] and
            1004 in data['menus'] and 1007 not in data['menus'],'wrong exterior restart')
    size=first['sizes']['autosave.ess']
    opens=[o for o in data['opens'] if o.get('auto') and o['creation']==3 and o['access']==0x80000000]
    returned={}
    io=data['saveIO']
    if returns:
        sizes=check_return_saves(returns,data['after'],first['digests'],data['digests'],
                                 data['rotations'],data['opens'],io)
        require(sizes[-2:]==[data['sizes'][name] for name in ('autosave.bak','autosave.ess')],
                'autosave sizes changed on reopen')
        returned['autosaveBytes']=sizes
        # Validate the original Continue handle independently of later autosaves.
        readers={o['result'] for o in opens}
        events=[e for e in io['events'] if e['handle'] in readers]
        io=dict(events=events,writes=sum(e['op']=='WriteFile' for e in events))
    else:
        require(data['after']==data['before'] and data['digests']==first['digests'] and
                data['sizes']==first['sizes'],'exterior saves changed on restart')
    read=check_reads(io,opens,size,False)
    rows=leg['changes']
    width,height=SIZES.get(data.get('resolution'),(640,480))
    notice=leg['notice']
    require(notice['active']==0x1e724 and notice['stage']==20 and
            86<=notice['opened']<notice['click']<notice['closed']<=data['origin'] and
            notice['clicks'][-1][0]==notice['click'] and math.dist(notice['clicks'][-1][1:],[width/2,height*326/480])<3,
            'missing MQ02 notification acknowledgement')
    require(rows and rows[0]['n']==0 and leg['hud']==0 and not leg.get('exit') and
            all(r['id']==0x5e3d and r['cg']==88 and r['mq']==100 and r['stages'][-3:]==[88,90,100] and r['amulet']['count']==1 and
                not r['playerState'] and 1004 in r['menus'] and 1007 not in r['menus'] for r in rows),
            'wrong exterior state on restart')
    step=movement(leg['exterior'],leg['hud'])
    require(data['firstScene']>100 and data['firstScene']==step['down']-8,'premature movement')
    position=step['positions'][0]
    distance=math.dist(position,first['movement']['positions'][0])
    require(distance<3,'unexpected exterior restart position')
    if returns:
        returned['roundTrips']=check_sewer_returns(leg['crossing'],step,data['frames']-data['origin'],returns)
        transitions=data['transitions']
        require(len(transitions)==2*returns and
                sum(t['bytes'] for t in transitions)+sum(p['bytes'] for p in data['phases'].values())<=data['assets']['received'],
                'inconsistent door demand')
        for door,phase in zip(returned['roundTrips']['doors'],transitions):
            require(phase['first']==door['down'] and phase['last']==door['hud']+40 and phase['ms']>0 and
                    0<=phase['waitMs']<=phase['ms']+1 and phase['bytes']>=0,'invalid door phase')
    timing=check_images(data,step,True,cross,returns,pixels=pixels)
    check_audio(data,True)
    check_phases(data['phases'],[0,data['firstScene'],step['down'],step['end']],
                 data['intervals'],data['assets']['received'],True)
    return dict(mode='Chrome restart, Continue without seeding, 1.0.228',wasmSha256=first['wasmSha256'],
                autoBytes=read,notice=notice,cell=rows[0]['id'],stage=rows[0]['mq'],amulet=rows[0]['amulet']['count'],
                distance=round(distance,4),timing=timing,movement=step,
                **returned,**({'travel':check_water(data,step)} if cross else {}),
                **{k:v for k,v in data.items() if k not in ('leg','saveIO','opens','travel')})


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--chrome',required=True)
    parser.add_argument('--dispatch',type=Path,help='directory containing a compatible dispatch trial')
    group=parser.add_mutually_exclusive_group()
    group.add_argument('--persistent-io3',action='store_true',help='balanced three-page Worker with resident reads and persistent pages')
    group.add_argument('--recovery-io3',action='store_true',help='test balanced page recovery after idle periods')
    group.add_argument('--balanced-io3',action='store_true',help='test paced three-page worker reads')
    parser.add_argument('--packs',type=Path,help='use verified N0 assets and streamed engine with --persistent-io3')
    parser.add_argument('--cached-reads',action='store_true',help='complete resident resource reads synchronously')
    parser.add_argument('--audio-window',action='store_true',help='use earned credit for blocking audio in persistent I/O mode')
    parser.add_argument('--import-spikes',action='store_true',help='identify the busiest import frame in each 30-second window')
    parser.add_argument('--frame-io',action='store_true',help='classify resource page arrivals by Present interval')
    parser.add_argument('--reverse-pair',action='store_true',help='start each timed group with the original kernel, implies --paired-soak')
    parser.add_argument('--paired-soak',action='store_true',help='alternate run_prefix and run after Continue, implies --poll-soak')
    parser.add_argument('--batch-soak',action='store_true',help='use the player adaptive loop during the outdoor soak')
    parser.add_argument('--poll-soak',action='store_true',help='use brief successful imports during outdoor endurance')
    parser.add_argument('--profile-threads',action='store_true',help='split soak time by selected guest thread and awaits')
    parser.add_argument('--soak-seconds',type=int,default=0,help='outdoor endurance after Continue, 30 to 1800 seconds in 30 second increments')
    parser.add_argument('--sewer-returns',type=int,choices=range(1,11),default=0,help='restart and repeat the sewer entry and exit')
    parser.add_argument('--cross-water',action='store_true',help='restart and continue across the water toward Vilverin')
    parser.add_argument('--restart',action='store_true',help='restart Chrome and Continue from its new autosave')
    parser.add_argument('--resolution',choices=SIZES,help='override only the temporary game display size')
    parser.add_argument('--preview',action='store_true')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    args.paired_soak |= args.reverse_pair
    args.poll_soak |= args.paired_soak or args.batch_soak
    args.restart |= args.cross_water or bool(args.sewer_returns or args.soak_seconds)
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.preview,args.restart,args.cross_water,args.sewer_returns,args.soak_seconds,
                 dispatch=args.dispatch,balanced_io3=args.balanced_io3,recovery_io3=args.recovery_io3,profile_threads=args.profile_threads,
                 poll_soak=args.poll_soak,batch_soak=args.batch_soak,paired_soak=args.paired_soak,reverse_pair=args.reverse_pair,
                 frame_io=args.frame_io,import_spikes=args.import_spikes,audio_window=args.audio_window,
                 cached_reads=args.cached_reads,persistent_io3=args.persistent_io3,packs=args.packs,resolution=args.resolution)
    if args.report:
        name=f'exterior-chrome-soak-{args.soak_seconds}-local.json' if args.soak_seconds else 'exterior-chrome-returns-local.json' if args.sewer_returns else 'exterior-chrome-water-local.json' if args.cross_water else 'exterior-chrome-restart-local.json' if args.restart else 'exterior-chrome-local.json'
        if args.resolution:
            name=name.replace('-local','-'+args.resolution+'-local')
        if args.dispatch:
            name=name.replace('-local','-'+(result['exit'] if args.restart else result)['wasmSha256'][:12]+'-local')
        if args.cached_reads:
            name=name.replace('-local','-resident-local')
        if args.audio_window:
            name=name.replace('-local','-audio-window-local')
        if args.frame_io:
            name=name.replace('-local','-wakes-pages-local')
        if args.import_spikes:
            name=name.replace('-local','-spikes-local')
        if args.reverse_pair:
            name=name.replace('-local','-reverse-local')
        if args.paired_soak:
            name=name.replace('-local','-paired-local')
        if args.batch_soak:
            name=name.replace('-local','-batch-local')
        elif args.poll_soak:
            name=name.replace('-local','-poll-local')
        if args.profile_threads:
            name=name.replace('-local','-threads-local')
        if args.packs:
            name=name.replace('-local','-packed-io3-local')
        elif args.persistent_io3:
            name=name.replace('-local','-persistent-io3-local')
        elif args.recovery_io3:
            name=name.replace('-local','-balanced-recovery-io3-local')
        elif args.balanced_io3:
            name=name.replace('-local','-balanced-io3-local')
        (REPORT/name).write_text(json.dumps(result,indent=2)+'\n')
    summary=result['reload'] if args.restart else result
    output={k:summary[k] for k in ('timing','phases','music','movement','travel') if k in summary}
    if args.soak_seconds:
        output['soak']=soak_summary(summary['soak'])
    if args.frame_io:
        output['frameIO']=frame_io_summary(summary['soak'])
        output['wakeSites']=wake_summary(summary['soak'])[:5]
    if args.paired_soak:
        output['paired']=pair_summary(summary['soak'])
    print(json.dumps(output))
