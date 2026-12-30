"""Compare a linked unit with a small direct branch table before its original code."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import subprocess

from tools.analyze.pe import require
from tools.build_client import sha
from tools.perf import cold_map, list_miss, store_pair, unit_probe, zone_stack_spike
from tools.perf.cold_map import const, sized, u
from tools.perf.driver_sizes import number, sections


def extract(wasm, unit, *, named_list=False):
    data = wasm.read_bytes()
    require(sha256(data).hexdigest() == (list_miss.FULL if named_list else cold_map.BASE),
            'expected named seven-path engine')
    wanted = f'unit_{unit:08x}(X86*, unsigned int)'.encode()
    index = None
    labels = {}
    for k, a, b in sections(data, 8, len(data)):
        if k == 3:
            count, types = number(data, a, b)
            require(count == b-types, 'unexpected function types')
        if k == 10:
            _, code = number(data, a, b)
        if k or data[a:a+5] != b'\x04name':
            continue
        for part, start, end in sections(data, a+5, b):
            if part != 1:
                continue
            n, p = number(data, start, end)
            for _ in range(n):
                i, p = number(data, p, end)
                size, p = number(data, p, end)
                name = data[p:p+size]
                if name == wanted:
                    index = i
                elif name.startswith(b'fn_'):
                    labels[i] = name
                p += size
    require(index is not None and data[types+index] == 8, 'unknown unit or wrong unit type')
    # This pinned binary has no imports. Its function and code indices agree.
    p = code
    for _ in range(index+1):
        size, q = number(data, p, len(data))
        p = q+size
    old = data[q:p]
    _, calls = store_pair.inspect(old)
    targets = sorted({i for i, _ in calls.values()})
    pcs = []
    for i in targets:
        require(i in labels and data[types+i] == 9, 'unexpected unit call')
        pc = int(labels[i][3:11], 16)
        require(labels[i] == f'fn_{pc:08x}(X86*)'.encode(), 'wrong target name')
        pcs.append(pc)
    require(pcs and len(set(pcs)) == len(pcs) and min(pcs) == unit, 'wrong unit keys')
    return store_pair.splice(old, [], calls, {i:j for j, i in enumerate(targets)}), pcs


def prepend(direct, pcs, start, end):
    require(min(pcs) <= start <= end <= max(pcs), 'window outside unit')
    ids = [i for i, pc in enumerate(pcs) if start <= pc <= end]
    require(ids, 'window has no targets')
    # Depth n returns false for holes. Depth n+1 drops through into the
    # original body, including for unsigned deltas that wrapped below start.
    n = len(ids)
    depths = {pcs[i]:depth for depth, i in enumerate(ids)}
    entries = b''.join(u(depths.get(pc, n)) for pc in range(start, end+1))
    arms = b''.join(b'\x0b\x20\x00\x10'+store_pair.call_operand(i)+b'\x41\x01\x0f'
                    for i in ids)
    prefix = (b'\x02\x40'*(n+2)+b'\x20\x01'+const(start)+b'\x6b\x0e'+
              u(end-start+1)+entries+u(n+1)+arms+b'\x0b\x41\x00\x0f\x0b')
    pos = store_pair.locals_end(direct)
    return direct[:pos]+prefix+direct[pos:]


def module(direct, candidate, pcs):
    # Same context-XOR recorder ABI as unit_probe, without a memory or table.
    stubs = [b'\x00\x20\x00'+const(pc)+b'\x73\x24\x00\x0b' for pc in pcs]
    n = len(pcs)
    parts = {
        1: b'\x02\x60\x01\x7f\x00\x60\x02\x7f\x7f\x01\x7f',
        3: u(n+2)+bytes(n)+b'\x01\x01',
        6: b'\x01\x7f\x01\x41\x00\x0b',
        7: (b'\x03'+sized(b'direct')+b'\x00'+u(n)+sized(b'window')+b'\x00'+u(n+1)+
            sized(b'seen')+b'\x03\x00'),
        10: u(n+2)+b''.join(map(sized, [*stubs, direct, candidate])),
    }
    return b'\0asm\x01\0\0\0'+b''.join(bytes([k])+sized(v) for k, v in parts.items())


def workload(pcs, trace=None, peak=False):
    if trace is not None:
        rows = json.loads(trace.read_bytes())
        require(isinstance(rows, list) and all(type(p) is int and 0 <= p < 2**32 for p in rows),
                'expected a JSON array of unsigned PCs')
        keys = set(pcs)
        return [pc for pc in rows if pc in keys]
    if peak:
        return unit_probe.workload(pcs)
    require(sha(cold_map.HISTOGRAM) == cold_map.PROFILE and
            sha(zone_stack_spike.HISTOGRAM) == zone_stack_spike.DIGEST, 'wrong histogram')
    pins = json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    hot, added, _ = cold_map.plan(cold_map.SOURCE, json.loads(zone_stack_spike.HISTOGRAM.read_bytes()),
                                  pins['pair-store-single'], 8)
    remaining = set(pcs)-set(hot)-set(added)
    rows = json.loads(cold_map.HISTOGRAM.read_bytes())['ordinary']['counts']
    return [pc for pc, _, held in rows if pc in remaining for _ in range(held)]


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    for field in ('unit', 'start', 'end'):
        cli.add_argument('--'+field, type=lambda v: int(v, 0), required=True, help='inclusive PC')
    source = cli.add_mutually_exclusive_group()
    source.add_argument('--trace', type=Path, help='ordered JSON array of dispatch PCs')
    source.add_argument('--peak', action='store_true', help='use peak instead of ordinary histogram')
    cli.add_argument('--bench', action='store_true')
    args = cli.parse_args()
    direct, pcs = extract(args.build/'oblivion.wasm', args.unit)
    candidate = prepend(direct, pcs, args.start, args.end)
    held = workload(pcs, args.trace, args.peak)
    require(held or not args.bench, 'no calls to this unit in workload')
    request = dict(wasm=module(direct, candidate, pcs).hex(), pcs=pcs, held=held,
                   source='trace' if args.trace else 'peak' if args.peak else 'ordinary',
                   start=args.start, end=args.end, addedBytes=len(candidate)-len(direct), bench=args.bench)
    subprocess.run(['node', str(Path(__file__).with_suffix('.mjs'))],
                   input=json.dumps(request), text=True, check=True)
