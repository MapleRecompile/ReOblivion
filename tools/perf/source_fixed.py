"""Try one ordinary, fixed-entry call at selected dynamic exits in a private driver."""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import entry_hash, reference_engine, route_engine
from tools.perf.dynamic_tail import CASE, END, EXCLUDED, GUARD
from tools.perf.stack_trial import build_trial
from tools.perf.zone_priority import ARGS, CALL, DEF, HEADER, ROUTE, ROUTER, definitions

CONTROL = '''
static_assert(image_base<=0x401000u && image_base+image_size>=0x975000u);
static_assert(stub_base>=0x975000u && return_sentinel<0x401000u);
static unsigned __attribute__((address_space(1))) route_enabled,route_runs;
extern "C" void route_select(unsigned on) { route_enabled=on!=0; }
extern "C" unsigned route_count() { return route_runs; }
'''


def choose(slots, edges, bypass):
    """Retain only sampled dynamic sources. Never use validation weights to break ties."""
    require(set(edges) == {'indirect-call', 'indirect-jump', 'return'}, 'expected dynamic edges')
    paired = {p for p, t, _, _ in edges['indirect-call'] if (p, t) in bypass}
    targets = set(slots.values())
    groups = defaultdict(list)
    for rows in edges.values():
        for pc, dst, train, held in rows:
            if (train >= 128 and dst in targets and pc >> 9 != dst >> 9 and
                    pc not in paired and (pc, dst) not in bypass and
                    not {pc & ~511, dst & ~511} & EXCLUDED):
                groups[pc].append((dst, train, held))
    return {pc: {dst: held for dst, _, held in sorted(group, key=lambda e: (-e[1], e[0]))[:2]}
            for pc, group in groups.items()}


def selection():
    slots, edges, bypass, _ = entry_hash.workloads(64)
    paths = choose(slots, edges, bypass)
    stats = dict(sources=len(paths), zones=len({p >> 9 for p in paths}),
                 targets=len({t for group in paths.values() for t in group}),
                 edges=sum(map(len, paths.values())), held=sum(sum(g.values()) for g in paths.values()))
    require(stats == dict(sources=82, zones=62, targets=64, edges=87, held=61278),
            'unexpected source selection')
    return paths, stats


def inject(case, pc, targets):
    marker = f'        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
    require(case.count(marker) == 1 and case.endswith(END) and 1 <= len(targets) <= 2
            and not re.search(r'\b\w*zone_[0-9a-f]{8}\(c,', case), 'unsupported source exit')
    before = case.removesuffix(END)
    if GUARD not in before[before.index(marker):]:
        before += GUARD
    for dst in targets:
        require(0x401000 <= dst < 0x975000 and pc >> 9 != dst >> 9
                and not {pc & ~511, dst & ~511} & EXCLUDED, 'invalid transfer')
        before += f'''        if (c->eip=={dst:#x}u) {{
            --left;
            static_cast<volatile uint32_t&>(prev)={dst:#x}u;
            return fixed_pc_{dst:08x}(c,{dst:#x}u,left,prev);
        }}
'''
    return before + END


def transform(driver, regions, paths):
    """Reuse the original fixed copies, replacing their scoped router with source guards."""
    targets = {t for group in paths.values() for t in group}
    slots = {entry_hash.slot(t): t for t in targets}
    require(len(slots) == len(targets) and 'route_enabled' not in driver and
            driver.count('uint32_t dynamic_base() { return 0xce0000u; }') == 1,
            'unexpected slots or host layout')
    fixed = entry_hash.transform(driver, regions, slots, scoped=True)
    marker = ROUTER + 'calls_region('
    start = driver.index(marker)
    router = driver[start:driver.index('extern "C" {', start)]
    routes = ROUTE.findall(router)
    names = {int(zone, 16): name for name, zone in routes}
    sources = {pc & ~511 for pc in paths}
    require(len(names) == len(routes) and sources <= names.keys(), 'unknown active source')
    known = definitions(fixed, HEADER)
    ordinary = definitions(regions, HEADER)
    helpers, copies, decl = [], [], []
    pending = set(paths)

    def patch(match):
        pc = int(match[1], 16)
        if pc not in paths:
            return match[0]
        require(pc in pending and int(match[2], 16) == pc and pc & ~511 == zone,
                'bad source label')
        pending.remove(pc)
        return inject(match[0], pc, paths[pc])

    for zone in sorted(sources):
        name = names[zone]
        text = regions if name.startswith('zone_') else driver
        signature = DEF + name + '('
        require(text.count(signature) == 1, 'ambiguous source')
        begin = text.index(signature)
        body = text[begin:text.index('\n}\n', begin)+3]
        for key in re.findall(r'\bhot_([0-9a-f]{8})\(c\);', body):
            pc = int(key, 16)
            if text is regions:
                require(pc in ordinary and (pc not in known or known[pc] == ordinary[pc]),
                        'conflicting source helper')
                if pc not in known:
                    known[pc] = ordinary[pc]
                    helpers.append(known[pc])
            require(pc in known, 'missing source helper')
        dst = f'source_zone_{zone:08x}'
        decl.append(f'bool {dst}({ARGS});\n')
        copies.append(CASE.sub(patch, body.replace(signature, DEF + dst + '(', 1)))
        call = f'return {name}(c,va,left,prev);'
        require(router.count(call) == 1, 'ambiguous route')
        router = router.replace(call, f'if (selected) return {dst}(c,va,left,prev); ' + call)
    require(not pending, 'missing dynamic case')
    router = router.replace(marker + ARGS + ')', marker + ARGS + ',bool selected)')
    pos = fixed.index(marker)
    end = fixed.index('extern "C" {', pos)
    run = fixed.index(route_engine.KERNEL, end)
    kernel = fixed[run:]
    require(kernel.count(CALL) == kernel.count(route_engine.KERNEL) == 1, 'unexpected run loop')
    kernel = kernel.replace(route_engine.KERNEL, route_engine.KERNEL + '''
    const bool enabled = route_enabled!=0;
    route_runs += enabled;
    const bool selected = enabled && !(g_watch_len|g_dirty_count|recomp_frame_watch);''')
    kernel = kernel.replace(CALL, CALL[:-1] + ',selected)')
    primary = fixed[:pos] + CONTROL + ''.join(decl) + router + fixed[end:run] + kernel
    require('return fixed_pc_' not in primary and primary.count(DEF + 'fixed_pc_') == len(targets)
            and router.count('if (selected)') == len(sources), 'unexpected fixed routing')
    return primary + '\n' + ''.join(helpers) + ''.join(copies)


def rewrite(source, paired):
    require(paired, 'expected late reference prefix')
    reference_engine.rewrite(source, True)
    m = snapshot(source)
    require(m['files']['driver.cpp'] == route_engine.DRIVER, 'wrong reference driver')
    paths, stats = selection()
    path = source / 'driver.cpp'
    path.write_text(transform(path.read_text(), (source / 'regions.cpp').read_text(), paths))
    m['files'][path.name] = sha(path)
    m['exports'].extend(['route_select', 'route_count'])
    for tool in (Path(__file__), Path(entry_hash.__file__)):
        m['generator']['tools/perf/' + tool.name] = sha(tool)
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')
    return stats


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, help='build a private switchable reference driver')
    args = cli.parse_args()
    if args.output:
        print(json.dumps(build_trial(args.output, True, rewrite, late_prefix=True)))
    else:
        print(json.dumps(selection()[1]))
