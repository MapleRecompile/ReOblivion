"""Trial a bounded JS import loop on a temporary copy of the host."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def change(root, name, edits):
    path = root / 'web/host' / (name + '.mjs')
    data = path.read_text()
    for before, after in edits:
        if data.count(before) != 1:
            raise ValueError('stale host trial: ' + before)
        data = data.replace(before, after)
    path.write_text(data)


def prepare(root, charge=False):
    shutil.copytree(ROOT / 'web', root / 'web')
    shutil.copytree(ROOT / 'third_party/RecompCore/web', root / 'third_party/RecompCore/web')
    # --charge now exercises the public runtime API as shipped. Keep
    # per-call accounting as a control without copying its implementation.
    if not charge:
        change(root, 'runtime', [
            ('lastSP=registers[4];', 'lastSP=registers[4]; scheduling.completed(success,false,lastSite);'),
            ('if (count) scheduling.chargeBatch(count,lastSite,lastPC,lastSP);', ''),
        ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', nargs='?', default='build/post')
    parser.add_argument('--pairs', type=int, default=1)
    parser.add_argument('--charge', action='store_true', help='publish scheduler state once per batch')
    parser.add_argument('--adaptive', action='store_true', help='cool down after low-hit windows')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        prepare(Path(tmp), args.charge)
        subprocess.run(['node', '--test', 'tests/perf/scalar_batch.mjs'], check=True, cwd=ROOT,
                       env={**os.environ, 'REOBLIVION_SCALAR_BATCH': tmp, 'REOBLIVION_SCALAR_BUILD': args.build})
        for n in range(args.pairs * 2):
            cmd = ['node', 'tools/perf/scalar_batch.mjs', tmp, args.build]
            if n % 2:
                cmd.append('--reverse')
            if args.adaptive:
                cmd.append('--adaptive')
            subprocess.run(cmd, check=True, cwd=ROOT)


if __name__ == '__main__':
    main()
