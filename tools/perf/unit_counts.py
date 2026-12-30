"""Count calls to linked cold units and record the most recent dispatch PCs."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from tools.analyze.pe import require
from tools.perf import list_miss
from tools.perf.cold_map import BASE, CPU, const, extend, sized, u
from tools.perf.driver_sizes import number, sections
from tools.perf.store_pair import inspect, locals_end

LIST_DIGEST = '23d68dc6a27d22e02dc732f538df4f4a2132590c8909e70269f517c8132467df'
COUNT = 381
RING = 1 << 22
PAGES = 257
DIGEST = 'bb40c83f8016c2cd47c82a21d400d2ed42a1eb3275ca0a4a164797eeb2f1a819'


def names(data, start, end):
    result = {}
    dispatch = None
    n, p = number(data, start, end)
    for _ in range(n):
        index, p = number(data, p, end)
        size, p = number(data, p, end)
        if data[p:p+5] == b'unit_':
            name = data[p:p+size]
            pc = int(name[5:13], 16)
            require(name == f'unit_{pc:08x}(X86*, unsigned int)'.encode(), 'bad unit name')
            result[index] = pc
        elif data[p:p+size] == b'dispatch(X86*, unsigned int)':
            dispatch = index
        p += size
    require(p == end and dispatch is not None and list(result.values()) == sorted(result.values())
            and len(set(result.values())) == len(result) == COUNT,
            'unexpected unit inventory')
    return sorted(result.items()), dispatch


def counter(slot):
    require(0 <= slot <= COUNT, 'invalid counter slot')
    address = const(slot*4)
    load = address+b'\x28\x42\x01\x00'  # i32.load, align=2, memory 1
    increment = address+load+const(1)+b'\x6a\x36\x42\x01\x00'
    if slot == COUNT:
        # dispatch's argument 0 is the PC. Keep only the last RING PCs.
        offset = load+const(RING-1)+b'\x71'+const(2)+b'\x74'
        return offset+b'\x20\x00\x36\x42\x01'+u(4096)+increment
    return increment


def rewrite(data, named=None):
    if named is None:
        require(sha256(data).hexdigest() == BASE, 'expected named seven-path engine')
        named = data
    else:
        require(sha256(data).hexdigest() == list_miss.LEAN and
                sha256(named).hexdigest() == list_miss.FULL, 'unexpected list-miss engine pair')
    spans = list(sections(data, 8, len(data)))
    payloads = {k:data[a:b] for k,a,b in spans if k}
    require(list(payloads) == [1,3,5,6,7,10,11], 'unexpected baseline sections')
    inventory, = [names(named, lo, hi) for k,a,b in sections(named, 8, len(named))
                  if not k and named[a:a+5] == b'\x04name'
                  for part,lo,hi in sections(named, a+5, b) if part == 1]
    units, dispatch = inventory
    ids = {index:slot for slot,(index,_) in enumerate(units)}
    types, code = payloads[3], payloads[10]
    count, p = number(types, 0, len(types))
    require(count == len(types)-p and types[p+dispatch] == 6 and all(types[p+i] == 8 for i in ids),
            'changed selector types')
    ids[dispatch] = COUNT
    n, p = number(code, 0, len(code))
    out = bytearray()
    cursor = 0
    for i in range(n):
        size, q = number(code, p, len(code))
        if i in ids:
            body = code[q:q+size]
            if i == dispatch:
                require(body.startswith(b'\x01\x01\x7f\x41\x00\x21\x01') and
                        body.count(const(CPU)) >= COUNT, 'unexpected dispatch body')
                require({v for v,_ in inspect(body)[1].values()} == set(ids)-{dispatch},
                        'dispatch no longer calls the expected units')
            pos = locals_end(body)
            out += code[cursor:p]+sized(body[:pos]+counter(ids[i])+body[pos:])
            cursor = q+size
        p = q+size
    require(p == len(code) and n == count, 'unexpected code section')
    out += code[cursor:]
    changes = {5:extend(payloads[5], [b'\x01'+u(PAGES)*2]),
               7:extend(payloads[7], [sized(b'unit_counts')+b'\x02\x01']), 10:bytes(out)}
    binary = bytearray(data[:8])
    cursor = 8
    for k,a,b in spans:
        binary += bytes([k])+sized(changes[k]) if k in changes else data[cursor:b]
        cursor = b
    return binary, [pc for _,pc in units]


def build(base, output, named=None):
    require(not output.exists() and not output.is_symlink(), 'provide a fresh directory')
    manifest = json.loads((base/'objects.json').read_bytes())
    reference = list_miss.LEAN if named else BASE
    require(manifest['wasm']['sha256'] == reference and
            (manifest.get('postLink', {}).get('mode') == 'list-miss-lean' if named else
             'postLink' not in manifest), 'unexpected manifest')
    binary, units = rewrite((base/'oblivion.wasm').read_bytes(),
                            (named/'oblivion.wasm').read_bytes() if named else None)
    digest = sha256(binary).hexdigest()
    require(digest == (LIST_DIGEST if named else DIGEST), 'unexpected probe build '+digest)
    manifest['wasm']['sha256'] = digest
    manifest['postLink'] = dict(tool='unit_counts', baseline=reference, units=units)
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        stage = Path(tmp)/'out'
        stage.mkdir()
        (stage/'oblivion.wasm').write_bytes(binary)
        (stage/'objects.json').write_text(json.dumps(manifest, sort_keys=True, indent=2)+'\n')
        stage.rename(output)
    return digest


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--base', type=Path, required=True)
    cli.add_argument('--output', type=Path, required=True)
    cli.add_argument('--named-list', type=Path, help='full symbol build for the lean list-miss engine')
    args = cli.parse_args()
    print(build(args.base, args.output, args.named_list))
