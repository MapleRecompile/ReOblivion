"""Compare private copies of startupHost on the same Wasm module, with a no-op control."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import statistics
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
HOST = Path('web/host/startup.mjs')
VARIANTS = {
    'copy': {},
    'checks': {
        'if (!fits(esp, cleanup))': 'if (!(esp>=65536 && esp<=bytes-cleanup))',
        'if (eax?.waitFor)': "if (typeof eax!=='number' && eax?.waitFor)",
    },
    'registers': {
        'new DataView(w.memory.buffer, w.regs() >>> 0, 36)':
            'new Uint32Array(w.memory.buffer,w.regs()>>>0,9)',
        'cpu.getUint32(32,true)': 'cpu[8]',
        'cpu.getUint32(16, true)': 'cpu[4]',
        'cpu.setUint32(0, eax, true);': 'cpu[0]=eax;',
        'cpu.setUint32(16, esp + cleanup, true);': 'cpu[4]=esp+cleanup;',
        'cpu.setUint32(32, next, true);': 'cpu[8]=next;',
    },
}


def measure(build, pairs, step):
    def node(*args):
        return subprocess.check_output(['node', *args], cwd=ROOT, text=True).strip()

    samples = {key: [] for key in VARIANTS}
    with tempfile.TemporaryDirectory(prefix='reob-scalar-') as directory:
        base = Path(directory) / 'base'
        for folder in ('web', 'third_party/RecompCore/web'):
            shutil.copytree(ROOT / folder, base / folder)
        source = (base / HOST).read_text()
        for key, replacements in VARIANTS.items():
            trial = base.parent / key
            shutil.copytree(base, trial)
            text = source
            for old, new in replacements.items():
                if text.count(old) != 1:
                    raise ValueError(f'unexpected startup source for {old}')
                text = text.replace(old, new)
            (trial / HOST).write_text(text)
        for i in range(2 * pairs):
            flags = (['--reverse'] if i % 2 else []) + (['--step'] if step else [])
            for key in (reversed(VARIANTS) if i % 2 else VARIANTS):
                run = json.loads(node('tools/perf/scalar_turns.mjs', base, base.parent / key,
                                      build, *flags))
                samples[key].append(run)
    summary = {}
    for key, runs in samples.items():
        summary[key] = {}
        for family in runs[0]['results']:
            summary[key][family] = {
                clock: round(100 * (statistics.median(r['results'][family][i]['ratio']
                                                     for r in runs) - 1), 2)
                for i, clock in enumerate(('cpu', 'wall'))}
    return {'node': node('-v'), 'step': step,
            'wasm': hashlib.sha256((build / 'oblivion.wasm').read_bytes()).hexdigest(),
            'startup': hashlib.sha256(source.encode()).hexdigest(),
            'medianDeltaPercent': summary, 'samples': samples}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', type=Path, nargs='?', default=Path('build/post'))
    parser.add_argument('--pairs', type=int, default=3)
    parser.add_argument('--step', action='store_true')
    args = parser.parse_args()
    if args.pairs < 1:
        parser.error('expected at least one pair')
    print(json.dumps(measure(args.build.resolve(), args.pairs, args.step)))
