"""Sample guest blocks during the verified 44-interval walk after the sewer exit."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import ROOT, require
from tools.build_client import sha
from tools.passage_cache import dungeon_checkpoint
from tools.perf.scene_targets import number
from tools.trace_escape import escape_path
from tools.trace_exterior import boundary
from tools.trace_passage import run


def require_movement(report,leg):
    if 'movement' in report:
        return report['movement']
    # Keep failed windows out of timing results. Show when the interruption
    # occurred without emitting guest memory, inventory or serialized saves.
    step=leg.get('exterior',{})
    down=step.get('down')
    rows=[r for r in leg.get('changes',[]) if down is None or r['n']>=down]
    context=dict(hud=leg.get('hud'),down=down,up=step.get('up'),end=step.get('end'),
                 interrupted=bool(step.get('interrupted')),polls=len(step.get('polls',[])),
                 states=[{k:r.get(k) for k in ('n','id','mq','playerState','menus')} for r in rows[-3:]],
                 stop=report.get('stop'))
    raise ValueError('incomplete exterior walk '+json.dumps(context,separators=(',',':')))


def capture(key,timing=None,steady=None):
    path=escape_path(os.environ['REOBLIVION_IMAGE'])
    options=os.environ.get('NODE_OPTIONS','')+' --import=./tools/perf/walk_blocks.mjs'
    with TemporaryDirectory(prefix='reoblivion-walk-') as work:
        dungeon_checkpoint(ROOT/'build/passage-cache',work,key,gate=True)
        with patch.dict(os.environ,NODE_OPTIONS=options.strip(),
                        REOBLIVION_WALK_STEADY=str(steady.resolve()) if steady else '',
                        REOBLIVION_WALK_TIMING=str(timing.resolve()) if timing else ''):
            trace=run(work,True,restore_dungeon=True,from_sanctum=True,from_key=True,
                      from_sewer=True,escape=path,leave_sewer=True)
    report=boundary(trace)
    build=trace['build']
    movement=require_movement(report,build['escape'])
    return dict(wasm=build['wasmSha256'],sample=build['walkBlocks'],movement=movement)


def coverage(rows,hot,targets,limit=64):
    """Match the static target and 512-byte bucket tests in region_source()."""
    groups={name:[0,0] for name in ('linked','localMissing','crossBucket','other')}
    candidates=[]
    for src,dst,a,b in rows:
        if dst not in targets[src]:
            key='other'
        elif src>>9!=dst>>9:
            key='crossBucket'
        elif src in hot and dst in hot:
            key='linked'
        else:
            key='localMissing'
            if a:
                candidates.append((src,dst,a,b))
        groups[key][0]+=a
        groups[key][1]+=b
    # Choose by the earlier half alone. Even adding a pair may connect other
    # edges within that same bucket, so rescore all later edges afterwards.
    chosen=set()
    zones={pc>>9 for pc in hot}
    for src,dst,a,b in sorted(candidates,key=lambda row:(-row[2],row[0],row[1])):
        add={src,dst}-hot-chosen
        if len(chosen)+len(add)>limit or (src>>9 not in zones and len(zones)>=255):
            continue
        chosen.update(add)
        zones.add(src>>9)
    expanded=hot|chosen
    gains=[0,0]
    for src,dst,a,b in rows:
        if src in expanded and dst in expanded and not (src in hot and dst in hot) and \
                src>>9==dst>>9 and dst in targets[src]:
            gains[0]+=a
            gains[1]+=b
    top=sorted(candidates,key=lambda row:(-row[2],row[0],row[1]))[:12]
    return dict(columns=['first','later'],edges=groups,extraLocal=gains,added=[hex(pc) for pc in sorted(chosen)],
                trainingLeaders=[dict(src=hex(src),dst=hex(dst),first=a,later=b) for src,dst,a,b in top])


def analyze(data,source):
    manifest=json.loads((source/'manifest.json').read_bytes())
    path=source/'source-map.json'
    require(sha(path)==manifest['files'][path.name],'source map mismatch')
    hot=set(map(number,manifest['sceneRegions']))
    sample=data['sample']
    rows=[tuple(map(number,row)) for row in sample['targets']]
    n=number(sample['samples'])
    require(sample['intervals']==44 and n>0 and sum(a for _,_,a,_ in rows)==n//2 and
            sum(b for _,_,_,b in rows)==n-n//2,'unbalanced or incomplete samples')
    pcs={src for src,*_ in rows}
    targets={}
    kinds={}
    with path.open() as stream:
        for line in stream:
            if not line.startswith('"0x'):
                continue
            pc=number(line[1:11])+0x400000
            if pc not in pcs:
                continue
            entry=next(iter(json.loads('{'+line.strip().rstrip(',')+'}').values()))
            require(number(entry['guestVA'])==pc,'bad source map entry')
            targets[pc]={number(x)+0x400000 for x in entry['targets']}
            kinds[pc]=entry['exit']
    require(pcs==kinds.keys(),'unknown retired block')
    hits=Counter()
    exits=Counter()
    for src,dst,a,b in rows:
        hits[src]+=a+b
        exits[kinds[src]]+=a+b
    def top(pcs):
        return [dict(pc=hex(pc),count=hits[pc],exit=kinds[pc],region=pc in hot)
                for pc in sorted(pcs,key=lambda pc:(-hits[pc],pc))[:20]]
    frames=normalize(sample['frames'])
    counts=normalize(sample['distribution'])
    require(len(frames)==44 and len(pcs)==number(sample['distinct']) and
            all(sum(r[k] for r in frames)==number(sample[k]) for k in ('entries','samples','draws')),
            'frame totals do not match')
    order=sorted(pcs,key=lambda pc:(-hits[pc],pc))[:8]
    require([row['pc'] for row in counts]==order and
            all(len(row['hits'])==44 and sum(row['hits'])==hits[row['pc']] for row in counts),
            'inconsistent block distribution')
    per_frame=[[r['entries'],r['draws'],r['samples'],*(row['hits'][i] for row in counts)]
               for i,r in enumerate(frames)]
    calls=sample['calls']
    require(number(calls['total'])==sum(number(row['count']) for row in calls['top'])+number(calls['other']),
            'inconsistent call totals')
    return dict(mode='Node simulated display, original outdoor walk, 1.0.228',
                wasmSha256=data['wasm'],blocks=manifest['blocks'],sourceMap=manifest['files'][path.name],
                movement=data['movement'],intervals=sample['intervals'],draws=number(sample['draws']),
                entries=number(sample['entries']),period=sample['period'],samples=n,distinct=len(pcs),
                calls=normalize(calls),exits=dict(exits.most_common()),inRegion=sum(hits[p] for p in hot),
                hottest=top(pcs),outside=top(pcs-hot),coverage=coverage(rows,hot,targets),
                frameColumns=['entries','draws','samples',*map(hex,order)],frames=per_frame)


def normalize(value):
    if isinstance(value,dict):
        return {k:normalize(v) for k,v in value.items()}
    if isinstance(value,list):
        return list(map(normalize,value))
    return number(value) if isinstance(value,str) and value.startswith('0x') else value


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--time-build',type=Path,help='time one compatible Wasm build without block sampling')
    args=cli.parse_args()
    data=capture(args.from_wasm,args.time_build)
    build=args.time_build or ROOT/'build/post'
    require(data['wasm']==json.loads((build/'objects.json').read_bytes())['wasm']['sha256'],
            'unexpected Wasm revision')
    if args.time_build:
        report=normalize(data)
        frames=report['sample']['frames']
        require(len(frames)==44 and all(row['elapsedUs']>0 for row in frames),'incomplete timing')
        print(report['wasm'],frames[0]['elapsedUs'],sum(r['elapsedUs'] for r in frames[1:]))
    else:
        report=analyze(data,ROOT/'generated/post')
        print(report['samples'],report['entries'],report['coverage']['edges'])
    args.output.write_text(json.dumps(report,indent=2)+'\n')
