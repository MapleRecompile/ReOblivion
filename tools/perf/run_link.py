"""Compare a direct Wasm import of run with an identical local noinline call."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.perf.driver_sizes import number, sections

SOURCE = Path(__file__).with_suffix('.c')


def bodies(data):
    require(data[:8] == b'\0asm\1\0\0\0', 'invalid module')
    result = []
    for kind, start, end in sections(data, 8, len(data)):
        require(kind not in (8, 11, 12), 'unexpected start or data')
        if kind != 10:
            continue
        count, p = number(data, start, end)
        for _ in range(count):
            size, p = number(data, p, end)
            require(p + size <= end, 'truncated body')
            result.append(data[p:p+size])
            p += size
        require(p == end, 'extra body data')
    require(result, 'missing code')
    return result


def build(root):
    clang = subprocess.check_output(['emcc','-print-prog-name=clang'], text=True).strip()
    flags = [clang, '--target=wasm32', '-nostdlib', '-O3']
    for name in ('caller','callee','callbacks'):
        subprocess.run(flags+['-D'+name.upper(), '-c', SOURCE, '-o', root/(name+'.o')], check=True)
    def link(name, objects):
        path = root/(name+'.wasm')
        memory = '--import-memory' if name=='side' else '--export-memory,--initial-memory=262144,--max-memory=262144'
        subprocess.run(flags+[f'-Wl,--no-entry,{memory},-z,stack-size=0,--global-base=0,--strip-all',
                              *(root/(o+'.o') for o in objects), '-o', path], check=True)
        return bodies(path.read_bytes())
    callee = link('engine', ['callee'])
    caller = link('side', ['caller','callbacks'])
    local = link('local', ['callee','caller','callbacks'])
    # Function zero is the sole function import in side, and the first
    # definition in local. Even the relocated call operands must match.
    require(len(callee)==1 and callee+caller==local, 'linked bodies differ')
    return [len(body) for body in local]


def run(bench=False):
    with TemporaryDirectory() as folder:
        print('body bytes',build(Path(folder)),flush=True)
        subprocess.run(['node','--no-liftoff','--no-wasm-tier-up','--no-wasm-inlining',
                        SOURCE.with_suffix('.mjs'),folder]+(['--bench'] if bench else []), check=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bench', action='store_true')
    run(parser.parse_args().bench)
