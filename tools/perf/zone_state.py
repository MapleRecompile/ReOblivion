"""Compare one zone-state experiment with the original in a private module."""
import argparse
import json
from pathlib import Path
import re
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, region_router, sha, snapshot
from tools.perf.paired_walk import kernel, rename


def specialize(regions, pcs, local):
    """Use the existing context alias contract at the outer zone boundary."""
    signature = '(X86* c, uint32_t va, uint32_t& left, uint32_t& prev) {'
    zones = sorted({pc & ~511 for pc in pcs})
    heads = re.findall(r'^__attribute__\(\(noinline\)\) bool zone_([a-f0-9]{8})' +
                       re.escape(signature) + '$', regions, re.M)
    require([int(h, 16) for h in heads] == zones and regions.count(signature) == len(zones),
            'unexpected hot zone signatures')
    # The driver's budget is a local. The saved site and CPU are distinct
    # static objects. Keep previous-site updates at each block for faults.
    restricted = ('(X86* RECOMP_CTX c, uint32_t va, '
                  'uint32_t& RECOMP_CTX left, uint32_t& RECOMP_CTX prev) {')
    if not local:
        return regions.replace(signature, restricted)
    # Save budget to its caller only on zone exit. The first switch miss
    # still leaves the original budget intact.
    split = regions.index('__attribute__((noinline)) bool zone_')
    body = regions[split:]
    require(body.count('default: return false;') == len(zones) and
            body.count('return true;') >= len(pcs) and
            'return' not in body.replace('return true;', '').replace('default: return false;', ''),
            'unexpected hot zone exits')
    return regions[:split] + body.replace(
        signature, restricted.replace(' left,', ' outer,') + '\n    uint32_t left = outer;'
    ).replace('return true;', '{ outer = left; return true; }')


def prepare(source, dest, local):
    manifest = snapshot(source)
    index = manifest.get('regionIndex')
    require(index in ('u8-driver', 'u16-driver') and 'run_prefix' not in manifest['exports']
            and 'prefix.cpp' not in manifest['files'], 'expected an unpaired driver')
    pcs = tuple(int(pc, 16) for pc in manifest['sceneRegions'])
    router = region_router(pcs, indexed=True, front=True, wide=index == 'u16-driver')
    raw = (source / 'driver.cpp').read_text()
    require(raw.count(router) == raw.count('extern "C" {') == 1 and
            'static X86 cpu;' in raw and 'static uint32_t previous;' in raw,
            'unexpected region router or CPU state')
    code = kernel(raw)
    require(code.count('region(&cpu,target,budget,previous)') == 1, 'unexpected zone arguments')
    regions = specialize((source / 'regions.cpp').read_text(), pcs, local)
    # A = run_prefix, the additional experiment. B = run, the unchanged
    # reference driver. The normal build validates all original zones.
    extra = rename(code).replace('uint32_t run(', 'uint32_t run_prefix(')
    driver = raw.replace('extern "C" {', rename(router) + 'extern "C" {')
    shutil.copytree(source, dest)
    (dest / 'driver.cpp').write_text(driver.replace(code, code + extra))
    (dest / 'prefix.cpp').write_text(rename(regions))
    manifest['exports'].append('run_prefix')
    manifest['sources'].append('prefix.cpp')
    for name in ('driver.cpp', 'prefix.cpp'):
        manifest['files'][name] = sha(dest / name)
    manifest['generator']['tools/perf/zone_state.py'] = sha(Path(__file__))
    (dest / 'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2) + '\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source', type=Path)
    cli.add_argument('output', type=Path)
    cli.add_argument('--cache', type=Path)
    cli.add_argument('--local', action='store_true')
    args = cli.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()), 'expected a fresh output directory')
    with TemporaryDirectory() as tmp:
        copied = Path(tmp) / 'source'
        prepare(args.source, copied, args.local)
        print(build(copied, args.output, 1, args.cache)['wasm']['sha256'])
