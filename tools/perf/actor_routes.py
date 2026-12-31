"""Extend shared routes from independent little-endian uint32 run(1) traces."""
from array import array
from collections import Counter
import json
from pathlib import Path
import sys

from tools.build_client import ROOT
from tools.perf.opening_routes import group_counts
from tools.scene_routes import BATCH, release_plan, slot, validate


def extension(base, frames, mapping):
    counts, edges = Counter(), Counter()
    for path in sorted(frames):
        trace = array('I')
        trace.frombytes(path.read_bytes())
        if sys.byteorder != 'little':
            trace.byteswap()
        counts.update(trace)
        edges.update(zip(trace, trace[1:]))

    busy = set(validate(base))
    candidates = group_counts(
        Counter({p: n for p, n in counts.items() if p not in busy}),
        Counter({(p, q): n for (p, q), n in edges.items() if p not in busy and q not in busy}),
        mapping)
    used = {slot(p) for heads, _ in base for p in heads}
    plan = [[heads.copy(), rows] for heads, rows in base]
    for heads, rows in candidates:
        heads = [p for p in heads if slot(p) not in used]
        if heads and sum(counts[p] for p, *_ in rows) >= 12 * len(rows):
            plan.append([heads, rows])
            used.update(slot(p) for p in heads)

    owners = {p: heads for heads, rows in plan for p, *_ in rows}
    links = {p: targets for _, rows in plan for p, *targets in rows}
    incoming = Counter()
    for (p, q), n in edges.items():
        if q in owners and q not in links.get(p, ()):
            incoming[q] += n
    for pc, count in incoming.most_common():
        if count >= 10 and slot(pc) not in used:
            owners[pc].append(pc)
            used.add(slot(pc))
    for pc in (*BATCH, 0x744c16):
        if pc in owners and slot(pc) not in used:
            owners[pc].append(pc)
            used.add(slot(pc))

    # Keep original dispatch for groups where inlining changes register
    # spills at exceptional exits in the bounded comparison.
    excluded = {0x552add, 0x71b6a6, 0x71bce6, 0x724936, 0x753da0, 0x754e9f,
                0x754f3f, 0x7bca9f, 0x552ac9, 0x71bc75, 0x725240, 0x770530,
                0x7a2ca8, 0x7ceddf, 0x81d844, 0x82ffed, 0x86b59b,
                0x765ca9, 0x7718f0}
    entries, groups = [], []
    for i, (heads, rows) in enumerate(plan):
        if any(p in excluded for p, *_ in rows):
            continue
        if i >= len(base):
            groups.append([heads, rows])
        elif heads != base[i][0]:
            entries.append([rows[0][0], *heads[len(base[i][0]):]])
    return entries, groups


if __name__ == '__main__':
    mapping = json.loads((ROOT / 'generated/release/engine/source-map.json').read_bytes())
    entries, groups = extension(release_plan(actors=False), map(Path, sys.argv[1:]), mapping)

    def lines(items):
        return ',\n'.join(json.dumps(row, separators=(',', ':')) for row in items)

    print('{\n"entries":[\n' + lines(entries) + '\n],\n"groups":[\n' + lines(groups) + '\n]\n}')
