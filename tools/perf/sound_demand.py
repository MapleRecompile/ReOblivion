"""Check whether the last exterior walk predicts the next walk's sound misses."""
import argparse
from bisect import bisect_right
from collections import Counter, OrderedDict
import json
import os
from pathlib import Path

from tools.image.resources import _File, _bsa
from tools.image.source import open_source


SOUNDS = 'Data/Oblivion - Sounds.bsa'
PAGE = 65536


def index(image):
    members = []
    with open_source(Path(image), image=True) as source:
        file = _File(source, SOUNDS)
        _bsa(file, visit=lambda name, start, size, packed:
             members.append((start, start + size, name.decode('cp1252'))))
    return file.size, sorted(members)


def events(rows, archive):
    size, members = archive
    starts = [m[0] for m in members]
    last = -1
    sizes = {}
    for frame, path, total, offset, length, _, _ in rows:
        if not (all(type(i) is int for i in (frame, total, offset, length))
                and -1 <= last <= frame <= 44 and 0 <= offset <= total
                and 0 < length <= min(2 * PAGE, total - offset)
                and isinstance(path, str) and path and sizes.setdefault(path, total) == total):
            raise ValueError('invalid logical read')
        last = frame
        if frame == 44:
            continue
        clip = None
        if path == SOUNDS:
            if size != total:
                raise ValueError('sound archive size mismatch')
            # A guest read may end in padding. Attribute by its starting byte.
            i = bisect_right(starts, offset) - 1
            clip = members[i][2] if i >= 0 and members[i][1] > offset else 'unclassified'
        for p in range(offset // PAGE, (offset + length - 1) // PAGE + 1):
            yield frame, (path, p), min(PAGE, total - p * PAGE), clip


def replay(stream, archive_size, hints=(), capacity=2048):
    """Optimistic bound: finish all hints before interval 0, using the same LRU."""
    cache = OrderedDict()
    pending = {}
    misses = {}
    demand = Counter()
    issued = useful = 0
    walking = saw_sound = False

    def touch(key):
        if key in cache:
            cache.move_to_end(key)
            return True
        if len(cache) == capacity:
            pending.pop(cache.popitem(last=False)[0], None)
        cache[key] = None
        return False

    for frame, key, length, clip in stream:
        if frame >= 0 and not walking:
            walking = True
            for page in hints:
                if not 0 <= page * PAGE < archive_size:
                    raise ValueError('hint outside sound archive')
                k = (SOUNDS, page)
                if k not in cache:
                    touch(k)
                    pending[k] = min(PAGE, archive_size - page * PAGE)
                    issued += pending[k]
        hit = touch(key)
        if frame < 0:
            continue
        saw_sound |= clip is not None
        if hit:
            useful += pending.pop(key, 0)
        else:
            demand['all'] += length
            if clip is not None:
                demand['sound'] += length
                misses.setdefault((frame, clip), []).append(key[1])
    if not saw_sound:
        raise ValueError('missing exterior sound demand')
    frames = Counter()
    for (f, _), pages in misses.items():
        frames[f] += len(pages)
    return dict(demandBytes=demand['all'], soundDemandBytes=demand['sound'],
                hintBytes=issued, usedHintBytes=useful, wastedHintBytes=issued - useful,
                totalBytes=demand['all'] + issued, maxSoundMisses=max(frames.values(), default=0),
                bursts=[dict(frame=f, clip=c, pages=pages) for (f, c), pages in misses.items()])


def compare(runs, archive):
    if len(runs) < 2:
        raise ValueError('need a training walk and at least one other walk')
    base = [replay(events(rows, archive), archive[0]) for rows in runs]
    # Freeze selection on run zero alone. Keep whole bursts and skip small clips.
    hints = []
    for group in sorted(base[0]['bursts'], key=lambda g: -len(g['pages'])):
        add = sorted(set(group['pages']) - set(hints))
        if 4 <= len(add) <= 16 - len(hints):
            hints.extend(add)
    trials = []
    for rows, before in zip(runs[1:], base[1:]):
        after = replay(events(rows, archive), archive[0], hints)
        after.pop('bursts')
        after['extraBytes'] = after['totalBytes'] - before['totalBytes']
        trials.append(after)
    return dict(pageBytes=PAGE, capacity=2048, intervals=44, archiveBytes=archive[0],
                baseline=base, trainedPages=hints, heldOut=trials)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('traces', nargs='+', type=Path)
    args = parser.parse_args()
    report = compare([json.loads(p.read_bytes()) for p in args.traces],
                     index(os.environ['REOBLIVION_IMAGE']))
    print(json.dumps(report, indent=2))
