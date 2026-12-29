"""Differential Wasm fixture for the complete five-block transform composition."""
import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import reference_engine
from tools.perf.route_engine import DRIVER, KERNEL
from tools.perf.stack_trial import build_trial
from tools.perf.zone_priority import ROUTE, ROUTER
from tools.perf.zone_dot import HEADER, rewrite as dot
from tools.perf.zone_tail import definitions

INC = Path(__file__).with_suffix('.inc')


CONTROL = '''
#include <bit>
static unsigned __attribute__((address_space(1))) route_enabled,route_runs,compose_count,compose_calls;
extern "C" void route_select(unsigned on) { route_enabled=on!=0; }
extern "C" unsigned route_count() { return route_runs; }
extern "C" unsigned compose_attempts() { return compose_calls; }
extern "C" unsigned compose_hits() { return compose_count; }
'''


def transform(driver, *, fixed=False):
    start = driver.index(ROUTER+'calls_region(')
    end = driver.index('extern "C" {', start)
    router = driver[start:end]
    names = [name for name, zone in ROUTE.findall(router) if zone == '00532400']
    require(len(names) == 1 and driver.count(KERNEL) == 1 and 'route_enabled' not in driver and
            'compose_transform<' not in driver,
            'unexpected transform driver')
    call = f'return {names[0]}(c,va,left,prev);'
    require(router.count(call) == 1, 'missing transform route')
    if fixed:
        branch = '''if (va==0x532410u && compose_transform<GUEST_SIZE>(c,left,prev)) return true;
        '''
        return (driver[:start] + '\n#include <bit>\n' + INC.read_text() +
                router.replace(call, branch + call) + driver[end:])
    router = router.replace(call, '''if (va==0x532410u && route_enabled) {
            ++compose_calls;
            if (compose_transform<GUEST_SIZE>(c,left,prev)) {
                ++compose_count;
                return true;
            }
        }
        ''' + call)
    return (driver[:start] + CONTROL + INC.read_text() + router +
            driver[end:].replace(KERNEL, KERNEL + '\n    route_runs+=route_enabled;'))


def rewrite(source, paired):
    require(paired, 'expected late reference prefix')
    reference_engine.rewrite(source, True)
    m = snapshot(source)
    require(m['files']['driver.cpp'] == DRIVER and
            m['files']['regions.cpp'] == 'e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'unexpected reference source')
    path = source/'driver.cpp'
    path.write_text(transform(path.read_text()))
    m['files'][path.name] = sha(path)
    m['exports'].extend(['route_select', 'route_count', 'compose_hits', 'compose_attempts'])
    for tool in (Path(__file__), INC):
        m['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


def source(root):
    regions = root/'regions.cpp'
    matrix = root/'src/blocks_00315f5b.cpp'
    require(sha(regions) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(matrix) == 'c356b18634e30b90b97acd3f3d2d13a465bc34346fa7b91a705091da25d71957' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed transform blocks')
    require(sha(root/'driver.cpp') == 'a9c18214d2938c92ac73defce1db1babe3da2f1b5a1f971e3d4b1791d6ce1c1b',
            'unexpected REP implementation')
    driver = (root/'driver.cpp').read_text()
    start = driver.index('int recomp_rep_bulk(')
    bulk = driver[start:driver.index('\n}\n', start)+3]
    text = regions.read_text()
    functions = definitions(text, HEADER)
    prologue = text[:text.index(HEADER)]
    binary = prologue[prologue.index('template<bool Multiply>'):prologue.index('static inline float reob_x87_store')]
    binary = binary.replace('reob_x87_binary', 'dot_binary').replace('ST(c, 0)', 'std::bit_cast<float>(left)')
    raw = matrix.read_text()
    signature = '__attribute__((noinline)) void fn_00716f30('
    start = raw.index(signature)
    original = raw[start:raw.index('\n}\n', start)+3].replace(signature, HEADER+'00716f30(')
    optimized, n = dot(original)
    require(n == 7, 'unexpected matrix dot count')
    return ''.join([prologue, binary, bulk, INC.with_name('branch_prefix.inc').read_text(), '''
static inline double dot_product(X86* c,uint32_t a,uint32_t b) {
    const uint32_t lhs=rd32(a),rhs=rd32(b);
    return dot_binary<true>(c,lhs,rhs);
}
''', optimized, *(functions[p] for p in (0x532410, 0x532438, 0x7170c0, 0x532455)),
                    INC.read_text(), '''
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial) {
    const auto input=cpu;
    hits=prev=0;
    unsigned left=0;
    for (unsigned i=0; i<rounds; ++i) {
        cpu=input;
        left=budget;
        if (!left || reob_fault) continue;
        --left;
        prev=0x532410;
        if (trial && compose_transform<sizeof(arena)>(&cpu,left,prev)) {
            ++hits;
            continue;
        }
        hot_00532410(&cpu);
        if (!left || reob_fault || cpu.eip!=0x716f30) continue;
        --left; prev=cpu.eip; hot_00716f30(&cpu);
        if (!left || reob_fault || cpu.eip!=0x532438) continue;
        --left; prev=cpu.eip; hot_00532438(&cpu);
        if (!left || reob_fault || cpu.eip!=0x7170c0) continue;
        --left; prev=cpu.eip; hot_007170c0(&cpu);
        if (!left || reob_fault || cpu.eip!=0x532455) continue;
        --left; prev=cpu.eip; hot_00532455(&cpu);
    }
    return left;
}
'''])


def run(bench=False):
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'compose.wasm'
        subprocess.run(['em++', '-std=c++20', '-O2', '-ffp-contract=off', '-fno-exceptions', '-mbulk-memory',
                        '--no-entry', '-I'+str(root/'include'), '-sSTANDALONE_WASM',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch',
                        '-x', 'c++', '-', '-o', wasm], input=source(root), text=True, check=True)
        subprocess.run(['node', '--no-liftoff', '--no-wasm-tier-up', Path(__file__).with_suffix('.mjs'), wasm]
                       + (['--bench'] if bench else []), check=True)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench', action='store_true')
    cli.add_argument('--output', type=Path, help='build a switchable private engine instead of the fixture')
    args = cli.parse_args()
    if args.output:
        print(json.dumps(build_trial(args.output, True, rewrite, late_prefix=True)))
    else:
        run(args.bench)
