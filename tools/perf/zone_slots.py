"""Trial arithmetic indexing of sparse PC switches in the combined inline driver."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import combined
from tools.perf.stack_trial import build_trial
from tools.perf.virtual_calls import PROFILE, DIGEST

DRIVER = '2eb1765b92452e7f454b4c08da7d5489f099027c3d3a4f3107322aec78d23b45'
ZONE = re.compile(r'^__attribute__\(\(noinline\)\) bool (?:stack|pair|arena|prefix)_zone_'
                  r'([0-9a-f]{8})\([^\n]+\) \{\n    switch \(va\) \{\n.*?^\}', re.M | re.S)
CASE = re.compile(r'^    case (0x[0-9a-f]+)u:\n    L_([0-9a-f]{8}):', re.M)


def plan(pcs):
    """Search deterministic odd multipliers. A miss remains a sparse switch."""
    require(len(set(pcs)) == len(pcs), 'duplicate PC')
    if len(pcs) < 8 or max(pcs)-min(pcs) < 4*len(pcs):
        return None
    for bits in range((len(pcs)-1).bit_length(), 7):
        if 1 << bits > 4*len(pcs):
            break
        for i in range(1, 513, 2):
            factor = (i*0x9e3779b1) & 0xffffffff
            slots = [(pc*factor & 0xffffffff) >> (32-bits) for pc in pcs]
            if len(set(slots)) == len(pcs):
                return factor, 32-bits, dict(zip(pcs, slots))


def lower(body, pcs, layout):
    factor, shift, slots = layout
    require(body.count('    switch (va) {') == body.count('    default: return false;') == 1
            and body.count('    case ') == len(pcs), 'unexpected switch')
    body = body.replace('    switch (va) {', f'    switch ((va * {factor}u) >> {shift}) {{')
    # Even a PC from another zone can land on a populated slot. Validate
    # the complete address before the label. Local goto edges bypass it.
    def emit(m):
        pc = int(m[1],16)
        require(pc == int(m[2],16), 'mismatched local label')
        return (f'    case {slots[pc]}u:\n        if (va != {pc:#x}u) return false;\n'
                f'    L_{pc:08x}:')
    result, count = CASE.subn(emit, body)
    require(count == len(pcs), 'missing case')
    return result


def transform(driver):
    active = set(re.findall(r'return (\w+_zone_[0-9a-f]{8})\(c,va,left,prev\);', driver))
    chosen = {}
    def zone(m):
        if m[0].split('bool ', 1)[1].split('(', 1)[0] not in active:
            return m[0]
        pcs = [int(row[1], 16) for row in CASE.finditer(m[0])]
        base = int(m[1],16)
        if len(pcs) != m[0].count("    case "):  # Custom pre-label hooks.
            return m[0]
        layout = plan(pcs)
        if layout is None:
            return m[0]
        require(base not in chosen and all(pc & ~511 == base for pc in pcs), 'bad zone')
        chosen[base] = pcs
        return lower(m[0], pcs, layout)
    result = ZONE.sub(zone, driver)
    return result, chosen


def coverage(chosen):
    require(sha(PROFILE) == DIGEST, 'unexpected dynamic edges')
    pcs = {pc for group in chosen.values() for pc in group}
    held = [0, 0]
    for group in json.loads(PROFILE.read_bytes())['edges'].values():
        for _, pc, _, n in group:
            if pc:
                held[pc in pcs] += n
    return dict(zones=len(chosen), entries=len(pcs), heldHits=held[1], heldKnown=sum(held))


def rewrite(source, paired):
    combined.rewrite(source, paired, inline=True)
    manifest = snapshot(source)
    path = source/'driver.cpp'
    require(manifest['files'][path.name] == sha(path) == DRIVER, 'unexpected inline driver')
    driver, chosen = transform(path.read_text())
    require(chosen, 'no indexed zones')
    print(json.dumps(coverage(chosen)), flush=True)
    path.write_text(driver)
    manifest['files'][path.name] = sha(path)
    manifest['generator']['tools/perf/zone_slots.py'] = sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2)+'\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, rewrite, late_prefix=True)))
