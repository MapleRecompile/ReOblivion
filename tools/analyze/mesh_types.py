"""Count declared block types in bounded Meshes.bsa prefixes. No object decoding."""
import argparse
from collections import Counter
import json
from pathlib import Path
import struct
import zlib

from tools.analyze.nif import TYPES
from tools.analyze.pe import CONFIG
from tools.image.resources import _bsa, _File
from tools.image.source import open_source

LIMIT = 4096
DIRECTORY_VERSIONS = {
    b'NetImmerse': (b'10.0.1.2',),
    b'Gamebryo': (b'10.1.0.106', b'10.2.0.0', b'20.0.0.4', b'20.0.0.5'),
}


def type_names(data):
    header, separator, body = data.partition(b'\n')
    if not separator:
        raise ValueError('missing header')
    family, _, version = header.partition(b' File Format, Version ')
    legacy = family == b'NetImmerse'
    if legacy and version in (b'3.3.0.13', b'4.0.0.2'):
        return None  # Names are interleaved with the objects in these formats.
    if version not in DIRECTORY_VERSIONS.get(family, ()):
        raise ValueError('unknown mesh version')
    if body[:4] != bytes(map(int, version.split(b'.')))[::-1]:
        raise ValueError('version mismatch')
    pos = 4
    if version.startswith(b'20.'):
        if body[pos:pos+1] != b'\x01':
            raise ValueError('expected little endian')
        pos += 1
    if legacy:
        blocks, = struct.unpack_from('<I', body, pos)
        pos += 8
    else:
        user, blocks, _ = struct.unpack_from('<III', body, pos)
        if user not in (10, 11):
            raise ValueError('unexpected user version')
        pos += 12
    for _ in range(3):
        pos += 1 + body[pos]
    count, = struct.unpack_from('<H', body, pos)
    pos += 2
    if not 0 < count <= blocks:
        raise ValueError('invalid type count')
    names = set()
    for _ in range(count):
        length, = struct.unpack_from('<I', body, pos)
        pos += 4
        name = body[pos:pos+length].decode('ascii')
        if len(name) != length or not name.isidentifier():
            raise ValueError('invalid or truncated type')
        names.add(name)
        pos += length
    return names


def audit(source):
    archive = _File(source, 'Data/Oblivion - Meshes.bsa')
    entries = []
    _bsa(archive, visit=lambda *args: entries.append(args))
    rows = json.loads((CONFIG/'post-window.json').read_bytes())
    reviewed = set(next(row['types'] for row in rows if row['kind'] == 'stream-types'))
    if reviewed - TYPES.keys():
        raise ValueError('missing registration evidence')
    counts = {'nif': Counter(), 'kf': Counter()}
    types, missing = Counter(), Counter()
    legacy = Counter()
    legacy_tables = []
    for name, offset, length, packed in sorted(entries, key=lambda row: row[1]):
        if not name.endswith((b'.nif', b'.kf')):
            continue
        totals = counts[name.rsplit(b'.', 1)[1].decode()]
        data = archive.read(offset, min(length, LIMIT))
        try:
            if packed:
                size, = struct.unpack_from('<I', data)
                data = zlib.decompressobj().decompress(data[4:], LIMIT)
                if len(data) > size:
                    raise ValueError('invalid member size')
            names = type_names(data)
        except (ValueError, IndexError, struct.error, zlib.error) as error:
            raise ValueError(f'{name!r} at {offset}: {error}') from error
        if data.startswith(b'NetImmerse '):
            legacy[data.split(b'\n', 1)[0].split()[-1].decode('ascii')] += 1
            if names is None:
                totals['inlineNamesSkipped'] += 1
            else:
                # Keep legacy naming separate from the modern factory inventory.
                totals['legacyTables'] += 1
                legacy_tables.append(dict(path=name.decode('ascii'), declared=len(names),
                                          unmatched=sorted(names-reviewed)))
            continue
        types.update(names)
        gap = names - reviewed
        totals['incomplete' if gap else 'declaredTypesCovered'] += 1
        missing.update(gap)
    return dict(prefixLimit=LIMIT, files=counts, legacyVersions=legacy, legacyTables=legacy_tables,
                declared=len(types),
                registered=len(types.keys() & reviewed), missing=dict(sorted(
                    missing.items(), key=lambda pair: (-pair[1], pair[0]))))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=Path)
    with open_source(parser.parse_args().image, image=True) as source:
        print(json.dumps(audit(source), indent=2))
