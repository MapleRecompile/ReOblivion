"""Measure exclusive leaf counts with the compact engine and scalar helper active."""
import argparse
import hashlib
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import quick_soak, scalar_sidecar, soak_cpu
from tools.perf.chrome_cpu import capture
from tools.perf.play_compact import SIDECAR, add_modes, continuous_runtime, engine_hash, player_env
from tools.perf.scalar_soak import SAVE

SEED=quick_soak.seed


def install(routes,host,*,profile=True,continuous=False,seconds=60):
    def replace(path,before,after):
        mime,read=routes[path]
        text=read().decode()
        require(text.count(before)==1,'changed CPU hook '+path)
        data=text.replace(before,after).encode()
        routes[path]=(mime,lambda:data)
    for name in ('runtime','startup','locals'):
        path='/web/host/'+name+'.mjs'
        routes[path]=(routes[path][0],(host/path[1:]).read_bytes)
    if continuous:
        path='/web/host/runtime.mjs'
        mime,read=routes[path]
        runtime=continuous_runtime(read().decode()).encode()
        routes[path]=(mime,lambda:runtime)
    # The acceptance watcher is still needed to navigate Continue. At soak
    # time use the same direct function import as the interactive player.
    replace('/web/host/runtime.mjs','memory:w.memory,run:w.run,advance',
            'memory:w.memory,run:w.sidecarRun,advance')
    replace(SAVE,'const rt=createRuntime(route.driver,',
            'route.driver.sidecarRun=w.run;\n    const rt=createRuntime(route.driver,')
    replace(SAVE,'samples=await soak({rt,',
            "if (!rt.sidecarActive) throw Error('missing sidecar');\n        route.driver.run=w.run;\n        samples=await soak({rt,")
    if profile:
        soak_cpu.instrument(routes)
    SEED(routes,seconds,True)


def counts(profiles):
    result={}
    for i,profile in enumerate(profiles):
        for kind,name,a,b in profile['rows']:
            if kind=='zone':
                require(len(name)==8 and all(c in '0123456789abcdef' for c in name),'invalid zone')
                key=int(name,16)
                row=result.setdefault(key,[0,0])
                require(not row[i] and a+b>0 and min(a,b)>=0,'duplicate or invalid zone')
                row[i]=a+b
    return [[k,*result[k]] for k in sorted(result)]


def run(image,chrome,key,*,timing=False,build=None,virtual=False,lookup=False,setters=False,continuous=False):
    with player_env(build,virtual=virtual,lookup=lookup,setters=setters) as env,TemporaryDirectory() as tmp:
        build=Path(env['REOBLIVION_PLAY_DISPATCH'])
        host=Path(tmp)
        require(hashlib.sha256(scalar_sidecar.prepare(host)).hexdigest()==SIDECAR,'unverified helper')
        expected=engine_hash(virtual,lookup,setters)
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host,profile=not timing,continuous=continuous)):
            if timing:
                result=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
                require(result['reload']['wasmSha256']==expected,'wrong player')
                result['sidecarSha256']=SIDECAR
                result['continuousBatch']=continuous
                return result
            data,profiles=capture(chrome,173,lambda launcher:
                quick_soak.check(image,launcher,key,build,'1920x1080',60,True))
    report=soak_cpu.summarize(data,profiles,173)
    report.update(zones=counts(profiles),sidecar=SIDECAR,continuousBatch=continuous)
    require(report['wasm']==expected and all(sum(row[i+1] for row in report['zones'])==w['hits']['zone']
            for i,w in enumerate(report['windows'])),'unexpected player profile')
    return report


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--timing',action='store_true',help='disable profiling and retain frame timings')
    cli.add_argument('--build',type=Path,help='reuse the corresponding pinned single-entry build')
    add_modes(cli)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'expected new output path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,
               timing=args.timing,build=args.build,virtual=args.virtual,lookup=args.lookup,setters=args.setters,continuous=args.continuous)
    with args.output.open('x') as f:
        f.write(json.dumps(result,separators=(',',':'))+'\n')
    if args.timing:
        print(result['summary'])
    for w in result.get('windows',[]):
        print(w['hits'],w['jsLocations'][:5])
