"""Split list-free to queue-check intervals between consecutive observed actors."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import path_callers, path_clock

VISIT = (1, 0x5f614e)
CHECK = (2, 0x63474d)
LIST = [(6, 0x5ee9ed), (7, 0x5ee9ed)]
CHANGE = (1, 0x453bf9)
FLAG = (1, 0x4d0ffb)
LOOKUP = (8, 0x4ceec2)


def split(marks, trace):
    """Use validated caller rows. Never pair across an observation boundary."""
    rows, ids = trace['rows'], trace['activityIds']
    sites = [(tag, pc) for _, tag, pc in rows]
    neighbors = None
    if 'hours' in trace:
        actors = [actor if (parent, root) == (0x65e446, 0x66367a) else 0
                  for actor, parent, root, *_ in trace['hours']['values'] if actor]
        neighbors = set(zip(actors, actors[1:]))
    groups = defaultdict(Counter)
    counts = Counter()
    search = False
    for i, (_, kind, thread, *_) in enumerate(marks):
        if kind in (3, 4):
            search = kind == 3
        if not i or kind != 1 or search or thread != 1 or marks[i-1][1:3] not in ([6, 1], [7, 1]):
            continue
        start, stop = trace['points'][i-1][1], trace['points'][i][1]
        visits = [j for j in range(start, stop) if sites[j] == VISIT]
        for left, right in zip(visits, visits[1:]):
            if sites[left+1:left+3] != LIST:
                continue
            counts['candidates'] += 1
            checks = [j for j in range(left+3, right) if sites[j] == CHECK]
            pair = ids[left], ids[right]
            if len(checks) != 1 or ids[checks[0]] != pair[1] or pair[0] == pair[1]:
                counts['unmatched'] += 1
                continue
            if neighbors is not None and pair not in neighbors:
                counts['outsideLow'] += 1
                continue
            end = checks[0]
            middle = sites[left+3:end]
            if not middle:
                key = 'direct'
            elif middle == [CHANGE]:
                key = 'change'
            elif middle == [CHANGE, (1, 0x5fe6c0), (1, 0x5d7f27)]:
                key = 'paired'
            elif LOOKUP in middle:
                key = 'lookup'
            else:
                key = 'other'
            # Each endpoint is a sampled timestamp. Keep zero-length spans.
            t0, t1 = rows[left+2][0], rows[end][0]
            first = rows[left+3][0] if middle else t1
            last = rows[end-1][0] if middle else t1
            groups[key].update(spans=1, us=t1-t0, beforeUs=first-t0, middleUs=last-first,
                               afterUs=t1-last, changes=middle.count(CHANGE),
                               flags=middle.count(FLAG), lookups=middle.count(LOOKUP))
    return dict(frame=trace['frame'], clockChecked=neighbors is not None, counts=dict(counts),
                threadSites=dict(Counter(hex(pc) for tag, pc in sites if tag == 1)), groups=dict(groups))


def evidence(data):
    verify = path_clock if data['sidecarSha256'] == path_clock.DIGEST else path_callers
    summary = verify.evidence(data)
    require('identities' in summary, 'actor identity trace required')
    samples = data['reload']['soak']
    trace = next(s['callTrace'] for s in samples if s['callTrace'])
    marks = next(m for s in samples for n, _, m in s['phases'] if n == summary['frame'])
    return split(marks, trace)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('report', type=Path)
    print(json.dumps(evidence(json.loads(parser.parse_args().report.read_bytes())), indent=2))
