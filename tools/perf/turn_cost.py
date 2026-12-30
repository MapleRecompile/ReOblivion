"""Compare observed time per Present, keeping script, music and camera differences visible."""
import json
from statistics import mean, median

from tools.analyze.pe import REPORT, require
from tools.perf import camera_match, outdoor_io, path_resume, path_trial

TRIALS = ('compact-clock','compact-isolated','compact-shared','rice-clock',
          'rice-shared-clock','rice-render-cpu')


def costs(data):
    game = data['reload']
    timing = outdoor_io.evidence(data,'object-list')['timing']
    samples = game['soak']
    rows,ordinary = [],[]
    for prev,window in zip(samples,samples[1:]):
        music = {item[0] for item in window['parks']}
        pages = {item[0] for item in window['demand']['rows'] if sum(item[4:])}
        for n,row in enumerate(window['frameRows'],prev['frame']+1):
            rows.append(row)
            if n>prev['frame']+1 and not row[2] and n not in music and n not in pages:
                ordinary.append(row[0])
    n = len(rows)
    # Individual rows are rounded upward. Use the original stopwatch for
    # total duration, and the event rows for the two explicit components.
    ms = samples[-1]['elapsedMs']/n
    wait = mean(r[2] for r in rows)/1000
    park = mean(r[3] for r in rows)/1000
    low,high = timing['metrics']['fps']
    require(n==timing['intervals'] and low<=1000/ms<=high,'inconsistent elapsed time')
    return dict(fps=1000/ms,meanMs=ms,waitMs=wait,yieldMs=park,remainingMs=ms-wait-park,
                draws=mean(r[1] for r in rows),ordinary=len(ordinary),medianMs=median(ordinary)/1000,
                worst10s=timing['metrics']['worst10sFps'][0],shared=game.get('musicMailbox') is not None,
                traced='renderClock' in data,host=data['hostDigest'])


def series():
    runs = {tag:json.loads((REPORT/f'outdoor-object-list-{tag}-io3-120s-1920x1080-f7d07887f563-local.json').read_bytes())
            for tag in TRIALS}
    baseline = runs[TRIALS[0]]
    result = {}
    with path_resume.lighting(True), path_trial.configuration('1'):
        for tag,data in runs.items():
            require(all(baseline['reload'][k]==data['reload'][k] for k in ('wasmSha256','browser','resolution')),
                    'different engine, browser or display')
            camera = camera_match.compare(baseline,data)
            result[tag] = dict(**costs(data),cameraMatch=camera['comparable'],maxXY=camera['maxXY'])
    return result


if __name__=='__main__':
    print(json.dumps(series(),indent=2))
