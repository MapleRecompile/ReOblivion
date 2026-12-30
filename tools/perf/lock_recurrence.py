"""Compare the highest lock-count interval in each exterior IO3 soak."""
import json
from statistics import median

from tools.analyze.pe import REPORT, require
from tools.perf import path_clock, path_resume, path_trial


def start_ms(samples, frame):
    """Anchor at the previous checkpoint to limit per-frame rounding drift."""
    for prev, cur in zip(samples, samples[1:]):
        if prev['frame'] < frame <= cur['frame']:
            before = frame - prev['frame'] - 1
            return prev['elapsedMs'] + sum(r[0] for r in cur['frameRows'][:before]) / 1000
    raise ValueError('frame outside soak')


def measure(data):
    game = data['reload']
    require((game['resolution'], game['cell'], game['autoBytes']) == ('1920x1080', 24125, 736519),
            'unexpected exterior')
    with path_resume.lighting(True):
        trial = path_trial.analyze(data, '1')
    require(all(data['pathTrial'][k] == v for k, v in trial.items()), 'stale path trial')
    peak = trial['mostLocks']
    samples = game['soak']
    elapsed = samples[-1]['elapsedMs']
    count = samples[-1]['frame']
    # Optimistic bound if the peak alone cost zero, all other intervals unchanged.
    gain = count * 1000 / (elapsed - peak['ms']) - count * 1000 / elapsed
    row = dict(**peak, startS=start_ms(samples, peak['frame']) / 1000,
               slowest=peak['frame'] == trial['slowest']['frame'], maxGain=gain)
    if data['sidecarSha256'] == path_clock.DIGEST:
        clock = path_clock.evidence(data)
        require(clock['frame'] == peak['frame'], 'clock probe missed lock peak')
        row['clock'] = {k: clock[k] for k in ('previous', 'common', 'low', 'lowSubmitted')}
    return row


def compare(rows):
    stats = {}
    for field in ('startS', 'frame', 'locks', 'ms', 'waitMs', 'maxGain'):
        values = [r[field] for r in rows]
        stats[field] = [min(values), median(values), max(values)]
    return dict(runs=len(rows), slowest=sum(r['slowest'] for r in rows),
                clocks=sum('clock' in r for r in rows), minMedianMax=stats)


if __name__ == '__main__':
    rows = {}
    for path in sorted(REPORT.glob('*-io3-120s-1920x1080-*-local.json')):
        data = json.loads(path.read_bytes())
        if 'pathTrial' in data:
            rows[path.name] = measure(data)
    print(json.dumps(dict(summary=compare(list(rows.values())), runs=rows), indent=2))
