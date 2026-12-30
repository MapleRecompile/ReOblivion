"""Inline guarded object queries in both active zones of the list-miss build."""
import argparse
import json
from pathlib import Path

from tools.analyze.pe import require
from tools.build_client import sha, snapshot
from tools.perf import list_miss, object_chain, stack_trial

DRIVER = '319730cb56a0251953ed2a6f8f7f74c1dcc0eed400655134c031b2afdc9d3ec1'
FULL = '14650ca66371848843eaf97df63f43a1711ed60843e5f1ae7d63039988e3bca2'
LEAN = 'f7d07887f5632003cd21a9aa877a6ae6a9eae03feed7c7a3199bbda5395b8106'


def rewrite(source, paired):
    list_miss.rewrite(source, paired)
    m = snapshot(source)
    path = source/'driver.cpp'
    require(m['files'][path.name] == sha(path) == list_miss.DRIVER == object_chain.DRIVER,
            'unexpected list-miss driver')
    path.write_text(object_chain.transform(path.read_text(), release=True))
    m['files'][path.name] = sha(path)
    for tool in (Path(__file__), Path(object_chain.__file__), object_chain.INC):
        m['generator']['tools/perf/'+tool.name] = sha(tool)
    (source/'manifest.json').write_text(json.dumps(m, sort_keys=True, indent=2)+'\n')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output', type=Path, required=True)
    print(json.dumps(stack_trial.build_trial(cli.parse_args().output, True, rewrite, late_prefix=True)))
