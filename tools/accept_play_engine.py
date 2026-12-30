"""Restart Chrome on one temporary origin and check actual OPFS reuse at first Present."""
import argparse
import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.accept_exterior import check_asset_catalog,check_resident,server_routes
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
const {acquire}=await playBuild(root,process.argv[2]),read=playEngine(acquire,root);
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


def validate(body,sizes,release,pace,warm,io_window=False,metadata=None):
    result=json.loads(body)
    require('error' not in result,body[:800])
    check_worker(result,io_window)
    check_resident({'assets':result},io_window)
    if metadata is not None:
        stats=result['pace']['packed']
        disk=stats['disk']
        files=[entry for entry in sizes if entry[0].startswith('/packs/')]
        sizes=[entry for entry in sizes if entry[0].startswith('/stream/')]
        payload=sum(n for _,_,n in files)
        index=sum(metadata['indexes'])
        catalog=metadata['catalog']
        check_asset_catalog(metadata,disk,warm)
        require(io_window and not stats['inFlight'] and stats['cachedBytes']<=8<<20 and
                result['pageNetworkBytes']==catalog+index+payload and
                ((disk['restoredPages']>0 and disk['restoredIndexes']>0) if warm else
                 (files and index>0 and not disk['restoredPages'] and not disk['restoredIndexes'])),
                'invalid compressed page traffic '+str(dict(warm=warm,reported=result['pageNetworkBytes'],
                    catalog=catalog,index=index,payload=payload,stats=stats)))
        result['assetRanges']=dict(count=len(files),largest=max((n for _,_,n in files),default=0),
                                   payload=payload,index=index,catalog=catalog)
    elif io_window:
        disk=result['pace']['disk']
        require(disk['available'] and disk['queued']==disk['invalid']==disk['dropped']==disk['evicted']==0 and
                disk['bytes']==(result['received'] if warm else 0) and
                disk['hits']==(result['ioWorker']['responses'] if warm else 0),
                'unexpected persistent page reuse '+str(disk))
    if io_window:
        require(result.get('flushMs',-1)>=0,'missing page cache flush')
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
            (metadata is not None or stats['arrived']+stats['cachedBytes']+stats.get('disk',{}).get('bytes',0)==
             result['received']+engine['requested']),
            'inconsistent shared page and engine budget')
    return dict(result,ranges=len(sizes),largest=largest)


def pack_routes(routes,ranges,directory,metadata):
    from tools.pack.assets import GROUPS
    for name in ('packs.json', 'packs-sound.json', 'packs-sound-compact.json', 'packs-sound-rice.json'):
        release=json.loads((REPORT/name).read_bytes())
        if (directory/'catalog'/(release['catalog']+'.json')).exists():
            break
    else:
        raise ValueError('missing verified N0 catalog')
    profile=json.loads(routes['/profile'][1]())
    metadata['catalogBytes']=release['catalogBytes']
    profile['packed']={k:release[k] for k in ('catalog','catalogBytes')}
    routes['/profile']=('application/json',lambda:json.dumps(profile).encode())
    for key in list(routes):
        if key.startswith('/asset/'):
            del routes[key]
    for name in ('play-packed','r2/assets','r2/page_cache','r2/sound_rice'):
        routes[f'/web/{name}.mjs']=('text/javascript',(ROOT/f'web/{name}.mjs').read_bytes)
    catalog=directory/'catalog'/(release['catalog']+'.json')
    require(digest(catalog)==release['catalog'],'wrong asset catalog')
    def manifest(path,is_index):
        data=path.read_bytes()
        if is_index:
            metadata['indexes'].append(len(data))
        else:
            metadata['catalog']+=len(data)
        return data
    routes['/packs/catalog/'+catalog.name]=('application/json',lambda:manifest(catalog,False))
    for file in json.loads(catalog.read_bytes())['files']:
        for key in file['indexes']:
            routes['/packs/index/'+key+'.bin']=('application/octet-stream',
                lambda p=directory/'index'/(key+'.bin'):manifest(p,True))
    for group in GROUPS:
        for path in (directory/'assets'/group).glob('*.pack'):
            if len(path.stem)==64 and all(c in '0123456789abcdef' for c in path.stem):
                ranges[f'/packs/assets/{group}/{path.name}']=path


def engine_routes(routes,tmp,dispatch=None):
    directory=Path(tmp)
    subprocess.run(['node','--input-type=module','-e',PACK,tmp,*([str(dispatch)] if dispatch else [])],cwd=ROOT,check=True,timeout=120)
    release=json.loads((directory/'release.json').read_bytes())
    require(release['wasmSha256']==digest((dispatch or ROOT/'build/post')/'oblivion.wasm'),'stale engine')
    catalog=json.loads((directory/'catalog.json').read_bytes())
    ranges={f'/stream/engine/{key}.pack':directory/(key+'.pack') for key,_,_ in catalog['objects']}
    routes['/stream/release.json']=('application/json',(directory/'release.json').read_bytes)
    routes[f"/stream/catalog/{release['catalog']}.json"]=('application/json',(directory/'catalog.json').read_bytes)
    for name,mime in [('zstd.mjs','text/javascript'),('zstd.wasm','application/wasm')]:
        routes['/vendor/'+name]=(mime,(directory/name).read_bytes)
    for name in ['sha2.js','_md.js','_u64.js','utils.js']:
        routes['/vendor/'+name]=('text/javascript',(ROOT/'tools/pack/worker/node_modules/@noble/hashes'/name).read_bytes)
    for name in ['tests/host/engine_launch','web/play-worker','web/play-metrics','web/play-engine',
                 'web/r2/engine','web/r2/zstd','web/r2/engine_cache','web/mods/hash']:
        routes['/'+name+'.mjs']=('text/javascript',(ROOT/(name+'.mjs')).read_bytes)
    return release,ranges


def check(image,chrome,pace,io_window=False,packs=None,dispatch=None):
    require(not packs or io_window,'packs require --io-window')
    with TemporaryDirectory(prefix='play-engine-') as tmp,open_source(image,image=True) as source:
        routes=server_routes(source,[],b'',False)
        del routes['/checkpoint']
        release,ranges=engine_routes(routes,tmp,dispatch)
        pace_routes(routes,pace)
        if io_window:
            io_routes(routes,True,3)
            routes['/web/play-page-cache.mjs']=('text/javascript',(ROOT/'web/play-page-cache.mjs').read_bytes)
        mode=pace+'-io3' if io_window else pace
        metadata=None
        if packs:
            mode+='-packed'
            metadata=dict(catalog=0,indexes=[])
            pack_routes(routes,ranges,packs,metadata)
        page=(f'<!doctype html><canvas width="640" height="480"></canvas><script>location.hash="{mode}"</script>'
              '<script type=module src="/tests/host/engine_launch.mjs"></script>').encode()
        routes['/']=('text/html',lambda:page)
        # Stop the diagnostic producer at the same Present that we measure.
        # Otherwise the game can begin a second frame (including another
        # index request) before the main thread receives the first message.
        worker='/web/play-worker.mjs'
        code=routes[worker][1]().decode()
        marker='      if (swapped || now-lastYield>16) {'
        require(code.count(marker)==1,'player loop changed')
        # Let the page record the first Present before waiting on writes.
        # Terminating the Worker here could discard the last queued pages.
        stop="""      if (row?.frames) {
        if (source.flushPages) {
          await source.flushPages();
          postMessage({pagesFlushed:true,pace:source.stats().pace});
        }
        return;
      }
"""
        snapshot=code.replace(marker,stop+marker).encode()
        routes[worker]=('text/javascript',lambda:snapshot)
        report=dict(mode='Chrome restart, temporary origin, no HTTP page cache, first Present',
                    wasmSha256=release['wasmSha256'])
        def restart(body,sizes):
            report['cold']=validate(body,sizes,release,pace,False,io_window,metadata)
            if metadata:
                metadata.update(catalog=0,indexes=[])
        body,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None,timeout=360,restart=restart)
        report['warm']=validate(body,sizes,release,pace,True,io_window,metadata)
        return report


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--pace',choices=['economy','balanced','fast'],default='balanced')
    parser.add_argument('--io-window',action='store_true',help='compile on the page Worker and read up to three pages')
    parser.add_argument('--packs',type=Path,help='mount a verified N0 pack directory and remove raw asset routes')
    parser.add_argument('--dispatch',type=Path,help='verify and pack this standalone dispatch build')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.pace,args.io_window,args.packs,args.dispatch)
    if args.report:
        mode=args.pace+'-io3' if args.io_window else args.pace
        if args.packs:
            mode+='-packed'
        if args.dispatch:
            mode+='-'+result['wasmSha256'][:12]
        (REPORT/f'play-engine-{mode}-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result))
