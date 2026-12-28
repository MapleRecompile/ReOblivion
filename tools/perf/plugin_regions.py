"""Build a private A/B module for the original ESP load-time comparator."""
import argparse
import json
from pathlib import Path
import shutil
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.build_client import build, region_router, region_source, sha, snapshot
from tools.perf.paired_walk import combine


# The two observed comparison paths share the existing CRT TLS getter.
# Include both the swap and already-ordered fallthrough. Never substitute
# a host string comparator or remove any observable call.
SORT = (0x523ff6, 0x523ffc, 0x524003, 0x524009, 0x524017, 0x524023, 0x52402a, 0x524031, 0x524038)
COMPARE = (0x961aad, 0x961ab7, 0x961ac9, 0x961acf, 0x961ada, 0x961be6,
           0x960e7f, 0x960e89, 0x960e9b, 0x960ea1, 0x960eac, 0x960ee5,
           0x9694e0, 0x9694f0, 0x9694f4, 0x969502, 0x969522, 0x969526)


def expand(source, dest):
    manifest = snapshot(source)
    index = manifest.get('regionIndex')
    require(index in ('u8-driver', 'u16-driver'), 'expected a driver-side region index')
    old = tuple(int(pc, 16) for pc in manifest['sceneRegions'])
    pcs = tuple(sorted(set(old).union(SORT, COMPARE)))
    require(len(pcs) > len(old), 'already covered')
    router = region_router(old, indexed=True, front=True, wide=index == 'u16-driver')
    new = region_router(pcs, indexed=True, front=True, wide=index == 'u16-driver')
    driver = (source / 'driver.cpp').read_text()
    require(driver.count(router) == 1, 'unrecognized routing')
    wanted = set(pcs)
    mapping = {}
    with (source / 'source-map.json').open() as stream:
        for line in stream:
            if line.startswith('"0x') and int(line[1:11], 16) + 0x400000 in wanted:
                mapping.update(json.loads('{' + line.strip().rstrip(',') + '}'))
    regions = region_source(source, mapping, pcs, indexed=True, front=True,
                            walk_prefix=manifest.get('walkPrefix', False))
    shutil.copytree(source, dest)
    (dest / 'driver.cpp').write_text(driver.replace(router, new))
    (dest / 'regions.cpp').write_text(regions)
    manifest['sceneRegions'] = [f'0x{pc:08X}' for pc in pcs]
    for name in ('driver.cpp', 'regions.cpp'):
        manifest['files'][name] = sha(dest / name)
    manifest['generator']['tools/perf/plugin_regions.py'] = sha(Path(__file__))
    (dest / 'manifest.json').write_text(json.dumps(manifest, indent=2, sort_keys=True)+'\n')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--cache', type=Path)
    parser.add_argument('--standalone', action='store_true', help='build only the normal candidate')
    args = parser.parse_args()
    require(not args.output.exists() and not args.output.is_symlink() and
            not args.output.resolve().is_relative_to(args.source.resolve()), 'use a new output directory')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=args.output.parent) as tmp:
        stage = Path(tmp) / 'stage'
        candidate = stage / 'source' if args.standalone else Path(tmp) / 'candidate'
        paired = Path(tmp) / 'paired'
        expand(args.source, candidate)
        if args.standalone:
            record = build(candidate, stage / 'candidate', 1, args.cache)
        else:
            combine(args.source, candidate, paired)
            record = build(paired, stage, 1, args.cache)
        stage.rename(args.output)
        print(record['wasm']['sha256'])
