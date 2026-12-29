"""Build a private cold-path variant with guarded transforms and no sampling counters."""
import argparse
from functools import partial
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike, compose_transform
from tools.perf.stack_trial import build_trial


COMBINED_TRANSFORM = 'f4c42011dceca18860385acbdc348c39edd2aedcdde7cef06e68321c2259f314'
COMBINED_TRANSFORM_DRIVER = '0ba1c16377815aa0d54939f69a05fe5d5ced38fc5cddf968905d970a2790bf40'
LEAN_COMBINED_TRANSFORM = '16ad377fe41f76c44b1c058460a4b9c825402f1058d1ee34e2b49c7a546baba3'


def rewrite(source, paired, *, combined_transform=False):
    if combined_transform:
        from tools.perf import combined
        combined.rewrite(source, paired, inline=True)
    else:
        cold_spike.rewrite(source, paired)
    manifest = snapshot(source)
    path = source/'driver.cpp'
    old = path.read_text()
    require(old.count('cold_spike(&cpu,target,budget,previous)') == 1, 'missing cold route')
    path.write_text(compose_transform.transform(old, fixed=True))
    manifest['files'][path.name] = sha(path)
    for tool in (Path(__file__), Path(compose_transform.__file__), compose_transform.INC):
        manifest['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(manifest, sort_keys=True, indent=2)+'\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--combined-transform', action='store_true')
    args = cli.parse_args()
    generate = partial(rewrite, combined_transform=args.combined_transform)
    print(json.dumps(build_trial(args.output, True, generate, late_prefix=True)))
