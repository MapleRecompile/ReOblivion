"""Classify sampled exits and score predicted targets on the later half."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path

from tools.build_client import sha


def number(x):
    return int(x,0) if isinstance(x,str) else x


def summarize(rows,hot):
    train=defaultdict(Counter)
    test=defaultdict(Counter)
    for src,dst,a,b in rows:
        if a:
            train[src][dst]+=a
        if b:
            test[src][dst]+=b
    totals=Counter(top1=0,top2=0,top4=0,hotTop1=0,selected=0)
    candidates=[]
    for src,targets in train.items():
        order=sorted(targets,key=lambda pc:(-targets[pc],pc))
        hits=test.get(src,Counter())
        for k in (1,2,4):
            totals[f'top{k}']+=sum(hits[d] for d in order[:k])
        dst=order[0]
        if src not in hot or dst not in hot:
            continue
        totals['hotTop1']+=hits[dst]
        # Reject rare or ambiguous predictions without consulting test counts.
        if targets[dst]>=10 and targets[dst]*5>=sum(targets.values())*4:
            totals['selected']+=hits[dst]
            candidates.append([hex(src),hex(dst),targets[dst],sum(targets.values()),hits[dst],sum(hits.values())])
    candidates.sort(key=lambda row:(-row[2],row[0]))
    return dict(training=sum(a for _,_,a,_ in rows),heldOut=sum(b for _,_,_,b in rows),
                trainSources=len(train),testSources=len(test),**totals,candidates=candidates)


def analyze(trace,source):
    if trace['stop'].get('reason')!='scene profile collected':
        raise ValueError('incomplete profile')
    build=trace['build']
    sample=build['sceneProfile']
    groups=defaultdict(list)
    rows=[tuple(map(number,row)) for row in sample['targets']]
    total=number(sample['samples'])
    if sum(a for _,_,a,_ in rows)!=total//2 or sum(b for _,_,_,b in rows)!=total-total//2:
        raise ValueError('unbalanced target sample')
    manifest=json.loads((source/'manifest.json').read_bytes())
    path=source/'source-map.json'
    if sha(path)!=manifest['files'][path.name]:
        raise ValueError('source map mismatch')
    hot=set(map(number,manifest['sceneRegions']))
    pcs={src for src,*_ in rows}
    kinds={}
    with path.open() as lines:
        for line in lines:
            if not line.startswith('"0x'):
                continue
            pc=number(line[1:11])+0x400000
            if pc in pcs:
                entry=next(iter(json.loads('{'+line.strip().rstrip(',')+'}').values()))
                if number(entry['guestVA'])!=pc:
                    raise ValueError('source PC mismatch')
                kinds[pc]=entry['exit']
    for row in rows:
        groups[kinds[row[0]]].append(row)
    return dict(wasm=build['wasmSha256'],blocks=manifest['blocks'],sourceMap=sha(path),
                samples=total,intervals=sample['intervals'],period=sample['period'],draws=sample['draws'],
                candidateFields=['source','target','trainHits','trainTotal','heldOutHits','heldOutTotal'],
                exits={k:summarize(groups[k],hot) for k in ('return','indirect-call','indirect-jump')})


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('profile',type=Path)
    cli.add_argument('source',type=Path)
    args=cli.parse_args()
    print(json.dumps(analyze(json.loads(args.profile.read_bytes()),args.source),indent=2))
