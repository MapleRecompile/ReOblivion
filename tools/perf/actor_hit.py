"""Isolated first-node ChangesMap hit, with unmodified guest blocks as reference."""
import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.build_client import sha

HERE = Path(__file__)
SHARDS = (
    ('00050000', '3ea10952044d13a1d330b60271f4961df23b34196465f0cc08a8161dbc6a7fae',
     (0x452f10, 0x452f29, 0x452f64, 0x452f68, 0x452f6f, 0x452f79)),
    ('002e0870', '58ed35c7c216695307c77368a42295acfe9acd5721c57d75268fbfe5ef29f62d',
     (0x6e0f60, 0x6e0f6f, 0x6e0f79, 0x6e0f80, 0x6e0f8c, 0x6e0f90, 0x6e0f96, 0x6e0f9e)),
    ('0015000b', '7f9032e157a679d653904c04107fd53d6d59421a61e19b0b2ab9648a4bd74c6f',
     (0x552c70, 0x552c80)),
)


def source(root):
    body, cases = [], []
    signature = '__attribute__((noinline)) void fn_'
    for shard, digest, pcs in SHARDS:
        path = root/f'src/blocks_{shard}.cpp'
        require(sha(path) == digest, 'changed lookup blocks')
        code = path.read_text()
        if not body:
            body.extend([code[:code.index(signature)], HERE.with_name('branch_prefix.inc').read_text()])
        for pc in pcs:
            start = code.index(signature+f'{pc:08x}(')
            body.append(code[start:code.index('\n}', start)+3])
            cases.append(f'case {pc:#x}: prev=cpu.eip; fn_{pc:08x}(&cpu); break;')
    body.append(HERE.with_suffix('.inc').read_text())
    body.append('''
void recomp_div_error(X86* c, unsigned at) { reob_fault=9; c->eip=at; }
extern "C" unsigned fault() { return reob_fault; }
extern "C" __attribute__((noinline)) unsigned probe(unsigned left,unsigned mode) {
    hits=0;
    if (mode && actor_hit<sizeof(arena)>(&cpu,left,prev)) ++hits;
    if (mode==2) return left;
    while (left && !reob_fault) {
        switch (cpu.eip) {
''' + '\n'.join(cases) + '''
        default: return left;
        }
        --left;
    }
    return left;
}
// One JS crossing per batch. Only for the fixed valid layout in setup().init({shift:0}).
extern "C" unsigned batch(unsigned n,unsigned mode) {
    unsigned initial[16];
    __builtin_memcpy(initial,&cpu,sizeof(initial));
    const unsigned slot=cpu.r[4]+4,form=rd32(slot),value=rd32(0x15000);
    unsigned total=0,remaining=0;
    for (unsigned i=0;i<n;++i) {
        __builtin_memcpy(&cpu,initial,sizeof(initial));
        wr32(slot,form);
        wr32(0x15000,value);
        remaining+=probe(20,mode);
        total+=hits;
    }
    hits=total;
    return remaining;
}
''')
    return '\n'.join(body)


def run(reference=None, benchmark=False):
    root = ROOT/'generated/post'
    with TemporaryDirectory(prefix='actor-hit-') as folder:
        wasm = Path(folder)/'actor.wasm'
        subprocess.run(['em++', '-std=c++20', '-O2', '-fno-exceptions', '-mbulk-memory',
                        '--no-entry', '-I'+str(root/'include'), '-sSTANDALONE_WASM',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch,_fault,_batch',
                        '-x', 'c++', '-', '-o', wasm], input=source(root), text=True, check=True)
        command = ['node', HERE.with_suffix('.mjs'), wasm]
        if reference:
            command.append(reference)
        if benchmark:
            command.append("--benchmark")
        return json.loads(subprocess.check_output(command))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reference', type=Path, help='optional existing seven-path build')
    parser.add_argument('--benchmark', action='store_true', help='also time paired Wasm batches')
    print(json.dumps(run(**vars(parser.parse_args())), indent=2))
