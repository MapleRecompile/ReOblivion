"""Restart Chrome on one temporary origin and check actual OPFS reuse at first Present."""
import argparse
import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.accept_exterior import check_resident,server_routes
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.image.source import open_source
from tools.passage_cache import digest
from tools.trial_routes import check_worker,io_routes,pace_routes


# Snapshot only the local pack endpoints for the range-counting probe.
PACK="""import {writeFile} from 'node:fs/promises';
import {join} from 'node:path';
import {playBuild} from './tools/play_build.mjs';
import {playEngine} from './tools/play_engine.mjs';
const root=process.cwd(),path=name=>join(process.argv[1],name);
const {acquire}=await playBuild(root),read=playEngine(acquire,root);
const release=(await read('/stream/release.json')).bytes;
const catalog=(await read('/stream/catalog/'+JSON.parse(release).catalog+'.json')).bytes;
await writeFile(path('release.json'),release);
await writeFile(path('catalog.json'),catalog);
for (const name of ['zstd.mjs','zstd.wasm']) await writeFile(path(name),(await read('/vendor/'+name)).bytes);
for (const [id,total] of JSON.parse(catalog).objects) {
  const chunks=[];
  for (let at=0;at<total;at+=131072) {
    const {bytes}=await read('/stream/engine/'+id+'.pack','bytes='+at+'-'+(Math.min(at+131072,total)-1));
    chunks.push(bytes);
  }
  await writeFile(path(id+'.pack'),Buffer.concat(chunks));
}"""


def validate(body,sizes,release,pace,warm,io_window=False):
    result=json.loads(body)
    require('error' not in result,body[:800])
    check_worker(result,io_window)
    check_resident({'assets':result},io_window)
    if io_window:
        disk=result['pace']['disk']
        require(disk['available'] and disk['invalid']==disk['dropped']==disk['evicted']==0 and
                disk['bytes']==(result['received'] if warm else 0) and
                disk['hits']==(result['ioWorker']['responses'] if warm else 0),
                'unexpected persistent page reuse '+str(disk))
        window=result['readWindow']
        require(window['width']==3 and window['batches']>=window['overlapped']>0 and
                2<=result['ioWorker']['peak']<=3,'missing concurrent resource reads')
    stats=result['pace']
    engine=stats['engine']
    amount=sum(length for _,_,length in sizes)
    rate={'economy':524288,'balanced':2097152,'fast':4194304}[pace]
    burst=65536 if pace=='economy' else 262144
    largest=max((length for _,_,length in sizes),default=0)
    require(result['frames']>=1 and result['received']>0 and stats['profile']==pace and
            engine['raw']==release['wasmBytes'] and 0<engine['encoded']<engine['raw'] and
            engine['requested']==512+release['catalogBytes']+amount and
            engine['cached']==(engine['encoded'] if warm else 0) and
            amount==(0 if warm else engine['encoded']),'unexpected engine reuse')
    require(largest<=min(burst,131072) and stats['rate']==rate and
            stats['requestPeak1s']<=rate+burst and stats['peakFlight']<=2*burst and
            stats['cancelled']==0 and stats['requested']==stats['arrived'] and
            result['pageNetworkBytes']==stats['arrived']-engine['requested'] and
            stats['arrived']+stats['cachedBytes']+stats.get('disk',{}).get('bytes',0)==
            result['received']+engine['requested'],
            'inconsistent shared page and engine budget')
    return dict(result,ranges=len(sizes),largest=largest)


def check(image,chrome,pace,io_window=False):
    with TemporaryDirectory(prefix='play-engine-') as tmp,open_source(image,image=True) as source:
        directory=Path(tmp)
        subprocess.run(['node','--input-type=module','-e',PACK,tmp],cwd=ROOT,check=True,timeout=120)
        release=json.loads((directory/'release.json').read_bytes())
        require(release['wasmSha256']==digest(ROOT/'build/post/oblivion.wasm'),'stale engine')
        catalog=json.loads((directory/'catalog.json').read_bytes())
        ranges={f'/stream/engine/{key}.pack':directory/(key+'.pack') for key,_,_ in catalog['objects']}
        routes=server_routes(source,[],b'',False)
        del routes['/checkpoint']
        pace_routes(routes,pace)
        if io_window:
            io_routes(routes,True,3)
            routes['/web/play-page-cache.mjs']=('text/javascript',(ROOT/'web/play-page-cache.mjs').read_bytes)
        mode=pace+'-io3' if io_window else pace
        page=(f'<!doctype html><canvas width="640" height="480"></canvas><script>location.hash="{mode}"</script>'
              '<script type=module src="/tests/host/engine_launch.mjs"></script>').encode()
        routes['/']=('text/html',lambda:page)
        routes['/stream/release.json']=('application/json',(directory/'release.json').read_bytes)
        routes[f"/stream/catalog/{release['catalog']}.json"]=('application/json',(directory/'catalog.json').read_bytes)
        for name,mime in [('zstd.mjs','text/javascript'),('zstd.wasm','application/wasm')]:
            routes['/vendor/'+name]=(mime,(directory/name).read_bytes)
        for name in ['sha2.js','_md.js','_u64.js','utils.js']:
            routes['/vendor/'+name]=('text/javascript',(ROOT/'tools/pack/worker/node_modules/@noble/hashes'/name).read_bytes)
        for name in ['tests/host/engine_launch','web/play-worker','web/play-metrics','web/play-engine',
                     'web/r2/engine','web/r2/zstd','web/r2/engine_cache','web/mods/hash']:
            routes['/'+name+'.mjs']=('text/javascript',(ROOT/(name+'.mjs')).read_bytes)
        report=dict(mode='Chrome restart, temporary origin, no HTTP page cache, first Present',
                    wasmSha256=release['wasmSha256'])
        def restart(body,sizes):
            report['cold']=validate(body,sizes,release,pace,False,io_window)
        body,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None,timeout=360,restart=restart)
        report['warm']=validate(body,sizes,release,pace,True,io_window)
        return report


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--pace',choices=['economy','balanced','fast'],default='balanced')
    parser.add_argument('--io-window',action='store_true',help='compile on the page Worker and read up to three pages')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.pace,args.io_window)
    if args.report:
        mode=args.pace+'-io3' if args.io_window else args.pace
        (REPORT/f'play-engine-{mode}-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result))
