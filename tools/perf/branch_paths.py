"""Sample conditional heads and follow their actual exits inside the guest budget."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import ROOT, require
from tools.perf.branch_chains import report, targets
from tools.perf.walk_cpu import graph
from tools.perf.ordinary_blocks import analyze
from tools.perf.spike_blocks import instrument


def plan():
    chains=[[int(pc,16) for pc in c['pcs']] for c in report()['chains']]
    pcs={p for chain in chains for p in chain}
    rows=graph(ROOT/'generated/post',pcs)
    require(len(chains)==17 and len(pcs)==56,'unexpected conditional selection')
    return [[[pc,*targets(rows[pc])] for pc in path] for path in chains]


def routes(table,chains):
    instrument(table,ordinary=True)
    module='/tools/perf/branch_paths.mjs'
    table[module]=('text/javascript',(ROOT/module[1:]).read_bytes)
    path='/tests/host/exterior_soak.mjs'
    mime,read=table[path]
    source=read().decode()
    marker='ordinaryBlocks(blockDriver)'
    require(source.count(marker)==1,'missing branch probe site')
    code=f"import {{followBranches}} from '{module}';\n"+source.replace(
        marker,f'ordinaryBlocks(blockDriver,512,80000,followBranches({json.dumps(chains)}))')
    table[path]=(mime,lambda:code.encode())
    return table


def summarize(record,chains):
    keys={32*i+4*j+k for i,c in enumerate(chains) for j in range(len(c)) for k in range(4)}
    analyze(record,keys,set(),keys)
    counts={key:[a,b] for key,a,b in record['counts']}
    result=[]
    for i,chain in enumerate(chains):
        rows=[]
        for j,(pc,a,b) in enumerate(chain):
            edges=[counts.get(32*i+4*j+k,[0,0]) for k in range(4)]
            incoming=edges[:2] if not j else [rows[-1]['exits'][hex(pc)]]
            require(a!=b and list(map(sum,zip(*edges)))==list(map(sum,zip(*incoming))),
                    'branch path count mismatch')
            rows.append(dict(pc=hex(pc),exits={hex(a):edges[0],hex(b):edges[1]},
                             budget=edges[2],interrupted=edges[3]))
        result.append(rows)
    return result


def run(image,chrome,key,build):
    chains=plan()
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:routes(serve(*a,**kw),chains)):
        data=exterior.check(image,chrome,key,soak=60,dispatch=build,poll_soak=True)['reload']
    record=data['soak'][-1]['blocks']
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    require(data['wasmSha256']==pins['stack-single'],'wrong branch probe build')
    paths=summarize(record,chains)
    return dict(wasm=data['wasmSha256'],browser=data['browser'],movement=data['movement'],
                musicUnderruns=data['music']['underruns'],period=record['period'],
                threshold=record['threshold'],windows=record['windows'],paths=paths)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as stream:
        stream.write(json.dumps(result,indent=2)+'\n')
    print(result['windows'],result['paths'][0])
