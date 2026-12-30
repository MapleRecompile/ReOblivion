"""Profile the lock peak in the paced, named 1080p exterior replay."""
import argparse
import json
from math import ceil, floor
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import (chrome_cpu, compose_cold, lock_soak, outdoor_cpu,
                        outdoor_engine, outdoor_io, spike_cpu)
from tools.perf.scalar_soak import SOAK


def install(routes, host, *, base=lock_soak.install, **options):
    spike_cpu.instrument(routes)
    base(routes, host, **options)
    mime, read = routes[SOAK]
    code = read().decode()
    for old, new in [
        ('at-start>=91000', 'at-start>=96000'),
        ('at-start>=117000', 'at-start>=108000'),
        ('        locks.push(totalLocks-lastLocks);', '''        locks.push(totalLocks-lastLocks);
        if (spike && frame>spike.first && (!spike.last || frame===spike.last) &&
            (!spike.peak || totalLocks-lastLocks>spike.peak.locks))
          spike.peak={frame,locks:totalLocks-lastLocks,endMs:at-start};''')]:
        require(code.count(old) == 1, 'unexpected late CPU hook '+old)
        code = code.replace(old, new)
    routes[SOAK] = mime, lambda: code.encode()


def locate(data):
    """Bound the peak time from independently rounded Present intervals."""
    peak = data['pathTrial']['mostLocks']
    samples = data['reload']['soak']
    require(len(samples) == 5 and samples[0]['frame'] == 0, 'missing late checkpoints')
    best, frame = -1, None
    for prev, cur in zip(samples, samples[1:]):
        require(len(cur['locks']) == len(cur['frameRows']) == cur['frame']-prev['frame'] > 0,
                'incomplete lock series')
        for i, count in enumerate(cur['locks'], prev['frame']+1):
            if count > best:
                best, frame = count, i
    prev, last = samples[-2:]
    n = frame-prev['frame']
    require(n > 0 and (best, frame) == (peak['locks'], peak['frame']), 'invalid late lock peak')
    us, draws, wait, park = last['frameRows'][n-1]
    rows = [r for r in last['demand']['rows'] if r[0] == frame]
    require(len(rows) == 1 and rows[0][1:4] == [us, wait, park] and
            [us/1000, draws, wait/1000, park/1000] ==
            [peak['ms'], peak['draws'], peak['waitMs'], peak['yieldMs']], 'peak timing mismatch')
    # Each recorded interval rounds upwards by less than one microsecond.
    upper = prev['elapsedMs'] + sum(r[0] for r in last['frameRows'][:n])/1000
    return (upper-n/1000, upper), rows[0]


def slices(spike, peak, profile):
    ticks = profile['ticks']
    require(96000 <= spike['begin'] <= spike['armed'] <= spike['leading'][0] <
            spike['leading'][1] < 108000 <= spike['end'] <= spike['trailing'][0] <
            spike['trailing'][1] <= spike['closed'], 'invalid late CPU window')
    previous = -1
    for at, index in ticks:
        require(type(at) is int and 0 <= at <= profile['elapsedUs'] and previous <= at and
                type(index) is int and 0 <= index < len(profile['labels']), 'invalid CPU tick')
        previous = at
    low, high = spike_cpu.alignment(spike, profile)
    require(low <= spike['armed']+1 and high >= spike['begin']-1 and
            low+profile['elapsedUs']/1000 <= spike['closed']+1 and
            high+profile['elapsedUs']/1000 >= spike['trailing'][1]-1, 'profile outside clock brackets')
    stamp = spike['peak']
    end = stamp['endMs']
    start = end - peak['ms']
    require(spike['first'] < stamp['frame'] == peak['frame'] <= spike['last'] and
            stamp['locks'] == peak['locks'] and peak['ms'] > 50 and
            spike['leading'][1] < start-1100 and end+1100 < spike['end'],
            'lock peak outside CPU window')
    # frameRows rounds elapsed time up. Remove one millisecond at each
    # boundary in addition to the entire uncertainty of the two clocks.
    lo = ceil((start-low+1)*1000)
    hi = floor((end-high-1)*1000)
    require(hi-lo > 30000, 'short peak interior')
    return dict(originBoundsMs=[low, high], profileUs=profile['elapsedUs'],
                before=spike_cpu.segment(profile, lo-1000000, lo-100000),
                during=spike_cpu.segment(profile, lo, hi),
                after=spike_cpu.segment(profile, hi+100000, hi+1000000))


def run(image, chrome, key, build, interval):
    require(interval in (100, 173, 500), 'invalid CPU interval')

    def launch(browser):
        with patch.object(lock_soak, 'install', install):
            return outdoor_io.run(image, browser, key, build, engine=outdoor_cpu.ENGINE, timer=True)

    with patch.dict(outdoor_engine.ENGINES, {outdoor_cpu.ENGINE: compose_cold.COMBINED_TRANSFORM}):
        data, profiles = chrome_cpu.capture(chrome, interval, launch, expected=1)
        trial = outdoor_io.evidence(data, outdoor_cpu.ENGINE)
    game = data['reload']
    last = game['soak'][-1]
    peak = data['pathTrial']['mostLocks']
    spike = last['spike']
    bounds, row = locate(data)
    require(bounds[0]-.001 <= spike['peak']['endMs'] <= bounds[1]+.001, 'inconsistent peak time')
    return dict(wasm=game['wasmSha256'], host=data['hostDigest'], browser=game['browser'],
                interval=interval, spike=spike, peak=peak, demand=row, music=game['music'],
                requestPeaks=trial['io']['peaks'], **slices(spike, peak, profiles[0]))


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--interval', type=int, default=173)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    report = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.interval)
    with args.output.open('x') as out:
        json.dump(report, out, indent=2, allow_nan=False)
        out.write('\n')
    print(report['peak'], report['during']['hits'])
