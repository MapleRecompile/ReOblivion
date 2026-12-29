"""Replay the sampled path iterator's empty-bucket loop in a private two-block Wasm."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.perf.path_burst import WASM, MAP

HEAD, STEP = 0x6e0ff3, 0x6e0ff9
HERE = Path(__file__)


def sampled(root):
    report = json.loads((REPORT/'spike-blocks-d9d2d7b2943e-128.json').read_bytes())
    raw = (root/'source-map.json').read_bytes()
    require(report['wasm']==WASM and report['sourceMap']==sha256(raw).hexdigest()==MAP,
            'different spike build')
    blocks = json.loads(raw)
    for pc, kind, targets in [(0x66a068, 'call', [0x669640, 0x66a074]),
                              (0x6696c4, 'call', [0x6e0fb0, 0x6696e2]),
                              (HEAD, 'branch', [0x6e100d, STEP]), (STEP, 'branch', [HEAD, 0x6e1001])]:
        row = blocks[f'0x{pc-0x400000:08X}']
        require(row['exit']==kind and [int(k,16)+0x400000 for k in row['targets']]==targets,
                'different path edge')
    # Count all direct callers. The histogram has no dynamic caller/callee pairs.
    callers = [int(k,16)+0x400000 for k,v in blocks.items()
               if v['exit']=='call' and v['targets'][0]=='0x002E0FB0']
    ordinary = json.loads((REPORT/'ordinary-blocks-d8300c31d256-512.json').read_bytes())
    require(ordinary['sourceMap']==MAP, 'different ordinary source map')

    def histogram(record, total):
        counts = {pc:a+b for pc,a,b in record['counts']}
        require(len(counts)==len(record['counts']) and sum(counts.values())==total,
                'inconsistent histogram')
        return dict(samples=total, period=record['period'],
                    sampledCallers={hex(pc):counts[pc] for pc in callers if pc in counts},
                    counts={hex(pc):counts.get(pc,0) for pc in (0x66a068,0x6e0fb0,0x6e0fed,HEAD,STEP)})

    peak, normal = report['peak'], ordinary['ordinary']
    return dict(frame=peak['frame'], directCallers=len(callers),
                spike=histogram(peak,peak['samples']),
                ordinary=histogram(normal,sum(w['samples'] for w in normal['windows'])))


def source(root):
    raw = (root/'src/blocks_002e0870.cpp').read_bytes()
    require(sha256(raw).hexdigest()=='58ed35c7c216695307c77368a42295acfe9acd5721c57d75268fbfe5ef29f62d',
            'unexpected iterator translation')
    code = raw.decode()
    signature = '__attribute__((noinline)) void fn_'
    return (code[:code.index(signature)] + HERE.with_name('branch_prefix.inc').read_text() +
            code[code.index(signature+'006e0ff3'):code.index(signature+'006e1001')] + '''
// Called before charging HEAD. Leave the final empty bucket to the original
// pair, which overwrites EDX and every arithmetic flag, including AF.
static unsigned empty_prefix(X86* c, unsigned left) {
    const unsigned index=c->r[0], address=c->r[1], end=c->r[7];
    if (left<4 || index>=end || g_mem!=arena || reob_fault || g_watch_len ||
        g_dirty_count || recomp_frame_watch || address<GUEST_NULL_LIMIT ||
        address>sizeof(arena)-8) return 0;
    unsigned limit=left/2;
    if (limit>end-index) limit=end-index;
    if (limit>(sizeof(arena)-address)/4) limit=(sizeof(arena)-address)/4;
    unsigned n=0;
    while (n<limit && !rd32(address+4*n)) ++n;
    if (n<2) return 0;
    c->r[0]+=n-1;
    c->r[1]+=4*(n-1);
    return 2*(n-1);
}
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial) {
    const auto initial=cpu;
    unsigned left=budget;
    hits=prev=0;
    for (unsigned i=0;i<rounds;i++) {
        cpu=initial;
        left=budget;
        if (trial && cpu.eip==0x6e0ff3) {
            unsigned skip=empty_prefix(&cpu,left);
            hits+=skip;
            left-=skip;
        }
        while (left && !reob_fault) {
            if (cpu.eip==0x6e0ff3) {prev=cpu.eip;fn_006e0ff3(&cpu);}
            else if (cpu.eip==0x6e0ff9) {prev=cpu.eip;fn_006e0ff9(&cpu);}
            else break;
            --left;
        }
    }
    return left;
}
''')


def run(engine=None, bench=False):
    root = ROOT/'generated/post'
    result = sampled(root)
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'buckets.wasm'
        subprocess.run(['em++','-std=c++20','-O2','-fno-exceptions','-mbulk-memory','--no-entry',
                        '-I'+str(root/'include'),'-sSTANDALONE_WASM',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch',
                        '-x','c++','-','-o',wasm], input=source(root), text=True, check=True)
        command = ['node', '--no-liftoff', '--no-wasm-tier-up', HERE.with_suffix('.mjs'), wasm]
        if engine:
            command.append(engine)
        if bench:
            command.append('--bench')
        result.update(json.loads(subprocess.check_output(command)))
    return result


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--engine',type=Path,help='compare against an existing full engine')
    cli.add_argument('--bench',action='store_true')
    args = cli.parse_args()
    print(json.dumps(run(args.engine,args.bench),indent=2))
