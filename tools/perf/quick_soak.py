"""Short local performance trial. Do not use this in place of accept_exterior.

--prepare runs the Node sewer exit once from the private gate cache. Subsequent
trials still exercise the game's Continue, MQ02 notice, walk, graphics and sound.
No existing browser profile is opened. No saves are placed in a report.
"""
import argparse
import base64
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import math
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory
from time import monotonic

from tools import accept_exterior as exterior
from tools.analyze.pe import PROFILE, ROOT, require
from tools.passage_cache import dungeon_checkpoint, digest
from tools.trace_exterior import boundary
from tools.trace_passage import run


# Same ordered plugin/provider pairs as the isolated exterior test profile.
CONTEXT=json.dumps([PROFILE,[['oblivion.esm','base'],['check.esp','check']]],separators=(',',':'))


def cache_dir(key,root=ROOT/'build'):
    require(re.fullmatch('[a-f0-9]{64}',key),'invalid gate key')
    path=root/'perf-outdoor'/key
    require(path.resolve()==path,'refusing redirected cache')
    return path


def validate_slots(blob,digests):
    rows=json.loads(blob)
    require([(r['key'],r['revision']) for r in rows]==[('autosave.ess',5),('quicksave.ess',13)]
            and rows[0]['latest']['modifiedMs']>rows[1]['latest']['modifiedMs'],
            'expected newest outdoor autosave')
    sizes={}
    for row in rows:
        require(row['latest'].get('backupLeaf','').lower()==row['key'][:-3]+'bak',
                'missing outdoor save rotation')
        for field,ext in [('latest','ess'),('previous','bak')]:
            record=row[field]
            name=row['key'][:-3]+ext
            raw=base64.b64decode(record['bytes'],validate=True)
            require(record['leaf'].lower()==row['key'] and record['revision']==row['revision']-(ext=='bak')
                    and record['context']==CONTEXT and raw.startswith(b'TES4SAVEGAME\x00\x7d')
                    and len(raw)==record['size'] and hashlib.sha256(raw).hexdigest()==record['sha256']==digests[name],
                    'invalid outdoor slot '+name)
            sizes[name]=len(raw)
    require(sizes.keys()==digests.keys(),'unexpected saved file')
    return sizes


def prepare(image,key):
    path=cache_dir(key)
    require(not path.exists(),'outdoor cache already exists')
    gate_dir=ROOT/'build/passage-cache'/key/'gate'
    require(gate_dir.resolve()==gate_dir and all(f.is_file() and not f.is_symlink()
            for f in (gate_dir/'probe.sqlite',gate_dir/'checkpoint.json')),'missing private gate cache')
    base=ROOT/'build/post/oblivion.wasm'
    sha=digest(base)
    with TemporaryDirectory(prefix='quick-exit-') as work:
        gate=dungeon_checkpoint(ROOT/'build/passage-cache',work,key,gate=True)
        trace=run(work,True,restore_dungeon=True,from_sanctum=True,from_key=True,from_sewer=True,
                  escape=exterior.escape_path(image),leave_sewer=True)
        state=trace['build']
        step=boundary(trace).get('movement')
        old,new=gate['build']['saveDigests'],state['saveDigests']
        require(step and state['wasmSha256']==sha==digest(base)
                and state['saveProbe']==dict(before=[4,13],after=[5,13],recovered=0)
                and state['saveStats']['files']==4 and not state['saveStats']['writers']
                and all(new[n]==old[n] for n in ('quicksave.ess','quicksave.bak'))
                and new['autosave.bak']==old['autosave.ess'] and new['autosave.ess'] not in old.values(),
                'unverified outdoor transition or autosave')
        blob=subprocess.check_output(['node','--input-type=module','-e',exterior.SLOTS,str(Path(work)/'probe.sqlite')])
    sizes=validate_slots(blob,new)
    info=dict(gate=key,preparedWith=sha,sha256=hashlib.sha256(blob).hexdigest(),
              after=[5,13],movement=step,digests=new,sizes=sizes)
    path.parent.mkdir(mode=0o700,exist_ok=True)
    with TemporaryDirectory(dir=path.parent) as folder:
        staging=Path(folder)
        (staging/'slots.json').write_bytes(blob)
        (staging/'metadata.json').write_text(json.dumps(info))
        staging.rename(path)
    return info


def load(key,root=ROOT/'build'):
    path=cache_dir(key,root)
    meta,slots=path/'metadata.json',path/'slots.json'
    require(path.is_dir() and all(p.is_file() and not p.is_symlink() for p in (meta,slots)),
            'missing private outdoor cache, run --prepare first')
    info=json.loads(meta.read_bytes())
    blob=slots.read_bytes()
    require(info['gate']==key and info['sha256']==hashlib.sha256(blob).hexdigest()
            and info['after']==[5,13] and info['sizes']==validate_slots(blob,info['digests'])
            and math.dist(info['movement']['positions'][0],[47073.25,82958.09,294.2])<3,
            'changed outdoor cache')
    return info,blob


def seed(routes,seconds,batch,paired=False,reverse=False):
    """Reuse the first launch's fresh-only, transactional import with restart input."""
    name='/tests/host/exterior_worker.mjs'
    mime,read=routes[name]
    code=read()
    marker=b'if (restart) return openSaveStore(store,context);'
    require(code.count(marker)==1 and b"if (fresh) resolve();else reject(" in code,
            'unexpected disposable store hook')
    code=code.replace(marker,b"if (!restart || warm) throw Error('expected private seeded Continue');")
    routes[name]=(mime,lambda:code)
    profile=json.loads(routes['/profile'][1]())
    del profile['path']
    profile.update(restart=True,returns=0,cross=False,soakSeconds=seconds,frameIO=True)
    if paired or reverse:
        profile.update(pairedSoak=True,reversePair=reverse)
    routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
    exterior.poll_soak_routes(routes)
    if batch:
        exterior.batch_soak_routes(routes)


def switch_order(routes):
    """Flip after checkpointing a complete window, before selecting the next kernel."""
    path='/tests/host/exterior_soak.mjs'
    mime,read=routes[path]
    code=read()
    edits=[
        (b'const normal=driver.run,pattern=',b'const normal=driver.run; let pattern='),
        (b'previousWait=previousParked=index=0;',
         b"previousWait=previousParked=index=0; pattern=pattern==='ABBABAAB'?'BAABABBA':'ABBABAAB';"),
    ]
    for old,new in edits:
        require(code.count(old)==1,'unexpected paired driver')
        code=code.replace(old,new)
    routes[path]=(mime,lambda:code)


def order_summaries(samples,reverse):
    require(len(samples) in (3,5),'expected two or four timed windows')
    orders=('ABBABAAB','BAABABBA')
    result={}
    for i,pattern in enumerate(orders):
        selected=[samples[0],*samples[1+(i^int(reverse))::2]]
        exterior.check_pairs(selected,pattern)
        result[pattern]=exterior.pair_summary(selected)
    return result


def checked_wasm(build,paired,base=ROOT/'build/post'):
    trial=build.resolve()!=base.resolve()
    require(not paired or trial,'paired timing requires a private paired --build')
    manifest=json.loads((build/'objects.json').read_bytes())
    if trial:
        candidate=exterior.without_prefix(manifest) if paired else manifest
        exterior.compare_objects(json.loads((base/'objects.json').read_bytes()),candidate)
    wasm=build/'oblivion.wasm'
    sha=digest(wasm)
    require(sha==manifest['wasm']['sha256'],'stale Wasm')
    return wasm,sha


def audio_routes(routes):
    """Use the player's bounded three-page reader and persistent cache on a fresh origin."""
    exterior.pace_routes(routes, 'balanced-audio')
    exterior.io_routes(routes, True, 3)
    config = json.loads(routes['/profile'][1]())
    config.update(cachedReads=True, persistent=True)
    routes['/profile'] = 'application/json', lambda: json.dumps(config).encode()
    name = '/web/play-page-cache.mjs'
    routes[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
    # Snapshot only the counters already returned with a page. Don't drain
    # disk writes or synchronously query the network worker on a frame.
    name = '/tests/host/exterior_soak.mjs'
    mime, read = routes[name]
    code = read().decode()
    raw = receipt_snapshots(code).encode()
    routes[name] = mime, lambda: raw


def receipt_snapshots(code):
    # Keep the frame demand and cumulative bytes on the same side of
    # measure.finish(). A page delivered during readback belongs to the
    # next Present (or to the final drain after the last window).
    for marker, replacement in (
        ('  function sample() {', '  function sample(receipts=source.stats()) {'),
        ('received:source.stats().received', 'received:receipts.received,pageIO:receipts'),
        ('const demand=pages?.take();', 'const demand=pages?.take(),pageIO=source.stats();'),
        ('await checkpoint({...sample(),', 'await checkpoint({...sample(pageIO),'),
    ):
        require(code.count(marker) == 1, 'missing receipt hook '+marker)
        code = code.replace(marker, replacement)
    return code


def sample_rss(pid, requested):
    started=monotonic()
    listing=subprocess.check_output(['ps','-Ao','pid=,ppid=,rss='],text=True,timeout=10)
    result=exterior.process_tree_rss(pid,listing)
    result.update(rssQueueMs=(started-requested)*1000, rssSampleMs=(monotonic()-started)*1000)
    return result


class SoakMemory:
    """Return intermediate progress replies without waiting for a ps scan."""
    def __init__(self, pool, last):
        self.pool=pool
        self.last=last
        self.pending={}

    def request(self, frame, pid):
        require(0<=frame<=self.last and frame not in self.pending, 'invalid RSS checkpoint')
        future=self.pool.submit(sample_rss,pid,monotonic())
        self.pending[frame]=future
        # Chrome may exit immediately after the final reply. Drain the queue
        # before sending it. This wait is outside the last measured interval.
        if frame==self.last:
            future.result()

    def results(self):
        return {frame:future.result() for frame,future in self.pending.items()}


def check(image,chrome,key,build,resolution,seconds,batch,paired=False,reverse=False,alternate=False,
          *,audio_window=False,packs=None,warm=False):
    require(not warm or packs,'warm check needs packed assets')
    require(not packs or audio_window,'packed trial needs audio pacing')
    require(not alternate or seconds in (60,120),'use 60 or 120 seconds to alternate orders')
    require(seconds in (30,60,90,120),'invalid outdoor duration')
    paired |= reverse or alternate
    start=monotonic()
    info,blob=load(key)
    wasm,sha=checked_wasm(build,paired)
    browser=None
    startup=None

    def launched(launch,pid):
        nonlocal browser
        require(not launch and browser is None,'unexpected extra launch')
        browser=pid

    def progress(stage,frame,mq,status):
        nonlocal startup
        if stage and status==3:
            if not frame:
                startup=round(monotonic()-start,2)
            memory.request(frame,browser)
            print('soak checkpoint',frame,round(monotonic()-start,2),'s',flush=True)

    with exterior.open_source(image,image=True) as source, TemporaryDirectory(prefix='quick-engine-') as tmp:
        routes=exterior.server_routes(source,None,blob,False)
        pixels=exterior.hd_display(routes,resolution)
        seed(routes,seconds,batch,paired,reverse)
        if alternate:
            switch_order(routes)
        if audio_window:
            audio_routes(routes)
        ranges={}
        if packs:
            from tools.accept_play_engine import engine_routes,pack_routes
            config=json.loads(routes['/profile'][1]())
            # Both launches import the same checkpoint into separate fresh stores.
            name='/tests/host/exterior_worker.mjs'
            mime,read=routes[name]
            code=read()
            marker=b"if (!restart || warm) throw Error('expected private seeded Continue');"
            require(code.count(marker)==1 and b"warm?'exterior-acceptance-warm'" in code,
                    'missing paired save isolation')
            code=code.replace(marker,marker.replace(b' || warm',b''))
            routes[name]=mime,lambda:code
            config.update(expectedEngine=sha,warm=warm)
            config.pop('persistent')
            routes['/profile']='application/json',lambda:json.dumps(config).encode()
            metadata=dict(catalog=0,indexes=[])
            release,ranges=engine_routes(routes,tmp,build)
            pack_routes(routes,ranges,packs,metadata)
            asset_release=json.loads(routes['/profile'][1]())['packed']
            require(not any(path.startswith('/asset/') for path in routes),'unexpected raw fallback')
        with ThreadPoolExecutor(max_workers=1,thread_name_prefix='soak-rss') as pool:
            memory=SoakMemory(pool,seconds//30)
            raw,sizes=exterior.check_browser(None if packs else wasm,chrome,routes=routes,ranges=ranges,
                expected=None,timeout=600+seconds,autoplay=True,progress=progress,
                max_result_bytes=2500000,on_launch=launched)
            rss=memory.results()
    data=json.loads(raw)
    require('error' not in data,raw[:1700])
    require(sha==digest(wasm),'build changed during capture')
    data['resolution']=resolution
    if packs:
        exterior.check_packed_worker(data,sizes,metadata,release,warm,expected='balanced-audio')
        data['assets']['release']=asset_release
    elif audio_window:
        exterior.check_balanced_worker(data,'balanced-audio',persistent=True)
    exterior.check_resident(data,audio_window)
    exterior.check_soak(data,rss,seconds,pixels)
    samples=data['soak']
    if batch:
        exterior.check_batches(samples)
    exterior.frame_io_summary(samples)
    exterior.wake_summary(samples)
    if paired and not alternate:
        exterior.check_pairs(samples,'BAABABBA' if reverse else 'ABBABAAB')
    require(all(row.get('mode')=='poll' for row in samples),'wrong polling mode')
    # verify_reload checks the original ESS reads, all four digests, notice,
    # quest state, ambient audio, five WebGPU captures and the input sequence.
    reload=exterior.verify_reload(data,{**info,'wasmSha256':sha},pixels=pixels)
    reload['mode']='Quick performance trial, seeded exterior Continue, no browser restart'
    if warm:
        reload['mode']='Quick performance trial, seeded exterior Continue after packed cache restart'
    summary=exterior.soak_summary(samples)
    if alternate:
        summary['orders']=order_summaries(samples,reverse)
    elif paired:
        summary['paired']=exterior.pair_summary(samples)
    return dict(reload=reload,summary=summary,batch=batch,
                preparedWith=info['preparedWith'],gate=key,untilSoakSeconds=startup,
                wallSeconds=round(monotonic()-start,2))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--prepare',action='store_true')
    cli.add_argument('--build',type=Path,default=ROOT/'build/post')
    cli.add_argument('--chrome',type=Path)
    cli.add_argument('--resolution',choices=exterior.SIZES,default='1920x1080')
    cli.add_argument('--soak',type=int,choices=(30,60,90,120),default=30)
    cli.add_argument('--batch',action='store_true')
    cli.add_argument('--paired-soak',action='store_true',help='alternate kernels within a paired build')
    cli.add_argument('--reverse-pair',action='store_true',help='use BAABABBA, implies --paired-soak')
    cli.add_argument('--alternate',action='store_true',help='switch paired order every 30 seconds (60 or 120 s)')
    cli.add_argument('--output',type=Path)
    args=cli.parse_args()
    image=Path(os.environ['REOBLIVION_IMAGE'])
    if args.prepare:
        require(not any((args.chrome,args.output,args.batch,args.paired_soak,args.reverse_pair,args.alternate))
                and args.build==ROOT/'build/post','use --prepare separately')
        print('Prepared local exterior slots',prepare(image,args.from_wasm)['sizes'])
    else:
        require(args.chrome and args.output and args.output.parent.is_dir() and not args.output.exists(),
                'provide --chrome and a fresh --output path')
        data=check(image,args.chrome,args.from_wasm,args.build,args.resolution,args.soak,args.batch,
                   args.paired_soak,args.reverse_pair,args.alternate)
        with args.output.open('x') as out:
            out.write(json.dumps(data)+'\n')
        print(data['summary'],data['wallSeconds'])
