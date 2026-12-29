"""Batch an unchanged prefix of the 006d7510 state list in a private driver."""
import argparse
from collections import Counter
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import reference_engine, route_engine, zone_calls, zone_stack
from tools.perf.dynamic_tail import CASE
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_priority import ARGS, DEF, ROUTER, definitions

INC = Path(__file__).with_suffix('.inc')
ORIGINAL = 'arena_zone_006d7400'
CONTROL = '''
static unsigned __attribute__((address_space(1))) route_enabled,route_runs,link_attempts,link_hits,link_nodes;
extern "C" void route_select(unsigned on) { route_enabled=on!=0; }
extern "C" unsigned route_count() { return route_runs; }
extern "C" unsigned linked_attempts() { return link_attempts; }
extern "C" unsigned linked_hits() { return link_hits; }
extern "C" unsigned linked_nodes() { return link_nodes; }
'''


def insert(body):
    marker = '    L_006d7510:\n'
    require(body.count(marker+'        hot_006d7510(c);') == 1 and
            body.count('    L_006d7524:\n        hot_006d7524(c);') == 1 and
            body.count('if (c->eip==0x6dfe40u &&') == 1 and
            body.count('stack_zone_006dfe00(c,0x6dfe40u,left,prev);') == 1 and
            body.count(DEF+ORIGINAL+'(') == 1, 'unexpected linked setter path')
    return body.replace(ORIGINAL, 'linked_zone').replace(marker, marker+'''        {
            ++link_attempts;
            const unsigned n=linked_setter(arena,c,left);
            if (n) {
                ++link_hits;
                link_nodes+=n;
                static_cast<volatile uint32_t&>(prev)=0x6d7524u;
                goto L_006d7524;
            }
        }
''')


def transform(driver):
    start = driver.index(ROUTER+'calls_region(')
    end = driver.index('extern "C" {', start)
    router = driver[start:end]
    call = 'return '+ORIGINAL+'(c,va,left,prev);'
    pos = driver.index(DEF+ORIGINAL+'(', end)
    body = driver[pos:driver.index('\n}\n', pos)+3]
    require(router.count(call) == driver.count(route_engine.KERNEL) == 1
            and 'route_enabled' not in driver, 'unexpected reference driver')
    router = router.replace(call, 'if (route_enabled) return linked_zone(c,va,left,prev); '+call)
    decl = 'bool linked_zone('+ARGS+');\n'
    kernel = driver[end:].replace(route_engine.KERNEL, route_engine.KERNEL+'\n    route_runs+=route_enabled;')
    return driver[:start]+CONTROL+decl+router+kernel+'\n'+INC.read_text()+insert(body)


def rewrite(source, paired):
    require(paired, 'expected late scan prefix')
    reference_engine.rewrite(source, True)
    m = snapshot(source)
    require(m['files']['driver.cpp'] == route_engine.DRIVER, 'wrong reference driver')
    path = source/'driver.cpp'
    path.write_text(transform(path.read_text()))
    m['files'][path.name] = sha(path)
    m['exports'].extend(['route_select','route_count','linked_attempts','linked_hits','linked_nodes'])
    for tool in (Path(__file__), INC):
        m['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


def fixture(root):
    path = root/'regions.cpp'
    require(sha(path) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed linked setter translation')
    raw = path.read_text()
    funcs, zones = definitions(raw, HEADER), definitions(raw, ZONE)
    pcs = (0x6d7510,0x6d7524,0x6dfe40,0x6dfe67,0x6dfe7d)
    text = [raw.split(HEADER)[0], INC.with_name('branch_prefix.inc').read_text(), CONTROL, INC.read_text()]
    for pc in pcs:
        body = funcs[pc]
        for push in (True, False):
            body = zone_stack.groups(body, push, Counter())
        text.append(body)

    def subset(base, name):
        zone = zones[base]
        cases = [m[0] for m in CASE.finditer(zone) if int(m[1],16) in pcs]
        return (zone.split('    case ')[0].replace(f'zone_{base:08x}',name)+''.join(cases)+
                '    default: return false;\n    }\n}\n')

    text.append(subset(0x6dfe00, 'stack_zone_006dfe00'))
    caller = subset(0x6d7400, ORIGINAL)
    # Stop both variants at the end of this loop or at a changed value.
    boundary = '        if (c->eip == 0x6d752bu) { --left; goto L_006d752b; }\n'
    require(caller.count(boundary)==1, 'missing loop boundary')
    caller = zone_calls.inject(caller.replace(boundary,''), 0x6d7510, 0x6dfe40, 0x6d7524, (0x6dfe7d,))
    caller = caller.replace('leaf_006dfe00(', 'stack_zone_006dfe00(')
    text.extend([caller, insert(caller), '''
extern "C" unsigned probe(unsigned rounds,unsigned budget) {
    const auto input=cpu;
    link_attempts=link_hits=link_nodes=prev=0;
    unsigned left=0;
    for (unsigned i=0;i<rounds;++i) {
        left=budget;
        cpu=input;
        if (!left || reob_fault) continue;
        --left; prev=cpu.eip;
        if (route_enabled) linked_zone(&cpu,cpu.eip,left,prev);
        else arena_zone_006d7400(&cpu,cpu.eip,left,prev);
    }
    return left;
}
'''])
    return ''.join(text)


def run(bench=False):
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'linked.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-fno-exceptions','-mbulk-memory','--no-entry',
                        '-I'+str(root/'include'),'-sSTANDALONE_WASM','-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_reset,_dirty,_watch,'
                        '_route_select,_linked_attempts,_linked_hits,_linked_nodes',
                        '-x','c++','-','-o',wasm], input=fixture(root), text=True, check=True)
        subprocess.run(['node','--no-liftoff','--no-wasm-tier-up',Path(__file__).with_suffix('.mjs'),wasm]
                       + (['--bench'] if bench else []), check=True)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path)
    cli.add_argument('--bench', action='store_true')
    args = cli.parse_args()
    if args.output:
        print(json.dumps(build_trial(args.output, True, rewrite, late_prefix=True)))
    else:
        run(args.bench)
