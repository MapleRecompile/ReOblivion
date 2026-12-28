"""Sample TOP and the full x87 control word before selected ordinary hot blocks."""
import argparse
from collections import defaultdict
from hashlib import sha256
import json
import os
from pathlib import Path
import re
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.hd_exterior import SIZES
from tools.perf.ordinary_blocks import analyze
from tools.perf.play_dispatch import selection
from tools.perf.spike_blocks import instrument
from tools.perf.walk_cpu import graph


def candidates():
    source=ROOT/'generated/post'
    m=json.loads((source/'manifest.json').read_bytes())
    digest=sha(source/'source-map.json')
    require(m['files']['source-map.json']==digest and
            sha(source/'include/x86.h')=='d3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'wrong source or CPU layout')
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in m['sceneRegions']),digest,reports)
    units=defaultdict(list)
    for pc,row in graph(source,set(pcs)).items():
        units[row['unit']].append((pc,row['line']-1))
    result={}
    for name,entries in units.items():
        raw=(source/name).read_bytes()
        require(sha256(raw).hexdigest()==m['files'][name],'changed shard')
        lines=raw.decode().splitlines()
        for pc,start in entries:
            require(f'void fn_{pc:08x}(' in lines[start],'wrong entry')
            body='\n'.join(lines[start:lines.index('}',start+1)])
            n=len(re.findall(r'\b(?:fpush|fdrop|fset)\(',body))
            if n:
                result[pc]=n
    require(len(result)==1072 and sum(result.values())==5102,'unexpected x87 inventory')
    return digest,dict(sorted(result.items()))


def routes(table,pcs):
    instrument(table,ordinary=True)
    module='/tools/perf/fpu_entries.mjs'
    table[module]=('text/javascript',(ROOT/module[1:]).read_bytes)
    for path,marker,sub in [
        ('/tools/perf/scene_blocks.mjs','const status=driver.run(n);','const status=driver.sampleEntry(n);'),
        ('/tests/host/exterior_soak.mjs','ordinaryBlocks(blockDriver)',
         f'ordinaryBlocks(blockDriver,512,80000,fpuTrace({json.dumps(list(pcs))}))')]:
        mime,read=table[path]
        original=read().decode()
        require(original.count(marker)==1,'missing x87 probe site')
        code=original.replace(marker,sub)
        if path.startswith('/tests/'):
            code=f"import {{fpuTrace}} from '{module}';\n"+code
        table[path]=(mime,lambda code=code:code.encode())
    return table


def summarize(record,sites):
    pcs=list(sites)
    keys={row[0] for row in record['counts']}
    analyze(record,keys,set(),keys)
    by_pc=defaultdict(dict)
    totals=defaultdict(lambda:[0,0])
    for key,a,b in record['counts']:
        if not key:
            continue
        idx,state=divmod(key,524288)
        require(1<=idx<=len(pcs),'unknown x87 PC')
        by_pc[pcs[idx-1]][state]=[a,b]
        totals[state][0]+=a
        totals[state][1]+=b
    require(totals and sum(x[0] for x in totals.values())>0 and sum(x[1] for x in totals.values())>0,
            'empty x87 windows')

    def best(counts):
        state=min(counts,key=lambda k:(-counts[k][0],k))
        return dict(top=state>>16,cw=hex(state&65535),hits=counts[state])
    def counts(values):
        return list(map(sum,zip(*values)))
    global_mode=best(totals)
    by_top=[[0,0] for _ in range(8)]
    by_cw=defaultdict(lambda:[0,0])
    for state,pair in totals.items():
        for i,n in enumerate(pair):
            by_top[state>>16][i]+=n
            by_cw[state&65535][i]+=n
    words=sorted(by_cw,key=lambda cw:(-by_cw[cw][0],cw))
    joint=sorted(totals,key=lambda x:(-totals[x][0],x))
    rows=[]
    for pc,table in by_pc.items():
        samples=counts(table.values())
        if samples[0]:
            rows.append(dict(pc=hex(pc),sites=sites[pc],samples=samples,**best(table)))
    rows.sort(key=lambda r:(-r['samples'][0],r['pc']))
    return dict(x87=counts(totals.values()),distinctPCs=len(by_pc),distinctStates=len(totals),
                topCounts=by_top,distinctCW=len(words),controlWords=[[hex(k),*by_cw[k]] for k in words[:16]],
                states=[[k>>16,hex(k&65535),*totals[k]] for k in joint[:16]],
                globalMode=global_mode,perPcHits=counts(r['hits'] for r in rows),
                top32Hits=counts(r['hits'] for r in rows[:32]),top32=rows[:32])


def run(image,chrome,key,build,resolution):
    digest,sites=candidates()
    pin=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())['stack-single']
    require(sha(build/'oblivion.wasm')==pin,'expected stack-single')
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:routes(serve(*a,**kw),sites)):
        data=exterior.check(image,chrome,key,soak=60,dispatch=build,poll_soak=True,resolution=resolution)['reload']
    require(data['wasmSha256']==pin,'unexpected x87 sample build')
    r=data['soak'][-1]['blocks']
    return dict(wasm=pin,sourceMap=digest,browser=data['browser'],movement=data['movement'],
                resolution=data.get('resolution','640x480'),musicUnderruns=data['music']['underruns'],
                period=r['period'],threshold=r['threshold'],windows=r['windows'],summary=summarize(r,sites))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--resolution',choices=SIZES)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh report path required')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.resolution)
    with args.output.open('x') as f:
        f.write(json.dumps(result,separators=(',',':'))+'\n')
    print(result['windows'],result['summary']['globalMode'])
