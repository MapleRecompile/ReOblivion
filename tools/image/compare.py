"""Compare the selected FAT32 files with a local game directory."""

import argparse
import hashlib
import json
from pathlib import Path
import random
import tempfile

if __package__:
    from .source import open_source
else:
    from source import open_source


CHUNK = 4 * 1024 * 1024
SEED = 42
FOUR_GIB = 1 << 32
INI = "oblivion_default.ini"


def _digest(source, name, output=None):
    size = source.files[name].size
    digest = hashlib.sha256()
    for offset in range(0, size, CHUNK):
        length = min(CHUNK, size - offset)
        data = source.read_at(name, offset, length)
        if len(data) != length:
            raise ValueError(f"{name}: short read [{offset}, {offset + length})")
        digest.update(data)
        if output is not None:
            output.write(data)
    return digest.digest()


def _ranges(file, cluster, rng):
    size = file.size
    yield "head", 0, 256
    yield "tail", max(0, size - 256), 512
    yield "eof", size, 1
    yield "eof", size + 1, 1
    for _ in range(4):
        yield "random", rng.randrange(size + 1), rng.randrange(1, cluster * 2)
    if size > cluster:
        boundary = rng.randrange(1, (size - 1) // cluster + 1) * cluster
        yield "cluster", boundary - 1, 2
    for logical, physical, length in file.extents:
        if logical:
            yield "extent", logical - 1, 2
        if physical < FOUR_GIB < physical + length:
            yield "cross4GiB", logical + FOUR_GIB - physical - 1, 2
        elif physical >= FOUR_GIB:
            yield "above4GiB", logical, 256


def compare(image, directory, *, copied=None):
    expected = {n.casefold(): n for n in image.files}
    actual = {n.casefold(): n for n in directory.files}
    required = {n for n in expected if n.startswith("data/")} | {INI}
    if not required <= expected.keys() or len(required) == 1:
        raise ValueError("image must include Data files and Oblivion_default.ini")
    if copied is not None:
        required = set(expected)
    missing = required - actual.keys()
    extra = actual.keys() - expected.keys()
    if missing or extra:
        raise ValueError(f"missing {sorted(missing)}, extra {sorted(extra)}")

    geometry = image.geometry
    cluster = geometry["sectors_per_cluster"] * geometry["bytes_per_sector"]
    rng = random.Random(SEED)
    counts = {}
    total = 0
    for key, other in sorted(actual.items()):
        name = expected[key]
        file = image.files[name]
        if directory.files[other].size != file.size:
            raise ValueError(f"{name}: size mismatch")
        for kind, offset, length in _ranges(file, cluster, rng):
            left = image.read_at(name, offset, length)
            right = directory.read_at(other, offset, length)
            if left != right or len(left) != max(0, min(length, file.size - offset)):
                raise ValueError(f"{name}: {kind} mismatch [{offset}, {offset + length})")
            counts[kind] = counts.get(kind, 0) + 1
        digest = copied[name] if copied is not None else _digest(image, name)
        if digest != _digest(directory, other):
            raise ValueError(f"{name}: SHA-256 mismatch")
        total += file.size
    return {"files": len(actual), "bytes": total, "seed": SEED, "checks": counts,
            "omitted": sorted(expected.keys() - actual.keys())}


def temporary_compare(image, build):
    build.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="compare-", dir=build) as tmp:
        digests = {}
        for name in image.files:
            path = Path(tmp) / name
            path.parent.mkdir(parents=True, exist_ok=True)
            with path.open("xb") as output:
                digests[name] = _digest(image, name, output)
        with open_source(Path(tmp), image=False) as directory:
            return compare(image, directory, copied=digests)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, required=True)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--game-dir", type=Path, help="requires Data and default INI, EXE/DLL optional")
    group.add_argument("--temporary-copy", action="store_true", help="copy to build/ for this run")
    args = parser.parse_args()
    try:
        with open_source(args.image, image=True) as image:
            if args.temporary_copy:
                result = temporary_compare(image, Path(__file__).resolve().parents[2] / "build")
            else:
                with open_source(args.game_dir, image=False) as directory:
                    result = compare(image, directory)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(json.dumps(result, sort_keys=True))


if __name__ == "__main__":
    main()
