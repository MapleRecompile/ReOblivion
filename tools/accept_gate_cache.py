"""Compare independent cold/warm Chrome launches from the same private gate ESS."""
import argparse
import json
import os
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


def pair(image,chrome,key):
    wasm=ROOT/'build/post/oblivion.wasm'
    sha=digest(wasm)
    require(sha==json.loads((wasm.parent/'objects.json').read_bytes())['wasm']['sha256'],'stale Wasm')
    with TemporaryDirectory() as tmp:
        info=dungeon_checkpoint(ROOT/'build/passage-cache',tmp,key,gate=True)
        checkpoint=subprocess.check_output(['node','--input-type=module','-e',SLOTS,str(Path(tmp)/'probe.sqlite')])
    events=[]
    runs=[]
    start=None
    def launched(launch,pid):
        nonlocal start
        start=monotonic_ns()
        print('warm' if launch else 'cold',flush=True)

    def observe(path,n):
        events.append((monotonic_ns(),path,n))

    def finish(raw):
        elapsed=(monotonic_ns()-start)//1_000_000
        data=json.loads(raw)
        require('error' not in data,raw[:1700])
        metrics=bandwidth(events,data['assets']['received'])
        events.clear()
        row=verify(data,sha,info['build'])
        keys=('browser','quickBytes','sizes','music','clock','phases','timing','movement','assets',
              'images','frames','before','after','fallback')
        runs.append(dict(wallMs=elapsed,traffic=metrics,**{k:row[k] for k in keys}))
        print(elapsed,metrics,row['timing'],flush=True)

    with open_source(image,image=True) as source:
        routes=server_routes(source,escape_path(image),checkpoint,False)
        def restart(raw,_sizes):
            finish(raw)
            profile=json.loads(routes['/profile'][1]())
            profile['warm']=True
            routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
        raw,_=check_browser(wasm,chrome,routes=routes,expected=None,timeout=600,autoplay=True,
                            restart=restart,cache_probe=observe,on_launch=launched,max_result_bytes=2500000)
        finish(raw)
    require(digest(wasm)==sha,'build changed during comparison')
    cold,warm=runs
    require(cold['traffic']['wasmBytes']==wasm.stat().st_size and
            warm['traffic']['servedFromCache']>0 and cold['quickBytes']==warm['quickBytes'],
            'missing cold load or warm reuse')
    return dict(wasmSha256=sha,sourceWasm=key,cold=cold,warm=warm)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    for index in range(1,4):
        result=pair(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm)
        if args.report:
            (REPORT/f'exterior-cache-{index}-local.json').write_text(json.dumps(result,indent=2)+'\n')
