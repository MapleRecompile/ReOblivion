"""Compare the same delivered sound pages under two version-2 encoders.

A delivery can come from memory, OPFS or the network. Compute encoded
demand only. Do not attribute a whole delivery to a specific transport.
"""
import argparse
from collections import Counter
import json
from pathlib import Path

from tools.analyze.pe import REPORT, require
from tools.pack import assets
from tools.perf import sound_reads
from tools.perf.sound_demand import SOUNDS


def compare(data, root):
    sound_reads.summarize(data)
    release = json.loads((REPORT/'packs-sound-compact.json').read_bytes())
    baseline = json.loads((REPORT/'packs-sound.json').read_bytes())
    require(assets.zstd.zstd_version == baseline['zstd'] == release['zstd'],
            'different compression library')
    game = data['reload']
    require(game['assets']['release'] == {k: release[k] for k in ('catalog', 'catalogBytes')},
            'expected compact pack')
    reader = assets.Reader(root, release['catalog'])
    archive = reader.files[SOUNDS.casefold()]
    sizes = {}
    frames = {}
    for sample in game['soak'][1:]:
        demand = sample['demand']
        require('soundReceipts' in demand, 'missing exact page numbers')
        for frame, number, size in demand['soundReceipts']:
            if number not in sizes:
                require(number*assets.PAGE < archive['bytes'], 'page outside sound archive')
                raw = reader.page(archive, number)
                record = assets.RECORD.unpack_from(reader.index, (number % assets.PAGES)*assets.RECORD.size)
                stored, codec = record[4], record[-1]
                mode, wire = assets.encode_sound(raw)
                require(mode == codec and stored <= len(wire), 'unexpected sound page coding')
                sizes[number] = len(raw), len(wire), stored
            require(size == sizes[number][0], 'wrong page length')
            frames.setdefault(frame, []).append(number)
    return summarize(frames, sizes)


def summarize(frames, sizes):
    """Charge each page separately, as in the three-wide player."""
    require(frames, 'missing sound deliveries')
    occurrences = Counter(p for row in frames.values() for p in row)
    result = dict(frames=len(frames), unique=len(occurrences), deliveries=sum(occurrences.values()),
                  smaller=sum(sizes[p][2] < sizes[p][1] for p in occurrences))
    for i, label in enumerate(('raw', 'delta', 'compact')):
        totals = {f:sum(sizes[p][i] for p in pages) for f, pages in frames.items()}
        charges = [sum((sizes[p][i]+4095)//4096*4096 for p in pages) for pages in frames.values()]
        result[label] = dict(bytes=sum(totals.values()), peak=max(totals.values()),
                             frame=max(totals, key=totals.get), over256KiB=sum(c > 262144 for c in charges))
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report', type=Path)
    cli.add_argument('--packs', required=True, type=Path)
    args = cli.parse_args()
    print(json.dumps(compare(json.loads(args.report.read_bytes()), args.packs), indent=2))
