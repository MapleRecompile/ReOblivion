"""Isolate zone entry switches from a generated inline driver, without linking the engine."""
import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.perf import combined, stack_trial
from tools.build_client import sha
from tools.perf.zone_slots import DRIVER, PROFILE, coverage, lower, plan, transform


def probe(chosen):
    # Distinct volatile writes prevent replacing a switch with a result table.
    parts = ['volatile unsigned sink;']
    for base, pcs in chosen.items():
        body = '    switch (va) {\n'
        for pc in pcs:
            body += (f'    case {pc:#x}u:\n    L_{pc:08x}:\n'
                     f'        sink = {pc}u; return true;\n')
        body += '    default: return false;\n    }\n'
        for mode, code in [('plain', body), ('slots', lower(body, pcs, plan(pcs)))]:
            parts.append(f'__attribute__((noinline)) bool {mode}{base}(unsigned va) {{\n'+code+'}')
    for mode in ('plain', 'slots'):
        parts.append(f'extern "C" unsigned {mode}(unsigned va) {{ sink=0; switch (va>>9) {{')
        for base in chosen:
            parts.append(f'case {base>>9}: {mode}{base}(va); break;')
        parts.append('} return sink; }')
    return '\n'.join(parts)


def run(driver):
    require(sha(driver) == DRIVER, 'unexpected driver')
    _, chosen = transform(driver.read_text())
    stats = coverage(chosen)
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/'probe.cpp'
        wasm = src.with_suffix('.wasm')
        src.write_text(probe(chosen))
        ld = subprocess.check_output(['em++', '-print-prog-name=wasm-ld'], text=True).strip()
        subprocess.run([Path(ld).with_name('clang++'), '--target=wasm32', '-O2', '-nostdlib',
                        '-Wl,--no-entry', '-Wl,--export=plain',
                        '-Wl,--export=slots', str(src), '-o', str(wasm)], check=True)
        subprocess.run(['node', Path(__file__).with_suffix('.mjs'), wasm, PROFILE],
                       input=json.dumps(chosen), text=True, check=True)
    print(json.dumps(stats))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('driver', type=Path, nargs='?', help='optional saved combined inline driver.cpp')
    driver = cli.parse_args().driver
    if driver:
        run(driver)
    else:
        with TemporaryDirectory() as tmp:
            source = Path(tmp)/'source'
            stack_trial.prepare(ROOT/'generated/post', source, 'visits')
            stack_trial.specialize_visits(source, json.loads((REPORT/'walk-zone-dot.json').read_bytes()))
            stack_trial.combine(source)
            stack_trial.stack(source, 'both')
            combined.rewrite(source, True, inline=True)
            run(source/'driver.cpp')
