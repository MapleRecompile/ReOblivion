"""Extend the release plan using three consecutive market run(1) frames."""
from collections import Counter
import json
from pathlib import Path
import sys

from tools.build_client import ROOT
from tools.perf.opening_routes import group
from tools.scene_routes import PLAN, slot, validate


def extension(base, trace, mapping):
    busy = set(validate(base))
    occupied = {slot(pc) for heads, _ in base for pc in heads}
    counts = Counter(trace)
    # A separator prevents the trainer from joining two blocks across an
    # intervening region that belongs to the original plan.
    candidates = group([0 if pc in busy else pc for pc in trace], mapping)
    extra = []
    for heads, rows in candidates:
        heads = [pc for pc in heads if slot(pc) not in occupied]
        if heads and sum(counts[row[0]] for row in rows) >= 12:
            extra.append([heads, rows])

    plan = [[heads.copy(), rows] for heads, rows in base] + extra
    owners = {pc: heads for heads, rows in plan for pc, *_ in rows}
    links = {pc: targets for _, rows in plan for pc, *targets in rows}
    occupied.update(slot(pc) for heads, _ in extra for pc in heads)
    # An import or a different caller can return into an existing group.
    incoming = Counter(q for p, q in zip(trace, trace[1:])
                       if q in owners and q not in links.get(p, ()))
    for pc, count in incoming.most_common():
        if count >= 6 and slot(pc) not in occupied:
            owners[pc].append(pc)
            occupied.add(slot(pc))

    # Adding entry points changed register spills on exceptional exits
    # in the bounded dispatcher comparison. Keep these groups intact.
    excluded = {0x552add, 0x724936, 0x753da0, 0x552ac9, 0x770530, 0x86b59b}
    entries, groups = [], []
    for i, (heads, rows) in enumerate(plan):
        if any(row[0] in excluded for row in rows):
            continue
        if i >= len(base):
            groups.append([heads, rows])
        elif heads != base[i][0]:
            entries.append([rows[0][0], *heads[len(base[i][0]):]])
    return entries, groups


if __name__ == '__main__':
    mapping = json.loads((ROOT / 'generated/release/engine/source-map.json').read_bytes())
    entries, groups = extension(json.loads(PLAN.read_bytes()),
                                json.loads(Path(sys.argv[1]).read_bytes()), mapping)

    def lines(items):
        return ',\n'.join(json.dumps(row, separators=(',', ':')) for row in items)

    print('{\n"entries":[\n' + lines(entries) + '\n],\n"groups":[\n' + lines(groups) + '\n]\n}')
