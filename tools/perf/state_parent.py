"""Fuse the two equal-state passes and the key-11 short circuit at 0x6d7230."""
import argparse
from functools import partial
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.bitmap_wrappers import DRIVER, REGIONS
from tools.perf.lookup_clear import ROUTER
from tools.perf.stack_trial import build_trial

CALL = re.compile(r'return (?:[a-z_]+_)?zone_006d7200\(c,va,left,prev\);')
CONTROL = """
// This probe is inserted before the CPU declaration. Use Wasm globals
// so the counters cannot change the runtime's guest and CPU offsets.
static unsigned __attribute__((address_space(1))) state_parent_disabled,state_parent_hits,state_parent_misses;
extern "C" void state_parent_select(unsigned on) { state_parent_disabled=!on; }
extern "C" unsigned state_parent_count(unsigned i) {
    return i==0 ? state_parent_hits : i==1 ? state_parent_misses : 0;
}
"""
FAST = Path(__file__).with_suffix('.inc').read_text()


def transform(driver, control=False):
    require(driver.count(ROUTER) == 1 and 'state_parent' not in driver, 'unexpected state driver')
    start = driver.index(ROUTER)
    end = driver.index('\n}\n', start)
    body = driver[start:end]
    routes = CALL.findall(body)
    require(len(routes) == 1, 'expected one active parent route')
    probe = 'if (va==0x6d7230u && state_parent(c,left,prev)) return true;'
    if control:
        probe = '''if (va==0x6d7230u && !state_parent_disabled) {
            if (state_parent(c,left,prev)) { ++state_parent_hits; return true; }
            ++state_parent_misses;
        }'''
    body = body.replace(routes[0], probe + '\n        ' + routes[0])
    return driver[:start] + (CONTROL if control else '') + FAST + body + driver[end:]


def rewrite(source, paired, *, control=False):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    path = source / 'driver.cpp'
    require(m['files']['driver.cpp'] == sha(path) == DRIVER and
            m['files']['regions.cpp'] == REGIONS and
            m['files']['include/x86.h'] == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected state translation or guest ABI')
    path.write_text(transform(path.read_text(), control))
    m['files'][path.name] = sha(path)
    for tool in (Path(__file__), Path(__file__).with_suffix('.inc')):
        m['generator']['tools/perf/' + tool.name] = sha(tool)
    if control:
        m['exports'].extend(['state_parent_select', 'state_parent_count'])
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--control', action='store_true')
    args = parser.parse_args()
    print(json.dumps(build_trial(args.output, True, partial(rewrite, control=args.control), late_prefix=True)))
