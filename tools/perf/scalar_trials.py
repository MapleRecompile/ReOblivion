"""Compare private JS hosts on the same Wasm module, with a no-op control."""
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


# The active CPU is already authoritative for stats(). Move the redundant
# writes to the actual switch, before the outgoing register window is replaced.
ON_SWITCH = {
    '      current.pc=regs[8];\n      current.site=site;\n      current.esp=regs[4];':
        '      current.site=site;',
    '    if (current!==task) {':
        '    if (current!==task) {\n      current.pc=regs[8];\n      current.esp=regs[4];',
}
QUANTUM = {
    'tasks.size===1 || turns<Math.max(4,32+2*current.priority)':
        'turns<Math.max(4,32+2*current.priority) || tasks.size===1',
}
SNAPSHOTS = {
    'copy': {},
    'quantum': QUANTUM,
    'switch': ON_SWITCH,
    'combined': {
        **ON_SWITCH, **QUANTUM,
        'let current=main,turns=0': 'let current=main,turns=0,activeSite',
        'current.site=site;': 'activeSite=site;',
        '      current.pc=regs[8];': '      current.site=activeSite;\n      current.pc=regs[8];',
        '      current=task;': '      current=task;\n      activeSite=task.site;',
        't.site=r.site;': 'activeSite=r.site;',
        'const {id,slot,priority,suspended,start,site,wait}=t;':
            'const {id,slot,priority,suspended,start,wait}=t;\n      const site=t===current?activeSite:t.site;',
    },
}


def measure(build, pairs, step, snapshots=False):
    def node(*args):
        return subprocess.check_output(['node', *args], cwd=ROOT, text=True).strip()

    variants = SNAPSHOTS if snapshots else VARIANTS
    host = Path('web/host/scheduler.mjs') if snapshots else HOST
    samples = {key: [] for key in variants}
    checked = {}
    with tempfile.TemporaryDirectory(prefix='reob-scalar-') as directory:
        base = Path(directory) / 'base'
        for folder in ('web', 'third_party/RecompCore/web'):
            shutil.copytree(ROOT / folder, base / folder)
        if snapshots:
            for test in ('tests/host/scheduler.test.mjs', 'tests/host/threads.test.mjs',
                         'tests/perf/scene_poll.mjs'):
                (base / test).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(ROOT / test, base / test)
        source = (base / host).read_text()
        for key, replacements in variants.items():
            trial = base.parent / key
            shutil.copytree(base, trial)
            text = source
            for old, new in replacements.items():
                if text.count(old) != 1:
                    raise ValueError(f'unexpected {host} source for {old}')
                text = text.replace(old, new)
            (trial / host).write_text(text)
            if snapshots:
                node('--test', trial / 'tests/host/scheduler.test.mjs', trial / 'tests/host/threads.test.mjs')
                node(trial / 'tests/perf/scene_poll.mjs', build)
                checked[key] = json.loads(node('tests/perf/schedule_snapshots.mjs', build, base, trial))
        for i in range(2 * pairs):
            flags = (['--reverse'] if i % 2 else []) + (['--step'] if step else [])
            for key in (reversed(variants) if i % 2 else variants):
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
            host.stem: hashlib.sha256(source.encode()).hexdigest(),
            **({'checked': checked} if snapshots else {}),
            'medianDeltaPercent': summary, 'samples': samples}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', type=Path, nargs='?', default=Path('build/post'))
    parser.add_argument('--pairs', type=int, default=3)
    parser.add_argument('--step', action='store_true')
    parser.add_argument('--snapshots', action='store_true', help='compare scheduler snapshots instead of startup')
    args = parser.parse_args()
    if args.pairs < 1:
        parser.error('expected at least one pair')
    print(json.dumps(measure(args.build.resolve(), args.pairs, args.step, args.snapshots)))
