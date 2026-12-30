"""Compare validated streamed turns without losing stalls at a checkpoint."""
import argparse
import json
from pathlib import Path

from tools.accept_exterior import check_wakes
from tools.analyze.pe import require
from tools.perf import camera_match, outdoor_io, path_resume, path_trial

LIMITS = {'16.67':16670, '25':25000, '33.3':33300, '50':50000, '100':100000}


def runs(durations, limit):
    """Strictly over a whole-microsecond threshold. Durations are rounded up."""
    total = groups = current = longest = first = 0
    for frame, duration in enumerate(durations, 1):
        require(type(duration) is int and duration > 0, 'invalid frame interval')
        if duration <= limit:
            current = 0
            continue
        total += 1
        current += 1
        groups += current == 1
        if current > longest:
            longest = current
            first = frame-current+1
    return dict(intervals=total, runs=groups, longest=longest, first=first or None)


def frames(samples):
    result = []
    for prev, cur in zip(samples, samples[1:]):
        require(prev['frame'] == len(result) and
                cur['frame']-prev['frame'] == len(cur['frameRows']) == len(cur['locks']),
                'missing turn intervals')
        check_wakes(prev, cur)
        demand = cur['demand']
        pages = {r[0]:r[4:] for r in demand['rows']}
        wakes = demand.get('wakes', {})
        delayed = {}
        for frame, site, us in wakes.get('slow', []):
            caller = wakes['sites'][site]
            delayed.setdefault(frame, []).append([caller['symbol'], caller['site'], us])
        for i, (us, draws, wait, park) in enumerate(cur['frameRows']):
            frame = prev['frame']+i+1
            sizes = pages.get(frame, [0]*4)
            require(len(sizes) == 4 and 0 <= wait+park <= us+2, 'invalid frame accounting')
            result.append(dict(frame=frame, us=us, wait=wait, park=park, residual=max(0,us-wait-park),
                               draws=draws, locks=cur['locks'][i], pages=sizes,
                               slowWakes=delayed.get(frame, []),
                               setupUs=round(1000*cur['boundary']['setupMs']) if not i else 0))
    return result


def stalls(samples, limit=100000):
    """Group long Present intervals by the largest observed wall-time component.

    Music parks are a subset of yields, not extra pauses. Several parks may
    land in one interval. This doesn't identify what ran during a yield.
    """
    path_resume.summarize(samples)
    music = {}
    for sample in samples[1:]:
        for frame, us, _ in sample['parks']:
            music[frame] = music.get(frame, 0) + us
    groups = {key:[] for key in ('wait', 'music', 'otherYield', 'residual', 'tie')}
    for row in frames(samples):
        if row['us'] <= limit:
            continue
        # The combined yield and individual events round independently.
        parked = min(row['park'], music.get(row['frame'], 0))
        parts = dict(wait=row['wait'], music=parked, otherYield=row['park']-parked,
                     residual=row['residual'])
        peak = max(parts.values())
        keys = [key for key, us in parts.items() if us == peak]
        groups[keys[0] if len(keys) == 1 else 'tie'].append(row['frame'])
    return groups


def summarize(data, engine):
    verified = outdoor_io.evidence(data, engine)
    rows = frames(data['reload']['soak'])
    durations = [r['us'] for r in rows]
    thresholds = {label:runs(durations, limit) for label, limit in LIMITS.items()}
    require({k:v['intervals'] for k,v in thresholds.items()} == data['summary']['frames']['all']['overMs'],
            'inconsistent frame threshold counts')
    def slowest(field):
        return sorted(rows, key=lambda r: -r[field])[:20]
    slow = slowest('us')
    busy = slowest('residual')
    require(busy[0]['frame'] == verified['tail']['longestResidualFrame'], 'inconsistent residual ranking')
    return dict(engine=engine, metrics=verified['timing']['metrics'], gates=verified['timing']['status'],
                intervals=len(rows), thresholds=thresholds, peakLocks=data['pathTrial']['mostLocks'],
                receiptAndWait50=sum(bool(sum(r['pages'])) and r['wait'] >= 50000 for r in rows),
                slow20WithPages=sum(bool(sum(r['pages'])) for r in slow),
                residual20WithPages=sum(bool(sum(r['pages'])) for r in busy),
                elapsedTop=slow, residualTop=busy)


def compare(before, after):
    require(before['hostDigest'] == after['hostDigest'], 'different host scripts')
    a = summarize(before, 'store-pair')
    b = summarize(after, 'list-miss')
    with path_resume.lighting(True), path_trial.configuration('1'):
        camera = camera_match.compare(before, after)
    return dict(camera=camera, before=a, after=b)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reference', type=Path)
    cli.add_argument('candidate', type=Path)
    cli.add_argument('--output', type=Path, required=True)
    args = cli.parse_args()
    result = compare(json.loads(args.reference.read_bytes()), json.loads(args.candidate.read_bytes()))
    with args.output.open('x') as out:
        json.dump(result, out, separators=(',', ':'), allow_nan=False)
        out.write('\n')
    print(result['camera'])
