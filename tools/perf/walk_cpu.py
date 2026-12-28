"""Rank steady-walk CPU samples, cold dispatch exposure and closed arithmetic leaves."""
import argparse
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import re
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf.walk_blocks import capture, normalize


def measure(key,folder,interval):
    options=os.environ.get('NODE_OPTIONS','')+' --import=./tools/perf/walk_cpu.mjs'
    with TemporaryDirectory() as tmp:
        output=Path(tmp)/'summary.json'
        with patch.dict(os.environ,NODE_OPTIONS=options.strip(),REOBLIVION_CPU_INTERVAL=str(interval),
                        REOBLIVION_CPU_SUMMARY=str(output)):
            data=normalize(capture(key,timing=folder))
        return data,json.loads(output.read_bytes())


def summary(data,profile):
    frames=data['sample']['frames'][4:]
    require(len(frames)==40 and data['movement']['polls']==24 and
            all(r['elapsedUs']>0 for r in frames),'bad CPU window')
    us=profile['cpuUs']
    wall=profile['elapsedUs']
    require(us>0 and wall>0,'bad CPU clock')
    result={k:profile[k] for k in ('interval','node','cpuUs','elapsedUs')}
    result.update(entries=sum(r['entries']for r in frames),draws=sum(r['draws']for r in frames),
                  forward=data['movement']['forward'],threadMs=round(us/40000,3),wallMs=round(wall/40000,3))
    if not profile['interval']:
        return result
    totals=Counter()
    for kind,name,a,b in profile['rows']:
        totals[kind]+=a+b
    require(sum(totals.values())==profile['samples'] and totals['router'] and totals['fn'] and totals['zone'],
            'unresolved or missing Wasm names')
    active=profile['samples']-totals['idle']
    result.update(samples=profile['samples'],active=active,gaps=profile['gaps'],hits=dict(totals),
                  estimatedMs={k:round(n/active*us/40000,3)for k,n in totals.items()if k!='idle'},
                  top=profile['rows'][:30])
    return result


def graph(source,wanted):
    rows={}
    with (source/'source-map.json').open() as stream:
        for line in stream:
            if not line.startswith('"0x'):
                continue
            pc=int(line[1:11],16)+0x400000
            if pc not in wanted:
                continue
            row=json.loads(line.strip().rstrip(',').split(':',1)[1])
            require(pc==int(row['guestVA'],16),'wrong source VA')
            rows[pc]=row
    require(rows.keys()==wanted,'missing sampled PCs')
    return rows


def direct_calls(rows,edges):
    calls=Counter()
    for src,dst,a,b in edges:
        if rows[src]['exit'] in ('call','indirect-call','vtable-call'):
            calls[dst]+=a+b
    return calls


# Conservative shape screen over the hashed generated source. It does not
# authorize substituting a function or running different invocations together.
END=re.compile(r'c->eip = rd32\(c->r\[4\]\); c->r\[4\] \+= \d+u; recomp_return\(c\); return;\s*\Z')
OP=re.compile(r'\b(\w+)(?:<\w+>)?\s*\(')
READ={'rd8','rd16','rd32','rd64','rdf32','rdf64'}
WRITE={'wr8','wr16','wr32','wr64','wrf32','wrf64'}
FLOAT={'bit_cast','reob_x87_binary','reob_x87_store','fpush','fset','ST','fdrop','fx87','fto_float'}


def shape(body):
    body=re.sub(r'/\*.*?\*/','',body,flags=re.S)
    m=END.search(body)
    if not m:
        return 'other',0,0
    body=body[:m.start()]
    if not body.strip():
        return 'bareRet',0,0
    words=OP.findall(body)
    ops=set(words)
    reads=sum(x in READ for x in words)
    writes=sum(x in WRITE for x in words)
    if (ops-READ-WRITE-FLOAT-{'parity8','rep_movsd'} or
            re.search(r'\b(?:if|goto|switch|while|asm|return|volatile|for|g_\w+)\b|->(?!r\[|eflags_)',body)):
        return 'other',reads,writes
    if 'rep_movsd' in ops:
        return ('fpBulk' if ops&FLOAT else 'bulk'),reads,writes
    if ops&FLOAT:
        return ('fpWrite' if writes else 'fpRead'),reads,writes
    if writes:
        return 'stores',reads,writes
    if reads:
        return 'reads',reads,writes
    if re.fullmatch(r'(?:\s|c->r\[[0-7]\]|c->eflags_[czsopa]f|0x[0-9a-f]+u|[0-9]+u?|'
                    r'uint(?:8|16|32|64)_t|(?:a_|b_|rf_|r_|v_|parity8)|[(){};=,<>~^&|+*-])+',body):
        return 'register',0,0
    return 'other',0,0


def slot(pc):
    return (pc*2654435761 & 0xffffffff)>>19


def select(edges,hot,limit=512):
    train,held=Counter(),Counter()
    for src,dst,a,b in edges:
        if src not in hot:
            train[src]+=a
            held[src]+=b
    picked={}
    for pc in sorted(train,key=lambda x:(-train[x],x)):
        if not train[pc] or len(picked)==limit:
            break
        picked.setdefault(slot(pc),pc)
    pcs=list(picked.values())
    return dict(pcs=[hex(pc) for pc in pcs],train=train.total(),held=held.total(),
                trainHits=sum(train[pc] for pc in pcs),heldHits=sum(held[pc] for pc in pcs))


def analyze(source,folder,runs,retired):
    manifest=snapshot(source)
    wasm=sha(folder/'oblivion.wasm')
    require(manifest.get('regionIndex')=='u16-driver' and 'regionOwners' not in manifest and
            wasm==json.loads((folder/'objects.json').read_bytes())['wasm']['sha256']==retired['wasm']
            and all(t['wasm']==wasm for t,p in runs),'expected one verified wide build')
    hot={int(x,16) for x in manifest['sceneRegions']}
    report=[summary(*run) for run in runs]
    profiles=[p for d,p in runs if p['interval']]
    require(profiles and all(p['node']==profiles[0]['node'] for d,p in runs),
            'need CPU samples from one runtime')
    samples=[Counter({(k,n):a+b for k,n,a,b in prof['rows']}) for prof in profiles]
    def hits(kind,pc):
        return [r[kind,f'{pc:08x}'] for r in samples]
    e=retired['sample']
    require(e['intervals']==43 and e['period']==128 and retired['movement']['polls']==24,
            'expected steady retirement window')
    edges=e['targets']
    visits=Counter()
    for pc,dst,a,b in edges:
        visits[pc]+=a+b
    require(visits.total()==e['samples'] and sum(a for _,_,a,b in edges)==e['samples']//2,
            'incomplete edge sample')
    cold={int(name,16) for sample in samples for kind,name in sample if kind=='fn'}
    rows=graph(source,set(visits)|cold)
    calls=direct_calls(rows,edges)
    by_file=defaultdict(list)
    for pc in (cold|set(visits))-hot:
        if calls[pc] and rows[pc]['exit']=='return':
            by_file[rows[pc]['unit']].append(pc)
    leaves=[]
    for unit,pcs in by_file.items():
        lines=(source/unit).read_text().splitlines()
        for pc in pcs:
            i=rows[pc]['line']
            require(f'void fn_{pc:08x}(' in lines[i-1],'unknown cold entry')
            category,nread,nwrite=shape('\n'.join(lines[i:lines.index('}',i)]))
            leaves.append(dict(pc=hex(pc),family=category,reads=nread,writes=nwrite,
                               calls=calls[pc],visits=visits[pc],hits=hits('fn',pc)))
    families={}
    for kind in sorted({leaf['family'] for leaf in leaves}):
        group=[row for row in leaves if row['family']==kind]
        families[kind]=dict(pcs=len(group),calls=sum(r['calls'] for r in group),
                            visits=sum(r['visits'] for r in group),
                            hits=list(map(sum,zip(*(r['hits'] for r in group)))),
                            top=sorted(group,key=lambda r:(-sum(r['hits']),-r['calls'],r['pc']))[:5],
                            frequent=sorted(group,key=lambda r:(-r['visits'],r['pc']))[:4])
    choice=select(edges,hot)
    chosen={int(x,16) for x in choice['pcs']}
    owners={pc&~511 for pc in hot}
    zone_visits=defaultdict(Counter)
    for pc,n in visits.items():
        if pc in hot:
            zone_visits[pc&~511][pc]+=n
    zones=sorted(owners,key=lambda z:(-sum(hits('zone',z)),z))[:16]
    top=[dict(zone=hex(z),hits=hits('zone',z),visits=zone_visits[z].total(),
              heads=[[hex(pc),n]for pc,n in zone_visits[z].most_common(4)])for z in zones]
    chosen_leaf=[r for r in leaves if int(r['pc'],16) in chosen]
    choice.update(fnHits=list(map(sum,zip(*(hits('fn',pc)for pc in chosen)))),
                  leafVisits=sum(r['visits'] for r in chosen_leaf))
    return dict(wasm=wasm,driver=manifest['files']['driver.cpp'],sourceMap=manifest['files']['source-map.json'],
                runs=report,period=e['period'],intervals=e['intervals'],samples=e['samples'],
                coldDistinct=len(set(visits)-hot),families=families,topZones=top,selection=choice)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--source',required=True,type=Path)
    cli.add_argument('--build',required=True,type=Path)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',required=True,type=Path)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a new report path')
    key=args.from_wasm
    first=measure(key,args.build,100)
    retired=normalize(capture(key,steady=args.build))
    runs=[first,measure(key,args.build,0),measure(key,args.build,173)]
    data=analyze(args.source,args.build,runs,retired)
    with args.output.open('x') as f:
        f.write(json.dumps(data,indent=2)+'\n')
