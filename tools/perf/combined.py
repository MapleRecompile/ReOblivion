"""Combine six bounded fast paths on the 1.0.228 cold-spike driver."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import bitmap_wrappers, lod_math, lookup_match, state_parent, type_miss, type_scan
from tools.perf.stack_trial import build_trial

COMBINED = 'ffddc74a4e9e74e3606f26fab41f668f4a163a895d085b3d5257d08ca90ce635'
LEAN_COMBINED = '637deb5e334edc0b1854c7fcb7857a7525c4dfb54d0a9d9a7f899d7dbb6f0c7e'
COMBINED_DRIVER = 'f83922a39f46350b3524f045312da14c2771c9e3fe7f22d28d01a16efd2fe4c2'

PROBES = ('bitmap', 'state_parent', 'lod_math', 'lookup', 'type_miss', 'type_scan')
LOOKUP_CONTROL = """
static unsigned __attribute__((address_space(1))) lookup_disabled,lookup_hits,lookup_fallbacks;
static __attribute__((noinline)) void lookup_hit_count() { ++lookup_hits; }
static __attribute__((noinline)) void lookup_miss_count() { ++lookup_fallbacks; }
extern "C" void lookup_select(unsigned on) { lookup_disabled=!on; }
extern "C" unsigned lookup_count(unsigned i) {
    return i==0?lookup_hits:i==1?lookup_fallbacks:0;
}
"""


def combine(driver, control):
    # type_miss has already guarded the first iteration. A failed proof
    # still leaves the per-row CRT fast path available in either loop.
    driver = type_scan.transform(driver, control)
    driver = bitmap_wrappers.transform(driver, control)
    driver = state_parent.transform(driver, control)
    driver = lod_math.transform(driver, control)
    driver = lookup_match.transform(driver)
    if control:
        anchor = 'if (va==0x41cd8eu && lookup_match(c,left,prev)) va=0x41cdccu;'
        require(driver.count(anchor) == driver.count(lookup_match.FAST) == 1,
                'unexpected combined lookup site')
        driver = driver.replace(lookup_match.FAST, LOOKUP_CONTROL + lookup_match.FAST)
        driver = driver.replace(anchor, """if (va==0x41cd8eu && !lookup_disabled) {
            if (lookup_match(c,left,prev)) { lookup_hit_count(); va=0x41cdccu; }
            else lookup_miss_count();
        }""")
        # LLVM can merge two counter stores into one indirect access,
        # which WebAssembly globals do not support. Keep these probes
        # in their original storage, after the driver's CPU declaration.
        for name in ('type_miss', 'type_scan', 'bitmap'):
            require(driver.count(f'static unsigned {name}_disabled,') == 1, 'unexpected control globals')
    for name in PROBES:
        for suffix in ('_select(', '_count('):
            require(driver.count(name + suffix) == int(control), 'unexpected ' + name + ' control')
    return driver


def rewrite(source, paired, *, control=False):
    # This also pins the original driver, hot regions, CRT shards,
    # cold dispatch and x86 definitions before inserting the first hook.
    type_miss.rewrite(source, paired, control=control)
    m = snapshot(source)
    shard = 'src/blocks_00097004.cpp'
    require(m['files'][shard] == sha(source / shard) ==
            '4c4fca539f589330dbae4bec72dbaf756ba861a80131be3d64f2f9ce3f424f7f', 'changed LOD source')
    path = source / 'driver.cpp'
    path.write_text(combine(path.read_text(), control))
    m['files'][path.name] = sha(path)
    if control:
        for name in PROBES:
            if name != 'type_miss':
                m['exports'].extend([name + '_select', name + '_count'])
    for module in (type_scan, bitmap_wrappers, state_parent, lod_math, lookup_match):
        script = Path(module.__file__)
        for file in (script, script.with_suffix('.inc')):
            if file.is_file():
                m['generator']['tools/perf/' + file.name] = sha(file)
    m['generator']['tools/perf/combined.py'] = sha(Path(__file__))
    (source / 'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--control', action='store_true')
    args = cli.parse_args()
    print(json.dumps(build_trial(args.output, True, partial(rewrite, control=args.control), late_prefix=True)))
