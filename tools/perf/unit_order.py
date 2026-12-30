"""Find frequent static successor pairs in ordered cold dispatch samples.

Only the cold dispatcher is observed. Adjacency alone does not exclude
intervening hot work or a yield. The source map filters impossible direct
successors. Any future specialized path still needs runtime guards.
"""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
from itertools import groupby, pairwise
import json
from pathlib import Path

from tools.analyze.pe import ROOT, require
from tools.perf import unit_counts, unit_soak, unit_window
from tools.perf.walk_cpu import graph


def static_edges(rows):
    edges = set()
    for pc, row in rows.items():
        kind = row['exit']
        if kind not in ('branch', 'fallthrough', 'jump', 'call'):
            continue
        # The second address on a direct CALL is the synthetic continuation.
        targets = row['targets'][:1] if kind == 'call' else row['targets']
        for target in targets:
            edges.add((pc, int(target, 16)+0x400000))
    return edges


def rank(traces, rows, limit=20):
    require(len(traces) == 4 and all(traces), 'expected four complete PC traces')
    edges = static_edges(rows)
    windows = [Counter(pair for pair in pairwise(trace) if pair in edges) for trace in traces]
    train, held = windows[0]+windows[1], windows[2]+windows[3]
    def select(candidates):
        order = sorted(candidates, key=lambda pair:(-train[pair], pair))[:limit]
        return [dict(pc=f'{pc:08x}', target=f'{target:08x}', kind=rows[pc]['exit'],
                     counts=[w[pc,target] for w in windows]) for pc,target in order]
    pairs = select(train)
    loops = select(pair for pair in train if pair[0] == pair[1])
    for row in loops:
        pc = int(row['pc'],16)
        row['longest'] = [max((sum(1 for _ in run) for value,run in groupby(trace)
                               if value == pc), default=0) for trace in traces]
    return dict(calls=list(map(len,traces)), matched=[w.total() for w in windows],
                heldTop=sum(held[p] for p in sorted(train,key=lambda p:(-train[p], p))[:limit]),
                heldCalls=sum(map(len, traces[2:])), pairs=pairs, loops=loops)


def priorities(traces, rows, limit=12):
    """Choose at most two leading PCs per unit using the first two frames only."""
    require(len(traces) == 4 and all(traces), 'expected four complete PC traces')
    counts = [Counter(t) for t in traces]
    train = counts[0]+counts[1]
    groups = defaultdict(list)
    for pc in train:
        groups[rows[pc]['unit']].append(pc)
    ranked = []
    for name, pcs in groups.items():
        top = sorted(pcs, key=lambda pc:(-train[pc], pc))[:2]
        hits = [sum(c[pc] for pc in top) for c in counts]
        ranked.append(dict(unit=name, top=[f'{pc:08x}' for pc in top], hits=hits))
    ranked.sort(key=lambda row:(-sum(row['hits'][:2]),row['unit']))
    return [dict(row, calls=[sum(n for pc,n in c.items() if rows[pc]['unit'] == row['unit'])
                             for c in counts]) for row in ranked[:limit]]


def choose(bases, train, width=512, minimum=300):
    """Select the busiest half-open window per unit, breaking ties by address."""
    grouped = defaultdict(Counter)
    for pc in train:
        index = bisect_right(bases, pc)-1
        require(index >= 0, 'PC below first unit')
        grouped[bases[index]][pc] += 1
    for unit, counts in sorted(grouped.items()):
        if counts.total() < minimum:
            continue
        best = current = left = 0
        keys = sorted(counts)
        for pc in keys:
            current += counts[pc]
            while pc-keys[left] >= width:
                current -= counts[keys[left]]
                left += 1
            if current > best:
                best, start = current, keys[left]
        if 2*best >= counts.total():
            yield unit, start, start+width-1


def ordered_commands(wasm, data):
    require(data['reload']['wasmSha256'] == unit_counts.LIST_DIGEST, 'need ordered list run')
    unit_soak.evidence(data)
    a, b, c, d = [w['unitSample']['trace'] for w in data['reload']['soak'][1:]]
    for unit, start, end in choose(data['unitBases'], a+b):
        direct, pcs = unit_window.extract(wasm, unit, named_list=True)
        keys = set(pcs)
        held = [pc for pc in c+d if pc in keys]
        require(held, 'empty held unit')
        end = min(end, max(pcs))
        candidate = unit_window.prepend(direct, pcs, start, end)
        blob = unit_window.module(direct, candidate, pcs)
        yield unit_window, dict(wasm=blob.hex(), pcs=pcs, held=held, bench=True, source='trace',
                                start=start, end=end, addedBytes=len(candidate)-len(direct))


def analyze(data):
    require(data['reload']['wasmSha256'] == unit_counts.LIST_DIGEST, 'need ordered list run')
    unit_soak.evidence(data)
    traces = [w['unitSample']['trace'] for w in data['reload']['soak'][1:]]
    rows = graph(ROOT/'generated/post', {pc for trace in traces for pc in trace})
    return dict(**rank(traces, rows), priorities=priorities(traces, rows))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report', type=Path)
    args = cli.parse_args()
    print(json.dumps(analyze(json.loads(args.report.read_bytes())), indent=2))
