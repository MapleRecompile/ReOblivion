"""Compare independent page sizes at evenly spaced windows of locked BSA and ESM files."""
import argparse
import hashlib
import json
from pathlib import Path

from tools.core_loader import PROFILE, ROOT
from tools.image.source import open_source
from tools.pack.assets import RECORD, encode, selected


def sample(source, lock):
    result = {}
    window = 128 << 10
    for name, item in selected(source, lock):
        ext = Path(name).suffix.casefold()
        if ext not in ('.bsa', '.esm'):
            continue
        sizes = (16, 32, 64) if ext == '.bsa' else (64, 128)
        digest = hashlib.sha256()
        for pos in range(0, item['bytes'], 4 << 20):
            digest.update(source.read_at(name, pos, 4 << 20))
        if digest.hexdigest() != item['sha256']:
            raise ValueError(f'Input mismatch: {name}')
        last = max(0, (item['bytes'] - 1) // window)
        for offset in sorted({window * (last * i // 63) for i in range(64)}):
            data = source.read_at(name, offset, window)
            for kib in sizes:
                row = result.setdefault(ext[1:] + str(kib),
                                        dict(rawBytes=0, storedBytes=0, indexBytes=0))
                row['rawBytes'] += len(data)
                size = kib << 10
                for i in range(0, len(data), size):
                    row['storedBytes'] += len(encode(data[i:i + size])[1])
                    row['indexBytes'] += RECORD.size
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path, required=True)
    args = parser.parse_args()
    lock = json.loads((ROOT / 'profiles' / PROFILE / 'inputs.lock.json').read_bytes())
    with open_source(args.image, image=True) as source:
        print(json.dumps(sample(source, lock), indent=2, sort_keys=True))
