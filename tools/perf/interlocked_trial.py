"""Create a private driver with an extra, one-turn Interlocked entry point."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

from tools.build_client import ROOT, sha, snapshot


HOST_PATHS = ('web', 'third_party/RecompCore/web')


def private_host(host):
    # Work on a standalone copy. Neither branch of the experiment is
    # intended to alter the normal driver or even the stock JS call shape.
    for path in HOST_PATHS:
        shutil.copytree(ROOT / path, host / path)
    patch = Path(__file__).with_name('interlocked_host.patch').resolve()
    subprocess.run(['patch', '-p1', '-f', '-F', '0', '-i', str(patch)], cwd=host, check=True)


def trial(source, output):
    roots = [source, *(ROOT / path for path in HOST_PATHS)]
    if output.exists() or output.is_symlink() or any(
            output.resolve().is_relative_to(root.resolve()) for root in roots):
        raise ValueError('provide a new output directory outside the source trees')
    manifest = snapshot(source)
    if not {'run', 'last_address', 'stop_address', 'thread_switch'} <= set(manifest['exports']):
        raise ValueError('expected a post-window threaded driver')
    extra = 'run_interlocked_v1'
    if extra in manifest['exports']:
        raise ValueError('driver already includes the experiment')
    helper = ROOT / 'runtime/interlocked.inc'
    with tempfile.TemporaryDirectory(dir=output.parent) as temp:
        trial_root = Path(temp) / 'trial'
        private_host(trial_root / 'host')
        dest = trial_root / 'source'
        shutil.copytree(source, dest)
        driver = dest / 'driver.cpp'
        if sha(driver) != manifest['files']['driver.cpp']:
            raise ValueError('driver changed while copying')
        with driver.open('ab') as stream:
            stream.write(b'\n' + helper.read_bytes())
        manifest['exports'].append(extra)
        manifest['files']['driver.cpp'] = sha(driver)
        manifest['generator']['runtime/interlocked.inc'] = sha(helper)
        manifest['generator']['tools/perf/interlocked_trial.py'] = sha(Path(__file__))
        (dest / 'manifest.json').write_text(json.dumps(manifest, indent=2, sort_keys=True)+'\n')
        snapshot(dest)
        trial_root.rename(output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    trial(args.source, args.output)
