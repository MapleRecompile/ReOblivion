"""Post-link an exact PC filter for the seven-path engine's cold dispatcher."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf import compose_cold, spike_entries, zone_stack_spike
from tools.perf.driver_sizes import number, sections
from tools.perf.zone_spike import plan

BASE = compose_cold.COMBINED_TRANSFORM
CANDIDATE = 'c3333469cd908573deabadf79894de3d1960db25ac0eac148f47368501d9fce2'
HISTOGRAM = REPORT/'ordinary-blocks-d8300c31d256-512.json'
PROFILE = '080b378601002cee0d5862837557e1f7d07649b8ecaee2bd5e390ae6245016a5'
CPU = 1080994712
SLOTS = 1 << 14
MULT = 0x9e3779b1
SOURCE = ROOT/'generated/post'


def slot(pc):
    return ((pc * MULT) & 0xffffffff) >> 18


def choose(rows, routed):
    # Ties go to lower PCs. Neither presence nor frequency in the second
    # window is a selection criterion.
    cold = [(pc, train, held) for pc, train, held in rows if pc not in routed]
    table = {}
    for pc, train, _ in sorted(cold, key=lambda r: (-r[1], r[0])):
        if train:
            table.setdefault(slot(pc), pc)
    keys = set(table.values())
    stats = dict(selected=len(keys), train=sum(t for _, t, _ in cold),
                 held=sum(h for _, _, h in cold),
                 selectedTrain=sum(t for pc, t, _ in cold if pc in keys),
                 selectedHeld=sum(h for pc, _, h in cold if pc in keys))
    return table, stats


def selection():
    require(sha(HISTOGRAM) == PROFILE and sha(zone_stack_spike.HISTOGRAM) == zone_stack_spike.DIGEST,
            'unexpected training reports')
    pins = json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    hot, added, _ = plan(SOURCE, json.loads(zone_stack_spike.HISTOGRAM.read_bytes()),
                         pins['pair-store-single'], 8)
    require(len(hot) == 9042 and len(added) == 559, 'changed seven-path routes')
    rows = json.loads(HISTOGRAM.read_bytes())['ordinary']['counts']
    return choose(rows, set(hot) | set(added))


def u(n):
    require(0 <= n < 1 << 32, 'invalid unsigned LEB')
    buf = bytearray()
    while n >= 128:
        buf.append(128 | (n & 127))
        n >>= 7
    buf.append(n)
    return bytes(buf)


def const(x):
    # A signed i32 LEB is required by i32.const, even for address arithmetic.
    n = x if x < 1 << 31 else x - (1 << 32)
    buf = bytearray([0x41])
    while not -64 <= n < 64:
        buf.append(128 | (n & 127))
        n >>= 7
    buf.append(n & 127)
    return bytes(buf)


def sized(blob):
    return u(len(blob)) + blob


def extend(payload, extra):
    n, pos = number(payload, 0, len(payload))
    return u(n+len(extra)) + payload[pos:] + b''.join(extra)


def resolve(data, wanted):
    names = {f'fn_{pc:08x}(X86*)'.encode(): pc for pc in wanted}
    names[b'dispatch(X86*, unsigned int)'] = 'dispatch'
    result = {}
    for tag, a, b in sections(data, 8, len(data)):
        if tag or data[a:a+5] != b'\x04name':
            continue
        for part, start, end in sections(data, a+5, b):
            if part != 1:
                continue
            count, p = number(data, start, end)
            for _ in range(count):
                index, p = number(data, p, end)
                size, p = number(data, p, end)
                key = names.get(data[p:p+size])
                if key is not None:
                    require(key not in result, 'ambiguous function')
                    result[key] = index
                p += size
            require(p == end, 'bad names')
    require(result.keys() == set(names.values()), 'missing cold functions')
    return result


def dispatch_body(body):
    # dispatch has a single PC argument, one i32 scratch local, and uses
    # a constant address for cpu. The original body resets local 1.
    require(body.startswith(b'\x01\x01\x7f\x41\x00\x21\x01') and
            body.count(const(CPU)) >= 381, 'unexpected cold dispatch body')
    enabled, hit, miss = 1, 2, 3
    def increment(index):
        return b'\x23'+u(index)+const(1)+b'\x6a\x24'+u(index)
    pc = b'\x20\x00'
    lookup = (pc + const(MULT) + b'\x6c' + const(18) + b'\x76\x22\x01'  # slot
              + const(2) + b'\x74\x28\x42\x01\x00')  # i32.load memory 1
    invoke = const(CPU) + b'\x20\x01\x11\x09\x00'  # call_indirect type 9, table 0
    prefix = (b'\x23'+u(enabled)+b'\x04\x40' + lookup + pc + b'\x46\x04\x40' +
              increment(hit) + invoke + const(1) + b'\x0f\x0b' + increment(miss) + b'\x0b')
    return body[:3] + prefix + body[3:]


def rewrite(data, table):
    require(sha256(data).hexdigest() == BASE, 'expected complete seven-path module')
    require(table and all(0x401000 <= pc <= 0x9dd94b and slot(pc) == i for i, pc in table.items()),
            'invalid cold table')
    ids = resolve(data, table.values())
    fn = ids.pop('dispatch')
    spans = {k:(a,b) for k,a,b in sections(data, 8, len(data)) if k}
    require(list(spans) == [1,3,5,6,7,10,11], 'unexpected seven-path sections')
    def payload(k):
        a,b = spans[k]
        return data[a:b]
    types = payload(3)
    n,p = number(types, 0, len(types))
    require(n == len(types)-p and types[p+fn] == 6 and all(types[p+i] == 9 for i in ids.values()),
            'unexpected function signatures')
    # An empty slot holds a nonmatching PC even for inputs 0 and 1.
    keys = [table.get(i, int(i == 0)) for i in range(SLOTS)]
    require(all((slot(pc) == i) == (i in table) for i,pc in enumerate(keys)), 'unsafe empty key')
    vacant = min(ids.values())
    elements = b''.join(u(ids.get(pc, vacant)) for pc in keys)
    global_names = [b'cold_enabled', b'cold_hits', b'cold_misses']
    exports = [sized(key)+b'\x03'+u(i) for i,key in enumerate(global_names, 1)]
    code = payload(10)
    count,p = number(code, 0, len(code))
    require(n == count and payload(6)[:1] == b'\x01', 'unexpected function or global count')
    for _ in range(fn):
        length,p = number(code, p, len(code))
        p += length
    length,q = number(code, p, len(code))
    new_code = code[:p]+sized(dispatch_body(code[q:q+length]))+code[q+length:]
    changes = {
        4: b'\x01\x70\x01'+u(SLOTS)*2,
        5: extend(payload(5), [b'\x01\x01\x01']),
        6: extend(payload(6), [b'\x7f\x01\x41\x00\x0b']*3),
        7: extend(payload(7), exports),
        9: b'\x01\x00\x41\x00\x0b'+u(SLOTS)+elements,
        10: new_code,
        11: extend(payload(11), [b'\x02\x01\x41\x00\x0b'+sized(struct.pack('<16384I', *keys))]),
    }
    out = bytearray(data[:8])
    cursor = 8
    for k,a,b in sections(data, 8, len(data)):
        if k in (5,10):
            out += bytes([k-1])+sized(changes[k-1])
        out += bytes([k])+sized(changes[k]) if k in changes else data[cursor:b]
        cursor = b
    return out


def build(base, output):
    require(not output.exists() and not output.is_symlink(), 'fresh output required')
    manifest = json.loads((base/'objects.json').read_bytes())
    require(manifest['wasm']['sha256'] == BASE and 'postLink' not in manifest, 'unexpected manifest')
    table, report = selection()
    raw = (base/'oblivion.wasm').read_bytes()
    binary = rewrite(raw, table)
    digest = sha256(binary).hexdigest()
    require(digest == CANDIDATE, 'unexpected cold map build')
    report.update(baseline=BASE, candidate=digest, growth=len(binary)-len(raw), profile=PROFILE)
    manifest['wasm']['sha256'] = digest
    manifest['postLink'] = dict(tool='cold_map', **report)
    output.parent.mkdir(exist_ok=True, parents=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        stage = Path(tmp)/'module'
        stage.mkdir()
        (stage/'oblivion.wasm').write_bytes(binary)
        (stage/'objects.json').write_text(json.dumps(manifest, sort_keys=True, indent=2)+'\n')
        stage.rename(output)
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--entries', action='store_true')
    args = parser.parse_args()
    if args.entries:
        table, report = selection()
        print(json.dumps(dict(baseline=BASE, **spike_entries.inventory(SOURCE, (), sorted(table.values())))))
    else:
        require(args.base and args.output, 'need --base and --output')
        print(json.dumps(build(args.base, args.output)))
