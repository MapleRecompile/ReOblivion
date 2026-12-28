"""Rank unlinked static edges after the one-time outdoor transition."""
from collections import Counter, defaultdict
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import region_router, region_source, sha, snapshot
from tools.perf.walk_blocks import capture, normalize


def plan(rows,hot,cap=255,minimum=20):
    """Train only on earlier visits. Charge a bucket only once."""
    existing={pc>>9 for pc in hot}
    zones=defaultdict(set)
    weight=Counter()
    for src,dst,a,b in rows:
        require(src>>9==dst>>9,'expected only bucket-local edges')
        if a<minimum or (src in hot and dst in hot):
            continue
        bucket=src>>9
        zones[bucket].update((src,dst))
        weight[bucket]+=a
    remaining=sorted(zones.keys()-existing,key=lambda bucket:(-weight[bucket],bucket))
    active=existing.union(remaining[:max(0,cap-len(existing))])
    add={pc for bucket in active for pc in zones[bucket]}-hot
    full=hot|add
    gains=[0,0]
    for src,dst,a,b in rows:
        if src in full and dst in full and not (src in hot and dst in hot):
            gains[0]+=a
            gains[1]+=b
    return dict(cap=cap,minimum=minimum,buckets=len(active),extraBlocks=len(add),
                extraTraining=gains[0],extraHeldOut=gains[1]),sorted(add)


def analyze(data,source,*,wide=False):
    s=normalize(data['sample'])
    n=s['samples']
    rows=s['targets']
    require(s['intervals']==43 and len(s['frames'])==43 and n and
            sum(r['samples'] for r in s['frames'])==n and sum(a for _,_,a,b in rows)==n//2 and
            sum(b for _,_,a,b in rows)==n-n//2,'wrong steady window')
    manifest=json.loads((source/'manifest.json').read_bytes())
    hot={int(pc,16) for pc in manifest['sceneRegions']}
    path=source/'source-map.json'
    require(sha(path)==manifest['files'][path.name],'source map mismatch')
    pcs={src for src,*_ in rows}
    require(len(pcs)==s['distinct'],'bad distinct block count')
    targets={}
    with path.open() as stream:
        for line in stream:
            if not line.startswith('"0x'):
                continue
            pc=int(line[1:11],16)+0x400000
            if pc in pcs:
                entry=next(iter(json.loads('{'+line.strip().rstrip(',')+'}').values()))
                require(int(entry['guestVA'],16)==pc,'wrong source VA')
                targets[pc]={int(x,16)+0x400000 for x in entry['targets']}
    require(targets.keys()==pcs,'unknown block')
    local=[]
    counts={k:[0,0] for k in ('linked','missing','crossBucket','dynamic')}
    for src,dst,a,b in rows:
        if dst not in targets[src]:
            category='dynamic'
        elif src>>9!=dst>>9:
            category='crossBucket'
        else:
            category='linked' if src in hot and dst in hot else 'missing'
            local.append((src,dst,a,b))
        counts[category][0]+=a
        counts[category][1]+=b
    plans=[plan(local,hot,cap,minimum)[0] for cap in (255,512,1024,2048)
           for minimum in (5,20,50)]
    selection,added=plan(local,hot,723,5) if wide else plan(local,hot)
    selection['added']=[hex(pc) for pc in added]
    top=[dict(pc=hex(row['pc']),count=row['count']) for row in s['blocks'][:16]]
    return dict(wasm=data['wasm'],sourceMap=manifest['files'][path.name],blocks=manifest['blocks'],
                intervals=s['intervals'],draws=s['draws'],entries=s['entries'],period=s['period'],
                samples=n,distinct=len(pcs),columns=['training','heldOut'],coverage=counts,
                plans=plans,top=top,calls=s['calls'],selection=selection)


def expand(source,report,output):
    """Rebuild the two generated dispatch units from verified guest blocks."""
    manifest=snapshot(source)
    owners=[[int(k,16),int(root,16)] for k,root in report.get('owners',())]
    visits=report.get('strategy')=='block-visits'
    if owners or visits:
        require(manifest['files']['driver.cpp']==report['driver'] and 'regionOwners' not in manifest,
                'wrong cluster baseline')
    if visits:
        require(not owners and manifest['files']['regions.cpp']==report['regions'],'wrong visit baseline')
    expected='u16-driver' if owners or visits else 'u8-driver'
    source_map=manifest['files']['source-map.json']
    pinned=None
    if source_map!=report['sourceMap']:
        # A reviewed AOT addition can leave every selected function unchanged.
        # Pin both the new map and the exact regenerated C++ for that selection.
        pinned=report.get('selection',{}).get('verifiedRegionSources',{}).get(source_map)
        require(not owners and not visits and bool(pinned),'wrong source snapshot')
    require(manifest.get('walkPrefix') and manifest['regionIndex']==expected,'wrong source snapshot')
    old=tuple(int(pc,16) for pc in manifest['sceneRegions'])
    added=report['added'] if owners else report['selection']['added']
    extra=tuple(int(pc,16) for pc in added)
    new=tuple(sorted(old+extra))
    require((extra or owners) and len(set(new))==len(new) and
            new[0]>>12==old[0]>>12 and new[-1]>>12==old[-1]>>12,'incompatible steady selection')
    require(not output.exists() and not output.is_symlink() and not output.resolve().is_relative_to(source.resolve()),
            'provide a fresh output directory outside the source tree')
    wanted=set(new)
    mapping={}
    with (source/'source-map.json').open() as stream:
        for line in stream:
            if line.startswith('"0x') and int(line[1:11],16)+0x400000 in wanted:
                mapping.update(json.loads('{'+line.strip().rstrip(',')+'}'))
    driver=(source/'driver.cpp').read_text()
    before=region_router(old,indexed=True,front=True,wide=expected=='u16-driver')
    require(driver.count(before)==1,'unrecognized region driver')
    wide=len({pc>>9 for pc in new})>255
    after=region_router(new,indexed=True,front=True,wide=wide,owners=owners)
    regions=region_source(source,mapping,new,indexed=True,front=True,walk_prefix=True,owners=owners)
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as work:
        dest=Path(work)/'snapshot'
        shutil.copytree(source,dest)
        (dest/'driver.cpp').write_text(driver.replace(before,after))
        (dest/'regions.cpp').write_text(regions)
        if visits:
            manifest['generator']['tools/perf/visit_regions.py']=sha(Path(__file__).with_name('visit_regions.py'))
        if owners:
            manifest['regionOwners']=owners
            manifest['generator']['tools/perf/cluster_walk.py']=sha(Path(__file__).with_name('cluster_walk.py'))
        if wide:
            manifest['regionIndex']='u16-driver'
            manifest['generator']['tools/build_client.py']=sha(Path(__file__).resolve().parents[1]/'build_client.py')
        manifest['sceneRegions']=[f'0x{pc:08X}' for pc in new]
        for name in ('driver.cpp','regions.cpp'):
            manifest['files'][name]=sha(dest/name)
        require(not pinned or pinned==manifest['files']['regions.cpp'],'changed region translation')
        manifest['generator']['tools/perf/steady_regions.py']=sha(Path(__file__))
        (dest/'manifest.json').write_text(json.dumps(manifest,indent=2,sort_keys=True)+'\n')
        snapshot(dest)
        dest.rename(output)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm')
    cli.add_argument('--wide',action='store_true',help='train up to 723 zones with at least 5 visits per edge')
    cli.add_argument('--build',type=Path)
    cli.add_argument('--source',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--expand',type=Path,help='apply the recorded selection to a fresh generated tree')
    args=cli.parse_args()
    if args.expand:
        if args.build or args.from_wasm or args.wide:
            cli.error('--expand does not run a trace')
        expand(args.source,json.loads(args.expand.read_bytes()),args.output)
    else:
        if not args.from_wasm or not args.build:
            cli.error('provide --build and --from-wasm for sampling')
        data=capture(args.from_wasm,steady=args.build)
        require(data['wasm']==json.loads((args.build/'objects.json').read_bytes())['wasm']['sha256'],
                'unexpected build')
        report=analyze(data,args.source,wide=args.wide)
        args.output.write_text(json.dumps(report,indent=2)+'\n')
        print(report['coverage'])
