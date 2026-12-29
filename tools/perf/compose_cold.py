"""Build a private cold-path variant with guarded transforms and no sampling counters."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import cold_spike, compose_transform
from tools.perf.stack_trial import build_trial


def rewrite(source, paired):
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
    print(json.dumps(build_trial(cli.parse_args().output, True, rewrite, late_prefix=True)))
