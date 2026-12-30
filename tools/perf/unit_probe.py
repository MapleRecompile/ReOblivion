"""Isolate one linked unit switch and compare a local ordinal table."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct
import subprocess

from tools.analyze.pe import require
from tools.build_client import sha
from tools.perf import cold_map, store_pair, zone_stack_spike
from tools.perf.cold_map import const, sized, u
from tools.perf.driver_sizes import number, sections

START = 0x630000
LAST = 0x635373
UNIT = 187431


def extract(wasm):
    data = wasm.read_bytes()
    require(sha256(data).hexdigest() == cold_map.BASE, 'expected named seven-path engine')
    labels = {}
    for k, a, b in sections(data, 8, len(data)):
        if k == 10:
            code = data[a:b]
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
                if name.startswith(b'fn_0063') or i == UNIT:
                    labels[i] = name
                p += size
    require(labels[UNIT] == b'unit_00630000(X86*, unsigned int)', 'wrong unit')
    _, p = number(code, 0, len(code))
    for _ in range(UNIT+1):
        size, q = number(code, p, len(code))
        p = q+size
    old = code[q:p]
    _, calls = store_pair.inspect(old)
    targets = sorted({i for i, _ in calls.values()})
    require(len(old) == 67923 and len(calls) == len(targets) == 2000, 'unexpected unit layout')
    pcs = []
    for i in targets:
        pc = int(labels[i][3:11], 16)
        require(labels[i] == f'fn_{pc:08x}(X86*)'.encode(), 'wrong target type')
        pcs.append(pc)
    # Keep the original branch structure and five-byte call operands. Both
    # dispatchers call the same numbered recorder stubs instead of game code.
    direct = store_pair.splice(old, [], calls, {i:j for j, i in enumerate(targets)})
    return direct, pcs


def table(pcs):
    require(len(set(pcs)) == len(pcs) == 2000 and min(pcs) == START and max(pcs) == LAST,
            'unexpected unit keys')
    slots = [0]*(LAST-START+1)
    for index, pc in enumerate(pcs, 1):
        slots[pc-START] = index
    return struct.pack('<'+'H'*len(slots), *slots)


def jump_table(pcs):
    # One branch per byte offset, with the outermost block as the default.
    # Keep direct calls so the VM can compile each target independently.
    n = len(pcs)
    targets = {pc:i for i, pc in enumerate(pcs)}
    entries = b''.join(u(targets.get(p, n)) for p in range(START, LAST+1))
    arms = b''.join(b'\x0b\x20\x00\x10'+store_pair.call_operand(i)+b'\x41\x01\x0f'
                    for i in range(n))
    return (b'\x00'+b'\x02\x40'*(n+1)+b'\x20\x01'+const(START)+b'\x6b\x0e'+
            u(LAST-START+1)+entries+u(n)+arms+b'\x0b\x41\x00\x0b')


def module(direct, pcs):
    slots = table(pcs)
    n = len(pcs)
    # One-based ordinals. Test the unsigned byte-address delta before
    # doubling it. A hole returns false and cannot issue an indirect call.
    lookup = (b'\x01\x01\x7f\x20\x01' + const(START) + b'\x6b\x22\x02' +
              const(LAST-START) + b'\x4b\x04\x40\x41\x00\x0f\x0b' +
              b'\x20\x02\x41\x01\x74\x2f\x01\x00\x22\x02\x45\x04\x40\x41\x00\x0f\x0b' +
              b'\x20\x00\x20\x02\x41\x01\x6b\x11\x00\x00\x41\x01\x0b')
    # Expose only the two selectors and an observable result. Mix the
    # forwarded context with the target PC so wrong arguments also fail.
    stubs = [b'\x00\x20\x00'+const(pc)+b'\x73\x24\x00\x0b' for pc in pcs]
    exports = [sized(b'jump')+b'\x00'+u(n+2), sized(b'direct')+b'\x00'+u(n),
               sized(b'local')+b'\x00'+u(n+1),
               sized(b'seen')+b'\x03\x00']
    parts = {
        1: b'\x02\x60\x01\x7f\x00\x60\x02\x7f\x7f\x01\x7f',
        3: u(n+3)+bytes(n)+b'\x01\x01\x01',
        4: b'\x01\x70\x01'+u(n)*2,
        5: b'\x01\x01\x01\x01',
        6: b'\x01\x7f\x01\x41\x00\x0b',
        7: u(len(exports))+b''.join(exports),
        9: b'\x01\x00\x41\x00\x0b'+u(n)+b''.join(map(u, range(n))),
        10: u(n+3)+b''.join(map(sized, [*stubs, direct, lookup, jump_table(pcs)])),
        11: b'\x01\x00\x41\x00\x0b'+sized(slots),
    }
    return b'\0asm\x01\0\0\0'+b''.join(bytes([k])+sized(v) for k,v in parts.items())


def workload(pcs):
    require(sha(zone_stack_spike.HISTOGRAM) == zone_stack_spike.DIGEST, 'wrong peak histogram')
    record = json.loads(zone_stack_spike.HISTOGRAM.read_bytes())
    pins = json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    hot, added, _ = cold_map.plan(cold_map.SOURCE, record, pins['pair-store-single'], 8)
    remaining = set(pcs)-set(hot)-set(added)
    return [pc for pc, _, held in record['peak']['counts'] if pc in remaining for _ in range(held)]


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build', type=Path, required=True)
    cli.add_argument('--bench', action='store_true')
    args = cli.parse_args()
    direct, pcs = extract(args.build/'oblivion.wasm')
    request = dict(wasm=module(direct, pcs).hex(), pcs=pcs, held=workload(pcs), bench=args.bench)
    subprocess.run(['node', str(Path(__file__).with_suffix('.mjs'))],
                   input=json.dumps(request), text=True, check=True)
