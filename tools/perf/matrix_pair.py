"""Measure and verify a private six-block matrix and two-vector path."""
import argparse
from collections import Counter
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.build_client import sha
from tools.perf import zone_pair_store, zone_stack
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import definitions

INC = Path(__file__).with_suffix('.inc')
CHAIN = (0x6ca0ad,0x717040,0x6ca0bd,0x717120,0x6ca0d3,0x717120)


def source(root):
    regions, driver = root/'regions.cpp', root/'driver.cpp'
    require(sha(regions) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(driver) == 'a9c18214d2938c92ac73defce1db1babe3da2f1b5a1f971e3d4b1791d6ce1c1b' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'unexpected post translation')
    code = driver.read_text()
    start = code.index('int recomp_rep_bulk(')
    bulk = code[start:code.index('\n}\n', start)+3]
    raw = regions.read_text()
    paired, _, hits = zone_pair_store.specialize(raw)
    require(hits[0x717040] == 7, 'missing paired stores')
    original = definitions(raw, HEADER)
    optimized = definitions(paired, HEADER)
    out = [paired.split(HEADER)[0], bulk, INC.with_name('branch_prefix.inc').read_text()]
    for pc in dict.fromkeys(CHAIN):
        if pc>>9 == 0x717000>>9:
            out.append(optimized[pc])
        else:
            body = original[pc]
            for push in (True,False):
                body = zone_stack.groups(body, push, Counter())
            out.append(body)
    out.extend([INC.read_text(), '''
extern "C" unsigned attempt(unsigned budget) {
    if (!budget) return 0;
    unsigned left=budget-1;
    bool match=matrix_pair<sizeof(arena)>(&cpu,left,prev);
    if (!match && left!=budget-1) __builtin_trap();
    return match ? left+1 : 0;
}
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial) {
    const auto input=cpu;
    hits=prev=0;
    unsigned left=0;
    for (unsigned i=0;i<rounds;i++) {
        cpu=input;
        left=budget;
        if (!left || reob_fault) continue;
        --left;
        prev=0x6ca0ad;
        if (trial && matrix_pair<sizeof(arena)>(&cpu,left,prev)) {
            ++hits;
            continue;
        }
        hot_006ca0ad(&cpu);
'''])
    for pc in CHAIN[1:]:
        out.append(f'''        if (!left || reob_fault || cpu.eip!={pc:#x}) continue;
        --left;
        static_cast<volatile unsigned&>(prev)=cpu.eip;
        hot_{pc:08x}(&cpu);
''')
    return ''.join(out)+'''    }
    return left;
}
'''


def run(bench=False, reference=None):
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'pair.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-ffp-contract=off','-fno-exceptions','-mbulk-memory',
                        '--no-entry','-I'+str(root/'include'),'-sSTANDALONE_WASM','-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_attempt,_count,_reset,_dirty,_watch',
                        '-x','c++','-','-o',wasm], input=source(root), text=True, check=True)
        script = INC.with_suffix('.mjs')
        subprocess.run(['node','--no-liftoff','--no-wasm-tier-up',script,wasm]
                       + (['--bench'] if bench else []), check=True)
        if reference:
            subprocess.run(['node',script,wasm,'--reference',reference], check=True)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench', action='store_true')
    cli.add_argument('--reference', type=Path, help='existing seven-full build directory')
    args = cli.parse_args()
    run(args.bench, args.reference)
