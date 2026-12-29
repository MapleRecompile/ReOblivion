"""Isolated Wasm comparison for the sphere containment prefix, no game edits."""
import argparse
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.build_client import sha
from tools.perf.zone_dot import HEADER, rewrite
from tools.perf.zone_tail import definitions


def scalarize(body):
    """Only remove temporaries that the radius operations overwrite before exit."""
    begin = body.index('    fpush(')
    end = body.index('    fpush(c, (double)rdf32((c->r[2] + 0xcu)))')
    out = ['    double temp1, temp2;']
    depth = peak = 0
    for line in body[begin:end].splitlines():
        line = line.replace('ST(c, 0)', f'temp{depth}').replace('ST(c, 1)', f'temp{depth-1}')
        line = line.replace('reob_x87_binary<true>', 'dot_binary<true>')
        push = re.fullmatch(r'\s*fpush\(c, (.*)\);.*', line)
        assign = re.fullmatch(r'\s*fset\(c, ([01]), (.*)\);', line)
        if push:
            depth += 1
            peak = max(peak, depth)
            line = f'    temp{depth} = {push[1]};'
        elif assign:
            line = f'    temp{depth-int(assign[1])} = {assign[2]};'
        elif 'fdrop(c);' in line:
            depth -= 1
            continue
        require(depth >= 0 and 'temp0' not in line, 'unexpected x87 input')
        out.append(line)
    require(depth == 0 and peak == 2, 'unexpected x87 depth')
    return body[:begin] + '\n'.join(out) + '\n' + body[end:]


def source(root):
    raw = root / 'regions.cpp'
    require(sha(raw) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'recheck sphere code and x87 layout')
    text = raw.read_text()
    funcs = definitions(text, HEADER)
    prologue = text[:text.index('static inline float reob_x87_store')]
    binary = prologue[prologue.index('template<bool Multiply>'):]
    binary = binary.replace('reob_x87_binary', 'dot_binary').replace('ST(c, 0)', 'std::bit_cast<float>(left)')
    original = funcs[0x749d40]
    dot, n = rewrite(original)
    require(n == 1, 'expected one dot')
    return ''.join([prologue, binary, Path(__file__).with_name('branch_prefix.inc').read_text(), """
static inline double dot_product(X86* c,uint32_t a,uint32_t b) {
    const uint32_t lhs=rd32(a),rhs=rd32(b);
    return dot_binary<true>(c,lhs,rhs);
}
""", original, dot.replace('hot_00749d40', 'dot_entry'),
        scalarize(original).replace('hot_00749d40', 'scalar_entry'),
        funcs[0x749dd1], funcs[0x749e52], """
// Only execute further blocks on the parent-contains-child branch.
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial) {
    const auto input=cpu;
    hits=prev=0;
    unsigned left=0;
    const auto initial=rounds>1 ? rd32(input.r[4]+4) : 0;
    for(unsigned i=0;i<rounds;++i) {
        cpu=input;
        left=budget;
        if(i) wr32(input.r[4]+4,initial);
        if(!left || reob_fault) continue;
        --left; prev=0x749d40;
        const auto sp=cpu.r[4],p=cpu.r[1];
        if(trial==2 && !g_watch_len && !g_dirty_count && !recomp_frame_watch &&
           sp>=65568 && sp<=sizeof(arena)-8 && p>=65536 && p<=sizeof(arena)-16 &&
           rd32(sp+4)>=65536 && rd32(sp+4)<=sizeof(arena)-16) {
            scalar_entry(&cpu); ++hits;
        } else if(trial==1) dot_entry(&cpu);
        else hot_00749d40(&cpu);
        if(!left || reob_fault || cpu.eip!=0x749dd1) continue;
        --left; prev=cpu.eip; hot_00749dd1(&cpu);
        if(!left || reob_fault || cpu.eip!=0x749e52) continue;
        --left; prev=cpu.eip; hot_00749e52(&cpu);
    }
    return left;
}
"""])


def run(bench=False):
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'sphere.wasm'
        subprocess.run(['em++', '-std=c++20', '-O2', '-ffp-contract=off', '-fno-exceptions', '-mbulk-memory',
                        '--no-entry', '-I'+str(root/'include'), '-sSTANDALONE_WASM', '-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch',
                        '-x', 'c++', '-', '-o', wasm], input=source(root), text=True, check=True)
        subprocess.run(['node', '--no-liftoff', '--no-wasm-tier-up', Path(__file__).with_suffix('.mjs'), wasm]+(['--bench'] if bench else []),
                       check=True)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench', action='store_true')
    run(cli.parse_args().bench)
