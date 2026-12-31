"""Check the Imperial City fast path against a local TES4 1.0.228 master."""

import argparse
import json
from pathlib import Path
import struct
import subprocess
import zlib

from tools.analyze.interior_path import records
from tools.analyze.pe import ROOT, require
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
                yield ident


def check(source):
    path, = [p for p in source.files if p.lower() == 'data/oblivion.esm']
    file = _File(source, path)
    expected = sorted(cells(file, 0, file.size))
    require(len(expected) == 566, 'unexpected district coverage')
    script = """
        import {isCityCell} from './web/host/prison_draws.mjs';
        const result=[];
        for (let id=0;id<0x1000000;id++) if (isCityCell(id)) result.push(id);
        console.log(JSON.stringify(result));
    """
    actual = json.loads(subprocess.check_output(
        ['node', '--input-type=module', '-e', script], cwd=ROOT))
    require(expected == actual, 'city CELL list differs from the local master')
    print(f'{len(actual)} Imperial City cells matched')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--image', action='store_true')
    args = parser.parse_args()
    with open_source(args.source, image=args.image) as source:
        check(source)
