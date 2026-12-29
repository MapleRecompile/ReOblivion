"""Fold the default LOD distance path at the shared 4990b4 label."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike
from tools.perf.bitmap_wrappers import DRIVER, REGIONS
from tools.perf.stack_trial import build_trial

ZONE = '__attribute__((noinline)) bool stack_zone_00499000('
FAST = Path(__file__).with_suffix('.inc').read_text()
CONTROL = """
static unsigned __attribute__((address_space(1))) lod_math_disabled,lod_math_hits,lod_math_misses;
extern "C" void lod_math_select(unsigned on) { lod_math_disabled=!on; }
extern "C" unsigned lod_math_count(unsigned i) {
    return i==0?lod_math_hits:i==1?lod_math_misses:0;
}
"""


def transform(driver, control=False):
    require(driver.count(ZONE) == 1 and 'lod_math' not in driver and
            driver.count('return stack_zone_00499000(c,va,left,prev);') == 1,
            'unexpected LOD driver')
    start = driver.index(ZONE)
    end = driver.index('\n}\n', start)
    body = driver[start:end]
    for pc in (0x499080, 0x4990b4, 0x499155, 0x499161, 0x499165, 0x4991a6, 0x4991cf, 0x4991ed):
        marker = f'    L_{pc:08x}:\n        hot_{pc:08x}(c);\n        prev={pc:#x}u;'
        require(body.count(marker) == 1, 'unexpected LOD block')
    require(body.count('--left; goto L_004990b4;') == 1, 'missing direct LOD edge')
    probe = '        if (lod_math(c,left)) goto lod_math_done;'
    if control:
        probe = """        if (!lod_math_disabled) {
            if (lod_math(c,left)) { ++lod_math_hits; goto lod_math_done; }
            ++lod_math_misses;
        }"""
    body = body.replace('    L_004990b4:\n', '    L_004990b4:\n' + probe + '\n')
    body = body.replace('        prev=0x4991a6u;', '    lod_math_done:\n        prev=0x4991a6u;')
    return driver[:start] + (CONTROL if control else '') + FAST + body + driver[end:]


def rewrite(source, paired, *, control=False):
    cold_spike.rewrite(source, paired)
    m = snapshot(source)
    pins = {'driver.cpp': DRIVER, 'regions.cpp': REGIONS,
            'include/x86.h': 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'src/blocks_00097004.cpp': '4c4fca539f589330dbae4bec72dbaf756ba861a80131be3d64f2f9ce3f424f7f'}
    for name, digest in pins.items():
        require(m['files'][name] == sha(source / name) == digest, 'changed LOD source ' + name)
    driver = source / 'driver.cpp'
    driver.write_text(transform(driver.read_text(), control))
    m['files'][driver.name] = sha(driver)
    if control:
        m['exports'].extend(['lod_math_select', 'lod_math_count'])
    for suffix in ('.py', '.inc'):
        m['generator']['tools/perf/lod_math' + suffix] = sha(Path(__file__).with_suffix(suffix))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, partial(rewrite, control=args.control), late_prefix=True)))
