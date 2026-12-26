"""A3 compile-only measurements on independent translated return blocks."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from time import perf_counter
from types import SimpleNamespace

from tools.analyze.pe import load, require
from tools.core_loader import PROFILE, ROOT

CFG = ROOT / 'analysis' / PROFILE / 'cfg.json'
PREAMBLE = '''#include "x86.h"
#include "intrinsics.h"
uint8_t *g_mem;
const int recomp_resumable_stacks = 1;
uint32_t g_watch_base, g_watch_len, g_dirty_count;
RecompDirty g_dirty[RECOMP_DIRTY_SLOTS];
void recomp_watch_hit(uint32_t, uint32_t, uint64_t) { __builtin_trap(); }
void recomp_callback_return(X86 *) { __builtin_trap(); }
int recomp_rep_bulk(X86 *, uint32_t, int) { return 0; }
'''
DRIVER = '''
extern "C" void evaluate(unsigned i, X86 *cpu, uint8_t *memory) {
    g_mem = memory;
    functions[i](cpu);
}
'''


def leaves(rows):
    previous = -1
    for start, run, kind, targets, _ in rows:
        if kind != 'return' or targets:
            continue
        require(start > previous and run and run[0][0] == start, 'unordered or malformed return')
        previous = start
        yield start, run


def generate(rows, image, kit, count):
    from recompcore.translate import translate_block
    translator = kit.Translator(image, set(), SimpleNamespace(eager_flags=True, x87_direct=True))
    rejected, accepted, source, functions = [], [], [PREAMBLE], []
    for start, run in leaves(rows):
        try:
            body = '\n'.join(translate_block(kit, translator, run))
            require('recomp_return(c)' in body, 'no modeled return')
            require(not any(token in body for token in
                            ('__builtin_trap', 'recomp_unmodelled', 'recomp_jump', 'recomp_call(')),
                    'trap or transfer')
            require(not any(f'div{bits}(' in body for bits in (8,16,32)), 'external divide error path')
            require(not translator.unmodelled, 'unmodeled instruction')
        except (ValueError, kit.TranslateError) as error:
            rejected.append(dict(rva=start, reason=str(error)))
            continue
        source.append(body)
        functions.append(f'fn_{image.base + start:08x}')
        accepted.append(start)
        if len(accepted) == count:
            break
    require(len(accepted) == count, 'insufficient closed return blocks')
    source.extend(['static void (*const functions[])(X86*) = {', ',\n'.join(functions), '};', DRIVER])
    return '\n'.join(source), accepted, rejected


def function_count(wasm):
    from recompcore.wasm_abi import Reader
    reader = Reader(wasm)
    require(reader.take(8) == b'\0asm\1\0\0\0', 'invalid wasm header')
    while reader.tell() < len(wasm):
        section = reader.byte()
        data = reader.take(reader.number())
        if section == 3:
            return Reader(data).number()
    raise ValueError('no function section')


# Isolate RUSAGE_CHILDREN per tier, including em++ subprocesses.
MEASURE = '''
import resource, subprocess, sys
subprocess.run(sys.argv[1:], check=True, stdout=sys.stderr)
peak = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss
print(peak if sys.platform == 'darwin' else peak * 1024)
'''


def tier(rows, image, kit, runtime, count):
    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        start = perf_counter()
        source, accepted, rejected = generate(rows, image, kit, count)
        cpp = root / 'tier.cpp'
        cpp.write_text(source)
        generated = perf_counter()
        wasm = root / 'tier.wasm'
        peak = int(subprocess.check_output([
            sys.executable, '-c', MEASURE, 'em++', '-std=c++20', '-O2', '-I', runtime, cpp,
            '--no-entry', '-sSTANDALONE_WASM', '-sEXPORTED_FUNCTIONS=_evaluate', '-o', wasm,
        ], env=dict(os.environ, EMCC_CORES='2', BINARYEN_CORES='2')))
        compiled = perf_counter()
        engine = json.loads(subprocess.check_output(['node', Path(__file__).with_suffix('.mjs'), wasm]))
        return dict(blocks=count, firstRva=accepted[0], lastRva=accepted[-1],
                    acceptedSha256=hashlib.sha256(json.dumps(accepted).encode()).hexdigest(),
                    rejected=rejected, sourceBytes=cpp.stat().st_size,
                    generationMs=round((generated-start)*1000, 2),
                    buildMs=round((compiled-generated)*1000, 2), peakRssBytes=peak,
                    wasmBytes=wasm.stat().st_size, functions=function_count(wasm.read_bytes()),
                    engine=engine)


def run():
    image, kit, path = load()
    raw = CFG.read_bytes()
    rows = json.loads(raw)['blocks']
    return dict(profile=PROFILE, cfgSha256=hashlib.sha256(raw).hexdigest(),
                executable=image.core_module.digest, optimization='-O2',
                emcc=subprocess.check_output(['em++', '--version'], text=True).splitlines()[0],
                candidates=sum(1 for _ in leaves(rows)),
                tiers=[tier(rows, image, kit, path/'runtime', n) for n in (100, 1000, 10000)])


if __name__ == '__main__':
    print(json.dumps(run(), indent=2, sort_keys=True))
