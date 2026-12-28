"""Rank static same-zone conditional chains. PC samples are not edge counts."""
import json
import re

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.ordinary_blocks import analyze
from tools.perf.play_dispatch import selection
from tools.perf.walk_cpu import graph

# Existing scan and copy loops, lookup experiments, linked list and bitmap.
EXCLUDED={0x459200,0x691e00,0x714c00,0x6dfe00,0x6d8000,0x86cc00,0x41cc00}


def targets(row):
    return [int(rva,16)+0x400000 for rva in row['targets']]


def chains(rows,train,minimum=500):
    active={pc for pc,row in rows.items() if pc&~511 not in EXCLUDED and
            row['exit']=='branch' and train.get(pc,0)>=minimum}
    successor={}
    for pc in active:
        options=[t for t in targets(rows[pc]) if t>pc and t in active and t>>9==pc>>9]
        if options:
            successor[pc]=min(options,key=lambda t:(-train[t],t))
    used=set()
    result=[]
    for pc in sorted(active,key=lambda x:(-train[x],x)):
        if pc in used:
            continue
        chain=[pc]
        while chain[-1] in successor and successor[chain[-1]] not in used:
            chain.append(successor[chain[-1]])
        if len(chain)>=3:
            used.update(chain)
            result.append(chain)
    return result


def inspect(source,files,rows,pcs):
    # These are syntactic hints, never permission to elide a memory access.
    details={}
    for name in sorted({rows[p]['unit'] for p in pcs}):
        path=source/name
        require(sha(path)==files[name],'stale translation')
        lines=path.read_text().splitlines()
        for pc in sorted(pcs):
            row=rows[pc]
            if row['unit']!=name:
                continue
            start=row['line']-1
            require(lines[start].startswith(f'__attribute__((noinline)) void fn_{pc:08x}('),
                    'wrong block location')
            body='\n'.join(lines[start:lines.index('}',start+1)])
            jumps=[int(t,16) for t in re.findall(r'recomp_jump\(c, (0x[0-9a-f]+)u\)',body)]
            require(jumps==targets(row) and len(jumps)==2,'unverified conditional exits')
            details[pc]=dict(reads=re.findall(r'\b(rdf?\d+)\(',body),
                             writes=re.findall(r'\b(wrf?\d+)\(',body),
                             registers=sorted(set(re.findall(r'c->r\[(\d)\] (?:[+\-*/]?=)(?!=)',body))),
                             flags=sorted(set(re.findall(r'c->eflags_([a-z]+) = ',body))))
    return details


def report():
    source=ROOT/'generated/post'
    path=REPORT/'ordinary-blocks-d8300c31d256-512.json'
    require(sha(path)=='080b378601002cee0d5862837557e1f7d07649b8ecaee2bd5e390ae6245016a5',
            'unexpected ordinary histogram')
    data=json.loads(path.read_bytes())
    m=json.loads((source/'manifest.json').read_bytes())
    require(data['sourceMap']==sha(source/'source-map.json')==m['files']['source-map.json'],
            'wrong source map')
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    hot=set(selection(tuple(int(pc,16) for pc in m['sceneRegions']),data['sourceMap'],reports))
    sample=data['ordinary']
    train={pc:a for pc,a,_ in sample['counts']}
    held={pc:b for pc,_,b in sample['counts']}
    rows=graph(source,hot|train.keys())
    analyze(sample,hot,set(),rows.keys())
    paths=chains({pc:rows[pc] for pc in hot},train)
    pcs={pc for path in paths for pc in path}
    details=inspect(source,m['files'],rows,pcs)
    def stats(path):
        return dict(train=sum(train[p] for p in path),held=sum(held[p] for p in path))
    focus=next(path for path in paths if path[0]==0x933a4e)
    exits=graph(source,{t for pc in focus for t in targets(rows[pc])})
    def point(pc):
        return [hex(pc),exits[pc]['exit'],train.get(pc,0),held.get(pc,0)]
    return dict(metric='sum of marginal PC samples, not executions of whole paths',
                blocks=len(pcs),zones=len({p>>9 for p in pcs}),**stats(pcs),
                chains=[dict(pcs=list(map(hex,path)),**stats(path)) for path in paths],
                focusExits={hex(pc):[point(t) for t in targets(rows[pc])] for pc in focus},
                stateHints={hex(pc):details[pc] for pc in sorted(pcs)})


if __name__=='__main__':
    print(json.dumps(report(),indent=2))
