"""Chain measured hot exits without merging functions or growing the Wasm stack."""
import argparse
from collections import Counter, defaultdict
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike, route_engine, zone_tail
from tools.perf.bitmap_wrappers import DRIVER, REGIONS
from tools.perf.stack_trial import build_trial
from tools.perf.trace_groups import static_edges
from tools.perf.virtual_calls import PROFILE, DIGEST
from tools.perf.walk_cpu import graph
from tools.perf.zone_context import KEEP
from tools.perf.zone_priority import ARGS, CALL, ROUTE
from tools.perf.zone_split import SAMPLE, DIGEST as ORDINARY_SHA
from tools.perf.zone_tail import CHECK, DEF, HEADER, ROUTER, TAIL, definitions

CONTROL = """
static unsigned __attribute__((address_space(1))) dynamic_tail_disabled,dynamic_tail_hits,dynamic_tail_misses;
extern "C" void dynamic_tail_select(unsigned on) { dynamic_tail_disabled=!on; }
extern "C" unsigned dynamic_tail_count(unsigned i) {
    return i==0 ? dynamic_tail_hits : i==1 ? dynamic_tail_misses : 0;
}
"""
CASE = re.compile(r'^    case (0x[0-9a-f]+)u:\n    L_([0-9a-f]{8}):\n.*?(?=^    (?:case |default:))', re.M | re.S)
END = '        return true;\n'
GUARD = '        if (!left || reob_fault) return true;\n'
# Exclude jump tables and zones with known trap-state regressions in earlier trials.
EXCLUDED = KEEP | {0x6d6200}


def choose(rows, dynamic, ordinary, minimum=16, width=2):
    direct, _ = static_edges(rows, ordinary)
    edges = list(direct)
    for kind, observations in dynamic.items():
        for p, t, a, b in observations:
            require(rows[p]['exit'] == kind and (not t or t in rows), 'invalid dynamic edge')
            edges.append((p, t, a, b))
    selected = defaultdict(dict)
    for p, t, a, b in sorted(edges, key=lambda r: (-r[2], r[0], r[1])):
        if not t or a < minimum or p >> 9 == t >> 9 or {p & ~511, t & ~511} & EXCLUDED:
            continue
        if len(selected[p]) < width:
            selected[p][t] = b
    return selected


def inject(case, pc, targets, names, control):
    marker = f'        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
    require(case.count(marker) == 1 and case.endswith(END) and targets, 'unexpected exit')
    # Existing local transfers and nested call/return pairs keep priority. Only
    # the final fall-out to run() may be replaced by a checked tail transfer.
    before = case.removesuffix(END)
    if not before.endswith(marker + GUARD):
        before += GUARD
    for target in targets:
        require(0x401000 <= target < 0x975000 and target >> 9 != pc >> 9, 'invalid hot target')
        name = names[target & ~511]
        before += f'''        if (c->eip=={target:#x}u) {{
            --left;
            static_cast<volatile uint32_t&>(prev)={target:#x}u;
'''
        if control:
            before += '            ++dynamic_tail_hits;\n'
        before += f'''            [[clang::musttail]] return {name}(c,{target:#x}u,left,prev);
        }}
'''
    if control:
        before += '        ++dynamic_tail_misses;\n'
    return before + END


def transform(driver, regions, rows, selected, control):
    start = driver.index(ROUTER + 'calls_region(')
    end = driver.index('extern "C" {', start)
    router = driver[start:end]
    routes = ROUTE.findall(router)
    names = {int(base, 16): name for name, base in routes}
    require(len(names) == len(routes) and names.keys() == {pc & ~511 for pc in rows}
            and 'uint32_t dynamic_base() { return 0xce0000u; }' in driver, 'unexpected hot routes')
    bodies, cases = {}, {}
    needed = set(selected) | {t for group in selected.values() for t in group}
    for base in sorted({p & ~511 for p in needed}):
        name = names[base]
        text = regions if name.startswith('zone_') else driver
        pos = text.index(DEF + name + '(')
        body = bodies[base] = text[pos:text.index('\n}\n', pos)+3]
        for match in CASE.finditer(body):
            pc = int(match[1], 16)
            require(pc == int(match[2], 16) and pc & ~511 == base and pc not in cases, 'bad active case')
            cases[pc] = match[0]
    require(needed <= cases.keys(), 'missing active case')
    # Exclude calls that already enter a specialized callee. A subsequent
    # nested return is not a new prediction at the original call site.
    jumps = {p: group for p, group in selected.items()
             if not re.search(r'\b\w*zone_[0-9a-f]{8}\(c,', cases[p])}
    sources = sorted({p & ~511 for p in jumps})
    dest = {**names, **{b: f'tail_zone_{b:08x}' for b in sources}}
    known, ordinary = definitions(driver, HEADER), definitions(regions, HEADER)
    helpers, copies, decl = [], [], []
    for base in sources:
        name = names[base]
        body = bodies[base]
        for key in re.findall(r'\bhot_([0-9a-f]{8})\(c\);', body):
            pc = int(key, 16)
            if name.startswith('zone_'):
                require(pc in ordinary and (pc not in known or known[pc] == ordinary[pc]), 'helper mismatch')
                if pc not in known:
                    known[pc] = ordinary[pc]
                    helpers.append(known[pc])
            require(pc in known, 'missing hot helper')
        def rewrite_case(match):
            p = int(match[1], 16)
            return inject(match[0], p, jumps[p], dest, control) if p in jumps else match[0]
        copies.append(CASE.sub(rewrite_case, body.replace(DEF + name + '(', TAIL + dest[base] + '(', 1)))
        decl.append(f'bool {dest[base]}({ARGS});\n')

    def route(match):
        b = int(match[2], 16)
        if b not in sources:
            return match[0]
        return f'if (use_tail) return {dest[b]}(c,va,left,prev); ' + match[0]

    router = ROUTE.sub(route, router).replace('calls_region(' + ARGS + ')', 'calls_region(' + ARGS + ',bool use_tail)')
    require(router.count('if (use_tail)') == len(sources) and router.count('bool use_tail') == 1
            and driver.count(CALL) == driver.count(route_engine.KERNEL) == 1, 'unexpected kernel')
    enabled = '!(g_watch_len|g_dirty_count|recomp_frame_watch)' + (' && !dynamic_tail_disabled' if control else '')
    kernel = driver[end:].replace(route_engine.KERNEL, route_engine.KERNEL + f'\n    const bool use_tail={enabled};')
    kernel = kernel.replace(CALL, CALL[:-1] + ',use_tail)')
    result = (driver[:start] + CHECK + (CONTROL if control else '') + ''.join(decl) + router + kernel
              + '\n' + ''.join(helpers) + ''.join(copies))
    held, counts = Counter(), Counter()
    for p, group in jumps.items():
        kind = rows[p]['exit']
        held[kind] += sum(group.values())
        counts[kind] += len(group)
    require(sources and result.count('[[clang::musttail]]') == counts.total(), 'missing tail edges')
    return result, dict(zones=len(sources), exits=len(jumps), skippedPairs=len(selected)-len(jumps),
                        edges=counts, heldSamples=held)


def generate(source, m, control):
    require(m['files']['driver.cpp'] == DRIVER and m['files']['regions.cpp'] == REGIONS
            and sha(PROFILE) == DIGEST and sha(SAMPLE) == ORDINARY_SHA, 'unexpected trial inputs')
    dyn = json.loads(PROFILE.read_bytes())
    ordinary = json.loads(SAMPLE.read_bytes())
    require(dyn['wasm'] == ordinary['wasm'] and dyn['sourceMap'] == ordinary['sourceMap'] == m['files']['source-map.json'],
            'incompatible profiles')
    rows = graph(source, {int(v, 16) for v in m['sceneRegions']})
    selected = choose(rows, dyn['edges'], ordinary['ordinary']['counts'])
    return transform((source/'driver.cpp').read_text(), (source/'regions.cpp').read_text(), rows, selected, control)


def rewrite(source, paired, *, control=False, stats=None):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    code, report = generate(source, m, control)
    if stats is not None:
        stats.update(report)
    path = source/'driver.cpp'
    path.write_text(code)
    m['files'][path.name] = sha(path)
    m['generator']['tools/perf/dynamic_tail.py'] = sha(Path(__file__))
    if control:
        m['exports'].extend(['dynamic_tail_select', 'dynamic_tail_count'])
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    stats = {}
    wasm = build_trial(args.output, True, partial(rewrite, control=args.control, stats=stats),
                       tail_source='driver.cpp', late_prefix=True)
    linked = zone_tail.verify(args.output/'oblivion.wasm')
    print(json.dumps(dict(**wasm, **linked, selection=stats)))
