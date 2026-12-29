"""Select one-block and bounded two-block probes for new and regenerated entries of a spike trial."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import re

from tools.analyze.pe import ROOT, require
from tools.build_client import sha
from tools.perf.play_compact import SCAN
from tools.perf.walk_cpu import graph
from tools.perf.zone_spike import plan

# Include REPE/REPNE and both forms of translated comments. A synthetic ECX
# can be a guest address, so even a single REP may otherwise run for minutes.
REP=re.compile(r'\brep(?:e|ne|z|nz)?(?:_|\b)',re.I)


# This exact block overwrites ECX with 9 and ESI with a fixed guest address
# before MOVSD.REP. Never authorize a different body at the same guest PC.
COPY=0x72f872
COPY_SHA='c52489541beb793cc7505d9756c7b152939cabdd677031d5954d81f6806b4085'


def inventory(source,hot,added):
    require(added,'no selected spike blocks')
    changed={pc&~511 for pc in added}
    old={pc for pc in hot if pc&~511 in changed}
    wanted=old.union(added)
    manifest=json.loads((source/'manifest.json').read_bytes())
    units=defaultdict(list)
    for pc,row in graph(source,wanted).items():
        units[row['unit']].append((pc,row))
    excluded=set()
    for name,rows in units.items():
        path=source/name
        require(sha(path)==manifest['files'][name],'stale source shard')
        lines=path.read_text().splitlines()
        for pc,row in rows:
            start=row['line']-1
            require(row['entry']==f'fn_{pc:08x}' and start>=0 and
                    lines[start].startswith('__attribute__((noinline)) void '+row['entry']+'('),
                    'wrong spike source entry')
            body='\n'.join(lines[start:lines.index('}',start+1)+1])
            if pc==COPY:
                require(hashlib.sha256(body.encode()).hexdigest()==COPY_SHA,'changed REP copy body')
            elif REP.search(body):
                excluded.add(pc)
    require(set(added)-excluded,'no non-REP or bounded spike blocks')
    return dict(added=sorted(set(added)-excluded),existing=sorted(old-excluded),excluded=sorted(excluded))


def direct_edges(rows,added,existing):
    # A first probe can mutate memory outside scratch. Even if its branch
    # changes when replayed, all possible destinations must be in scope.
    allowed=(set(added)|set(existing))-{COPY}
    new=set(added)
    edges=[]
    for pc in sorted(allowed):
        row=rows[pc]
        arity={'jump':1,'fallthrough':1,'branch':2}.get(row['exit'])
        if arity is None or len(row['targets'])!=arity:
            continue
        targets=sorted({int(t,16)+0x400000 for t in row['targets']})
        if all(t in allowed and pc>>9==t>>9 and (pc in new or t in new) for t in targets):
            edges.append([pc,*targets])
    return edges


def select(path,minimum,stack=False,two=False,*,scan=False):
    require(not (stack and scan),'choose one spike baseline')
    source=ROOT/'generated/post'
    report=json.loads(path.read_bytes())
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    # Training always used the store driver, even for the later stack and scan baselines.
    hot,added,_=plan(source,report,pins['pair-store-single'],minimum)
    base=SCAN if scan else pins['stack-single' if stack else 'pair-store-single']
    result=dict(baseline=base,minimum=minimum,**inventory(source,hot,added))
    if two:
        new,old=result['added'],result['existing']
        # Pin the original 559 + 182 one-block inventory, including the
        # new/old split. Other thresholds remain available for single steps.
        encoded=json.dumps([new,old],separators=(',',':')).encode()
        require(hashlib.sha256(encoded).hexdigest()=='fd6c17295649fc4a9f5777060a025e738f01f672ab0a2c005acec639ae771698',
                'two-block probes require the measured 741 entries (minimum 8)')
        result['edges']=direct_edges(graph(source,set(new+old)),new,old)
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report',type=Path)
    cli.add_argument('--minimum',type=int,default=8)
    base=cli.add_mutually_exclusive_group()
    base.add_argument('--stack',action='store_true',help='use the standalone stack module as baseline')
    base.add_argument('--scan',action='store_true',help='use the late scan module as baseline')
    cli.add_argument('--two',action='store_true',help='also check new direct in-zone edges after single steps')
    args=cli.parse_args()
    print(json.dumps(select(args.report,args.minimum,args.stack,args.two,scan=args.scan)))
