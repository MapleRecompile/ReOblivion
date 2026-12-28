"""Cold and warm WebGPU comparisons isolating the unit_table driver change."""
import argparse
import json
import os
from pathlib import Path

from tools.accept_gate_cache import pair
from tools.analyze.pe import ROOT, require
from tools.passage_cache import digest
from tools.trial_routes import compare_objects


def verify(post,baseline,trial):
    # Apply both original walk checks separately. The additional restriction
    # excludes changing region membership between these two walk builds.
    compare_objects(post,baseline)
    compare_objects(post,trial)
    def rows(m):
        return {r['source']:r['sha256'] for r in m['objects']}
    a,b=rows(baseline),rows(trial)
    require({k for k in a if a[k]!=b[k]}=={'driver.cpp'},'expected only driver.cpp to change')


def run(image,chrome,key,baseline,candidate,reverse=False):
    folders={'baseline':baseline,'candidate':candidate}
    post=json.loads((ROOT/'build/post/objects.json').read_bytes())
    manifests={name:json.loads((path/'objects.json').read_bytes()) for name,path in folders.items()}
    verify(post,manifests['baseline'],manifests['candidate'])
    result={}
    modules={}
    for name in reversed(folders) if reverse else folders:
        print(name,flush=True)
        result[name]=pair(image,chrome,key,walk=folders[name],modules=modules)
    for name,folder in folders.items():
        require(result[name]['wasmSha256']==manifests[name]['wasm']['sha256']==digest(folder/'oblivion.wasm'),
                'walk module changed during comparison')
    require(result['candidate']['moduleSha256']==result['baseline']['moduleSha256'],'different client scripts')
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--baseline',type=Path,required=True)
    cli.add_argument('--candidate',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--reverse',action='store_true')
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a new report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,
               args.baseline,args.candidate,args.reverse)
    with args.output.open('x') as output:
        output.write(json.dumps(result,indent=2)+'\n')
