"""Collect indirect call, jump and return edges in separate ordinary-frame windows."""
import argparse
import json
import os
from collections import defaultdict
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import ROOT, require
from tools.build_client import sha
from tools.perf.arena_entries import select
from tools.perf.ordinary_blocks import analyze
from tools.perf.spike_blocks import instrument
from tools.perf.walk_cpu import graph

KINDS=('indirect-call','indirect-jump','return')


def routes(table,sources,targets):
    instrument(table,ordinary=True)
    helper='/tools/perf/dynamic_edges.mjs'
    table[helper]=('text/javascript',(ROOT/helper[1:]).read_bytes)
    path='/tests/host/exterior_soak.mjs'
    mime,read=table[path]
    code=read().decode()
    marker='ordinaryBlocks(blockDriver)'
    require(code.count(marker)==1,'missing ordinary sampler')
    call=f'dynamicTrace({json.dumps(sources)},{json.dumps(targets)})'
    code=f"import {{dynamicTrace}} from '{helper}';\n"+code.replace(marker,
        f'ordinaryBlocks(blockDriver,512,80000,{call})')
    table[path]=(mime,lambda:code.encode())
    return table


def decode(record,sources,targets):
    analyze(record,set(),set(),{key for key,_,_ in record['counts']})
    result=[]
    for key,a,b in record['counts']:
        if not key:
            continue
        i,j=divmod(key,len(targets)+1)
        require(1<=i<=len(sources),'invalid dynamic source')
        result.append([sources[i-1],targets[j-1] if j else 0,a,b])
    return result


def choose(edges,minimum=32):
    # Holdout counts do not influence selection. Unknown targets contribute
    # to the denominator and never become predicted successors.
    by_pc=defaultdict(list)
    for edge in edges:
        by_pc[edge[0]].append(edge)
    chosen=[]
    for group in by_pc.values():
        pc,target,a,b=min(group,key=lambda x:(-x[2],x[1]))
        if target and a>=minimum and 5*a>=4*sum(r[2] for r in group):
            chosen.append([pc,target,a,b])
    return sorted(chosen,key=lambda r:(-r[2],r[0]))


def coverage(edges):
    selected=choose(edges)
    return dict(samples=[sum(r[i] for r in edges) for i in (2,3)],
                selected=len(selected),hits=[sum(r[i] for r in selected) for i in (2,3)])


def run(image,chrome,key,build):
    inv=select()
    require(sha(build/'oblivion.wasm')==inv['baseline'],'expected stack-single')
    targets=sorted(inv['added']+inv['excluded'])
    src=ROOT/'generated/post'
    rows=graph(src,set(targets))
    sources=[p for p in targets if rows[p]['exit'] in KINDS]
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:routes(serve(*a,**kw),sources,targets)):
        data=exterior.check(image,chrome,key,soak=60,dispatch=build,poll_soak=True,
                            batch_soak=True,resolution='1920x1080')['reload']
    require(data['wasmSha256']==inv['baseline'],'different sampled Wasm')
    record=data['soak'][-1]['blocks']
    edges=decode(record,sources,targets)
    by_kind={k:[r for r in edges if rows[r[0]]['exit']==k] for k in KINDS}
    return dict(wasm=inv['baseline'],sourceMap=sha(src/'source-map.json'),
                browser=data['browser'],resolution=data['resolution'],musicUnderruns=data['music']['underruns'],
                period=record['period'],threshold=record['threshold'],windows=record['windows'],
                edges=by_kind,coverage={k:coverage(group) for k,group in by_kind.items()})


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh report path required')
    report=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as f:
        f.write(json.dumps(report,separators=(',',':'))+'\n')
    print(report['coverage'])
