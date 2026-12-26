"""Check only the tools needed by each workflow."""
import argparse
import importlib.metadata
import json
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys

from core_loader import ROOT, PROFILE, activate, git


def locate(name):
    tool = shutil.which(name)
    if not tool and os.environ.get('EMSDK'):
        tool = shutil.which(name, path=str(Path(os.environ['EMSDK']) / 'upstream/bin'))
    if not tool:
        raise FileNotFoundError(f'Missing {name}. Check PATH and activate emsdk.')
    return tool


def version(name):
    return subprocess.check_output([locate(name), '--version'], text=True).splitlines()[0]


def chrome():
    path = (os.environ.get('CHROME') or shutil.which('google-chrome') or
            shutil.which('chromium') or '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome')
    if not Path(path).is_file():
        raise FileNotFoundError('Set CHROME to the browser executable')
    return path


def inspect(mode):
    info = {'python': platform.python_version(), 'platform': platform.system(),
            'machine': platform.machine()}
    if mode in ('build', 'maintainer'):
        info.update({k: version(k) for k in ('em++', 'emcc', 'wasm-ld')})
        if not re.search(r'\b7\.0\.5\b', info['em++']):
            raise ValueError('Expected emsdk 7.0.5')
    if mode in ('play', 'maintainer'):
        info['node'] = version('node')
        if int(info['node'].lstrip('v').split('.')[0]) < 22:
            raise ValueError('Expected Node 22+')
    if mode == 'play':
        info['chrome'] = chrome()
        info['webgpu'] = 'requires browser adapter test'
    if mode == 'maintainer':
        core, kit = activate()
        from recompcore.runtime import X86_SHA256
        info.update(core=git(core, 'rev-parse', 'HEAD'), kit=git(kit, 'rev-parse', 'HEAD'),
                    x86=X86_SHA256, developmentOverride='RECOMP_CORE_ROOT' in os.environ)
        for line in (ROOT / 'requirements.txt').read_text().splitlines():
            name, expected = line.split('==')
            if importlib.metadata.version(name) != expected:
                raise ValueError(f'Expected {line}')
            info[name] = expected
    return info


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('mode', choices=('maintainer', 'build', 'play'))
    cli.add_argument('--report', action='store_true')
    args = cli.parse_args()
    info = inspect(args.mode)
    if args.report:
        if args.mode != 'maintainer' or info['developmentOverride']:
            cli.error('Only pinned maintainer installs can write the baseline')
        output = ROOT / 'reports' / PROFILE / 'toolchain.json'
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(json.dumps(info, indent=2, sort_keys=True) + '\n')
    print(json.dumps(info, indent=2))
    print('Free GiB:', shutil.disk_usage(ROOT).free // (1 << 30))
    if args.mode == 'maintainer':
        core, kit = activate()
        print('Core:', core, '\nKit:', kit, '\nDirty tree:', bool(git(ROOT,'status','--porcelain')))
    for name in ('em++', 'emcc', 'wasm-ld', 'node'):
        if name in info:
            print(name, locate(name))
