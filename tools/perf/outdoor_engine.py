"""Measure lean engines with identical JS and no extra guest probes."""
import argparse
from hashlib import sha256
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import require
from tools.perf import (approach, camera_match, combined, frame_budget, lean_engine, list_miss, lock_cache,
                        object_list, path_resume, path_trial, stability, store_release, view_trial)

ENGINES = {'cold': lean_engine.LEAN_COLD, 'inline': combined.LEAN_INLINE, 'compose': lean_engine.LEAN_COMPOSE,
           'combined-transform': lean_engine.LEAN_COMBINED_TRANSFORM, 'store-pair': store_release.LEAN,
           'list-miss': list_miss.LEAN, 'object-list': object_list.LEAN}


def freeze(routes, pinned=None):
    """Bind the actual scripts before launch so a concurrent edit cannot mix host versions."""
    digest = sha256()
    names = sorted(name for name in routes if name.endswith(('.mjs', '.js')))
    require(names and (not pinned or names == sorted(pinned)), 'changed script set')
    for name in names:
        mime, read = routes[name]
        raw = pinned[name] if pinned is not None and name in pinned else read()
        if pinned is not None:
            pinned[name] = raw
        digest.update(name.encode()+b'\0'+sha256(raw).digest())
        routes[name] = mime, lambda data=raw: data
    return digest.hexdigest()


def verify(data, engine):
    game = data['reload']
    samples = game['soak']
    require(game['wasmSha256'] == ENGINES[engine] and data['sidecarSha256'] == lock_cache.DIGEST
            and data['continuousBatch'] and data['mathBatch'], 'unexpected player build')
    require(len(bytes.fromhex(data['hostDigest'])) == 32, 'invalid host digest')
    with path_resume.lighting(True), path_trial.configuration('1'):
        require(path_trial.analyze(data, '1') == data['pathTrial'], 'changed path trial')
        view_trial.check_effects(data, view_trial.LIGHTING)
        timing = stability.analyze(data)
    accept_exterior.check_audio(game, restart=True)
    accept_exterior.check_batches(samples)
    require(path_resume.summarize(samples) == data['musicResume'], 'missing music resume')
    if game.get('musicMailbox') is not None:
        # The shared path may complete every buffered read before a normal
        # priority promotion. Require proof of the alternate delivery path.
        from tools.perf import music_shared
        activity = music_shared.summarize(game)
        require(activity['early'] > 0 and activity['shared']['turns'] > 0, 'missing shared delivery')
    else:
        require(data['musicResume']['boosts'] > 0, 'missing music resume')
    return dict(timing=timing, budget=frame_budget.budget(samples),
                excess=frame_budget.receipt_excess(samples))


def compare(cold, inline, variant='inline'):
    require(variant in ENGINES and variant != 'cold', 'expected a cold comparison variant')
    require(cold['hostDigest'] == inline['hostDigest'], 'different host scripts')
    summaries = [verify(data, engine) for data, engine in ((cold, 'cold'), (inline, variant))]
    with path_resume.lighting(True), path_trial.configuration('1'):
        camera = camera_match.compare(cold, inline)
    return dict(camera=camera, runs=summaries)


def run(image, chrome, key, build, engine, pinned=None):
    setup, browser = approach.install, accept_exterior.check_browser
    scripts = []

    def install(routes):
        setup(routes)
        path_resume.instrument(routes)

    def launch(*args, **kwargs):
        scripts.append(freeze(kwargs['routes'], pinned))
        return browser(*args, **kwargs)

    with path_resume.lighting(True), path_trial.configuration('1'), \
            patch.object(approach, 'install', install), patch.object(accept_exterior, 'check_browser', launch):
        data = approach.run(image, chrome, key, build, ENGINES[engine], seconds=120, preset='distance')
        data['pathTrial'] = path_trial.analyze(data, '1')
    data['hostDigest'], = scripts
    data['musicResume'] = path_resume.summarize(data['reload']['soak'])
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--engine', choices=ENGINES, required=True)
    cli.add_argument('--second-build', type=Path, help='compare against cold, or inline if cold is first, with the same scripts')
    cli.add_argument('--second-output', type=Path)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    require(bool(args.second_build) == bool(args.second_output), 'missing second input or output')
    jobs = [(args.engine, args.build, args.output)]
    if args.second_output:
        require(not args.second_output.exists() and args.second_output.parent.is_dir() and
                args.output.resolve() != args.second_output.resolve(), 'fresh second output required')
        other = 'inline' if args.engine == 'cold' else 'cold'
        jobs.append((other, args.second_build, args.second_output))
    pinned, reports = {}, {}
    for name, build, output in jobs:
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, build, name, pinned)
        with output.open('x') as out:
            json.dump(data, out, separators=(',', ':'), allow_nan=False)
        print(name, verify(data, name)['timing'], flush=True)
        reports[name] = data
    if len(reports) == 2:
        variant, = reports.keys() - {'cold'}
        print(compare(reports['cold'], reports[variant], variant)['camera'])
