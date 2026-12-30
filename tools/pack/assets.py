"""Build local N0 asset packs from the checked-in S1 lock. No upload step."""
import argparse
from collections import Counter
from compression import zstd
import hashlib
import json
from pathlib import Path
import struct
import tempfile

from tools.core_loader import PROFILE, ROOT
from tools.image.inventory import role
from tools.image.source import open_source
from tools.pack import sound_delta

PAGE = 65536
PAGES = 256
OBJECT = 16 << 20
GROUPS = ('shared', 'menu', 'esm', 'meshes', 'textures', 'sounds', 'voices', 'video', 'misc')
RECORD = struct.Struct('<32s32sIIIIBB')
CATALOG_LIMIT = 65536
INDEX_LIMIT = 32768


def group(key):
    if key.endswith('.bsa'):
        for label in GROUPS[3:7]:
            if ' - ' + label in key:
                return label
        return 'misc'
    if key.endswith('.esm'):
        return 'esm'
    if key.endswith('.bik'):
        return 'video'
    if key.endswith('.mp3'):
        return 'sounds'
    return 'menu'


def encode(data, *, level=1):
    compressed = zstd.compress(data, level=level)
    return (1, compressed) if len(compressed) < len(data) else (0, data)


CODECS = ('raw', 'zstd', 'delta1', 'delta2')
RICE_CODECS = CODECS + ('rice',)


def encode_sound(data, *, compact=False, rice=False):
    """Keep the legacy frame unless a reversible predictor beats it."""
    best = encode(data)
    for stride in (1, 2):
        payload = zstd.compress(sound_delta.encode(data, stride), level=1)
        if len(payload) < len(best[1]):
            best = (stride + 1, payload)
    # The low and high planes have very different symbol distributions.
    # Flush one block at their boundary, but keep one ordinary Zstd frame
    # with a declared size, and retain the original bytes on a tie.
    if (compact or rice) and best[0] >= 2:
        planes = sound_delta.encode(data, best[0] - 1)
        boundary = 1 + (len(planes) - 1) // 2
        compressor = zstd.ZstdCompressor(level=15)
        compressor.set_pledged_input_size(len(planes))
        candidate = (compressor.compress(planes[:boundary], compressor.FLUSH_BLOCK) +
                     compressor.compress(planes[boundary:], compressor.FLUSH_FRAME))
        if len(candidate) < len(best[1]):
            best = (best[0], candidate)
    if rice:
        from tools.pack import sound_rice
        candidate = sound_rice.encode(data)
        if len(candidate) < len(best[1]):
            return 4, candidate
    return best


def put(root, folder, suffix, data):
    digest = hashlib.sha256(data).hexdigest()
    path = root / folder / (digest + suffix)
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists():
        with path.open('xb') as stream:
            stream.write(data)
    return digest


def selected(source, lock):
    names = {name.casefold(): name for name in source.files}
    for key, item in sorted(lock['files'].items()):
        if item['role'] != 'playerAssets':
            continue
        if key != item['path'].casefold() or role(key) != 'playerAssets':
            raise ValueError(f'Invalid player asset {key}')
        if key not in names or source.files[names[key]].size != item['bytes']:
            raise ValueError(f'Missing asset or length mismatch: {key}')
        yield names[key], item


def scan(source, lock):
    # No output until every selected file has passed the input lock.
    files, unique = [], {}
    for name, item in selected(source, lock):
        category = group(name.casefold())
        digest = hashlib.sha256()
        pages = []
        for pos in range(0, item['bytes'], PAGE):
            data = source.read_at(name, pos, PAGE)
            digest.update(data)
            key = hashlib.sha256(data).digest()
            pages.append(key)
            if key not in unique:
                unique[key] = (category, name, pos)
            elif unique[key][0] != category:
                unique[key] = ('shared', name, pos)
        if digest.hexdigest() != item['sha256']:
            raise ValueError(f'Input digest mismatch: {name}')
        files.append((item, pages))
    if not files:
        raise ValueError('No player assets')
    return files, unique


def _encode_page(item):
    key,data,transform,compact,rice = item
    codec,stored = encode_sound(data,compact=compact,rice=rice) if transform else encode(data)
    return key,len(data),codec,stored


def _pages(source, unique, label, delta, compact, rice):
    for key, (owner, name, pos) in unique.items():
        if owner != label:
            continue
        data = source.read_at(name, pos, PAGE)
        if hashlib.sha256(data).digest() != key:
            raise ValueError(f'Changed input {name} at {pos}')
        transform = ((delta or compact or rice) and label == 'sounds' and
                     name.casefold() == 'data/oblivion - sounds.bsa')
        yield key,data,transform,compact,rice


def _encoded(pages, jobs):
    # Keep archive access, hashing and object layout on the parent. Only
    # bounded, ordered pages cross the process boundary, never file handles.
    if jobs == 1:
        yield from map(_encode_page,pages)
    else:
        from concurrent.futures import ProcessPoolExecutor
        with ProcessPoolExecutor(max_workers=jobs) as pool:
            yield from pool.map(_encode_page,pages,buffersize=2*jobs)


def write_objects(source, unique, root, *, delta=False, compact=False, rice=False, jobs=1):
    records = {}
    codecs = Counter()
    for number, label in enumerate(GROUPS):
        blob, pending = bytearray(), []

        def flush():
            if not pending:
                return
            digest = bytes.fromhex(put(root, 'assets/' + label, '.pack', blob))
            for key, offset, stored, raw, codec in pending:
                records[key] = RECORD.pack(key, digest, len(blob), offset, stored, raw, number, codec)
            pending.clear()
            blob.clear()

        pages = _pages(source,unique,label,delta,compact,rice)
        for key, raw, codec, stored in _encoded(pages, jobs if label == 'sounds' else 1):
            codecs[RICE_CODECS[codec]] += 1
            if len(blob) + len(stored) > OBJECT:
                flush()
            pending.append((key, len(blob), len(stored), raw, codec))
            blob.extend(stored)
        flush()
    return records, codecs


def build(source, lock, root, *, delta=False, compact=False, rice=False, jobs=1):
    if type(jobs) is not int or not 1 <= jobs <= 16:
        raise ValueError("expected 1 to 16 sound workers")
    files, unique = scan(source, lock)
    root.mkdir(parents=True, exist_ok=False)
    records, codecs = write_objects(source, unique, root, delta=delta, compact=compact, rice=rice, jobs=jobs)
    schema = 3 if rice else 2 if delta or compact else 1
    catalog = dict(schema=schema, groups=GROUPS, pageBytes=PAGE, indexPages=PAGES, files=[])
    for item, pages in files:
        indexes = []
        for i in range(0, len(pages), PAGES):
            data = b''.join(records[key] for key in pages[i:i + PAGES])
            if len(data) > INDEX_LIMIT:
                raise ValueError('Index exceeds byte budget')
            indexes.append(put(root, 'index', '.bin', data))
        catalog['files'].append(dict(item, indexes=indexes))
    raw = json.dumps(catalog, sort_keys=True, separators=(',', ':')).encode()
    if len(raw) > CATALOG_LIMIT:
        raise ValueError('Catalog exceeds byte budget')
    digest = put(root, 'catalog', '.json', raw)
    summary = dict(catalog=digest, catalogBytes=len(raw), files=len(files), codecs=codecs,
                   pages=sum(len(p) for _, p in files), uniquePages=len(unique),
                   sourceBytes=sum(item['bytes'] for item, _ in files),
                   zstd=zstd.zstd_version, pageBytes=PAGE, indexPages=PAGES)
    if schema > 1:
        summary['schema'] = schema
    for label, pattern in [('index', 'index/*.bin'), ('assets', 'assets/*/*.pack')]:
        sizes = [p.stat().st_size for p in root.glob(pattern)]
        summary[label] = dict(count=len(sizes), bytes=sum(sizes), maxBytes=max(sizes, default=0))
    return summary


def checked(path, digest, size):
    if path.stat().st_size != size:
        raise ValueError(f'Length mismatch: {path.name}')
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f'Digest mismatch: {path.name}')
    return data


def decode(data, codec, raw):
    if codec == 0:
        return data
    if codec == 4:
        from tools.pack import sound_rice
        return sound_rice.decode(data, raw)
    if codec not in (1, 2, 3):
        raise ValueError('Unknown codec')
    decoder = zstd.ZstdDecompressor()
    try:
        result = decoder.decompress(data, max_length=raw + 1)
    except zstd.ZstdError as error:
        raise ValueError('Corrupt Zstd page') from error
    if not decoder.eof or decoder.unused_data or len(result) != raw:
        raise ValueError('Invalid Zstd frame or length')
    return sound_delta.decode(result, codec - 1) if codec > 1 else result


class Reader:
    """Local reference decoder. One index cached, no full-object fetch on a page miss."""

    def __init__(self, root, digest):
        self.root = root
        path = root / 'catalog' / (digest + '.json')
        size = path.stat().st_size
        if size > CATALOG_LIMIT:
            raise ValueError('Catalog exceeds byte budget')
        catalog = json.loads(checked(path, digest, size))
        files = catalog.pop('files')
        self.schema = catalog.pop('schema', None)
        if (type(self.schema) is not int or self.schema not in (1, 2, 3) or
                catalog != dict(groups=list(GROUPS), pageBytes=PAGE, indexPages=PAGES)):
            raise ValueError('Unsupported catalog')
        self.files = {}
        for item in files:
            key = item['path'].casefold()
            count = (item['bytes'] + PAGE * PAGES - 1) // (PAGE * PAGES)
            if key in self.files or item['bytes'] < 0 or len(item['indexes']) != count:
                raise ValueError(f'Duplicate or malformed file: {key}')
            self.files[key] = item
        self.cached = None
        self.visited = {path}

    def page(self, item, number):
        shard, row = divmod(number, PAGES)
        digest = item['indexes'][shard]
        pages = (item['bytes'] + PAGE - 1) // PAGE
        size = min(PAGES, pages - shard * PAGES) * RECORD.size
        if self.cached != (digest, size):
            path = self.root / 'index' / (digest + '.bin')
            self.index = checked(path, digest, size)
            self.visited.add(path)
            self.cached = digest, size
        key, obj, total, offset, stored, raw, group_id, codec = RECORD.unpack_from(
            self.index, row * RECORD.size)
        max_codec = {1: 1, 2: 3, 3: 4}[self.schema] if group_id == GROUPS.index('sounds') else 1
        if (group_id >= len(GROUPS) or codec > max_codec or not 0 < stored <= raw
                or (stored >= raw if codec else stored != raw)
                or raw != min(PAGE, item['bytes'] - number * PAGE)
                or offset + stored > total or total > OBJECT):
            raise ValueError('Invalid page descriptor')
        path = self.root / 'assets' / GROUPS[group_id] / (obj.hex() + '.pack')
        with path.open('rb') as stream:
            stream.seek(offset)
            block = stream.read(stored)
        if len(block) != stored or path.stat().st_size != total:
            raise ValueError('Truncated object')
        self.visited.add(path)
        data = decode(block, codec, raw)
        if len(data) != raw or hashlib.sha256(data).digest() != key:
            raise ValueError('Page digest mismatch')
        return data

    def read_at(self, name, start, length):
        item = self.files[name.casefold()]
        end = start + length
        if start < 0 or length < 0 or end > item['bytes']:
            raise ValueError(f'{name}: out of bounds [{start}, {end})')
        result = bytearray()
        while start < end:
            number, skip = divmod(start, PAGE)
            data = self.page(item, number)
            result.extend(data[skip:skip + end - start])
            start += len(data) - skip
        return bytes(result)


def verify(source, lock, root, digest):
    reader = Reader(root, digest)
    expected = dict(selected(source, lock))
    if reader.files.keys() != {n.casefold() for n in expected}:
        raise ValueError('Wrong asset list')
    for name, item in expected.items():
        actual = reader.files[name.casefold()]
        if actual != dict(item, indexes=actual['indexes']):
            raise ValueError(f'Metadata mismatch: {name}')
        hasher = hashlib.sha256()
        for start in range(0, item['bytes'], 1 << 20):
            count = min(1 << 20, item['bytes'] - start)
            data = reader.read_at(name, start, count)
            if len(data) != count or data != source.read_at(name, start, count):
                raise ValueError(f'Byte mismatch: {name} at {start}')
            hasher.update(data)
        if hasher.hexdigest() != item['sha256']:
            raise ValueError(f'File digest mismatch: {name}')
    if reader.visited != {p for p in root.rglob('*') if p.is_file()}:
        raise ValueError('Unexpected files in pack')
    for path in root.glob('assets/*/*.pack'):
        checked(path, path.stem, path.stat().st_size)


def run(source, lock, root, *, delta=False, compact=False, rice=False, jobs=1):
    report = build(source, lock, root, delta=delta, compact=compact, rice=rice, jobs=jobs)
    verify(source, lock, root, report['catalog'])
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group(required=True)
    inputs.add_argument('--image', type=Path)
    inputs.add_argument('--game-dir', type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--output', type=Path)
    mode.add_argument('--check', action='store_true')
    sounds = parser.add_mutually_exclusive_group()
    sounds.add_argument('--sound-rice', action='store_true',
                        help='emit schema 3 and use Rice for Sounds.bsa pages smaller than compact encoding')
    sounds.add_argument('--sound-compact', action='store_true',
                        help='try separate Zstd blocks for schema 2 sound delta planes')
    sounds.add_argument('--sound-delta', action='store_true',
                        help='emit a schema 2 catalog with independent lossless sound page predictors')
    parser.add_argument('--sound-jobs',type=int,default=1,help='parallel sound encoders (1 to 16)')
    args = parser.parse_args()
    options = dict(delta=args.sound_delta, compact=args.sound_compact, rice=args.sound_rice, jobs=args.sound_jobs)
    lock = json.loads((ROOT / 'profiles' / PROFILE / 'inputs.lock.json').read_bytes())
    if lock['profile'] != PROFILE or lock['schema'] != 1:
        parser.error('Profile mismatch')
    with open_source(args.image or args.game_dir, image=bool(args.image)) as source:
        if args.check:
            base = ROOT / 'build'
            base.mkdir(exist_ok=True)
            with tempfile.TemporaryDirectory(dir=base) as tmp:
                report = run(source, lock, Path(tmp) / 'first', **options)
                if run(source, lock, Path(tmp) / 'second', **options) != report:
                    raise ValueError('Non-reproducible packs')
                report['verifiedBuilds'] = 2
        else:
            report = run(source, lock, args.output, **options)
            report['verifiedBuilds'] = 1
    print(json.dumps(report, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
