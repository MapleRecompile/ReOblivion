"""Compare the generated clip-plane loop to an isolated, guarded whole scan."""
import argparse
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.zone_ceiling import compare_rates
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_split import SAMPLE, DIGEST
from tools.perf.zone_tail import definitions


def profiles():
    runs = [json.loads((REPORT/f'math-cpu-{tag}1920x1080-e498f94dc7f1-local.json').read_bytes())
            for tag in ('', '733-')]
    ranks = compare_rates(*runs)
    require('0x708800' in ranks['common'], 'zone outside top ten')
    result = []
    for run in runs:
        _, first, second = next(row for row in run['zones'] if row[0] == 0x708800)
        for n in (first, second):
            row = ranks['windows'][len(result)]
            result.append(dict(interval=row['interval'], zone=n, active=row['active'],
                               percent=round(100*n/row['active'], 3)))
    return result


def counts():
    """Estimate the scale from separate PC samples, never a measured path."""
    require(sha(SAMPLE) == DIGEST, 'unexpected ordinary block sample')
    data = json.loads(SAMPLE.read_bytes())['ordinary']
    rows = {pc: (a, b) for pc, a, b in data['counts']}
    out = []
    for i, window in enumerate(data['windows']):
        scale = data['period']/window['frames']
        pcs = {hex(pc): v[i] for pc, v in rows.items() if 0x7088f0 <= pc <= 0x70895f}
        out.append(dict(samples=pcs, scansPerFrame=scale*rows[0x70895f][i],
                        distanceTestsPerFrame=scale*rows[0x708901][i],
                        maskLoadsPerFrame=scale*(rows[0x7088f0][i]+rows[0x708942][i])))
    return out


def source(root):
    raw = root/'regions.cpp'
    require(sha(raw) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'recheck clipping code and x87 layout')
    text = raw.read_text()
    funcs = definitions(text, HEADER)
    zone = definitions(text, ZONE)[0x708800]
    selected = {pc for pc in funcs if 0x7088f0 <= pc <= 0x70895f}
    # Keep the original multiply helper. No other x87 rewrites are applied.
    prologue = text[:text.index('\n}', text.index('static inline double reob_x87_binary'))+3]
    parts = [prologue, Path(__file__).with_name('branch_prefix.inc').read_text()]
    cases = []
    for case in re.finditer(r'    case (0x[0-9a-f]+)u:.*?        return true;\n', zone, re.S):
        pc = int(case[1], 16)
        if pc in selected:
            parts.append(funcs[pc])
            # End at both original destinations, before CALL or epilogue.
            cases.append(''.join(line for line in case[0].splitlines(True)
                                 if 'goto L_' not in line or int(line.split('goto L_')[1][:8], 16) in selected))
    require(len(cases) == len(selected) == 8, 'expected eight clip blocks')
    parts.extend([zone.split('    case ')[0], *cases, '    default: return false;\n    }\n}\n',
                  Path(__file__).with_suffix('.inc').read_text(), """
extern "C" unsigned probe(unsigned rounds,unsigned budget,unsigned trial) {
    const auto input=cpu;
    unsigned left=0;
    hits=prev=0;
    // Only used with validated synthetic data in the timing test.
    unsigned initial=rounds>1?rd32(input.r[6]+0x8c):0;
    for(unsigned i=0;i<rounds;++i) {
        cpu=input;
        if(i) wr32(cpu.r[6]+0x8c,initial);
        left=budget;
        if(!left || reob_fault) continue;
        --left;
        prev=cpu.eip;
        if(trial && cpu.eip==0x7088f0 && plane_scan(&cpu,left,prev)) ++hits;
        else zone_00708800(&cpu,cpu.eip,left,prev);
    }
    return left;
}
"""])
    return ''.join(parts)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    options = cli.add_mutually_exclusive_group()
    options.add_argument('--bench', action='store_true')
    options.add_argument('--counts-only', action='store_true')
    args = cli.parse_args()
    print(json.dumps(dict(zone=profiles(), ordinary=counts())), flush=True)
    if args.counts_only:
        raise SystemExit(0)
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        wasm = Path(tmp)/'scan.wasm'
        subprocess.run(['em++', '-std=c++20', '-O2', '-ffp-contract=off', '-fno-exceptions', '-mbulk-memory',
                        '--no-entry', '-I'+str(root/'include'), '-sSTANDALONE_WASM', '-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch',
                        '-x', 'c++', '-', '-o', wasm], input=source(root), text=True, check=True)
        subprocess.run(['node', Path(__file__).with_suffix('.mjs'), wasm]+(['--bench'] if args.bench else []),
                       check=True)
