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

INLINE = 'e8b7a1af0eedbc8db0dab04f6e8f39ef5933a55793918648cc9a34be3274554c'
LEAN_INLINE = '7a071cbb656db39a6c135d8e68bd4eced77abda46513c26f823326f2bbfe839c'
INLINE_DRIVER = '9472f99aa794a91483f3f2555ed6a368e005c685a13c1948cd256380a668ea97'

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


def inline_helpers(driver):
    # Keep conversion inlining local to the four LOD stores. Shared
    # headers and the original translated x87 calls remain untouched.
    marker = 'static inline bool lod_math('
    require(driver.count(marker) == 1 and driver.count(lod_math.FAST) == 1, 'unexpected LOD body')
    force = '__attribute__((always_inline)) '
    cast = force + """static inline float lod_store(const X86* c, double value) {
    [[clang::always_inline]] return fto_float(c, value);
}
"""
    driver = driver.replace(lod_math.FAST, cast + lod_math.FAST.replace('fto_float(', 'lod_store('))
    for name in ('static bool state_parent(', 'static inline bool lookup_match('):
        require(driver.count(name) == 1, 'unexpected combined helper')
        driver = driver.replace(name, force + name)
    return driver


def rewrite(source, paired, *, control=False, inline=False):
    # This also pins the original driver, hot regions, CRT shards,
    # cold dispatch and x86 definitions before inserting the first hook.
    type_miss.rewrite(source, paired, control=control)
    m = snapshot(source)
    shard = 'src/blocks_00097004.cpp'
    require(m['files'][shard] == sha(source / shard) ==
            '4c4fca539f589330dbae4bec72dbaf756ba861a80131be3d64f2f9ce3f424f7f', 'changed LOD source')
    path = source / 'driver.cpp'
    driver = combine(path.read_text(), control)
    if inline:
        require(not control, 'expected release driver')
        driver = inline_helpers(driver)
    path.write_text(driver)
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
    mode = cli.add_mutually_exclusive_group()
    mode.add_argument('--control', action='store_true')
    mode.add_argument('--inline-helpers', action='store_true')
    args = cli.parse_args()
    generate = partial(rewrite, control=args.control, inline=args.inline_helpers)
    print(json.dumps(build_trial(args.output, True, generate, late_prefix=True)))
