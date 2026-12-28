"""Sample exclusive V8 leaves during 40 real outdoor WebGPU intervals."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
import shlex
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import accept_gate_cache as gate
from tools.analyze.pe import require


def instrument(routes):
    name='/tests/host/save_scene.mjs'
    mime,load=routes[name]
    code=load().decode()
    mark='player?.present(rt,trace.sceneSwaps);'
    require(code.count(mark)==1,'missing or ambiguous scene Present')
    data=code.replace(mark,mark+"""
        const offset=trace.sceneSwaps-player.quest.controlsAt-exterior.options.detour.record.exterior?.down;
        if (offset===4) console.profile('walk-steady');
        if (offset===44) console.profileEnd('walk-steady');""").encode()
    routes[name]=(mime,lambda:data)
    return routes


def run(image,chrome,key,build,interval):
    if not interval:
        pair=gate.pair(image,chrome,key,walk=build)
        return summarize(pair,[None,None])
    serve=gate.server_routes
    with patch.object(gate,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        pair,profiles=capture(chrome,interval,lambda launcher:gate.pair(image,launcher,key,walk=build))
    return summarize(pair,profiles)


def capture(chrome,interval,launch,*,expected=2):
    """Use a private pipe, then discard the temporary launcher and profile log."""
    with TemporaryDirectory() as directory:
        log=Path(directory)/'summary'
        launcher=Path(directory)/'chrome'
        command=shlex.join(['node',str(Path(__file__).resolve().with_suffix('.mjs')),
                            str(chrome.resolve()),str(log),str(interval)])
        launcher.write_text('#!/bin/sh\nexec '+command+' "$@"\n')
        launcher.chmod(0o700)
        result=launch(launcher)
        events=[json.loads(line) for line in log.read_text().splitlines()]
    profiles=[e for e in events if e['event']=='result']
    require(len(profiles)==expected and all(profile['interval']==interval for profile in profiles),
            'missing CPU sample: '+str([e['event'] for e in events]))
    return result,profiles


def profile_summary(profile,window):
    hits=Counter()
    for kind,_,first,second in profile['rows']:
        hits[kind]+=first+second
    require(sum(hits.values())==profile['samples'] and
            all(hits[k] for k in ('router','zone','unit','fn')),'unresolved Wasm samples')
    require(abs(profile['elapsedUs']-window)<window/20,'profile and Present windows diverged')
    wasm=sum(hits[k] for k in ('router','zone','unit','fn','wasm'))
    # Each row is (category, label, first half hits, second half hits).
    # Retain dispersion as well as the biggest individual targets.
    hot={}
    for kind in ('router','unit','zone','fn','js'):
        rows=[r[1:] for r in profile['rows'] if r[0]==kind]
        hot[kind]=dict(labels=len(rows),top=rows[:10])
    return dict({k:profile[k] for k in ('samples','interval','elapsedUs','gaps')},
                hits=dict(hits),hot=hot,wasm=wasm,routeSharePct=round(100*hits['router']/wasm,2))


def summarize(pair,profiles):
    require(len(profiles)==2,'need cold and warm results')
    result={k:pair[k] for k in ('wasmSha256','moduleSha256','sourceWasm')}
    for label,profile in zip(('cold','warm'),profiles):
        row=pair[label]
        intervals=row['intervals'][4:]
        draws=row['walkPrograms'][4:]
        require(len(intervals)==len(draws)==40 and min(intervals)>0 and min(draws)>0 and
                row['movement']['polls']==24,'unexpected walk window')
        window=sum(intervals)
        result[label]=dict(browser=row['browser'],forward=row['movement']['forward'],
                           draws=sum(draws),intervalUs=intervals,meanMs=round(window/40000,3))
        if profile is None:
            continue
        result[label].update(profile_summary(profile,window))
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--interval',type=int,choices=(0,100,173),default=100)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a new report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.interval)
    with args.output.open('x') as out:
        out.write(json.dumps(result,indent=2)+'\n')
