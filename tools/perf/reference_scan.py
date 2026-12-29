"""Isolated scan between reference increments. No game module or browser.

--counts-only reads two archived builds. The decrement count bounds the
possible number of pairs, including those that will fail the safety guards.
The two prefix samples do not track full iterations.

The default run extracts a single original zone with 14 entry points and
models scalar calls on synthetic lists. It compares all CPU bytes, return
status, last PC, dirty/watch data, scalar accounting, stack and list memory.
--bench also times repeated successful pairs. These timings exclude the real
driver, cross-module calls, and scheduling and cannot predict game FPS.
"""
import argparse
import json
from pathlib import Path
import re
from statistics import median
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_tail import definitions


def branch_samples():
    # These independent starts come from an earlier build. They do not
    # establish the joint probability of a complete pair or a safe release.
    path = REPORT/'branch-paths-d8300c31d256-512.json'
    require(sha(path) == '3aa962e5a94a0b0b875ddb470b2178dfb7de5e806abb4514b054568edad0aa02',
            'recheck branch samples')
    paths = {rows[0]['pc']: rows for rows in json.loads(path.read_bytes())['paths']}

    def prefix(start, via, target):
        rows = paths[start]
        require([r['pc'] for r in rows[:len(via)]] == via, 'unexpected reference prefix')
        enters = list(map(sum, zip(*rows[0]['exits'].values())))
        return dict(entered=enters, reached=rows[len(via)-1]['exits'][target])

    return {'46f_506_50c_421': prefix('0x93446f', ['0x93446f', '0x934506', '0x93450c'], '0x934421'),
            '421_42c_430': prefix('0x934421', ['0x934421', '0x93442c'], '0x934430')}


def observations():
    # Top-64 rows contain all three exact counts. Neither timestamp order
    # nor reference values can be recovered from this aggregate table.
    path = REPORT/'pan-imports-1920x1080-a7ac99989bec-local.json'
    require(sha(path) == '4884bbbc9860b0a6c33c214fa29f231f8028c56e9f806f52bd6b59773d436e2b',
            'recheck import sample')
    pairs = json.loads(path.read_bytes())['reload']['soak'][-1]['panPairs']
    samples = []
    for pair in pairs:
        for key in ('first', 'control'):
            sites = {pc: (n, symbol) for pc, n, symbol in pair[key]['sites']}

            def count(pc, operation):
                n, symbol = sites[pc]
                require(symbol == 'kernel32.dll!Interlocked'+operation and n > 0, 'wrong reference site')
                return n

            dec = count(0x93443a, 'Decrement')
            inc = count(0x934463, 'Increment')
            tail = count(0x93452b, 'Decrement')
            require(dec+tail == inc, 'unbalanced reference sites')
            samples.append((dec, inc, tail))
    upper = [row[0] for row in samples]
    return dict(frames=len(samples), minCounts=list(map(min, zip(*samples))),
                maxCounts=list(map(max, zip(*samples))),
                order=['93443a', '934463', '93452b'],
                medianPairCeiling=median(upper), nsPerPairForOneMs=1e6/median(upper))


def source(root):
    cpp = root/'regions.cpp'
    require(sha(cpp) == 'aab7b74c1d8ed0888bfece65d3982da1bb73039ccdd2410907ba0d81d597cbf1' and
            sha(root/'include/x86.h') == 'd3d253c9e72576c9d587f5237012456570e2508dd660b947c0489beb1eaf203d',
            'recheck reference loop and CPU layout')
    raw = cpp.read_text()
    zone = definitions(raw, ZONE)[0x934400]
    funcs = definitions(raw, HEADER)
    selected = {pc for pc in funcs if 0x934421 <= pc < 0x93451d and pc != 0x9344e6}
    parts = [raw.split('#include <bit>')[0], Path(__file__).with_name('branch_prefix.inc').read_text()]
    cases = []
    for match in re.finditer(r'    case (0x[0-9a-f]+)u:.*?        return true;\n', zone, re.S):
        pc = int(match[1], 16)
        if pc in selected:
            parts.append(funcs[pc])
            cases.append(''.join(line for line in match[0].splitlines(True)
                                 if 'goto L_' not in line or int(line.split('goto L_')[1][:8], 16) in selected))
    require(len(cases) == len(selected) == 14, 'missing scan block')
    parts.extend([zone.split('    case ')[0], *cases, '    default: return false;\n    }\n}\n',
                  Path(__file__).with_suffix('.inc').read_text()])
    return ''.join(parts)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--bench', action='store_true')
    cli.add_argument('--counts-only', action='store_true', help='read archived samples without a compiler')
    args = cli.parse_args()
    print(json.dumps(dict(pan=observations(), independentPrefixes=branch_samples())), flush=True)
    if args.counts_only:
        raise SystemExit(0)
    root = ROOT/'generated/post'
    with TemporaryDirectory() as tmp:
        output = Path(tmp)/'scan.wasm'
        subprocess.run(['em++', '-std=c++20', '-O2', '-fno-exceptions', '-mbulk-memory', '--no-entry',
                        '-I'+str(root/'include'), '-sSTANDALONE_WASM', '-Wl,--export=__stack_pointer',
                        '-sEXPORTED_FUNCTIONS=_regs,_guest,_bytes,_last,_probe,_count,_reset,_dirty,_watch,_stats',
                        '-x', 'c++', '-', '-o', output], input=source(root), text=True, check=True)
        subprocess.run(['node', Path(__file__).with_suffix('.mjs'), output]+(['--bench'] if args.bench else []),
                       check=True)
