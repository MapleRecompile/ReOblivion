"""Compare independent cold/warm Chrome launches from the same private gate ESS."""
import argparse
import json
import os
from hashlib import sha256
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from time import monotonic_ns

from tools.accept_exterior import SLOTS, escape_path, server_routes, verify
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.image.source import open_source
from tools.passage_cache import dungeon_checkpoint, digest


def bandwidth(events,logical):
    # Timestamp successful response completions. This includes duplicate 64 KiB
    # pages after LRU eviction, but not hits satisfied by Chrome's HTTP cache.
    pages=sorted((at,n) for at,path,n in events if path.startswith('/asset/'))
    def peak(ms):
        left=total=highest=0
        for at,n in pages:
            total+=n
            while pages[left][0]<=at-ms*1_000_000:
                total-=pages[left][1]
                left+=1
            highest=max(highest,total)
        return highest
    sent=sum(n for _,n in pages)
    require(0<=sent<=logical and logical>0,'inconsistent asset traffic')
    return dict(assetResponses=len(pages),assetBytes=sent,logicalBytes=logical,
                servedFromCache=logical-sent,peak100ms=peak(100),peak1s=peak(1000),
                wasmBytes=sum(n for _,path,n in events if path=='/probe.wasm'))


def compare_objects(base,candidate):
    require(base['profile']==candidate['profile']=='tes4-1.0.228-cb6aa2fb' and
            base['schema']==candidate['schema'],'incompatible walk build')
    def hashes(manifest):
        rows=manifest['objects']
        result={o['source']:o['sha256'] for o in rows}
        require(len(result)==len(rows),'duplicate walk object')
        return result
    left,right=hashes(base),hashes(candidate)
    require(left.keys()==right.keys() and {k for k in left if left[k]!=right[k]}=={'driver.cpp','regions.cpp'},
            'changes outside walk dispatch')


def freeze_modules(routes,modules):
    # Serve identical client code across independent processes, even if the
    # working tree changes during the four launches. Leave game pages lazy.
    names={name for name,(mime,_) in routes.items() if mime=='text/javascript'}
    if not modules:
        modules.update({name:routes[name][1]() for name in names})
    require(names==modules.keys(),'module list changed during comparison')
    for name,code in modules.items():
        routes[name]=('text/javascript',lambda code=code:code)
    return sha256(json.dumps({k:sha256(v).hexdigest() for k,v in modules.items()},sort_keys=True).encode()).hexdigest()


def pace_routes(routes,pace):
    # Use a separate versioned namespace on this temporary test origin.
    profile=json.loads(routes['/profile'][1]())
    version=sha256(json.dumps(profile['files'],sort_keys=True).encode()).hexdigest()
    profile.update(pace=pace,assetVersion=version)
    routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
    for path in list(routes):
        if path.startswith('/asset/'):
            routes['/asset/'+version+'/'+path[7:]]=routes.pop(path)
    for module in ['play-pacing','r2/pacing','r2/transport']:
        path='web/'+module+'.mjs'
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)


def check_worker(assets,enabled):
    worker=assets.get('ioWorker')
    require(bool(worker)==enabled,'unexpected page worker')
    if enabled:
        require(worker['transferred']==assets['received'] and worker['errors']==0 and
                worker.get('cancelled',0)==worker['pending']==0 and
                worker['responses']==worker['requests']>0,'page worker transfer mismatch')


def pair(image,chrome,key,*,walk=None,modules=None,pace=None,io_worker=None,io_window=None):
    wasm=(walk or ROOT/'build/post')/'oblivion.wasm'
    sha=digest(wasm)
    manifest=json.loads((wasm.parent/'objects.json').read_bytes())
    require(sha==manifest['wasm']['sha256'],'stale Wasm')
    if walk:
        compare_objects(json.loads((ROOT/'build/post/objects.json').read_bytes()),manifest)
    with TemporaryDirectory() as tmp:
        info=dungeon_checkpoint(ROOT/'build/passage-cache',tmp,key,gate=True)
        checkpoint=subprocess.check_output(['node','--input-type=module','-e',SLOTS,str(Path(tmp)/'probe.sqlite')])
    events=[]
    runs=[]
    start=ended=None
    def launched(launch,pid):
        nonlocal start,ended
        start,ended=monotonic_ns(),None
        print('warm' if launch else 'cold',flush=True)

    def received():
        nonlocal ended
        ended=monotonic_ns()

    def observe(path,n):
        events.append((monotonic_ns(),path,n))

    def finish(raw):
        require(ended is not None and ended>=start,'missing result arrival')
        elapsed=(ended-start)//1_000_000
        data=json.loads(raw)
        require('error' not in data,raw[:1700])
        if io_worker is not None:
            check_worker(data['assets'],io_worker)
            if io_window==3:
                stats=data['assets']['readWindow']
                require(stats['width']==3 and stats['batches']>=stats['overlapped']>0 and
                        data['assets']['ioWorker']['peak']>=2,'no overlapping worker page misses')
        metrics=bandwidth(events,data['assets']['received'])
        events.clear()
        row=verify(data,sha,info['build'])
        keys=('browser','quickBytes','sizes','music','clock','phases','timing','movement','assets',
              'images','frames','intervals','before','after','fallback','walkPrograms')
        require(len(row['walkPrograms'])==len(row['intervals']) and min(row['walkPrograms'])>0,
                'missing exterior draw samples')
        runs.append(dict(wallMs=elapsed,traffic=metrics,**{k:row[k] for k in keys}))
        print(elapsed,metrics,row['timing'],flush=True)

    with open_source(image,image=True) as source:
        routes=server_routes(source,escape_path(image),checkpoint,False)
        if pace:
            pace_routes(routes,pace)
        if io_worker is not None:
            profile=json.loads(routes['/profile'][1]())
            profile['ioWorker']=io_worker
            if io_window:
                profile['ioWindow']=io_window
            routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
            for name in ['worker-assets','page-worker','play-pacing','r2/transport','r2/pacing']:
                path='web/'+name+'.mjs'
                routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
        module_sha=freeze_modules(routes,modules if modules is not None else {})
        def restart(raw,_sizes):
            finish(raw)
            profile=json.loads(routes['/profile'][1]())
            profile['warm']=True
            routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
        raw,_=check_browser(wasm,chrome,routes=routes,expected=None,timeout=600,autoplay=True,
                            restart=restart,cache_probe=observe,on_launch=launched,on_result=received,
                            max_result_bytes=2500000)
        finish(raw)
    require(digest(wasm)==sha,'build changed during comparison')
    cold,warm=runs
    require(cold['traffic']['wasmBytes']==wasm.stat().st_size and
            warm['traffic']['servedFromCache']>0 and cold['quickBytes']==warm['quickBytes'],
            'missing cold load or warm reuse')
    if pace:
        for r in runs:
            stats=r['assets']['pace']
            require(stats['profile']==pace and stats['cancelled']==0 and
                    stats['arrived']+stats['cachedBytes']==r['traffic']['logicalBytes'] and
                    stats['requested']==stats['arrived'] and stats['requestPeak1s']<=stats['rate']+262144,
                    'unexpected paced asset accounting')
        require(warm['assets']['pace']['cacheHits']>0,'no direct HTTP cache reuse')
    return dict(wasmSha256=sha,moduleSha256=module_sha,sourceWasm=key,
                wallClock='Chrome launch to receipt of /result',cold=cold,warm=warm)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--report',action='store_true')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--pace',choices=['economy','balanced','fast'],help='limit the rate of asset page requests')
    mode.add_argument('--compare-window',action='store_true',help='compare serial and bounded worker reads')
    mode.add_argument('--compare-io',action='store_true',help='move cache misses to a dedicated worker')
    mode.add_argument('--io-first',action='store_true',help='repeat the worker comparison with the second worker first')
    mode.add_argument('--compare-walk',type=Path,metavar='DIR',help='compare build/post with a matching walk build')
    args=parser.parse_args()
    config=Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm
    if args.compare_window:
        modules={}
        result={f'pages{n}':pair(*config,modules=modules,io_worker=True,io_window=n) for n in (1,3)}
        require(result['pages1']['wasmSha256']==result['pages3']['wasmSha256'],'build changed during comparison')
        if args.report:
            (REPORT/'exterior-page-window-local.json').write_text(json.dumps(result,indent=2)+'\n')
    elif args.compare_io or args.io_first:
        modules={}
        result={}
        for enabled in (args.io_first,not args.io_first):
            result['candidate' if enabled else 'baseline']=pair(*config,modules=modules,io_worker=enabled)
        require(result['baseline']['wasmSha256']==result['candidate']['wasmSha256'],'build changed during comparison')
        if args.report:
            name='exterior-io-first-local.json' if args.io_first else 'exterior-io-worker-local.json'
            (REPORT/name).write_text(json.dumps(result,indent=2)+'\n')
    elif args.pace:
        result=pair(*config,pace=args.pace)
        if args.report:
            (REPORT/f'exterior-pace-{args.pace}-local.json').write_text(json.dumps(result,indent=2)+'\n')
    elif args.compare_walk:
        modules={}
        result=dict(baseline=pair(*config,modules=modules),candidate=pair(*config,walk=args.compare_walk,modules=modules))
        require(result['baseline']['wasmSha256']==digest(ROOT/'build/post/oblivion.wasm'),
                'baseline changed during comparison')
        if args.report:
            (REPORT/f"walk-chrome-{result['candidate']['wasmSha256'][:12]}-local.json").write_text(json.dumps(result,indent=2)+'\n')
    else:
        for index in range(1,4):
            result=pair(*config)
            if args.report:
                (REPORT/f'exterior-cache-{index}-local.json').write_text(json.dumps(result,indent=2)+'\n')
