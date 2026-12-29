"""Measure the actor flag return path in alternating frames of one lit exterior."""
import argparse
import json
import os
from pathlib import Path
from statistics import median
from unittest.mock import patch

from tools import accept_exterior
from tools.analyze.pe import ROOT, require
from tools.perf import lock_soak, opt_soak, outdoor_engine, path_resume
from tools.perf.scalar_soak import SOAK
from tools.perf.setter_pair import PATTERNS

CONTROL = '9f749201b809e066792f3f3c2635c2b9b2eccfd751cee465172f45abd3314da5'


def instrument(routes, baseline=False, diagnose=False):
    def edit(path, changes):
        mime, read = routes[path]
        code = read().decode()
        for marker, replacement in changes:
            require(code.count(marker) == 1, 'unexpected thread tail hook '+marker)
            code = code.replace(marker, replacement)
        routes[path] = mime, lambda: code.encode()

    edit(lock_soak.RUNTIME, [
        ('  function lockBatch(on) {', '  w.thread_tail_select(0);\n  function lockBatch(on) {'),
        ('sidecarActive:!!candidate,', '''sidecarActive:!!candidate,tailSelect:w.thread_tail_select,
    tailCounts:()=>[0,1,2].map(i=>w.thread_tail_count(i)>>>0),''')])
    edit(SOAK, [
        ('  const locks=[];', '''  const locks=[],tails=[];
  const patterns='''+json.dumps(PATTERNS)+''';
  let tailOn,priorTail=rt.tailCounts();
  function selectTail() {
    tailOn=+(patterns[(samples.length-1)&1][tails.length&7]==='B');
    rt.tailSelect('''+('0' if baseline else 'tailOn')+''');
  }'''),
        ('    await checkpoint(sample());', '    await checkpoint(sample());\n    selectTail();'),
        ('    const waitUs=Math.round(waitMs*1000)', '''    const nextTail=rt.tailCounts();
    tails.push([tailOn,...nextTail.map((v,i)=>(v-priorTail[i])>>>0)]);
    priorTail=nextTail;
    selectTail();
    const waitUs=Math.round(waitMs*1000)'''),
        ('frameRows,parks:parks.splice(0)', 'frameRows,tails:tails.splice(0),parks:parks.splice(0)'),
        ('          frameRows=[];', '          frameRows=[];\n          selectTail();')])

    if diagnose:
        for name in ('/tools/perf/soak_drift.mjs', '/tools/contact_input.mjs'):
            routes[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
        edit('/web/host/dinput.mjs', [
            ('export function directInput(', """import {keyboard as driftKeys} from '/tools/perf/soak_drift.mjs';
export function directInput("""),
            ('          return data.call(name,args,frame);', """          {
            const result=data.call(name,args,frame);
            if (kb && name==='GetDeviceState' && a===256 && result===0) driftKeys(guest,b);
            return result;
          }""")])
        edit(SOAK, [
            ('import {sceneSequence}', """import {driftProbe} from '/tools/perf/soak_drift.mjs';
import {sceneSequence}"""),
            ('  let previous=start,', '  const drift=driftProbe(rt,start);\n  let previous=start,'),
            ('    frame++;', '''    frame++;
    drift.record(frame,at,at-previous,samples[0].position);'''),
            ('    checkSoakPosition(samples,row);', '''    try {checkSoakPosition(samples,row);}
    catch (error) {throw Error(error.message+' trace='+JSON.stringify(drift.rows));}''')])


def groups(windows, pattern):
    sides = [[], []]
    differences, residual, counts = [], [], []
    for w in windows:
        frames, modes = w['frameRows'], w['tails']
        require(len(frames) == len(modes), 'missing actor frames')
        for i, (mode, hits, misses, equal) in enumerate(modes):
            require(all(type(x) is int and 0 <= x < 2**32 for x in (mode, hits, misses, equal))
                    and mode == int(pattern[i % 8] == 'B') and equal <= hits
                    and (mode or hits+misses == 0), 'invalid actor counters')
        for start in range(opt_soak.WARMUP, len(frames)-7, 8):
            total = net = 0
            for i in range(start, start+8):
                mode, *calls = modes[i]
                if mode:
                    counts.append(calls)
                sides[mode].append(frames[i])
                us, _, wait, park = frames[i]
                total += (1-2*mode)*us
                net += (1-2*mode)*(us-wait-park)
            differences.append(total/4000)
            residual.append(net/4000)
    require(counts and any(row[0] for row in counts), 'insufficient actor samples')
    hits, misses, equal = zip(*counts)
    return dict(groups=len(differences), faster=sum(d>0 for d in differences),
                medianMs=median(differences), residualMs=median(residual),
                hits=sum(hits), misses=sum(misses), equal=sum(equal), medianHits=median(hits),
                maxHits=max(hits), sides=[opt_soak.metrics(rows) for rows in sides])


def verify(data):
    require(type(data['baseline']) is bool and type(data['diagnostic']) is bool, 'invalid trial mode')
    samples = data['reload']['soak']
    accept_exterior.check_soak(data['reload'], {i: {} for i in range(len(samples))}, 120, 1920*1080)
    with patch.dict(outdoor_engine.ENGINES, tail=CONTROL):
        trial = outdoor_engine.verify(data, 'tail')
    if data['baseline']:
        for n, row in enumerate(samples[1:]):
            pattern = PATTERNS[n%2]
            require(row['tails'] == [[int(pattern[i%8] == 'B'), 0, 0, 0]
                                     for i in range(len(row['frameRows']))], 'active baseline')
        return dict(trial=trial, pairs={})
    pairs = {p: groups(samples[i+1::2], p) for i, p in enumerate(PATTERNS)}
    peak = max((dict(frame=a['frame']+i, hits=hits, equal=equal, ms=us/1000,
                     waitMs=wait/1000, parkMs=park/1000, locks=locks)
                for a, b in zip(samples, samples[1:])
                for i, ((mode, hits, _, equal), (us, _, wait, park), locks)
                in enumerate(zip(b['tails'], b['frameRows'], b['locks'], strict=True), 1) if mode),
               key=lambda row: row['hits'])
    return dict(trial=trial, pairs=pairs, peak=peak)


def run(image, chrome, key, build, baseline=False, diagnose=False):
    setup = path_resume.instrument

    def install(routes):
        setup(routes)
        instrument(routes, baseline, diagnose)

    with patch.dict(outdoor_engine.ENGINES, tail=CONTROL), patch.object(path_resume, 'instrument', install):
        data = outdoor_engine.run(image, chrome, key, build, 'tail')
    data['baseline'] = baseline
    data['diagnostic'] = diagnose
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--baseline', action='store_true', help='keep the selector off in both arms')
    cli.add_argument('--diagnose', action='store_true', help='capture movement keys and contacts on drift')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.baseline, args.diagnose)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    result = verify(data)
    print(dict(diagnostic=data['diagnostic'], baseline=data['baseline'],
               timing=result['trial']['timing'], pairs=result['pairs'], peak=result.get('peak')))
