"""Isolated Wasm scalar loop on the current host and the original game module."""
import argparse
import base64
import json
import os
from pathlib import Path
import statistics
import subprocess
import tempfile

from tools.perf.scalar_batch import ROOT, prepare as batch_host


def prepare(root):
    """This experiment never rewrites the shipped web tree or game binary."""
    batch_host(root, charge=True)
    clang = subprocess.check_output(['emcc', '-print-prog-name=clang'], text=True).strip()
    binary = root / 'sidecar.wasm'
    subprocess.run([clang, '--target=wasm32', '-O3', '-nostdlib',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o', binary, Path(__file__).with_suffix('.c')], check=True)
    # Keep the scratch state in module globals. Data segments or a C stack
    # would otherwise overwrite the existing engine's linear memory.
    raw = binary.read_bytes()
    if raw[:8] != b'\0asm\1\0\0\0':
        raise ValueError('invalid sidecar binary')
    offset = 8
    while offset < len(raw):
        section = raw[offset]
        if section in (8, 11, 12):
            raise ValueError('unexpected start function or data segment in sidecar')
        offset += 1
        size = shift = 0
        while True:
            byte = raw[offset]
            offset += 1
            size |= (byte & 127) << shift
            if byte < 128:
                break
            shift += 7
        offset += size
    patch = Path(__file__).with_suffix('.patch').read_text()
    if patch.count('@WASM@') != 1:
        raise ValueError('stale sidecar template')
    patch = patch.replace('@WASM@', base64.b64encode(raw).decode())
    subprocess.run(['git', 'apply', '-'], cwd=root, input=patch.encode(), check=True)
    return raw


def measure(root, build, pairs):
    env = {**os.environ, 'REOBLIVION_SCALAR_BATCH': str(root), 'REOBLIVION_SCALAR_BUILD': str(build)}
    subprocess.run(['node', '--test', 'tests/perf/scalar_batch.mjs', 'tests/perf/scalar_sidecar.mjs'], check=True, cwd=ROOT, env=env)
    bench = (ROOT / 'tools/perf/scalar_batch.mjs').read_text()
    # Both paths use adaptive polling, with separate host modules and Wasm instances.
    for old, new in [
        ('../../web/host/runtime.mjs', (ROOT / 'web/host/runtime.mjs').as_uri()),
        ('windows(rt,seq.length,progress,i)', 'windows(rt,seq.length,progress,true)'),
        ('    ctx.call(\'InitializeCriticalSection\',lock);',
         "    if (i) assert.ok(ctx.rt.sidecarActive);\n    ctx.call('InitializeCriticalSection',lock);"),
    ]:
        if bench.count(old) != 1:
            raise ValueError('stale benchmark: ' + old)
        bench = bench.replace(old, new)
    path = root / 'bench.mjs'
    path.write_text(bench)
    runs = []
    for i in range(2 * pairs):
        cmd = ['node', path, root, build, '--adaptive']
        if i % 2:
            cmd.append('--reverse')
        runs.append(json.loads(subprocess.check_output(cmd, cwd=ROOT))['results'])
    for case in runs[0]:
        cpu = [r[case]['ratios'][0] for r in runs]
        print(case, 'CPU median %+.2f%%' % (100 * (statistics.median(cpu) - 1)),
              sum(t < 1 for t in cpu), '/', len(cpu))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('build', type=Path, nargs='?', default=ROOT / 'build/fps-stack-single/candidate')
    cli.add_argument('--pairs', type=int, default=3)
    args = cli.parse_args()
    if args.pairs < 1:
        cli.error('need at least one pair')
    with tempfile.TemporaryDirectory() as folder:
        trial = Path(folder).resolve()
        print('sidecar bytes', len(prepare(trial)))
        measure(trial, args.build.resolve(), args.pairs)
