"""Reconcile path-search entry counts with the independent block sample."""
from hashlib import sha256
import json

from tools.analyze.pe import BASE, REPORT, ROOT, hx, require
from tools.perf import spike_blocks

WASM = 'd9d2d7b2943e4499a8738f9b300d5e2d4d5c7cd09c4c0f67490150faf8a2210f'
MAP = '9b46b6fee61617ea4f83c03427c53787bd51b89b5b4cbe714f3192e372092778'
GATES = (0x630e8e, 0x63111c, 0x631dae, 0x63771f)


def census(peak):
    rows = peak['enterReturns']
    # import_spikes retains only the top 20 distinct returns. Never treat
    # an absent return as zero if even one key might have been truncated.
    require(peak['dropped'] == 0 and 0 < len(rows) < 20 and
            all(type(pc) is int and pc >= BASE and type(n) is int and n > 0 for pc, n in rows)
            and len(dict(rows)) == len(rows), 'incomplete enter census')
    counts = dict(rows)
    total = sum(counts.values())
    site = [r['hits'] for r in peak['top'] if r['site'] == 0x401010
            and r['symbol'] == 'kernel32.dll!EnterCriticalSection']
    require(total <= peak['count'] and (site == [total] or
            (not site and len(peak['top']) == 20 and total <= peak['top'][-1]['hits'])),
            'enter total mismatch')
    return dict(frame=peak['frame'], ms=round(peak['ms'], 3), enters=total,
                searches=counts.get(0x669f9d, 0), lookups=counts.get(0x41cd8e, 0),
                sharedWrapper=counts.get(0x497b2a, 0))


def routes(blocks, peak):
    def edge(pc, kind):
        block = blocks[hx(pc - BASE)]
        require(block['exit'] == kind, f'unexpected exit at {pc:x}')
        return [BASE + int(t, 16) for t in block['targets']]

    def call(pc, target):
        callee, resume = edge(pc, 'call')
        require(callee == target, f'unexpected call at {pc:x}')
        return resume

    require(call(0x674a88, 0x674550) == 0x674a90 and
            call(0x674575, 0x669ef0) == 0x674594 and
            call(0x669f8e, 0x401010) == 0x669f9d and
            call(0x669f9d, 0x66a810) == 0x669fa2 and
            call(0x497b20, 0x401010) == 0x497b2a, 'unexpected search chain')
    spike_blocks.analyze(peak, set(), {BASE + int(k, 16) for k in blocks})
    counts = {pc: a+b for pc, a, b in peak['counts']}
    result = {}
    for gate in GATES:
        direct, background = edge(gate, 'branch')
        call(direct, 0x674a20)
        submit = call(background, 0x649540)
        collect = call(submit, 0x66d400)
        call(collect, 0x66ca30)
        result[hex(gate)] = dict(direct=hex(direct), directSamples=counts.get(direct, 0),
                                 submitSamples=counts.get(submit, 0), collectSamples=counts.get(collect, 0))
    return result


def analyze():
    game = json.loads((REPORT/'exterior-chrome-soak-120-d9d2d7b2943e-wakes-pages-spikes-poll-local.json')
                      .read_bytes())['reload']
    cpu = json.loads((REPORT/'spike-cpu-d9d2d7b2943e-100.json').read_bytes())
    sample = json.loads((REPORT/'spike-blocks-d9d2d7b2943e-128.json').read_bytes())
    raw = (ROOT/'generated/post/source-map.json').read_bytes()
    require(game['wasmSha256'] == cpu['wasm'] == sample['wasm'] == WASM and
            sample['sourceMap'] == sha256(raw).hexdigest() == MAP, 'different build')
    windows = game['soak']
    require(len(windows) == 5 and windows[0]['frame'] == 0, 'missing windows')
    peaks = []
    for prev, cur in zip(windows, windows[1:]):
        row = census(cur['imports']['peak'])
        require(prev['frame'] < row['frame'] <= cur['frame'], 'peak outside window')
        peaks.append(row)
    return dict(importPeaks=peaks, cpuPeak=census(cpu['peak']),
                sampledRoutes=routes(json.loads(raw), sample['peak']))


if __name__ == '__main__':
    print(json.dumps(analyze(), indent=2))
