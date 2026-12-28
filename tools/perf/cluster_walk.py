"""Score and group static cross-zone edges in the sustained exterior walk."""
from collections import Counter
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import snapshot
from tools.perf.walk_blocks import capture, normalize


def cluster(hot,edges,limit=48,minimum=5,include_cold=True):
    """Bound the number of old entries per merged group before adding endpoints."""
    weights=Counter()
    for src,dst,a,b in edges:
        require(src>>9!=dst>>9,'expected cross-zone edge')
        if a>=minimum and (include_cold or src in hot and dst in hot):
            weights[tuple(sorted((src & ~511,dst & ~511)))]+=a
    sizes=Counter(pc & ~511 for pc in hot)
    owner={z:z for z in sizes}
    for (src,dst),_ in sorted(weights.items(),key=lambda row:(-row[1],row[0])):
        lo,hi=sorted((owner.get(src,src),owner.get(dst,dst)))
        if lo==hi or sizes[lo]+sizes[hi]>limit:
            continue
        sizes[lo]+=sizes[hi]
        for z in owner:
            if owner[z]==hi:
                owner[z]=lo
        owner[src]=owner[dst]=lo
    extra=set()
    relevant=[]
    for src,dst,a,b in edges:
        x,y=src & ~511,dst & ~511
        if x in owner and y in owner and owner[x]==owner[y]:
            if a>=minimum and include_cold:
                extra.update((src,dst))
            relevant.append((src,dst,a,b))
    full=hot|extra
    active={pc & ~511 for pc in full}
    require(active==owner.keys(),'zone without entries')
    linked=[(a,b)for src,dst,a,b in relevant if src in full and dst in full]
    ids={k:v for k,v in owner.items()if k!=v}
    result=dict(limit=limit,minimum=minimum,includeCold=include_cold,added=len(full-hot),
                groups=len(active)-len(ids),merged=len(ids),zones=len(active),
                training=sum(a for a,b in linked),heldOut=sum(b for a,b in linked))
    return result,sorted(full-hot),sorted(ids.items())


def analyze(source,data):
    m=snapshot(source)
    hot={int(pc,16)for pc in m['sceneRegions']}
    s=normalize(data['sample'])
    rows=s['targets']
    require(s['intervals']==43 and sum(a for src,dst,a,b in rows)==s['samples']//2 and
            sum(b for src,dst,a,b in rows)==s['samples']-s['samples']//2,'expected two equal windows')
    pcs={src for src,dst,a,b in rows if src>>9!=dst>>9}
    blocks={}
    with (source/'source-map.json').open() as stream:
        for line in stream:
            if not line.startswith('"0x'):
                continue
            pc=int(line[1:11],16)+0x400000
            if pc in pcs:
                row=next(iter(json.loads('{'+line.strip().rstrip(',')+'}').values()))
                require(int(row['guestVA'],16)==pc,'unexpected PC')
                blocks[pc]=({int(t,16)+0x400000 for t in row['targets']},row['exit'])
    require(blocks.keys()==pcs,'missing PC')
    edges=[(src,dst,a,b)for src,dst,a,b in rows if src>>9!=dst>>9 and dst in blocks[src][0]]
    kinds=Counter()
    for src,dst,a,b in edges:
        kinds[blocks[src][1]]+=b
    choice,added,groups=cluster(hot,edges)
    plans=[cluster(hot,edges,n,5,allow)[0]for n in (16,24,36,48,64,96)for allow in (False,True)]
    top=[[hex(src),hex(dst),a,b]for src,dst,a,b in sorted(edges,key=lambda row:(-row[2],row[0],row[1]))[:16]]
    return dict(wasm=data['wasm'],driver=m['files']['driver.cpp'],sourceMap=m['files']['source-map.json'],
                samples=s['samples'],intervals=s['intervals'],entries=s['entries'],draws=s['draws'],
                crossEdges=len(edges),training=sum(a for src,dst,a,b in edges),heldOut=sum(kinds.values()),
                heldOutKinds=dict(kinds),plans=plans,top=top,selection=choice,
                added=[hex(pc)for pc in added],owners=[[hex(z),hex(root)]for z,root in groups])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--source',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    data=capture(args.from_wasm,steady=args.build)
    require(data['wasm']==json.loads((args.build/'objects.json').read_bytes())['wasm']['sha256'],
            'unexpected build')
    report=analyze(args.source,data)
    args.output.write_text(json.dumps(report,indent=2)+'\n')
    print(report['selection'])
