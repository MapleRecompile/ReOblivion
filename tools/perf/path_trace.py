"""Count batched path search entries by guest thread during disposable INI trials."""
import argparse
import base64
from hashlib import sha256
import json
import os
from pathlib import Path
import sys
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach, lock_cache, lock_sites, path_trial, plane_soak
from tools.perf.lean_engine import LEAN_COLD
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = 'e1ecbc9f1444fe592128e3b5607bd417a6645369823c696b07df66c83b35d6e5'
COUNTERS = """static volatile U GLOBAL path_main, path_other;
EXPOSE(paths) U paths(U other) {
    U a=path_main,b=path_other;
    return other?b:a;
}
"""


def extend(source):
    loop = 'static U loop(U budget,U limit,U thread,U teb) {'
    footer = '        site=load(last);\n        completed=n+1;'
    require(source.count(loop) == source.count(footer) == 1, 'unexpected poll loop')
    # Only count successful commits, both slot hits and the JS miss path.
    return source.replace(loop, COUNTERS + loop).replace(footer, """        if (p==enter && pc==0x669f9du) {
            path_main+=thread==1;
            path_other+=thread!=1;
        }
""" + footer)


def prepare(host):
    base = lock_cache.prepare(host)
    raw = lock_sites.compile_helper(host, extend)
    require(sha256(raw).hexdigest() == DIGEST, 'unexpected path probe')
    change(host, 'runtime', [
        (base64.b64encode(base).decode(), base64.b64encode(raw).decode()),
        ('lockBatch,lockCount,', 'lockBatch,lockCount,paths:()=>[candidate.paths(0)>>>0,candidate.paths(1)>>>0],')])
    return raw


def instrument(routes):
    mime, read = routes[SOAK]
    code = read().decode()
    for marker, new in [
        ('  const locks=[];', '''  const locks=[],pathRows=[];
  let priorPaths=rt.paths();'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const currentPaths=rt.paths();
        if (currentPaths.some((x,i)=>x!==priorPaths[i])) {
          pathRows.push([frame,currentPaths[0]-priorPaths[0],currentPaths[1]-priorPaths[1]]);
          priorPaths=currentPaths;
        }'''),
        ('lockHits:rt.lockCount(),', 'lockHits:rt.lockCount(),paths:priorPaths,pathRows:pathRows.splice(0),')]:
        require(code.count(marker) == 1, 'unexpected path hook')
        code = code.replace(marker, new)
    routes[SOAK] = mime, lambda: code.encode()


def summarize(samples):
    first = samples[0]
    require(first['frame'] == 0 and not first['pathRows'], 'unexpected path preroll')
    totals = list(first['paths'])
    require(len(totals) == 2 and all(type(n) is int and n>=0 for n in totals), 'bad path totals')
    events = []
    for before, after in zip(samples, samples[1:]):
        prior = before['frame']
        for frame, main, other in after['pathRows']:
            require(all(type(n) is int for n in (frame, main, other)) and prior < frame <= after['frame']
                    and min(main, other)>=0 and main+other>0, 'invalid path row')
            index = frame-before['frame']-1
            us, draws, wait, park = after['frameRows'][index]
            events.append(dict(frame=frame, main=main, other=other, ms=us/1000,
                               locks=after['locks'][index], draws=draws, waitMs=wait/1000, yieldMs=park/1000))
            totals[0] += main
            totals[1] += other
            prior = frame
        require(totals == after['paths'], 'path totals disagree')
    return dict(activeFrames=len(events), main=totals[0]-first['paths'][0], other=totals[1]-first['paths'][1],
                busiest=max(events, key=lambda r:r['main']+r['other'], default=None))


def verify(data, mode):
    from tools import accept_exterior
    game = data['reload']
    require(data['sidecarSha256'] == DIGEST and game['wasmSha256'] == LEAN_COLD,
            'unexpected path build')
    result = path_trial.analyze(data, mode)
    result.update(summarize(game['soak']))
    accept_exterior.check_audio(game, restart=True)
    accept_exterior.frame_io_summary(game['soak'])
    accept_exterior.check_batches(game['soak'])
    return result


def compare(baseline, candidate):
    from tools.perf import camera_match
    runs = []
    for data, mode in ((baseline, '0'), (candidate, '1')):
        require(verify(data, mode) == data['pathTrial'], 'inconsistent path report')
        # The full INI was validated above under its own explicit pathing mode.
        # Recheck the five common graphics overrides with the camera verifier.
        settings = dict(data['ini']['settings'])
        del settings['pathing']
        runs.append(dict(data, ini=dict(data['ini'], settings=settings)))
    return camera_match.compare(*runs)


def run(image, chrome, key, build, mode):
    launch = plane_soak.inline_run

    def measured(image, chrome, key, build, digest, name, setup, *, module, seconds):
        require(module is lock_cache and digest == LEAN_COLD, 'unexpected baseline')
        def probe(routes, host):
            setup(routes, host)
            instrument(routes)
        return launch(image, chrome, key, build, digest, name, probe,
                      module=sys.modules[__name__], seconds=seconds)

    with path_trial.configuration(mode), patch.object(plane_soak, 'inline_run', measured):
        data = approach.run(image, chrome, key, build, LEAN_COLD, seconds=120, preset='distance')
    data['pathTrial'] = verify(data, mode)
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--background', choices=('0', '1'), required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.background)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'))
    print(data['pathTrial'])
