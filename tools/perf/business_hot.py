"""Offline sizing of child traversal and bounding sphere merges.

Block samples estimate marginal visits only. Separate CPU profiles cover
whole 512-byte zones including unrelated code. Neither measures savings.
"""
import json

from tools.analyze.pe import REPORT, require

SITES = {'child': 0x700b80, 'mergeCall': 0x700bdb, 'mergeEntry': 0x749d40,
         'copy': 0x749dae, 'sqrt': 0x749dd6, 'updateRadius': 0x749e43}
ZONES = sorted({pc & ~511 for pc in SITES.values()})


def columns(rows):
    require(all(len(row) == 3 and all(type(n) is int and n >= 0 for n in row)
                for row in rows), 'expected PC and two sample counts')
    result = {pc: (a, b) for pc, a, b in rows}
    require(len(result) == len(rows), 'duplicate PC')
    return result


def visits(ordinary):
    counts = columns(ordinary['counts'])
    period = ordinary['period']
    windows = ordinary['windows']
    require(len(windows) == 2 and period > 0, 'invalid block windows')
    result = []
    for i, window in enumerate(windows):
        frames = window['frames']
        require(frames > 0 and sum(pair[i] for pair in counts.values()) == window['samples'],
                'invalid block totals')
        per_frame = {name: counts.get(pc, (0, 0))[i] * period / frames
                     for name, pc in SITES.items()}
        calls = per_frame['mergeCall']
        result.append(dict(frames=frames, estimatedVisitsPerFrame=per_frame,
                           nsPerMergeCallForHalfMs=500000 / calls if calls else None))
    return result


def zone_share(profile):
    counts = columns(profile['zones'])
    require(len(profile['windows']) == 2, 'expected two CPU windows')
    result = []
    for i, window in enumerate(profile['windows']):
        hits = window['hits']
        active = window['samples'] - hits.get('idle', 0)
        require(active > 0 and sum(hits.values()) == window['samples']
                and all(n >= 0 for n in hits.values())
                and sum(pair[i] for pair in counts.values()) == hits['zone'],
                'invalid CPU totals')
        zones = {hex(pc): counts.get(pc, (0, 0))[i] for pc in ZONES}
        result.append(dict(active=active, zoneHits=zones,
                           combinedZonePct=round(100 * sum(zones.values()) / active, 3)))
    return result


if __name__ == '__main__':
    blocks = REPORT / 'ordinary-blocks-d8300c31d256-512.json'
    profiles = {}
    for path in sorted(REPORT.glob('*cpu*1920x1080-*-local.json')):
        profile = json.loads(path.read_bytes())
        if isinstance(profile.get('zones'), list):
            profiles[path.name] = zone_share(profile)
    print(json.dumps({blocks.name: visits(json.loads(blocks.read_bytes())['ordinary']),
                      'wholeZoneSamples': profiles}, indent=2))
