"""Run the 120 s distance replay with positional COM setters in a disposable host."""
import argparse
from contextlib import contextmanager
from hashlib import sha256
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach, frame_setters, lock_soak, path_trial


@contextmanager
def configuration(control=False):
    """Apply after normal lock-cache generation, preserving all other routes."""
    original = lock_soak.install
    stamps = {}

    def install(routes, host, **options):
        original(routes, host, **options)
        names = ('/web/host/com.mjs', '/web/host/d3d_device.mjs')
        for name in names:
            require(routes[name][1]() == (host/name[1:]).read_bytes(), 'unexpected host override '+name)
        if not control:
            frame_setters.extend(host)
        for name in names:
            source = (host/name[1:]).read_bytes()
            require(b'export let arrays=' not in source, 'instrumented setter route')
            stamps[name] = sha256(source).hexdigest()
            routes[name] = (routes[name][0], lambda data=source: data)

    with patch.object(lock_soak, 'install', install):
        yield stamps


def run(image, chrome, key, build, digest, mode, control=False):
    with path_trial.configuration(mode), configuration(control) as stamps:
        data = approach.run(image, chrome, key, build, digest, seconds=120, preset='distance')
    require(len(stamps) == 2 and data['sidecarSha256'] == frame_setters.lock_cache.DIGEST,
            'missing setter routes or unexpected lock helper')
    data['pathTrial'] = path_trial.analyze(data, mode)
    data['frameSetters'] = dict(enabled=not control, sources=stamps)
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--background', choices=('0', '1'), required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--sha256', required=True)
    cli.add_argument('--control', action='store_true', help='use the original COM handlers')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build,
               args.sha256, args.background, args.control)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'))
    print(data['pathTrial'], data['frameSetters'])
