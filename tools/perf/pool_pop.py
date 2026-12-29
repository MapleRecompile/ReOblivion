"""Private 00401a67 pool allocation experiment. By default test only two small zones."""
import argparse
from collections import Counter
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.build_client import sha, snapshot
from tools.perf import reference_engine, route_engine, zone_stack
from tools.perf.dynamic_tail import CASE
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_priority import ROUTER, definitions

INC = Path(__file__).with_suffix('.inc')
CALL = 'return stack_zone_00401a00(c,va,left,prev);'
CONTROL = '''
static unsigned __attribute__((address_space(1))) route_enabled,route_runs,pop_attempts,pop_hits;
extern "C" void route_select(unsigned on) { route_enabled=on!=0; }
extern "C" unsigned route_count() { return route_runs; }
extern "C" unsigned pool_attempts() { return pop_attempts; }
extern "C" unsigned pool_hits() { return pop_hits; }
'''
TRY = '''if (va==0x401a67u && route_enabled) {
        ++pop_attempts;
        if (pool_pop(arena,c,left,prev)) { ++pop_hits; return true; }
    }
    '''


def transform(driver):
    start = driver.index(ROUTER+'calls_region(')
    end = driver.index('extern "C" {', start)
    router = driver[start:end]
    require(router.count(CALL) == driver.count(route_engine.KERNEL) == 1
            and 'route_enabled' not in driver, 'unexpected pool route')
    kernel = driver[end:].replace(route_engine.KERNEL, route_engine.KERNEL+'\n    route_runs+=route_enabled;')
    return driver[:start]+CONTROL+INC.read_text()+router.replace(CALL, TRY+CALL)+kernel


def rewrite(source, paired):
    require(paired, 'expected late reference prefix')
    reference_engine.rewrite(source, True)
    m = snapshot(source)
    require(m['files']['driver.cpp'] == route_engine.DRIVER, 'wrong reference driver')
    path = source/'driver.cpp'
    path.write_text(transform(path.read_text()))
    m['files'][path.name] = sha(path)
    m['exports'].extend(['route_select','route_count','pool_attempts','pool_hits'])
    for tool in (Path(__file__), INC):
        m['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


def fixture(root):
    path = root/'regions.cpp'
    require(sha(path) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'changed pool translation')
    raw = path.read_text()
    funcs, zones = definitions(raw, HEADER), definitions(raw, ZONE)
    pcs = (0x401a67,0x401a71,0x401a79,0x401a89,0x401a8e,0x401a94,
           0x402470,0x4025b4,0x4025bd,0x4025d1,0x4025d8,0x4025dc,0x4025ff)
    text = [raw.split(HEADER)[0], INC.with_name('branch_prefix.inc').read_text()]
    for pc in pcs:
        body = funcs[pc]
        for push in (True, False):
            body = zone_stack.groups(body, push, Counter())
        text.append(body)
    for base in (0x401a00,0x402400):
        zone = zones[base]
        cases = ''.join(m[0] for m in CASE.finditer(zone) if int(m[1],16) in pcs)
        # CALL transfers to the Leave thunk. Do not import it in this fixture.
        cases = cases.replace('        if (c->eip == 0x401a9eu) { --left; goto L_00401a9e; }\n','')
        text.append(zone.split('    case ')[0].replace('bool zone_', 'bool stack_zone_')+
                    cases+'    default: return false;\n    }\n}\n')
    text.append(ROUTER+'''calls_region(X86* c,unsigned va,unsigned& left,unsigned& prev) {
    if ((va&~511u)==0x401a00) {
        return stack_zone_00401a00(c,va,left,prev);
    }
    return stack_zone_00402400(c,va,left,prev);
}
extern "C" {
uint32_t run(uint32_t budget) {
    while (budget && !reob_fault) {
        unsigned pc=cpu.eip;
        if (pc!=0x401a67 && pc!=0x402470 && pc!=0x401a8e) break;
        --budget;
        static_cast<volatile unsigned&>(prev)=pc;
        if (!calls_region(&cpu,pc,budget,prev)) __builtin_trap();
    }
    return budget;
}
unsigned probe(unsigned rounds,unsigned budget,unsigned head,unsigned next) {
    const auto input=cpu;
    pop_attempts=pop_hits=prev=0;
    unsigned left=0;
    for (unsigned i=0;i<rounds;++i) {
        cpu=input;
        if (rounds>1) {
            wr32(0x20044,head);
            wr32(0x20114,2);
            if (next) wr32(next,head);
            wr16(0x21002,5);
        }
        left=run(budget);
    }
    return left;
}
}
''')
    return transform(''.join(text))


def run(bench=False):
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'pop.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-fno-exceptions','-mbulk-memory','--no-entry',
                        '-I'+str(root/'include'),'-sSTANDALONE_WASM','-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_reset,_dirty,_watch,'
                        '_route_select,_route_count,_pool_attempts,_pool_hits',
                        '-x','c++','-','-o',wasm], input=fixture(root), text=True, check=True)
        subprocess.run(['node','--no-liftoff','--no-wasm-tier-up',Path(__file__).with_suffix('.mjs'),wasm]
                       + (['--bench'] if bench else []), check=True)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    mode = cli.add_mutually_exclusive_group()
    mode.add_argument('--output', type=Path)
    mode.add_argument('--bench', action='store_true')
    args = cli.parse_args()
    if args.output:
        print(json.dumps(build_trial(args.output, True, rewrite, late_prefix=True)))
    else:
        run(args.bench)
