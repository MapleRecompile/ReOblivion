"""Direct each selected indirect transfer to its predicted destination in a private Wasm instance."""
from collections import Counter
import argparse
import json
from pathlib import Path
import re
import subprocess

from tools.analyze.pe import ROOT, require
from tools.perf import arena_entries, entry_hash_check, source_fixed
from tools.perf.walk_cpu import graph
from tools.perf.zone_dot_single import measured, verify_visits


def inputs(src, ops):
    """Return [addressing kind, byte offset] for a stack, vtable or jump-table target."""
    end = ops[-1]
    if end.startswith('RET'):
        offset = 0
        for op in ops[:-1]:
            if op.startswith('POP '):
                offset += 4
            elif op.startswith('PUSH '):
                offset -= 4
            elif op.startswith(('ADD ESP,', 'SUB ESP,')):
                offset += (1 if op.startswith('ADD') else -1)*int(op.split(',')[1], 0)
            elif op == 'MOV ESP,EBP':
                require(src == 0x8b36d8, 'unexpected frame pointer')
                offset = 0  # EBP is seeded with the original ESP here.
        require(0 <= offset <= 128 and offset % 4 == 0, 'invalid stack target')
        return ['stack', offset]
    if src == 0x8b2beb:
        require(end == 'JMP dword ptr [ECX*0x4 + 0x8b36e8]', 'unexpected table')
        return ['table', 0]
    match = re.fullmatch(r'(?:CALL|JMP) dword ptr \[E(?:AX|BX|DX) \+ (0x[0-9a-f]+)\]', end)
    require(match and 0 < int(match[1], 16) < 512, 'unexpected virtual call')
    return ['object', int(match[1], 16)]


def seeds():
    paths, stats = source_fixed.selection()
    root = ROOT/'generated/post'
    rows = graph(root, set(paths))
    result = []
    for pc, targets in sorted(paths.items()):
        row = rows[pc]
        lines = (root/row['unit']).read_text().splitlines()
        start = row['line']
        ops = [line.split('/* ')[-1][9:-3] for line in lines[start:lines.index('}', start)] if '/* ' in line]
        kind, offset = inputs(pc, ops)
        result.extend([pc, target, kind, offset] for target in targets)
    require(len(result) == stats['edges'], 'incomplete transfer matrix')
    return result


CANDIDATE = '1c13e280d513502676da41717332490cc709ac0db08626fa10ea0cafcee5bafd'


def check(general, directed):
    checks = entry_hash_check.check(general)
    require(general['candidate'] == CANDIDATE and checks == 100360 and
            general['routeChecks'] == 88 and general['routeCount'] == checks+88,
            'incomplete route coverage')
    require(directed == dict(rows=87, enabled=1400, disabled=1400, successors=700,
                             fallback=700, traps=4, guestBytes=1 << 30),
            'incomplete directed coverage')


def run(reference, trial):
    verify_visits(measured(reference, entry_hash_check.BASE), measured(trial, CANDIDATE))

    def invoke(script, data, *args):
        result = subprocess.check_output(['node', 'tools/perf/'+script, *args, reference, trial],
                                         input=json.dumps(data), text=True, cwd=ROOT, timeout=300)
        return json.loads(result)

    general = invoke('driver_entries.mjs', arena_entries.select(), '--route')
    matrix = seeds()
    directed = invoke('source_edges.mjs', matrix)
    check(general, directed)
    return dict(general=general, directed=directed,
                seeds=Counter(row[2] for row in matrix),
                bytesAdded=(trial/'oblivion.wasm').stat().st_size-(reference/'oblivion.wasm').stat().st_size)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('reference', 'trial', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(args.reference, args.trial)
    with args.output.open('x') as target:
        json.dump(data, target, indent=2)
        target.write('\n')
    print(data['directed'], data['bytesAdded'])
