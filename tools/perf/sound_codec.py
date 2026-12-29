"""Measure independent Sounds.bsa payloads without writing a pack.

All touched pages are exact. Receipt bounds assume a resident page is not
evicted during the turn, and each synchronous read accounts for the new pages
arriving during it. Unknown initially resident pages are never guessed. Indexes,
cache format, HTTP overhead and time spent decoding are outside these totals.
"""
import argparse
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import re
import struct

from tools.analyze.pe import REPORT, require
from tools.image.resources import _File, _bsa
from tools.image.source import open_source
from tools.pack import assets
from tools.perf import sound_reads
from tools.perf.sound_demand import SOUNDS

PAGE = assets.PAGE
DEFAULT = REPORT / 'outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json'


def demands(data):
    sound_reads.summarize(data)
    seen = set()
    requests = []
    offsets = set()
    for window in data['reload']['soak'][1:]:
        demand = window['demand']
        received = Counter()
        for first, last, offset, length, _, count in demand['soundReads']:
            require(first == last and length > 0, 'expected same-frame sound reads')
            pages = set(range(offset // PAGE, (offset + length - 1) // PAGE + 1))
            new = pages - seen
            require(count <= len(new), 'overlap or eviction invalidates first-touch model')
            requests.append((last, sorted(new), count))
            seen.update(new)
            offsets.add(offset)
            received[last] += count * PAGE
        expected = {r[0]: r[4] for r in demand['rows'] if r[4]}
        require(dict(+received) == expected, 'unexpected sound receipts')
    require(requests, 'no sound reads')
    return requests, seen, offsets


def bounds(requests, sizes):
    """Per-read best and worst choices, also with 4 KiB rolling-window charges."""
    frames = defaultdict(lambda: [0, 0, 0, 0])
    for frame, candidates, count in requests:
        values = sorted(sizes[p] for p in candidates)
        for i, subset in enumerate((values[:count], values[len(values)-count:])):
            frames[frame][i] += sum(subset)
            frames[frame][2+i] += sum((v+4095)//4096*4096 for v in subset)
    low, high, low_charge, high_charge = zip(*frames.values())
    return dict(payloadBytes=[sum(low), sum(high)], peakFrameBytes=[max(low), max(high)],
                framesAbove256KiB=[sum(v > 262144 for v in column) for column in (low_charge, high_charge)])


def measure(image, data):
    requests, pages, offsets = demands(data)
    sizes = {name: {} for name in ('raw', 'legacy', 'candidate')}
    codecs = Counter(dict.fromkeys(assets.CODECS, 0))
    formats = Counter()
    silent = zero_runs = 0
    with open_source(image, image=True) as source:
        archive = _File(source, SOUNDS)
        members = []
        _bsa(archive, visit=lambda name, start, length, packed:
             members.append((start, start+length, packed, name.lower().endswith(b'.wav'))))
        for start, end, packed, wav in members:
            if not any(start <= pos < end for pos in offsets):
                continue
            require(not packed and wav and end-start >= 36, 'unexpected sound member')
            header = archive.read(start, 36)
            tag, channels, rate, _, _, bits = struct.unpack_from('<HHIIHH', header, 20)
            require(header[:4] == b'RIFF' and header[8:16] == b'WAVEfmt ' and tag == 1,
                    'unexpected sound header')
            formats[f'{channels}ch-{rate}Hz-{bits}bit-offset{start%2}'] += 1
        for p in sorted(pages):
            raw = archive.read(p * PAGE, PAGE)
            silent += not raw.strip(b'\0')
            zero_runs += sum(len(m[0]) for m in re.finditer(rb'\x00{16,}', raw))
            mode, previous = assets.encode(raw)
            codec, stored = assets.encode_sound(raw)
            for kind, payload in ((mode, previous), (codec, stored)):
                require(assets.decode(payload, kind, PAGE) == raw, 'page round-trip mismatch')
            codecs[assets.CODECS[codec]] += 1
            sizes['raw'][p] = PAGE
            sizes['legacy'][p] = len(previous)
            sizes['candidate'][p] = len(stored)
    return dict(reads=len(requests), touched=len(pages), received=sum(n for _, _, n in requests),
                codecs=dict(codecs), memberFormats=dict(formats), zeroPages=silent,
                zeroRunBytesAtLeast16=zero_runs, zstd=assets.zstd.zstd_version,
                totals={name: dict(touchedBytes=sum(lengths.values()), **bounds(requests, lengths))
                        for name, lengths in sizes.items()})


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('report', type=Path, nargs='?', default=DEFAULT)
    args = parser.parse_args()
    print(json.dumps(measure(Path(os.environ['REOBLIVION_IMAGE']), json.loads(args.report.read_bytes())), indent=2))
