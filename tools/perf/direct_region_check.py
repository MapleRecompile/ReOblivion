"""Bounded entry inventory and directed checks for direct_region."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import subprocess

from tools.analyze.pe import ROOT, require
from tools.perf import arena_entries, source_edges
from tools.perf.walk_cpu import graph
from tools.perf.spike_entries import COPY


def inputs(stats):
    digest=hashlib.sha256(json.dumps(stats,sort_keys=True).encode()).hexdigest()
    require(digest=='52427c57244e7e633ffea132b02da1b8029839f280ff745624c5298e47ac0752','unexpected direct-region plan')
    inv=arena_entries.select()
    root=ROOT/'generated/post'
    added=set(inv['added'])
    rows=graph(root,added)
    links=[]
    for p,r in rows.items():
        n={'branch':2,'jump':1,'fallthrough':1}.get(r['exit'])
        if n and len(r['targets'])==n:
            links.append([p,*[int(x,16)+0x400000 for x in r['targets']]])
    groups=defaultdict(list)
    for p,t,k in stats['edges']:
        if {p,t}<=added and COPY not in (p,t):
            groups[rows[p]['unit']].append((p,t,k))
    seeds=[]
    for unit,edges in sorted(groups.items()):
        lines=(root/unit).read_text().splitlines()
        for p,t,k in edges:
            require(rows[p]['exit']==k or (k=='static' and rows[p]['exit'] in
                    ('call','jump','fallthrough')),'unexpected edge kind')
            if k=='static':
                require(int(rows[p]['targets'][0],16)+0x400000==t,'unexpected static successor')
                seeds.append([p,t,'static',0])
            else:
                start=rows[p]['line']
                ops=[l.split('/* ')[-1][9:-3] for l in lines[start:lines.index('}',start)] if '/* ' in l]
                try:
                    kind,offset=source_edges.inputs(p,ops)
                except ValueError:
                    continue
                if kind in ('object','stack'):
                    seeds.append([p,t,kind,offset])
    return dict(added=inv['added'],links=links,seeds=seeds)


def run(base,trial,stats):
    cmd=['node',Path(__file__).with_suffix('.mjs'),base,trial]
    subprocess.run(cmd,input=json.dumps(inputs(stats)),text=True,check=True)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('base',type=Path)
    parser.add_argument('trial',type=Path)
    parser.add_argument('plan',type=Path)
    args=parser.parse_args()
    run(args.base,args.trial,json.loads(args.plan.read_bytes()))
