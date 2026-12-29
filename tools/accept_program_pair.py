"""Check the observed SM2 pair with synthetic data or a fresh local guest draw."""
import argparse
import os
import subprocess
import json
from hashlib import sha256
from pathlib import Path

from tools.accept_graphics import PAGE
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.build_client import sha
from tools.image.resources import sdp_ranges
from tools.image.source import open_source


def check(image,chrome,report,replay=False,next_pair=False):
    stage_name='scene-pass' if next_pair else 'shader-parameters'
    trace=json.loads((REPORT/f'{stage_name}-local-trace.json').read_bytes())
    draw=trace['stop']['draw']
    pipeline=ROOT.parent/'v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js'
    baseline=json.loads((REPORT/'shaders-v86-offline.json').read_bytes())
    script=pipeline.read_bytes()
    require(sha256(script).hexdigest()==baseline['translatorSha256'],'wrong translator')
    routes={'/':('text/html',lambda:PAGE),'/d9wg.js':('text/javascript',lambda:script),
            '/draw':('application/json',lambda:json.dumps(draw).encode())}
    routes['/texture.mjs']=('text/javascript',(ROOT/'web/gpu/texture.mjs').read_bytes)
    if replay:
        result=subprocess.run(['node','tools/trace.mjs','build/post','generated/post/initializers/initializers.json',
            '--trace-forms','--unregistered-graph','--trace-new-game','--no-world-fx','--replay-strip'],
            cwd=ROOT,env={**os.environ,'REOBLIVION_IMAGE':str(image.resolve())},
            stdout=subprocess.PIPE,check=True)
        packet=json.loads(result.stdout)
        require(packet['wasmSha256']==sha(ROOT/'build/post/oblivion.wasm') and packet['hashes']==[
            draw['shaders'][k]['sha256'] for k in ['vs','ps']],'replay build or shaders changed')
        strip=packet['strip']
        expected=json.loads((REPORT/'program-strip-local-trace.json').read_bytes())['frames']['programStrip']
        for row in expected['images']:
            if isinstance(row['format'],str):
                row['format']=int(row['format'],16)
        require(strip==expected and strip['offscreen'] and strip['viewport']==[0,0,640,480,0,1],
                'replay resource or viewport change')
        routes['/strip']=('application/json',lambda:json.dumps(packet).encode())
        routes['/draw']=('application/json',lambda:json.dumps(dict(draw,replay=True)).encode())
    files={'worker.mjs':'tests/host/program_pair.mjs','shaders.mjs':'web/gpu/shaders.mjs',
           'programmable.mjs':'web/gpu/programmable.mjs'}
    for route,name in files.items():
        routes['/'+route]=('text/javascript',(ROOT/name).read_bytes)
    records={}
    with open_source(image,image=True) as source:
        path=next(p for p in source.files if p.lower()=='data/shaders/shaderpackage002.sdp')
        spans=list(sdp_ranges(source,path))
        for stage,index in ([('vs',428),('ps',460)] if next_pair else [('vs',70),('ps',193)]):
            offset,length=spans[index]
            data=source.read_at(path,offset,length)
            digest=sha256(data).hexdigest()
            require(digest==draw['shaders'][stage]['sha256'],'shader mismatch')
            records[stage]=dict(index=index,sha256=digest)
            if next_pair and stage=='vs':
                require(source.read_at(path,*spans[390])==data,'expected identical vertex bytecode')
                records[stage]['alsoMatches']=[390]
            routes['/'+stage]=('application/octet-stream',lambda data=data:data)
    body,_=check_browser(None,chrome,routes=routes,expected=None)
    result=json.loads(body)
    require('error' not in result,body)
    require(result['modules']==2 and result.get('batchMatched') is True and result.get('mergeMatched') is True,body)
    if replay:
        require(result['primitives']==109 and 0<result['changedPixels']<640*480,body)
    else:
        require(result['storedCenter']==result['center']==result['splitCenter']==result['listCenter']==result['fartherPassed']=='ffff0000' and
                result['outside']==result['alphaRejected']==result['unequal']=='ff0000ff' and result['additive']=='ffff00ff',body)
        if not next_pair:
            require(result['biased']==['ff0000ff','ffff0000'] and result['cubeSwitch']==result['biased']*2,body)
    require(result['layout']==[dict(slot=0,arrayStride=72,attributes=[
        dict(shaderLocation=i,offset=offset,format='float32x2' if i==4 else 'float32x3')
        for i,offset in enumerate([0,48,60,12,40])])],'unexpected semantic layout')
    result.update(records=records,translatorSha256=baseline['translatorSha256'],
                  wasmSha256=packet['wasmSha256'] if replay else trace['wasmSha256'],syntheticInputs=not replay,
                  sources={name:sha(ROOT/name) for name in files.values()})
    if report:
        name='scene-pass-pair.json' if next_pair else 'program-replay.json' if replay else 'program-pair.json'
        (REPORT/name).write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
    print(json.dumps(result))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image',type=Path,required=True)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--report',action='store_true')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--replay',action='store_true')
    mode.add_argument('--next-pair',action='store_true',help='Link the shaders reached after 43 scene draws')
    args=parser.parse_args()
    check(**vars(args))
