"""Run the playable manager, actual game worker and synthetic ESS/ESP fixtures in a disposable browser."""
import argparse
import json
import os
from pathlib import Path
import re
import secrets
from tempfile import TemporaryDirectory

from tools.accept_exterior import server_routes
from tools.accept_probe import check_browser
from tools.trial_routes import io_routes,pace_routes
from tools.analyze.pe import ROOT, REPORT, require
from tools.image.source import open_source
from tools.passage_cache import digest


def check(image,chrome,pace=None,io_worker=False,io_window=False,packs=None):
    require(not packs or io_window and pace in ('balanced','balanced-audio','economy','fast'),'packed mode requires pace and io-window')
    io_worker=io_worker or io_window
    wasm=ROOT/'build/post/oblivion.wasm'
    sha=digest(wasm)
    require(sha==json.loads((wasm.parent/'objects.json').read_bytes())['wasm']['sha256'],'stale Wasm')
    with open_source(image,image=True) as source,TemporaryDirectory(prefix='mod-play-') as tmp:
        routes=server_routes(source,[],b'',False)
        del routes['/checkpoint']
        if pace:
            pace_routes(routes,pace)
        config=json.loads(routes['/profile'][1]())
        config['modManager']=True
        config['backupTrial']='backup-'+secrets.token_hex(8)
        routes['/profile']=('application/json',lambda:json.dumps(config).encode())
        page=(ROOT/'web/play.html').read_bytes().replace(b'/web/play.mjs',b'/tests/host/mod_launch.mjs')
        routes['/']=('text/html; charset=utf-8',lambda:page)
        routes['/game.wasm']=('application/wasm',wasm.read_bytes)
        for name in ['play','play-worker','play-metrics','input','mods/manager','mods/config','mods/hash',
                     'mods/launch','mods/save','mods/plugin_list','mods/backups','mods/restore']:
            routes['/web/'+name+'.mjs']=('text/javascript',(ROOT/'web'/(name+'.mjs')).read_bytes)
        if io_worker:
            io_routes(routes,True,3 if io_window else 1)
        routes['/web/mods/manager.css']=('text/css',(ROOT/'web/mods/manager.css').read_bytes)
        routes['/tests/host/mod_launch.mjs']=('text/javascript',(ROOT/'tests/host/mod_launch.mjs').read_bytes)
        for name in ['sha2.js','_md.js','_u64.js','utils.js']:
            dep=ROOT/'tools/pack/worker/node_modules/@noble/hashes'/name
            routes['/vendor/'+name]=('text/javascript',dep.read_bytes)
        ranges={}
        if packs:
            from tools.accept_play_engine import engine_routes,pack_routes
            del routes['/game.wasm']
            _,ranges=engine_routes(routes,tmp)
            encoded=sum(path.stat().st_size for path in ranges.values())
            pack_routes(routes,ranges,packs,dict(catalog=0,indexes=[]))
        body,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None,timeout=240)
    result=json.loads(body)
    require('error' not in result,body[:1200])
    if packs:
        assets=[n for path,_,n in sizes if path.startswith('/packs/')]
        engine=[n for path,_,n in sizes if path.startswith('/stream/')]
        require(result.get('packsShown') and assets and engine and max(assets)<=65536 and
                sum(engine)==encoded,
                'missing compressed player handoff')
        result.update(assetRanges=len(assets),engineRanges=len(engine))
    if io_window:
        require(result['windowShown'],'missing parallel window status')
    if io_worker:
        require(result['workerShown'],'missing I/O worker metrics')
    if pace:
        require(result['paced']==pace and result['paceShown'],'missing traffic meter')
    require(result['checkedBackups']==dict(emptyReadOnly=True,latest=True,previous=True,metadata=True,
                                            unchanged=True,isolated=True,refusedOccupied=True,restoredNew=True,
                                            restoredAlias=True,raceBlocked=True),'invalid save backup or restore')
    require(result['checkedList']==dict(blockedPartial=True,isolated=True,restored=True,exportedCRLF=True),
            'invalid Plugins.txt handoff')
    require(result['checkedSave']==dict(missing=True,reordered=True,extra=True,disabled=True,
                                        rechecked=True,matched=True),'invalid save comparison')
    require(result['restored'] and result['blockedChanged'] and result['playerVisible'] and
            result['plugins']==['Oblivion.esm','Second.esp','Sample.esp'] and
            re.fullmatch('[0-9a-f]{64}',result['fingerprint']) and sha==digest(wasm),'unexpected mod launch')
    return dict(mode='Chrome, synthetic directory, ESS and Plugins.txt, isolated saves, first game Present',
                wasmSha256=sha,**result)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--packs',type=Path,help='disable raw asset and Wasm routes')
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--io-worker',action='store_true')
    parser.add_argument('--io-window',action='store_true',help='test worker with three-page window')
    parser.add_argument('--pace',choices=['economy','balanced','balanced-recovery','balanced-audio','fast'])
    args=parser.parse_args()
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.pace,args.io_worker,args.io_window,args.packs)
    if args.report:
        name=f'mod-manager-{args.pace}-local.json' if args.pace else 'mod-manager-local.json'
        if args.io_window:
            name=name.replace('-local','-io3-local')
        elif args.io_worker:
            name=name.replace('-local','-io-local')
        if args.packs:
            name=name.replace('-local','-packed-local')
        (REPORT/name).write_text(json.dumps(result,indent=2)+'\n')
    print(result)
