"""Compare whole passes with virtual calls on the same scalar-batched player."""
import argparse
import hashlib
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import lookup_soak, quick_soak, scalar_sidecar, scalar_sidecar_soak
from tools.perf.play_compact import SIDECAR

CONTROL='895a29cfee4dc46be2b2742950b66ee3fe69a624c78827b3cd1f6cb1ae7a4d43'


def install(routes,trial):
    # Keep the real single Wasm run() as the helper import for BOTH choices.
    # Only change the guest lookup switch, once between consecutive Presents.
    scalar_sidecar_soak.instrument(routes,trial,60,False)
    lookup_soak.instrument(routes)
    name=lookup_soak.SOAK
    mime,read=routes[name]
    code=read().decode()
    for old,new in [
        ('const kernels={A:false,B:true};','const kernels={A:1,B:0};'),
        ('run=kernels[pattern[++index%pattern.length]];',
         'run=kernels[pattern[++index%pattern.length]]; w.lookup_select(run);'),
        ('      run=kernels[pattern[0]];','      run=kernels[pattern[0]]; w.lookup_select(run);'),
        ('driver.run=w.run;','driver.run=w.run; w.lookup_select(run);'),
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         'const polls=batchPoll(rt);'),
        ('    enabled:()=>run,',''),
    ]:
        require(code.count(old)==1,'unexpected sidecar frame implementation')
        code=code.replace(old,new)
    require(code.count('w.lookup_select(run);')==3,'missing lookup mode reset')
    routes[name]=(mime,lambda:code.encode())


def check(image,chrome,key,build):
    require(quick_soak.digest(build/'oblivion.wasm')==CONTROL,'wrong control build')
    with TemporaryDirectory() as tmp:
        host=Path(tmp)
        require(hashlib.sha256(scalar_sidecar.prepare(host)).hexdigest()==SIDECAR,'wrong helper')
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host)):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==CONTROL,'changed control build')
    samples=data['reload']['soak']
    for prev,cur in zip(samples,samples[1:]):
        entries=cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle']
        require(0<cur['sideCalls']-prev['sideCalls']<=entries==sum(r[1] for r in cur['paired']['rows']),
                'inconsistent scalar entries')
    orders=quick_soak.order_summaries(samples,False)
    hits=lookup_soak.summarize(samples)
    require(all(c['frames']==orders[k]['A']['n'] and c['eight']['hits'] and c['five']['hits']
                for k,c in hits.items()),'no measured lookups')
    data['summary'].update(orders=orders,lookup=hits)
    data['sidecarSha256']=SIDECAR
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as out:
        out.write(json.dumps(result)+'\n')
    print(result['summary'])
