"""Rank cold caller CPU samples by static direct target, not dynamic edge counts."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re

from tools.analyze.pe import ROOT, require
from tools.perf.outdoor_cpu import histogram

BLOCK = re.compile(r'void fn_([0-9a-f]{8})\([^\n]+\) \{(.*?)\n\}', re.S)
CALL = re.compile(r'/\* [0-9a-f]{8} CALL 0x([0-9a-f]+) \*/')


def rank(profiles, source):
    require(len(profiles) == 4, 'expected four CPU windows')
    windows = [histogram(p) for p in profiles]
    wanted = {pc for window in windows for kind, pc in window if kind == 'fn'}
    seen = set()
    callers = defaultdict(list)
    units = defaultdict(list)
    selectors = {pc for window in windows for kind, pc in window if kind == 'unit'}
    for path in source.glob('blocks_*.cpp'):
        code = path.read_text()
        names = re.findall(r'bool unit_([0-9a-f]{8})\(', code)
        require(len(names) == 1 and names[0] not in units, 'unexpected unit '+path.name)
        members = units[names[0]]
        for pc, body in BLOCK.findall(code):
            if pc not in wanted:
                continue
            require(pc not in seen, 'duplicate translated block '+pc)
            seen.add(pc)
            members.append(pc)
            targets = CALL.findall(body)
            require(len(targets) <= 1, 'ambiguous direct call '+pc)
            if targets:
                callers[targets[0].zfill(8)].append(pc)
    require(seen == wanted, f'missing {len(wanted-seen)} sampled blocks')
    # Select targets on the first two windows, leaving late spikes out of training.
    require(selectors <= units.keys(), 'missing sampled unit')
    unit_rows = []
    for unit, pcs in units.items():
        dispatch = [w['unit', unit] for w in windows]
        blocks = [sum(w['fn', pc] for pc in pcs) for w in windows]
        score = sum(dispatch[:2])+sum(blocks[:2])
        if score:
            unit_rows.append(dict(unit=unit, selectorSamples=dispatch, blockSamples=blocks, train=score))
    unit_rows.sort(key=lambda row: (-row['train'], row['unit']))
    rows = {}
    for target, pcs in callers.items():
        samples = [sum(w['fn', pc] for pc in pcs) for w in windows]
        if sum(samples[:2]):
            rows[target] = dict(target=target, callerSamples=samples, sampledBlocks=sorted(pcs))
    order = sorted(rows, key=lambda t: (-sum(rows[t]['callerSamples'][:2]), t))
    return dict(active=[sum(n for (k, _), n in w.items() if k != 'idle') for w in windows],
                units=unit_rows[:15], ranked=[rows[t] for t in order[:15]])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('profile', type=Path)
    parser.add_argument('--source', type=Path, default=ROOT/'generated/post/src')
    args = parser.parse_args()
    print(json.dumps(rank(json.loads(args.profile.read_bytes())['cpuLeaves'], args.source), indent=2))
