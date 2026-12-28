"""Compare three prebound scalar providers against the pinned Wasm sidecar."""
import argparse
import base64
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import ROOT, require
from tools.perf import quick_soak, scalar_sidecar, scalar_sidecar_soak as paired
from tools.perf.play_compact import VIRTUAL

VIRTUAL_BUILD = ROOT / 'build/fps-virtual-player/candidate'
DIGEST = 'cade881bc5b9354f14e2792a0e4e2adc408120b7e5ea6c7342082ceab8904209'


def prepare(trial):
    original = scalar_sidecar.prepare(trial)
    require(hashlib.sha256(original).hexdigest() == paired.SIDECAR, 'wrong baseline scalar module')
    src = trial / 'scalar.c'
    shutil.copyfile(Path(scalar_sidecar.__file__).with_suffix('.c'), src)
    delta = Path(__file__).with_suffix('.patch').read_bytes()
    subprocess.run(['git', 'apply', '-'], input=delta, cwd=trial, check=True)
    clang = subprocess.check_output(['emcc', '-print-prog-name=clang'], text=True).strip()
    output = trial / 'callbacks.wasm'
    subprocess.run([clang, '--target=wasm32', '-O3', '-nostdlib',
                    '-Wl,--no-entry,--import-memory,-z,stack-size=0,--global-base=0,--strip-all',
                    '-o', output, src], check=True)
    raw = output.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == DIGEST, 'wrong callback module')
    runtime = trial / 'web/host/runtime.mjs'
    text = runtime.read_text()
    require(text.count('@CALLBACKS@') == 1, 'missing callback module marker')
    runtime.write_text(text.replace('@CALLBACKS@', base64.b64encode(raw).decode()))
    return raw


def instrument(routes, trial, seconds, reverse, alternate):
    paired.instrument(routes, trial, seconds, reverse, alternate)
    mime, read = routes[paired.SOAK]
    code = read()
    marker = b'sideCalls:rt.sidecarCalls(),'
    require(code.count(marker) == 1, 'missing sidecar accounting')
    code = code.replace(marker, marker + b'callbacks:rt.callbackCounts(),')
    routes[paired.SOAK] = (mime, lambda: code)


def summarize(samples, reverse, alternate):
    report = paired.summarize(samples, reverse, alternate)
    report.update(A='original sidecar', B='direct callbacks', baseline=paired.SIDECAR, sha256=DIGEST)
    for before, after, window in zip(samples, samples[1:], report['windows']):
        calls = [b - a for a, b in zip(before['callbacks'], after['callbacks'], strict=True)]
        require(len(calls) == 3 and all(type(n) is int and n >= 0 for n in calls)
                and min(calls[:2]) > 0 and sum(calls) + window['sideCalls'] <= window['candidateEntries'],
                'invalid callback coverage')
        window.update(enter=calls[0], leave=calls[1], tlsGet=calls[2])
    return report


def selected_build(virtual, build):
    # Reuse existing artifacts. Never generate or clean an operator's build.
    build = (build or (VIRTUAL_BUILD if virtual else paired.BUILD)).resolve()
    expected = VIRTUAL if virtual else paired.STACK
    _, sha = quick_soak.checked_wasm(build, False)
    require(sha == expected, 'wrong virtual build' if virtual else 'wrong stack build')
    return build, expected


def browser(trial, chrome, key, build, expected):
    image = Path(os.environ['REOBLIVION_IMAGE'])
    with patch.object(quick_soak, 'seed', lambda routes, *_: instrument(routes, trial, 60, False, True)):
        result = quick_soak.check(image, chrome, key, build, '1920x1080', 60, True)
    require(result['reload']['wasmSha256'] == expected, 'wrong reported engine')
    result['callbackTrial'] = summarize(result['reload']['soak'], False, True)
    return result


def micro(trial, pairs, build):
    env = dict(os.environ, REOBLIVION_SCALAR_BATCH=str(trial), REOBLIVION_SCALAR_BUILD=str(build))
    subprocess.run(['node', '--test', 'tests/perf/scalar_batch.mjs', 'tests/perf/scalar_sidecar.mjs',
                    'tests/perf/scalar_callbacks.mjs'], env=env, cwd=ROOT, check=True)
    with TemporaryDirectory() as folder:
        baseline = Path(folder).resolve()
        scalar_sidecar.prepare(baseline)
        new = (baseline / 'web/host/runtime.mjs').as_uri()
        # Keep the established benchmark's adaptive controller on each arm.
        bench = (ROOT / 'tools/perf/scalar_batch.mjs').read_text()
        require(bench.count('../../web/host/runtime.mjs') == bench.count('windows(rt,seq.length,progress,i)') == 1,
                'stale benchmark')
        bench = bench.replace('../../web/host/runtime.mjs', new).replace(
            'windows(rt,seq.length,progress,i)', 'windows(rt,seq.length,progress,true)')
        bench = bench.replace("    ctx.call('InitializeCriticalSection'", "    assert.ok(ctx.rt.sidecarActive);\n    ctx.call('InitializeCriticalSection'")
        path = trial / 'bench.mjs'
        path.write_text(bench)
        for i in range(2 * pairs):
            subprocess.run(['node', path, trial, build, '--adaptive'] + (['--reverse'] if i % 2 else []),
                           cwd=ROOT, check=True)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--virtual', action='store_true', help='use the verified virtual-call engine')
    cli.add_argument('--build', type=Path, help='existing build directory matching the selected engine')
    cli.add_argument('--chrome', type=Path)
    cli.add_argument('--from-wasm')
    cli.add_argument('--output', type=Path)
    cli.add_argument('--pairs', type=int, default=3)
    args = cli.parse_args()
    build, expected = selected_build(args.virtual, args.build)
    with TemporaryDirectory() as folder:
        trial = Path(folder).resolve()
        prepare(trial)
        if args.chrome:
            require(args.from_wasm and args.output and not args.output.exists() and args.output.parent.is_dir(),
                    'provide gate key and a fresh output file')
            result = browser(trial, args.chrome, args.from_wasm, build, expected)
            with args.output.open('x') as out:
                out.write(json.dumps(result) + '\n')
            print(json.dumps(result['callbackTrial']))
        else:
            require(args.pairs > 0, 'expected at least one pair')
            micro(trial, args.pairs, build)
            require(paired.exterior.digest(build / 'oblivion.wasm') == expected, 'changed engine')
