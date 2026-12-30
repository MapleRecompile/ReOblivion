"""Rebuild the opening-cell plan from a single ordered run(1) PC trace."""
from collections import Counter, defaultdict
import json
from pathlib import Path
import sys

from tools.build_client import ROOT
from tools.scene_routes import slot, validate


def group(trace, mapping):
    counts = Counter(trace)
    edges = Counter(zip(trace, trace[1:]))
    # Greedily join the busiest edges first. Break ties in trace order.
    owners = {p: {p} for p, n in counts.items()
              if n >= 3 and f'0x{p-0x400000:08X}' in mapping}
    for (p, t), _ in edges.most_common():
        if p not in owners or t not in owners or owners[p] is owners[t]:
            continue
        if len(owners[p]) + len(owners[t]) <= 48:
            merged = owners[p] | owners[t]
            for member in merged:
                owners[member] = merged

    links = defaultdict(list)
    incoming = counts.copy()
    for (p, t), n in edges.most_common():
        if p in owners and t in owners[p] and len(links[p]) < 3:
            links[p].append(t)
            incoming[t] -= n
    # Assign a colliding slot to the more frequent external entry.
    slots = {}
    for p, n in incoming.most_common():
        if n and p in owners:
            slots.setdefault(slot(p), p)

    plan = []
    # Preserve the original compiler's register spills on exceptional exits.
    excluded = {0x5663f0, 0x75703e, 0x7a9100}
    for pc in sorted(owners):
        members = owners[pc]
        if pc != min(members) or excluded & members:
            continue
        heads = sorted(members.intersection(slots.values()), key=lambda p: -incoming[p])
        if heads:
            plan.append([heads, [[p, *links[p]] for p in sorted(members)]])
    # Keep both exits of this sampler-state branch in the same group.
    # Splitting the rare load from the branch changed last() on a trap.
    branch, load, store = 0x6dfe67, 0x6dfe6f, 0x6dfe7d
    if [[load], [[load]]] in plan:
        for heads, rows in plan:
            if branch in heads and store in heads and [branch, store] in rows:
                heads.append(load)
                edge = next(row for row in rows if row[0] == branch)
                edge.append(load)
                rows.append([load, store])
                rows.sort()
                plan.remove([[load], [[load]]])
                break
    validate(plan)
    return plan


if __name__ == '__main__':
    mapping = json.loads((ROOT / 'generated/release/engine/source-map.json').read_bytes())
    plan = group(json.loads(Path(sys.argv[1]).read_bytes())['chunk'], mapping)
    print('[\n' + ',\n'.join(json.dumps(g, separators=(',', ':')) for g in plan) + '\n]')
