"""Identify cold blocks inside the measured late-frame dispatch surge."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.play_dispatch import selection
from tools.perf.walk_cpu import graph


def instrument(routes,*,ordinary=False):
    module='ordinary_blocks' if ordinary else 'spike_blocks'
    sampler='ordinaryBlocks' if ordinary else 'lateBlocks'
    for script in ('scene_blocks',module):
        path='/tools/perf/'+script+'.mjs'
        routes[path]=('text/javascript',(ROOT/path[1:]).read_bytes)
    def edit(file,changes):
        path='/tests/host/'+file+'.mjs'
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'spike block marker '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())
    edit('save_scene',[('samples=await soak({rt,','samples=await soak({blockDriver:route.driver,rt,')])
    edit('exterior_soak',[
        ('export async function soak({rt,',f"""import {{{sampler}}} from '/tools/perf/{module}.mjs';
export async function soak({{blockDriver,rt,"""),
        ('const samples=[];', f'const samples=[],blocks={sampler}(blockDriver);'),
        ('    programs=0;', '    blocks.present(frame,at-start,at-previous,programs);\n    programs=0;'),
        ('yieldMs:parked});','yieldMs:parked,blocks:blocks.result()});'),
        ('    trial?.restore();','    blocks.restore();\n    trial?.restore();')])
    return routes


def analyze(peak,hot,known):
    rows=peak['counts']
    require(peak['threshold']==80000 and peak['period']==128 and peak['entries']>peak['threshold']
            and 91000<peak['elapsed']<120000 and peak['ms']>100 and peak['draws']>0
            and 0<len(rows)<=32000 and all(len(r)==3 and all(type(n) is int and n>=0 for n in r)
                and r[1]+r[2]>0 for r in rows),'invalid spike block histogram')
    pcs=[pc for pc,_,_ in rows]
    n=peak['samples']
    require(sorted(set(pcs))==pcs and set(pcs)<=known and n>0 and
            sum(r[1] for r in rows)==(n+1)//2 and sum(r[2] for r in rows)==n//2,
            'missing or duplicate spike samples')
    cold=[r for r in rows if r[0] not in hot]
    ranked=sorted(cold,key=lambda r:(-r[1],r[0]))
    return dict(distinct=len(rows),cold=len(cold),coldSamples=sum(a+b for _,a,b in cold),
                topCold=ranked[:20],coverage=[dict(minimum=t,blocks=sum(a>=t for _,a,b in cold),
                    held=sum(b for _,a,b in cold if a>=t)) for t in (8,16,32,64,128)])


def run(image,chrome,key,build):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        data=exterior.check(image,chrome,key,soak=120,dispatch=build,poll_soak=True,frame_io=True)['reload']
    rows=data['soak']
    peak=rows[-1]['blocks']
    demand=next((r for r in rows[-1]['demand']['rows'] if r[0]==peak['frame']),None)
    require(demand and abs(demand[1]-1000*peak['ms'])<=1,'missing matching spike frame')
    source=ROOT/'generated/post'
    m=json.loads((source/'manifest.json').read_bytes())
    digest=sha(source/'source-map.json')
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    hot=selection(tuple(int(k,16) for k in m['sceneRegions']),digest,reports)
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    require(data['wasmSha256']==pins['pair-store-single'] and len(hot)==9042,'wrong store build')
    known=graph(source,{pc for pc,_,_ in peak['counts']})
    return dict(wasm=data['wasmSha256'],sourceMap=digest,browser=data['browser'],
                movement=data['movement'],musicUnderruns=data['music']['underruns'],
                peak=peak,demand=demand,summary=analyze(peak,set(hot),known.keys()))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as stream:
        stream.write(json.dumps(result,indent=2)+'\n')
    print(result['summary'])
