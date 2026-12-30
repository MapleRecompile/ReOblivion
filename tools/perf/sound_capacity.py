"""Lower bound on sound payload that must move out of a single 100 ms window.

Only the observed network ranges count. Ignore token debt, other traffic,
responses and CPU time. A fit does not imply the frame will meet its deadline.
"""
import argparse
from collections import defaultdict
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import sound_reads, sound_stages

SLOT = 4096
LIMIT = 64


def resolution(samples):
    quanta = {s['demand'].get('audioQuantum',SLOT) for s in samples[1:]}
    require(len(quanta)==1 and quanta <= {1024,SLOT}, 'inconsistent short window resolution')
    return quanta.pop()


def capacity(sizes, quantum=SLOT):
    """Keep the most payload within 256 KiB. Prefer fewer early pages on ties."""
    require(quantum in (1024,SLOT),'invalid accounting quantum')
    limit = LIMIT*SLOT//quantum
    best = {0:(0,0)}
    charged = 0
    for size in sizes:
        require(type(size) is int and 0<size<=65536, 'invalid page size')
        cost = (size+quantum-1)//quantum
        charged += cost
        for slots in range(limit-cost,-1,-1):
            if slots in best:
                payload,count = best[slots]
                best[slots+cost] = max(best.get(slots+cost,(0,0)),(payload+size,count+1))
    kept,count = max(best.values())
    return dict(bytes=sum(sizes), charged=charged*quantum, earlyBytes=sum(sizes)-kept,
                earlyPages=len(sizes)-count)


def compare_charges(frames):
    """Replay per-frame sound costs, holding only the wire requests fixed."""
    old = new = 0
    fit = []
    for frame,pages in frames.items():
        lengths = [size for size,_ in pages.values()]
        previous = sum((size+4095)//4096*4096 for size in lengths)
        current = sum((size+1023)//1024*1024 for size in lengths)
        old += previous
        new += current
        if current<=LIMIT*SLOT<previous:
            starts = [start for _,start in pages.values()]
            fit.append(dict(frame=frame,bytes=sum(lengths),old=previous,new=current,
                            spanUs=max(starts)-min(starts)))
    return dict(charge4096=old,charge1024=new,newlyFit=fit)


def analyze(data, history=(), root=None):
    game = data['reload']
    checked = sound_stages.checked_sizes(game,root) if root else None
    sound_stages.analyze(data,root)
    frames = defaultdict(dict)
    sizes = {}
    for sample in game['soak'][1:]:
        demand = sample['demand']
        for receipt, timing in zip(demand['soundReceipts'],demand['soundTiming']):
            frame,number,_ = receipt
            p,_ = sound_stages.unpack(timing)
            if p['wire'] is None:
                continue
            require(number not in sizes, 'repeated network page')
            sizes[number] = p['wire']
            frames[frame][number] = (p['wire'],p['dispatch'])
    quantum = resolution(game['soak'])
    bursts = []
    for frame, pages in frames.items():
        lengths,starts = zip(*pages.values())
        cost = capacity(lengths,quantum)
        if cost['earlyPages']:
            span = max(starts)-min(starts)
            require(span>=100000, 'observed burst violated short window')
            bursts.append(dict(frame=frame,spanUs=span,**cost))
    result = dict(charges=compare_charges(frames),bursts=bursts,overRaw=sum(b['bytes']>LIMIT*SLOT for b in bursts),
                  earlyBytes=sum(b['earlyBytes'] for b in bursts),
                  earlyPages=sum(b['earlyPages'] for b in bursts))
    if history:
        # A page observed in every previous turn is a candidate, not a guarantee.
        common = None
        for old in history:
            prev = old['reload']
            require(prev['assets']['release']==game['assets']['release'] and
                    prev['wasmSha256']==game['wasmSha256'], 'different release')
            require(old!=data,'target cannot train itself')
            sound_reads.summarize(old)
            seen = {row[1] for w in prev['soak'][1:] for row in w['demand']['soundReceipts']}
            common = seen if common is None else common & seen
        unused = common - sizes.keys()
        remaining = [capacity([size for n,(size,_) in pages.items() if n not in common],quantum)
                     for pages in frames.values()]
        result['history'] = dict(common=len(common),unused=len(unused),
            usefulBytes=sum(sizes[n] for n in common-unused),
            unusedBytes=sum(checked(n) for n in unused) if checked else None,
            stillOver=sum(bool(b['earlyPages']) for b in remaining),
            stillEarlyBytes=sum(b['earlyBytes'] for b in remaining))
    return result


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('report',type=Path)
    parser.add_argument('history',type=Path,nargs='*')
    parser.add_argument('--packs',type=Path)
    args = parser.parse_args()
    print(json.dumps(analyze(json.loads(args.report.read_bytes()),
        [json.loads(p.read_bytes()) for p in args.history],args.packs),indent=2))
