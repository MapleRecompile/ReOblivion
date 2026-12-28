"""Select one-block probes for new and regenerated entries of a spike trial."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re

from tools.analyze.pe import ROOT, require
from tools.build_client import sha
from tools.perf.walk_cpu import graph
from tools.perf.zone_spike import plan

# Include REPE/REPNE and both forms of translated comments. A synthetic ECX
# can be a guest address, so even a single REP may otherwise run for minutes.
REP=re.compile(r'\brep(?:e|ne|z|nz)?(?:_|\b)',re.I)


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
            if any(REP.search(line) for line in lines[start:lines.index('}',start+1)]):
                excluded.add(pc)
    require(set(added)-excluded,'no non-REP spike blocks')
    return dict(added=sorted(set(added)-excluded),existing=sorted(old-excluded),excluded=sorted(excluded))


def select(path,minimum):
    source=ROOT/'generated/post'
    report=json.loads(path.read_bytes())
    pin=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())['pair-store-single']
    hot,added,_=plan(source,report,pin,minimum)
    return dict(baseline=pin,minimum=minimum,**inventory(source,hot,added))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report',type=Path)
    cli.add_argument('--minimum',type=int,default=8)
    args=cli.parse_args()
    print(json.dumps(select(args.report,args.minimum)))
