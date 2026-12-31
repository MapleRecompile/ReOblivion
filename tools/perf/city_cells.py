"""Check the original Imperial City benchmark cells against a local TES4 1.0.228 master."""

import argparse
from pathlib import Path
import struct
import zlib

from tools.analyze.interior_path import records
from tools.analyze.pe import require
from tools.image.resources import _File
from tools.image.source import open_source


def fields(file, start, end, flags):
    data = file.read(start, end-start)
    if flags & 0x40000:
        size, = struct.unpack_from('<I', data)
        require(size <= 1048576, 'oversized CELL')
        data = zlib.decompressobj().decompress(data[4:], size+1)
        require(len(data) == size, 'bad CELL length')
    offset = 0
    while offset < len(data):
        key, size = struct.unpack_from('<4sH', data, offset)
        offset += 6
        require(offset+size <= len(data), 'truncated CELL field')
        yield key, data[offset:offset+size]
        offset += size


def cells(file, start, end, world=None):
    for tag, flags, ident, a, b in records(file, start, end):
        if tag == b'GRUP':
            if ident == 0 and flags == int.from_bytes(b'WRLD', 'little'):
                yield from cells(file, a, b)
            elif ident == 1 and (flags == 0x3c or 0x2c107 <= flags <= 0x2c10f):
                yield from cells(file, a, b, flags)
            elif ident in (4, 5) and world is not None:
                yield from cells(file, a, b, world)
        elif tag == b'CELL' and world is not None:
            data = dict(fields(file, a, b, flags))
            if b'XCLC' not in data:
                continue
            if world != 0x3c or data.get(b'EDID', b'').lower().startswith(b'icwaterfront'):
                require(b'DATA' in data and data[b'DATA'] and not data[b'DATA'][0] & 1,
                        f'expected exterior CELL {ident:#x}')
                yield ident


def check(source):
    path, = [p for p in source.files if p.lower() == 'data/oblivion.esm']
    file = _File(source, path)
    expected = sorted(cells(file, 0, file.size))
    require(len(expected) == 566, 'unexpected district coverage')
    require(len(set(expected)) == len(expected), 'duplicate district cell')
    print(f'{len(expected)} Imperial City exterior cells verified')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--image', action='store_true')
    args = parser.parse_args()
    with open_source(args.source, image=args.image) as source:
        check(source)
