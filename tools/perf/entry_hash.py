"""Offline coverage and private fixed-PC router experiment for the reference driver."""
import argparse
from collections import Counter
from functools import partial
import json
import re
from pathlib import Path

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import reference_engine, route_engine, virtual_calls, zone_split
from tools.perf.arena_entries import select
from tools.perf.stack_trial import build_trial
from tools.perf.walk_cpu import graph
from tools.perf.zone_priority import ARGS, DEF, EXCLUDE, HEADER, ROUTE, ROUTER, SWITCH, definitions

SKIP = EXCLUDE | {0x6d6200}
MULT = 2654435761
SHIFT = 22


def slot(pc):
    return ((pc * MULT) & 0xffffffff) >> SHIFT


def choose(edges, bypass, limit):
    """Only train on sampled cross-zone dynamic edges without existing pair links."""
    require(1 <= limit <= 1024, 'invalid entry limit')
    weights = Counter()
    for group in edges.values():
        for src, pc, train, held in group:
            require(0 <= pc <= 0xffffffff and min(train, held) >= 0, 'bad edge')
            if (pc and train and pc >> 9 != src >> 9 and pc & ~511 not in SKIP
                    and (src, pc) not in bypass):
                weights[pc] += train
    slots = {}
    for pc in sorted(weights, key=lambda p: (-weights[p], p)):
        slots.setdefault(slot(pc), pc)
        if len(slots) == limit:
            break
    return slots


def coverage(edges, bypass, slots):
    result = {}
    for kind, group in edges.items():
        counts = Counter()
        for src, pc, _, held in group:
            if not pc:
                key = 'unknown'
            elif src >> 9 == pc >> 9:
                key = 'local'
            elif (src, pc) in bypass:
                key = 'paired'
            elif slots.get(slot(pc)) == pc:
                key = 'exact'
            elif slot(pc) in slots:
                key = 'collision'
            else:
                key = 'empty'
            counts[key] += held
        result[kind] = dict(counts, total=counts.total())
    return result


def workloads(limit):
    inv = select()
    hot = set(inv['added'] + inv['excluded'])
    rows = graph(ROOT / 'generated/post', hot)
    require(sha(zone_split.SAMPLE) == zone_split.DIGEST and
            sha(virtual_calls.PROFILE) == virtual_calls.DIGEST, 'changed samples')
    ordinary = json.loads(zone_split.SAMPLE.read_bytes())
    samples = json.loads(virtual_calls.PROFILE.read_bytes())
    require(samples['wasm'] == inv['baseline'] and
            samples['sourceMap'] == sha(ROOT / 'generated/post/source-map.json'), 'wrong build')
    edges = samples['edges']
    require(all(rows[src]['exit'] == kind and (not pc or pc in hot)
                for kind, group in edges.items() for src, pc, _, _ in group), 'bad dynamic VA')
    calls, _ = virtual_calls.select_virtual(rows, ordinary)
    bypass = {(p, t) for p, t, *_ in calls}
    bypass.update((ret, k) for _, _, k, returns, *_ in calls for ret in returns)
    slots = choose(edges, bypass, limit)
    require(len(slots) == limit, 'insufficient distinct training slots')
    # Separate run. Only the first target of a CALL is the direct successor.
    direct = []
    for src, a, b in ordinary['ordinary']['counts']:
        if src in rows and rows[src]['exit'] in ('call', 'jump', 'fallthrough'):
            pc = virtual_calls.targets(rows[src])[0]
            if pc in hot and src >> 9 != pc >> 9:
                direct.append((src, pc, a, b))
    return slots, edges, bypass, direct


def analyze(limit):
    slots, edges, bypass, direct = workloads(limit)
    return slots, dict(entries=len(slots), zones=len({p >> 9 for p in slots.values()}),
                       dynamic=coverage(edges, bypass, slots),
                       directSources=coverage({'direct': direct}, set(), slots)['direct'])


def transform(driver, regions, slots, *, scoped=False):
    """Keep regions.cpp canonical. Copy missing ordinary helpers into the driver."""
    signature = ROUTER + 'calls_region(' + ARGS + ') {'
    require(driver.count(signature) == 1 and slots and 'fixed_pc_' not in driver + regions,
            'unexpected driver')
    start = driver.index(signature)
    routes = ROUTE.findall(driver[start:driver.index('extern "C" {', start)])
    names = {int(zone, 16): name for name, zone in routes}
    require(len(names) == len(routes), 'ambiguous active zone')
    decl, cases = [], []
    extra, helpers = [], []
    known = definitions(driver, HEADER)
    ordinary = definitions(regions, HEADER)
    for index, pc in sorted(slots.items()):
        zone = pc & ~511
        require(0 < pc <= 0xffffffff and slot(pc) == index and zone in names and zone not in SKIP,
                'invalid fixed entry')
        name = names[zone]
        owner = int(name.startswith('zone_'))
        source = (driver, regions)[owner]
        marker = DEF + name + '('
        require(source.count(marker) == 1, 'missing active zone')
        pos = source.index(marker)
        body = source[pos:source.index('\n}\n', pos) + 3]
        label = f'    case {pc:#x}u:\n    L_{pc:08x}:\n'
        require(body.count(SWITCH) == body.count(label) == 1, 'missing exact case')
        dst = f'fixed_pc_{pc:08x}'
        decl.append(f'bool {dst}({ARGS});\n')
        # The optimizer removes the constant switch. Preserve all internal gotos.
        if owner:
            for key in re.findall(r'\bhot_([0-9a-f]{8})\(c\);', body):
                va = int(key, 16)
                require(va in ordinary and known.get(va, ordinary[va]) == ordinary[va],
                        'missing or conflicting ordinary helper')
                if va not in known:
                    known[va] = ordinary[va]
                    helpers.append(known[va])
        extra.append(body.replace(marker, DEF + dst + '(', 1).replace(
            SWITCH, f'    switch ({pc:#x}u) {{\n'))
        cases.append(f'    case {index}: if (va=={pc:#x}u) return {dst}(c,va,left,prev); break;\n')
    if scoped:
        # Compare the full VA only after the original route picks its zone.
        # Every miss still enters the unmodified active function.
        by_zone = {}
        for pc in slots.values():
            by_zone.setdefault(pc & ~511, []).append(pc)

        def specialize(match):
            targets = by_zone.pop(int(match[2], 16), ())
            if not targets:
                return match[0]
            checks = ''.join(f'if (va=={pc:#x}u) return fixed_pc_{pc:08x}(c,va,left,prev); '
                             for pc in targets)
            return '{ ' + checks + match[0] + ' }'

        end = driver.index('extern "C" {', start)
        router = ROUTE.sub(specialize, driver[start:end])
        require(not by_zone, 'missing scoped destination')
        return (driver[:start] + ''.join(decl) + router + driver[end:]
                + '\n' + ''.join(helpers) + ''.join(extra))
    # No initialized data table that could move the guest arena.
    probe = f'\n    switch ((va*{MULT}u)>>{SHIFT}) {{\n' + ''.join(cases) + '    }\n'
    return (driver[:start] + ''.join(decl) + signature + probe + driver[start + len(signature):]
            + '\n' + ''.join(helpers) + ''.join(extra))


def rewrite(source, paired, *, slots, scoped=False):
    require(paired, 'expected late reference prefix')
    reference_engine.rewrite(source, True)
    manifest = snapshot(source)
    require(manifest['files']['driver.cpp'] == route_engine.DRIVER, 'unexpected reference driver')
    path = source / 'driver.cpp'
    path.write_text(transform(path.read_text(), (source / 'regions.cpp').read_text(), slots, scoped=scoped))
    manifest['files'][path.name] = sha(path)
    manifest['generator']['tools/perf/entry_hash.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--limit', type=int, default=64)
    cli.add_argument('--output', type=Path, help='optional independent private build')
    args = cli.parse_args()
    selected, stats = analyze(args.limit)
    if args.output:
        stats['wasm'] = build_trial(args.output, True, partial(rewrite, slots=selected), late_prefix=True)
    print(json.dumps(stats, indent=2))
