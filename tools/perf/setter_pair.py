"""Alternate positional and array COM setters during a single lit exterior run."""
import argparse
from hashlib import sha256
import json
import os
from pathlib import Path
from statistics import median
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require
from tools.perf import approach, frame_setters_soak, lock_cache, opt_soak, path_trial, view_trial
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.scalar_soak import SOAK

EFFECTS = ('canopy', 'specular', 'waterDepth')
PATTERNS = ('ABBABAAB', 'BAABABBA')
COM = '/web/host/com.mjs'


def instrument(routes):
    def edit(path, changes):
        mime, read = routes[path]
        source = read().decode()
        for marker, text in changes:
            require(source.count(marker) == 1, 'unexpected pair hook '+marker)
            source = source.replace(marker, text)
        raw = source.encode()
        routes[path] = mime, lambda: raw
        return sha256(raw).hexdigest()

    com = edit(COM, [
        ('export function guestCom(', '''let positional=false,eligible=0,fast=0;
export function setters(on) {
  const result=[Number(positional),eligible,fast];
  positional=on;
  eligible=fast=0;
  return result;
}
export function guestCom('''),
        ('        if (setter && obj.deviceSetter) {', '''        if (setter && obj.deviceSetter) eligible++;
        if (positional && setter && obj.deviceSetter) {
          fast++;''')])
    soak = edit(SOAK, [
        ("import {sceneSequence}", "import {setters} from '/web/host/com.mjs';\nimport {sceneSequence}"),
        ('  const locks=[];', '''  const locks=[],setterRows=[];
  const patterns=['ABBABAAB','BAABABBA'];
  const useSetter=i=>patterns[(samples.length-1)&1][i&7]==='B';'''),
        ('    await checkpoint(sample());', '''    await checkpoint(sample());
    setters(useSetter(0));'''),
        ('    const waitUs=Math.round(waitMs*1000)', '''    setterRows.push(setters(useSetter(setterRows.length+1)));
    const waitUs=Math.round(waitMs*1000)'''),
        ('yieldMs:parked,frameRows,locks:', 'yieldMs:parked,frameRows,setterRows:setterRows.splice(0),locks:'),
        ('          frameRows=[];', '''          frameRows=[];
          setters(useSetter(0));''')])
    return dict(com=com, soak=soak)


def groups(windows, pattern):
    sides = [[], []]
    differences, residual = [], []
    calls = [0, 0]
    for w in windows:
        frames = w['frameRows']
        modes = w['setterRows']
        require(len(frames) == len(modes), 'missing setter frames')
        for i, (mode, eligible, fast) in enumerate(modes):
            require(all(type(x) is int and x >= 0 for x in (mode, eligible, fast))
                    and mode == int(pattern[i % 8] == 'B') and fast == mode * eligible,
                    'inconsistent positional calls')
        for start in range(32, len(frames)-7, 8):
            difference = net = 0
            for j in range(start, start+8):
                mode, count, _ = modes[j]
                calls[mode] += count
                sides[mode].append(frames[j])
                us, _, wait, park = frames[j]
                sign = 1-2*mode
                difference += sign*us
                net += sign*(us-wait-park)
            differences.append(difference/4000)
            residual.append(net/4000)
    require(differences and min(calls)>0, 'insufficient setter samples')
    return dict(groups=len(differences), faster=sum(d>0 for d in differences),
                medianMs=median(differences), residualMs=median(residual),
                calls=calls, sides=[opt_soak.metrics(rows) for rows in sides])


def verify(data):
    game = data['reload']
    require(game['wasmSha256'] == LEAN_COLD and data['sidecarSha256'] == lock_cache.DIGEST,
            'wrong setter engine')
    require(data['frameSetters']['enabled'] is True and set(data['setterSources']) == {'com', 'soak'}
            and set(data['frameSetters']['sources']) == {COM, '/web/host/d3d_device.mjs'}
            and data['frameSetters']['sources'][COM] != data['setterSources']['com'],
            'missing setter instrumentation')
    for key in EFFECTS:
        row = data['ini']['settings'][key]
        require(not row['writes'] and 0 < row['reads'] <= 32 and
                all(e.get('stored') == '1' for e in row['events']), 'ambiguous override '+key)
    with view_trial.configuration(EFFECTS):
        require(path_trial.analyze(data, '1') == data['pathTrial'], 'inconsistent path summary')
    accept_exterior.check_audio(game, restart=True)
    accept_exterior.frame_io_summary(game['soak'])
    accept_exterior.check_batches(game['soak'])
    return {pattern: groups(game['soak'][i+1::2], pattern) for i, pattern in enumerate(PATTERNS)}


def run(image, chrome, key, build):
    setup = approach.install
    stamps = {}
    def install(routes):
        setup(routes)
        stamps.update(instrument(routes))
    with view_trial.configuration(EFFECTS), patch.object(approach, 'install', install):
        data = frame_setters_soak.run(image, chrome, key, build, LEAN_COLD, '1')
    data['setterSources'] = stamps
    data['setterPair'] = verify(data)
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(data['setterPair'])
