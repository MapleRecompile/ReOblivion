"""Static CALL source samples, not observed transitions, returns or saved time.

hotCross includes both windows, requires a hot caller and a hot direct target in
different zones. Ranked pools exclude zero training counts and 0x723e00.
direct includes outbound-only sites. local also requires a hot continuation in
the caller zone. paired additionally requires a possible local RET, stopping
the graph at any nested call. nested8 limits this graph to eight nodes.
unbounded rejects nesting. original imposes both limits. compact selects whole
paired source zones by training density within 112 KiB.

sourceBytes measures baseline zone bodies copied for a non-inlined paired
experiment. retainedBytes counts only zones that overlap destinations and would
need their old bodies for a non-recursive single entry. Both exclude new code,
any linker changes and compression. Runtime checks are still required.
"""
import argparse
from collections import Counter
from fractions import Fraction
from dataclasses import dataclass
import json
import mmap
import re

from tools.analyze.pe import ROOT, REPORT, require
from tools.build_client import sha
from tools.perf.play_dispatch import selection
from tools.perf.spike_subset import uleb
from tools.perf.walk_cpu import graph
from tools.perf.zone_split import SAMPLE, DIGEST


def sizes(data):
    """Baseline Wasm body bytes per zone. A proxy excluding router and new glue."""
    require(data[:8]==b'\0asm\1\0\0\0','invalid Wasm')
    pos=8
    code=None
    names={}
    while pos<len(data):
        kind=data[pos]
        size,start=uleb(data,pos+1)
        pos=start+size
        require(pos<=len(data) and kind!=2,'expected import-free module')
        if kind==10:
            code=start
        if kind!=0 or data[start:start+5]!=b'\4name':
            continue
        i=start+5
        while i<pos:
            part=data[i]
            length,j=uleb(data,i+1)
            i=j+length
            if part==1:
                count,j=uleb(data,j)
                for _ in range(count):
                    idx,j=uleb(data,j)
                    n,j=uleb(data,j)
                    if n>=13 and data[j:j+5] in (b'zone_',b'stack',b'prefi',b'pair_'):
                        m=re.match(rb'(?:(?:stack|prefix|pair)_)?zone_([0-9a-f]{8})\(',data[j:j+n])
                        if m:
                            names[idx]=int(m[1],16)
                    j+=n
    require(code and names,'missing zone names or code')
    count,i=uleb(data,code)
    result={}
    for idx in range(count):
        n,i=uleb(data,i)
        if idx in names:
            result[names[idx]]=n
        i+=n
    require(len(result)==len(names),'ambiguous zone bodies')
    return result


@dataclass(frozen=True)
class Site:
    pc:int
    target:int
    cont:int
    blocks:int
    nested:bool
    exits:tuple
    train:int
    held:int


def scan(rows,counts):
    sites=[]
    for pc,a,b in counts:
        if pc not in rows or rows[pc]['exit']!='call':
            continue
        t,k=(int(x,16)+0x400000 for x in rows[pc]['targets'])
        if t not in rows or t>>9==pc>>9:
            continue
        seen=set()
        pending=[t]
        nested=False
        exits=[]
        while pending:
            addr=pending.pop()
            if addr in seen:
                continue
            seen.add(addr)
            r=rows[addr]
            # Never follow nested calls, including their synthetic continuation.
            if r['exit'].endswith('call'):
                nested=True
            elif r['exit']=='return':
                exits.append(addr)
            elif r['exit'] in ('branch','jump','fallthrough'):
                for v in r['targets']:
                    dst=int(v,16)+0x400000
                    if dst in rows and t>>9==dst>>9:
                        pending.append(dst)
        sites.append(Site(pc,t,k,len(seen),nested,tuple(sorted(exits)),a,b))
    return sorted(sites,key=lambda s:(-s.train,s.pc))


def pools(rows,sites):
    direct=[s for s in sites if s.train and 0x723e00 not in (s.pc&~511,s.target&~511)]
    local=[s for s in direct if s.cont in rows and s.pc>>9==s.cont>>9]
    ret=[s for s in local if s.exits]
    return dict(original=[s for s in ret if s.blocks<=8 and not s.nested],
                unbounded=[s for s in ret if not s.nested],
                nested8=[s for s in ret if s.blocks<=8],paired=ret,
                local=local,direct=direct)


def compact(paired,cost,budget=112*1024):
    """Greedy whole-zone selection. Score only the training window."""
    scores=Counter()
    for s in paired:
        scores[s.pc&~511]+=s.train
    chosen=set()
    for base in sorted(scores,key=lambda b:(-Fraction(scores[b],cost[b]),b)):
        if cost[base]<=budget:
            chosen.add(base)
            budget-=cost[base]
    return [s for s in paired if s.pc&~511 in chosen]


def summarize(sites,cost):
    src={s.pc&~511 for s in sites}
    dst={s.target&~511 for s in sites}
    return dict(sites=len(sites),train=sum(s.train for s in sites),held=sum(s.held for s in sites),
                sources=len(src),sourceBytes=sum(cost[b] for b in src),
                retained=len(src&dst),retainedBytes=sum(cost[b] for b in src&dst))


def compact_edges(rows,report):
    wasm=ROOT/'build/fps-stack-single/candidate/oblivion.wasm'
    require(report['wasm']==sha(wasm),'changed stack baseline')
    with wasm.open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as data:
        cost=sizes(data)
    require(cost.keys()=={p&~511 for p in rows},'unexpected stack zones')
    candidates=pools(rows,scan(rows,report['ordinary']['counts']))
    chosen=compact(candidates['paired'],cost)
    require(len(chosen)==70 and max(s.blocks for s in chosen)==9,'changed compact paths')
    return [(s.pc,s.target,s.cont,s.exits,s.train,s.held) for s in chosen]


def main():
    from tools.perf.zone_calls import select
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--list',dest='listing',help='include source PCs in rank order for one pool')
    args=cli.parse_args()
    source=ROOT/'generated/post'
    wasm=ROOT/'build/fps-stack-single/candidate/oblivion.wasm'
    report=json.loads(SAMPLE.read_bytes())
    require(sha(SAMPLE)==DIGEST and report['sourceMap']==sha(source/'source-map.json')
            and report['wasm']==sha(wasm),'expected stack-single profile and build')
    m=json.loads((source/'manifest.json').read_bytes())
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in m['sceneRegions']),report['sourceMap'],reports)
    rows=graph(source,set(pcs))
    with wasm.open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as data:
        cost=sizes(data)
    require(cost.keys()=={p&~511 for p in pcs},'unexpected stack zones')
    counts=report['ordinary']['counts']
    sites=scan(rows,counts)
    options=pools(rows,sites)
    require([(s.pc,s.target,s.cont,s.exits,s.train,s.held) for s in options['original'][:32]]
            ==select(rows,counts),'unexpected top 32')
    options['compact']=compact(options['paired'],cost)
    out=dict(note=__doc__.splitlines()[0],heldTotal=sum(b for _,a,b in counts),hotCross=summarize(sites,cost))
    for name,pool in options.items():
        out[name]=[summarize(pool[:n],cost) for n in (32,64,128,256) if n<len(pool)]
        out[name].append(summarize(pool,cost))
    if args.listing:
        if args.listing not in options:
            cli.error('select one of '+', '.join(options))
        out['sources']=[hex(s.pc) for s in options[args.listing]]
    print(json.dumps(out))


if __name__=='__main__':
    main()
